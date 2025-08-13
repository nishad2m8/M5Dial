#ifndef SCREEN_MANAGER_H
#define SCREEN_MANAGER_H

#include "main_screen.h"
#include "incubator_screen.h"

enum ScreenType {
    SCREEN_MAIN,
    SCREEN_INCUBATOR
};

class ScreenManager {
public:
    ScreenManager();
    
    void init();
    void handle_input();
    void switch_to_screen(ScreenType screen);
    
    // Get and set the selected egg type
    EggType get_selected_egg_type() const { return selected_egg_type; }
    void set_selected_egg_type(EggType type) { selected_egg_type = type; }
    
private:
    ScreenType current_screen;
    EggType selected_egg_type;
    
    // Screen switch pending flag
    bool pending_screen_switch;
    ScreenType next_screen;
    
    MainScreen main_screen;
    IncubatorScreen incubator_screen;
    
    void perform_screen_switch(ScreenType screen);
};

extern ScreenManager g_screen_manager;

#endif // SCREEN_MANAGER_H