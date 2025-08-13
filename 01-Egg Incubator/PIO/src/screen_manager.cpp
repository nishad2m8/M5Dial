#include "screen_manager.h"
#include "ui.h"
#include <Arduino.h>

ScreenManager g_screen_manager;

ScreenManager::ScreenManager() 
    : current_screen(SCREEN_MAIN)
    , selected_egg_type(EGG_CHICKEN)
    , pending_screen_switch(false)
    , next_screen(SCREEN_MAIN)
{
}

void ScreenManager::init() {
    // Initialize screens
    ui_init();
    
    // Switch to main screen
    perform_screen_switch(SCREEN_MAIN);
}

void ScreenManager::handle_input() {
    // First check if we have a pending screen switch
    if (pending_screen_switch) {
        perform_screen_switch(next_screen);
        pending_screen_switch = false;
        return; // Skip input handling this frame
    }
    
    // Normal input handling
    switch (current_screen) {
        case SCREEN_MAIN:
            main_screen.handle_encoder();
            main_screen.handle_button();
            break;
        case SCREEN_INCUBATOR:
            // Incubator screen handles button input and needs periodic updates
            incubator_screen.handle_button();
            incubator_screen.update();  // Call update to refresh display
            break;
        default:
            break;
    }
}

void ScreenManager::switch_to_screen(ScreenType screen) {
    // Don't switch if already on the target screen (except main screen can be reloaded)
    if (screen == current_screen && current_screen != SCREEN_MAIN) return;
    
    // Set pending switch instead of switching immediately
    next_screen = screen;
    pending_screen_switch = true;
}

void ScreenManager::perform_screen_switch(ScreenType screen) {
    current_screen = screen;
    
    switch (screen) {
        case SCREEN_MAIN:
            // Load main screen
            lv_scr_load(objects.main);
            main_screen.init();
            main_screen.set_initial_focus();
            Serial.println("Switched to main screen");
            break;
            
        case SCREEN_INCUBATOR:
            // Load incubator screen
            lv_scr_load(objects.incubator);
            incubator_screen.init();
            incubator_screen.set_egg_type(selected_egg_type);
            Serial.println("Switched to incubator screen");
            break;
            
        default:
            break;
    }
}