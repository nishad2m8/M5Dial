#ifndef INCUBATOR_SCREEN_H
#define INCUBATOR_SCREEN_H

#include <M5Dial.h>
#include <lvgl.h>
#include "main_screen.h"

class IncubatorScreen {
public:
    IncubatorScreen();
    
    void init();
    void handle_button();
    void set_egg_type(EggType type);
    void update();  // Add periodic update method
    
    // Public setters for target values
    void set_target_temp(float temp) { target_temp = temp; }
    void set_target_humidity(float hum) { target_humidity = hum; }
    
private:
    EggType current_egg_type;
    float temperature;
    float humidity;
    int days_left;
    bool heater_on;
    bool humidifier_on;
    lv_obj_t* egg_image_obj;  // Store reference to egg image
    unsigned long last_sensor_update;  // Track last sensor update time
    float target_temp;        // Current target temperature
    float target_humidity;    // Current target humidity
    
    void update_display();
    void update_sensor_data();  // New method to update sensor readings
    
    // Incubation parameters for different egg types
    struct IncubationParams {
        float target_temp;
        float target_humidity;
        int incubation_days;
    };
    
    static const IncubationParams egg_params[EGG_COUNT];
};

#endif // INCUBATOR_SCREEN_H