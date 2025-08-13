#include "dht22_sensor.h"
#include <Arduino.h>

// Global instance
DHT22Sensor g_dht22_sensor;

DHT22Sensor::DHT22Sensor() 
    : dht(DHT_PIN, DHT_TYPE)
    , temperature(0.0)
    , humidity(0.0)
    , valid_reading(false)
    , last_update(0)
    , sensor_task_handle(NULL)
    , data_mutex(NULL)
    , task_running(false) {
}

DHT22Sensor::~DHT22Sensor() {
    stop();
}

void DHT22Sensor::init() {
    // Initialize DHT sensor
    dht.begin();
    
    // Create mutex for thread safety
    data_mutex = xSemaphoreCreateMutex();
    if (data_mutex == NULL) {
        Serial.println("✗ Failed to create DHT22 mutex!");
        return;
    }
    
    // Start the sensor task
    task_running = true;
    
    // Create sensor task on Core 0 with low priority
    xTaskCreatePinnedToCore(
        sensor_task,          // Task function (static)
        "DHT22_Task",         // Task name
        4096,                 // Stack size (4KB)
        this,                 // Parameters (pass 'this' pointer)
        0,                    // Priority (lowest)
        &sensor_task_handle,  // Task handle
        0                     // Core 0
    );
    
    if (sensor_task_handle == NULL) {
        Serial.println("✗ Failed to create DHT22 task!");
        task_running = false;
        return;
    }
    
    Serial.println("✓ DHT22 sensor initialized");
}

void DHT22Sensor::stop() {
    task_running = false;
    
    if (sensor_task_handle != NULL) {
        vTaskDelete(sensor_task_handle);
        sensor_task_handle = NULL;
    }
    
    if (data_mutex != NULL) {
        vSemaphoreDelete(data_mutex);
        data_mutex = NULL;
    }
}

float DHT22Sensor::get_temperature() {
    float temp = 0.0;
    
    if (xSemaphoreTake(data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        temp = temperature;
        xSemaphoreGive(data_mutex);
    }
    
    return temp;
}

float DHT22Sensor::get_humidity() {
    float hum = 0.0;
    
    if (xSemaphoreTake(data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        hum = humidity;
        xSemaphoreGive(data_mutex);
    }
    
    return hum;
}

bool DHT22Sensor::is_valid() {
    bool valid = false;
    
    if (xSemaphoreTake(data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        valid = valid_reading;
        xSemaphoreGive(data_mutex);
    }
    
    return valid;
}

unsigned long DHT22Sensor::get_last_update() {
    unsigned long last = 0;
    
    if (xSemaphoreTake(data_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        last = last_update;
        xSemaphoreGive(data_mutex);
    }
    
    return last;
}

// Static task function
void DHT22Sensor::sensor_task(void* pvParameters) {
    // Get the 'this' pointer from parameters
    DHT22Sensor* sensor = static_cast<DHT22Sensor*>(pvParameters);
    
    // Call the safe wrapper
    sensor_task_safe(pvParameters);
}

// Static task safe wrapper
void DHT22Sensor::sensor_task_safe(void* pvParameters) {
    // Get the 'this' pointer from parameters
    DHT22Sensor* sensor = static_cast<DHT22Sensor*>(pvParameters);
    
    TickType_t last_wake_time = xTaskGetTickCount();
    const TickType_t task_delay = pdMS_TO_TICKS(READ_INTERVAL_MS);
    
    // Initial delay to let sensor stabilize
    vTaskDelay(pdMS_TO_TICKS(2000));
    
    while (sensor->task_running) {
        // Read sensor data
        sensor->update_internal();
        
        // Wait for the next reading interval
        vTaskDelayUntil(&last_wake_time, task_delay);
    }
    
    // Task cleanup
    vTaskDelete(NULL);
}

void DHT22Sensor::update_internal() {
    // Read temperature and humidity
    float new_humidity = dht.readHumidity();
    float new_temperature = dht.readTemperature();
    
    // Check if readings are valid
    bool readings_valid = !isnan(new_humidity) && !isnan(new_temperature);
    
    if (readings_valid) {
        // Additional validation - reasonable range check
        readings_valid = (new_temperature >= -40.0 && new_temperature <= 80.0) &&
                        (new_humidity >= 0.0 && new_humidity <= 100.0);
    }
    
    // Update data with mutex protection
    if (xSemaphoreTake(data_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
        if (readings_valid) {
            temperature = new_temperature;
            humidity = new_humidity;
            valid_reading = true;
            last_update = millis();
            
            // Debug output (only on successful readings)
            static unsigned long last_debug = 0;
            if (millis() - last_debug > 5000) {  // Print every 5 seconds
                Serial.printf("DHT22: Temp=%.1f°C, Humidity=%.0f%%\n", 
                             new_temperature, new_humidity);
                last_debug = millis();
            }
        } else {
            // Keep previous values but mark as potentially stale
            if (millis() - last_update > 10000) {  // 10 seconds without valid reading
                valid_reading = false;
                Serial.println("DHT22: No valid reading for 10 seconds");
            }
        }
        
        xSemaphoreGive(data_mutex);
    }
}

bool DHT22Sensor::update_internal_safe() {
    // This method wraps update_internal for potential future use
    update_internal();
    return true;
}