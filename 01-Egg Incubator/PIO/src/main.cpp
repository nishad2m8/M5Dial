#include <lvgl.h>
#include <M5Dial.h>
#include "M5Dial-LVGL.h"
#include <Arduino.h>
#include "../lib/M5Dial-LVGL-Arduino/M5Dial-LVGL.h"
#include "ui.h"
#include "screen_manager.h"
#include "dht22_sensor.h"

// Task handles
TaskHandle_t lvgl_task_handle = NULL;
TaskHandle_t input_task_handle = NULL;

// Mutex for thread-safe LVGL operations
SemaphoreHandle_t lvgl_mutex = NULL;

// LVGL task - handles UI rendering and LVGL timer
void lvgl_task(void* pvParameters) {
    const TickType_t task_delay = pdMS_TO_TICKS(5); // 5ms = ~200Hz
    
    while (1) {
        // Take mutex before LVGL operations
        if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            // Handle LVGL timers and rendering
            uint32_t wait_ms = lv_timer_handler();
            
            // Release mutex
            xSemaphoreGive(lvgl_mutex);
            
            // Use the calculated wait time, but cap it to reasonable values
            TickType_t actual_delay = pdMS_TO_TICKS(constrain(wait_ms, 1, 20));
            vTaskDelay(actual_delay);
        } else {
            // If we can't get the mutex, just delay a bit
            vTaskDelay(task_delay);
        }
    }
}

// Input handling task - handles encoder, button, and touch input
void input_task(void* pvParameters) {
    const TickType_t task_delay = pdMS_TO_TICKS(10); // 10ms = 100Hz
    TickType_t last_wake_time = xTaskGetTickCount();
    
    while (1) {
        // Update M5Dial hardware state OUTSIDE the mutex
        M5Dial.update();
        
        // Take mutex before handling input that affects LVGL
        if (xSemaphoreTake(lvgl_mutex, pdMS_TO_TICKS(10)) == pdTRUE) {
            // Handle screen manager input
            g_screen_manager.handle_input();
            
            // LVGL tick increment
            lv_tick_inc(10);
            
            // Release mutex
            xSemaphoreGive(lvgl_mutex);
        }
        
        // Use vTaskDelayUntil for more consistent timing
        vTaskDelayUntil(&last_wake_time, task_delay);
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("=====================================");
    Serial.println("M5Dial Egg Incubator v2.0");
    Serial.println("=====================================");

    // Configure and initialize M5Dial
    auto cfg = M5.config();
    M5Dial.begin(cfg, true, false);
    M5Dial.Speaker.begin();
    M5Dial.Speaker.setVolume(255);

    // Create mutex for LVGL thread safety FIRST
    lvgl_mutex = xSemaphoreCreateMutex();
    if (lvgl_mutex == NULL) {
        Serial.println("✗ Failed to create LVGL mutex!");
        while(1) delay(1000);
    }
    Serial.println("✓ LVGL mutex created");

    // Initialize LVGL
    lv_init();
    Serial.println("✓ LVGL core initialized");
    
    // Initialize display port
    lv_port_disp_init();
    Serial.println("✓ Display port initialized");
    
    // Initialize input devices
    lv_port_indev_init();
    Serial.println("✓ Input devices initialized");
    
    // Initialize screen manager (this will also initialize UI)
    g_screen_manager.init();
    Serial.println("✓ Screen manager initialized");

    // Initialize DHT22 sensor (will create its own task)
    g_dht22_sensor.init();

    Serial.println("\nTask Configuration:");
    Serial.println("=====================================");

    // Create LVGL task on Core 1 (same core as Arduino loop by default)
    // Higher priority for smooth UI rendering
    xTaskCreatePinnedToCore(
        lvgl_task,          // Task function
        "LVGL_Task",        // Task name
        16384,              // Stack size (16KB for complex UI)
        NULL,               // Parameters
        2,                  // Priority (higher = more important)
        &lvgl_task_handle,  // Task handle
        1                   // Core 1 (same as Arduino)
    );

    if (lvgl_task_handle == NULL) {
        Serial.println("✗ Failed to create LVGL task!");
        while(1) delay(1000);
    }
    Serial.println("✓ LVGL Task: Core 1, Priority 2, Stack 16KB");

    // Create input task on Core 0 
    // Lower priority than LVGL but higher than DHT22
    xTaskCreatePinnedToCore(
        input_task,         // Task function
        "Input_Task",       // Task name
        4096,               // Stack size (4KB)
        NULL,               // Parameters
        1,                  // Priority
        &input_task_handle, // Task handle
        0                   // Core 0
    );

    if (input_task_handle == NULL) {
        Serial.println("✗ Failed to create Input task!");
        while(1) delay(1000);
    }
    Serial.println("✓ Input Task: Core 0, Priority 1, Stack 4KB");
    Serial.println("✓ DHT22 Task: Core 0, Priority 0, Stack 4KB");
    
    Serial.println("=====================================");
    Serial.println("All systems initialized successfully!");
    Serial.println("=====================================\n");
}

void loop() {
    // Main loop is now free for monitoring and diagnostics
    
    // Monitor system health every 10 seconds
    static unsigned long last_health_check = 0;
    if (millis() - last_health_check > 10000) {
        last_health_check = millis();
        
        Serial.println("\n--- System Health Check ---");
        Serial.printf("Free heap: %d bytes (%.1f%%)\n", 
                     ESP.getFreeHeap(), 
                     (ESP.getFreeHeap() * 100.0) / ESP.getHeapSize());
        
        // Check task stack usage
        if (lvgl_task_handle) {
            Serial.printf("LVGL task stack remaining: %d bytes\n", 
                         uxTaskGetStackHighWaterMark(lvgl_task_handle) * 4);
        }
        
        if (input_task_handle) {
            Serial.printf("Input task stack remaining: %d bytes\n", 
                         uxTaskGetStackHighWaterMark(input_task_handle) * 4);
        }
        
        // Check if DHT22 is providing valid data
        if (g_dht22_sensor.is_valid()) {
            Serial.printf("DHT22 status: OK (Last update: %lu ms ago)\n", 
                         millis() - g_dht22_sensor.get_last_update());
        } else {
            Serial.println("DHT22 status: Waiting for valid reading...");
        }
        
        Serial.println("-------------------------\n");
    }
    
    // Keep a reasonable delay to prevent watchdog issues
    delay(100);
    
    // Feed the watchdog for the main loop task
    yield();
}