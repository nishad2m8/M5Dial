#ifndef MAIN_SCREEN_H
#define MAIN_SCREEN_H

#include <M5Dial.h>
#include <lvgl.h>

enum EggType {
    EGG_CHICKEN = 0,
    EGG_DUCK,
    EGG_QUAIL,
    EGG_DRAGON,
    EGG_COUNT
};

class MainScreen {
public:
    MainScreen();
    
    void init();
    void handle_encoder();
    void handle_button();
    void set_initial_focus();
    
private:
    EggType current_egg_type;
    lv_obj_t* egg_images[EGG_COUNT];
    
    void update_egg_selection(EggType new_type);
    void scroll_to_egg_image(EggType egg_type);
    void sync_roller_with_selection(EggType egg_type);
    
    static const char* egg_type_names[EGG_COUNT];
};

#endif // MAIN_SCREEN_H