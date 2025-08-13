#include "main_screen.h"
#include "ui.h"
#include <Arduino.h>
#include "screen_manager.h"

const char* MainScreen::egg_type_names[EGG_COUNT] = {
    "Chicken", "Duck", "Quail", "Dragon"
};

MainScreen::MainScreen() 
    : current_egg_type(EGG_CHICKEN)
{
    for (int i = 0; i < EGG_COUNT; ++i) {
        egg_images[i] = nullptr;
    }
}

void MainScreen::init() {
    // Map the egg images from the UI objects
    egg_images[EGG_CHICKEN] = objects.image_chicken;
    egg_images[EGG_DUCK] = objects.image_duck;
    egg_images[EGG_QUAIL] = objects.image_quail;
    egg_images[EGG_DRAGON] = objects.image_dragon;
    
    // Clear focus state from all images initially
    for (int i = 0; i < EGG_COUNT; ++i) {
        if (egg_images[i]) {
            lv_obj_clear_state(egg_images[i], LV_STATE_FOCUSED);
        }
    }
    
    // Set initial focus
    set_initial_focus();
    
    Serial.println("MainScreen initialized");
}

void MainScreen::update_egg_selection(EggType new_type) {
    // Don't update if it's the same selection
    if (new_type == current_egg_type) return;
    
    // Remove focus state from previous egg image
    if (egg_images[current_egg_type]) {
        lv_obj_clear_state(egg_images[current_egg_type], LV_STATE_FOCUSED);
    }
    
    current_egg_type = new_type;
    
    // Add focus state to new egg image
    if (egg_images[current_egg_type]) {
        lv_obj_add_state(egg_images[current_egg_type], LV_STATE_FOCUSED);
    }
    
    // Update the roller to match the selection
    sync_roller_with_selection(new_type);
    
    // Scroll the image container to show the selected egg
    scroll_to_egg_image(new_type);
    
    Serial.printf("Selected egg type: %s\n", egg_type_names[new_type]);
}

void MainScreen::scroll_to_egg_image(EggType egg_type) {
    // Get the image to scroll to
    if (!egg_images[egg_type]) return;
    
    // Use LVGL's built-in scroll to view function
    // This respects the LV_SCROLL_SNAP_CENTER setting on the container
    lv_obj_scroll_to_view(egg_images[egg_type], LV_ANIM_ON);
}

void MainScreen::sync_roller_with_selection(EggType egg_type) {
    if (objects.roller_eggtype) {
        lv_roller_set_selected(objects.roller_eggtype, egg_type, LV_ANIM_ON);
        // Set focus state on the roller to show it's active
        lv_obj_add_state(objects.roller_eggtype, LV_STATE_FOCUSED);
    }
}

void MainScreen::handle_encoder() {
    long current = M5Dial.Encoder.read();
    
    // Check if encoder has moved enough (threshold of 4 steps)
    if (abs(current) >= 4) {
        int step = (current > 0) ? 1 : -1;
        
        // Calculate new egg type with wrapping
        int new_type_int = (int)current_egg_type + step;
        
        // Handle wrapping
        if (new_type_int < 0) {
            new_type_int = EGG_COUNT - 1;
        } else if (new_type_int >= EGG_COUNT) {
            new_type_int = 0;
        }
        
        EggType new_type = static_cast<EggType>(new_type_int);
        
        // Update the selection
        update_egg_selection(new_type);
        
        // Play feedback sound
        M5Dial.Speaker.tone(6000, 20);
        
        // Reset encoder position
        M5Dial.Encoder.write(0);
    }
}

void MainScreen::handle_button() {
    // Direct button handling without complex debouncing
    if (M5Dial.BtnA.wasPressed()) {
        Serial.printf("Button pressed! Selected egg: %s\n", egg_type_names[current_egg_type]);
        
        // Play confirmation sound
        M5Dial.Speaker.tone(8000, 50);
        
        // Switch to incubator screen
        g_screen_manager.set_selected_egg_type(current_egg_type);
        g_screen_manager.switch_to_screen(SCREEN_INCUBATOR);
    }
}

void MainScreen::set_initial_focus() {
    current_egg_type = EGG_CHICKEN;
    
    // Clear focus state from all egg images first
    for (int i = 0; i < EGG_COUNT; ++i) {
        if (egg_images[i]) {
            lv_obj_clear_state(egg_images[i], LV_STATE_FOCUSED);
        }
    }
    
    // Set focus state on the initial egg image
    if (egg_images[current_egg_type]) {
        lv_obj_add_state(egg_images[current_egg_type], LV_STATE_FOCUSED);
    }
    
    // Set roller to initial position without animation for initial setup
    if (objects.roller_eggtype) {
        lv_roller_set_selected(objects.roller_eggtype, current_egg_type, LV_ANIM_OFF);
    }
    
    // Scroll to the first egg image using LVGL's built-in function
    if (egg_images[current_egg_type]) {
        lv_obj_scroll_to_view(egg_images[current_egg_type], LV_ANIM_OFF);
    }
    
    // Reset encoder
    M5Dial.Encoder.write(0);
    
    Serial.println("MainScreen focus set to Chicken");
}