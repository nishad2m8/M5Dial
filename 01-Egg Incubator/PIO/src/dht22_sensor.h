#ifndef DHT22_SENSOR_H
#define DHT22_SENSOR_H

#include <Arduino.h>
#include <DHT.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// DHT22 configuration
#define DHT_PIN G1        // GPIO pin connected to DHT22 data pin
#define DHT_TYPE DHT22   // DHT sensor type

class DHT22Sensor {
public:
    DHT22Sensor();
    ~DHT22Sensor();
    
    // Initialize the sensor and start the task
    void init();
    
    // Stop the sensor task
    void stop();
    
    // Get current readings (thread-safe)
    float get_temperature();
    float get_humidity();
    
    // Check if readings are valid
    bool is_valid();
    
    // Get last update time
    unsigned long get_last_update();
    
private:
    DHT dht;
    
    // Sensor data protected by mutex
    float temperature;
    float humidity;
    bool valid_reading;
    unsigned long last_update;
    
    // FreeRTOS task handle
    TaskHandle_t sensor_task_handle;
    
    // Mutex for thread-safe access
    SemaphoreHandle_t data_mutex;
    
    // Running flag
    volatile bool task_running;
    
    // Task functions (static)
    static void sensor_task(void* pvParameters);
    static void sensor_task_safe(void* pvParameters);
    
    // Internal update functions
    void update_internal();
    bool update_internal_safe();
    
    // Minimum time between readings (DHT22 spec: 2 seconds)
    static const unsigned long READ_INTERVAL_MS = 2000;
};

// Global instance
extern DHT22Sensor g_dht22_sensor;

#endif // DHT22_SENSOR_H