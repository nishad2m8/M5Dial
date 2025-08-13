#include "incubator_screen.h"
#include "ui.h"
#include "images.h"
#include <Arduino.h>
#include "screen_manager.h"
#include "dht22_sensor.h"

// Define incubation parameters for each egg type
const IncubatorScreen::IncubationParams IncubatorScreen::egg_params[EGG_COUNT] = {
    {37.5, 55.0, 21},  // Chicken: 37.5°C, 55% humidity, 21 days
    {37.5, 65.0, 28},  // Duck: 37.5°C, 65% humidity, 28 days
    {37.6, 45.0, 17},  // Quail: 37.6°C, 45% humidity, 17 days
    {39.0, 90.0, 99}   // Dragon: 39.0°C, 90% humidity, 35 days (fictional)
};

IncubatorScreen::IncubatorScreen()
    : current_egg_type(EGG_CHICKEN)
    , temperature(25.0)  // Default room temp
    , humidity(50.0)     // Default humidity
    , days_left(21)
    , heater_on(false)
    , humidifier_on(false)
    , egg_image_obj(nullptr)
    , last_sensor_update(0)
    , target_temp(37.5)
    , target_humidity(55.0)
{
}

static void temp_arc_event_handler(lv_event_t * e) {
    lv_obj_t * arc = (lv_obj_t *)lv_event_get_target(e);
    int value = lv_arc_get_value(arc);
    float temp = value / 2.0;  // Convert from 0-100 to 0-50°C
    
    // Update the label
    if (objects.label_temp_ideal) {
        char temp_str[32];
        snprintf(temp_str, sizeof(temp_str), "Ideal - %.1f", temp);
        lv_label_set_text(objects.label_temp_ideal, temp_str);
    }
}

static void humidity_arc_event_handler(lv_event_t * e) {
    lv_obj_t * arc = (lv_obj_t *)lv_event_get_target(e);
    int value = lv_arc_get_value(arc);
    
    // Update the label
    if (objects.label_hum_ideal) {
        char hum_str[32];
        snprintf(hum_str, sizeof(hum_str), "Ideal - %d", value);
        lv_label_set_text(objects.label_hum_ideal, hum_str);
    }
}

void IncubatorScreen::init() {
    // Set initial values
    temperature = 25.0;  // Start with room temp
    humidity = 50.0;
    
    // Find egg image object
    egg_image_obj = nullptr;
    uint32_t child_count = lv_obj_get_child_count(objects.incubator);
    
    for (uint32_t i = 0; i < child_count; i++) {
        lv_obj_t* child = lv_obj_get_child(objects.incubator, i);
        if (lv_obj_check_type(child, &lv_image_class)) {
            lv_coord_t x = lv_obj_get_x(child);
            lv_coord_t y = lv_obj_get_y(child);
            if (x == 95 && y == 174) {
                egg_image_obj = child;
                break;
            }
        }
    }
    
    // Add event handlers for the ideal arcs
    if (objects.arc_temp_ideal) {
        lv_obj_add_event_cb(objects.arc_temp_ideal, temp_arc_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
    }
    
    if (objects.arc_humidty_ideal) {
        lv_obj_add_event_cb(objects.arc_humidty_ideal, humidity_arc_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
    }
    
    // Initialize display
    update_display();
    
    Serial.println("IncubatorScreen initialized");
}

void IncubatorScreen::set_egg_type(EggType type) {
    current_egg_type = type;
    const IncubationParams& params = egg_params[type];
    days_left = params.incubation_days;
    target_temp = params.target_temp;
    target_humidity = params.target_humidity;
    
    // Update egg icon
    if (egg_image_obj) {
        const void* new_src = nullptr;
        switch (type) {
            case EGG_CHICKEN: new_src = &img_egg_chicken; break;
            case EGG_DUCK: new_src = &img_egg_duck; break;
            case EGG_QUAIL: new_src = &img_egg_quail; break;
            case EGG_DRAGON: new_src = &img_egg_dragon; break;
        }
        if (new_src) {
            lv_image_set_src(egg_image_obj, new_src);
        }
    }
    
    // Update ideal temperature arc (0-100 scale)
    if (objects.arc_temp_ideal) {
        // Map temperature to 0-100 scale (assuming 0°C = 0, 50°C = 100)
        int ideal_temp_value = (int)(target_temp * 2);  // Simple mapping
        ideal_temp_value = constrain(ideal_temp_value, 0, 100);
        lv_arc_set_value(objects.arc_temp_ideal, ideal_temp_value);
        Serial.printf("Set ideal temp arc to %d for %.1f°C\n", ideal_temp_value, target_temp);
    }
    
    // Update ideal humidity arc (already 0-100)
    if (objects.arc_humidty_ideal) {
        lv_arc_set_value(objects.arc_humidty_ideal, (int)target_humidity);
    }
    
    // Update ideal labels
    if (objects.label_temp_ideal) {
        char temp_str[32];
        snprintf(temp_str, sizeof(temp_str), "Ideal - %.1f", target_temp);
        lv_label_set_text(objects.label_temp_ideal, temp_str);
    }
    
    if (objects.label_hum_ideal) {
        char hum_str[32];
        snprintf(hum_str, sizeof(hum_str), "Ideal - %.0f", target_humidity);
        lv_label_set_text(objects.label_hum_ideal, hum_str);
    }
    
    update_display();
}

void IncubatorScreen::update() {
    update_display();
}

void IncubatorScreen::update_sensor_data() {
    // Get readings from DHT22 sensor (thread-safe)
    if (g_dht22_sensor.is_valid()) {
        temperature = g_dht22_sensor.get_temperature();
        humidity = g_dht22_sensor.get_humidity();
    }
    
    // Read current ideal arc values to get target settings
    if (objects.arc_temp_ideal) {
        int temp_arc_value = lv_arc_get_value(objects.arc_temp_ideal);
        target_temp = temp_arc_value / 2.0;  // Convert from 0-100 to 0-50°C
    }
    
    if (objects.arc_humidty_ideal) {
        target_humidity = (float)lv_arc_get_value(objects.arc_humidty_ideal);
    }
    
    // Update control logic based on target values
    // Heater control with hysteresis
    if (temperature < target_temp - 0.5) {
        heater_on = true;
    } else if (temperature > target_temp + 0.5) {
        heater_on = false;
    }
    
    // Humidifier control with hysteresis
    if (humidity < target_humidity - 5.0) {
        humidifier_on = true;
    } else if (humidity > target_humidity + 5.0) {
        humidifier_on = false;
    }
    
    // Debug control state changes
    static bool last_heater = false;
    static bool last_humidifier = false;
    static float last_target_temp = 0;
    static float last_target_hum = 0;
    
    if (heater_on != last_heater || humidifier_on != last_humidifier || 
        target_temp != last_target_temp || target_humidity != last_target_hum) {
        Serial.printf("Control Update: Temp=%.1f°C (target %.1f), Heater=%s | Hum=%.0f%% (target %.0f), Humidifier=%s\n",
                     temperature, target_temp, heater_on ? "ON" : "OFF",
                     humidity, target_humidity, humidifier_on ? "ON" : "OFF");
        last_heater = heater_on;
        last_humidifier = humidifier_on;
        last_target_temp = target_temp;
        last_target_hum = target_humidity;
    }
}

void IncubatorScreen::update_display() {
    // Update sensor data every 500ms (more frequent than DHT22 updates for responsive UI)
    unsigned long current_time = millis();
    if (current_time - last_sensor_update >= 500) {
        update_sensor_data();
        last_sensor_update = current_time;
    }
    
    // Update temperature label
    if (objects.label_temp) {
        char temp_str[16];
        snprintf(temp_str, sizeof(temp_str), "%.1f", temperature);
        lv_label_set_text(objects.label_temp, temp_str);
    }
    
    // Update humidity label
    if (objects.label_humidity) {
        char hum_str[16];
        snprintf(hum_str, sizeof(hum_str), "%.0f", humidity);
        lv_label_set_text(objects.label_humidity, hum_str);
    }
    
    // Update days left
    if (objects.label_dayes_left) {
        char days_str[16];
        snprintf(days_str, sizeof(days_str), "%d", days_left);
        lv_label_set_text(objects.label_dayes_left, days_str);
    }
    
    // Update temperature arc - Use same scale as ideal arc (0°C = 0, 50°C = 100)
    if (objects.arc_temp) {
        int temp_value = (int)(temperature * 2);  // Same mapping as ideal
        temp_value = constrain(temp_value, 0, 100);
        lv_arc_set_value(objects.arc_temp, temp_value);
    }
    
    // Update humidity arc (already 0-100)
    if (objects.arc_humidty) {
        int hum_value = constrain((int)humidity, 0, 100);
        lv_arc_set_value(objects.arc_humidty, hum_value);
    }
    
    // Update heater image
    if (objects.image_heater) {
        if (heater_on) {
            lv_obj_clear_state(objects.image_heater, LV_STATE_CHECKED);  // ON = bright (active)
        } else {
            lv_obj_add_state(objects.image_heater, LV_STATE_CHECKED);    // OFF = dark (inactive)
        }
    }
    
    // Update humidifier image
    if (objects.image_humidifier) {
        if (humidifier_on) {
            lv_obj_clear_state(objects.image_humidifier, LV_STATE_CHECKED);  // ON = bright (active)
        } else {
            lv_obj_add_state(objects.image_humidifier, LV_STATE_CHECKED);    // OFF = dark (inactive)
        }
    }
}

void IncubatorScreen::handle_button() {
    if (M5Dial.BtnA.wasPressed()) {
        Serial.println("Button pressed! Returning to main screen");
        M5Dial.Speaker.tone(4000, 50);
        g_screen_manager.switch_to_screen(SCREEN_MAIN);
    }
}