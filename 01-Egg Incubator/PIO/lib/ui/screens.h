#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *incubator;
    lv_obj_t *roller_eggtype;
    lv_obj_t *container_icons;
    lv_obj_t *image_chicken;
    lv_obj_t *image_duck;
    lv_obj_t *image_quail;
    lv_obj_t *image_dragon;
    lv_obj_t *obj0;
    lv_obj_t *arc_humidty;
    lv_obj_t *obj1;
    lv_obj_t *arc_temp;
    lv_obj_t *arc_temp_ideal;
    lv_obj_t *arc_humidty_ideal;
    lv_obj_t *label_temp;
    lv_obj_t *label_humidity;
    lv_obj_t *label_dayes_left;
    lv_obj_t *egg_icon;
    lv_obj_t *label_t;
    lv_obj_t *label_h;
    lv_obj_t *image_heater;
    lv_obj_t *image_humidifier;
    lv_obj_t *label_temp_ideal;
    lv_obj_t *label_hum_ideal;
} objects_t;

extern objects_t objects;

enum ScreensEnum {
    SCREEN_ID_MAIN = 1,
    SCREEN_ID_INCUBATOR = 2,
};

void create_screen_main();
void delete_screen_main();
void tick_screen_main();

void create_screen_incubator();
void delete_screen_incubator();
void tick_screen_incubator();

void create_screen_by_id(enum ScreensEnum screenId);
void delete_screen_by_id(enum ScreensEnum screenId);
void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();


#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/