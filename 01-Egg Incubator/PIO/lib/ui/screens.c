#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;
lv_obj_t *tick_value_change_obj;
uint32_t active_theme_index = 0;

void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 240, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff1f160a), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // Roller eggtype
            lv_obj_t *obj = lv_roller_create(parent_obj);
            objects.roller_eggtype = obj;
            lv_obj_set_pos(obj, 71, 156);
            lv_obj_set_size(obj, 98, 33);
            lv_roller_set_options(obj, "Chicken\nDuck\nQuail\nDragon", LV_ROLLER_MODE_INFINITE);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_SELECTED | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_20, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xfffe9c14), LV_PART_MAIN | LV_STATE_FOCUSED);
        }
        {
            // Container icons
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.container_icons = obj;
            lv_obj_set_pos(obj, 0, 44);
            lv_obj_set_size(obj, 240, 100);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_HOR);
            lv_obj_set_scroll_snap_x(obj, LV_SCROLL_SNAP_CENTER);
            lv_obj_set_style_layout(obj, LV_LAYOUT_FLEX, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_flex_flow(obj, LV_FLEX_FLOW_ROW, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_column(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // Image Chicken
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.image_chicken = obj;
                    lv_obj_set_pos(obj, 69, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_image_set_src(obj, &img_chicken);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_add_state(obj, LV_STATE_FOCUSED);
                    lv_obj_set_style_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_x(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_y(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_x(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_y(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                }
                {
                    // Image Duck
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.image_duck = obj;
                    lv_obj_set_pos(obj, 69, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_image_set_src(obj, &img_duck);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_x(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_y(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_x(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_y(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                }
                {
                    // Image Quail
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.image_quail = obj;
                    lv_obj_set_pos(obj, 69, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_image_set_src(obj, &img_quail);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_x(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_y(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_x(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_y(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                }
                {
                    // Image Dragon
                    lv_obj_t *obj = lv_image_create(parent_obj);
                    objects.image_dragon = obj;
                    lv_obj_set_pos(obj, 69, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_image_set_src(obj, &img_dragon);
                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS|LV_OBJ_FLAG_CLICKABLE);
                    lv_obj_set_style_opa(obj, 150, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_obj_set_style_opa(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_x(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_scale_y(obj, 255, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_x(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                    lv_obj_set_style_transform_pivot_y(obj, 0, LV_PART_MAIN | LV_STATE_FOCUSED);
                }
            }
        }
    }
    
    tick_screen_main();
}

void delete_screen_main() {
    lv_obj_delete(objects.main);
    objects.main = 0;
    objects.roller_eggtype = 0;
    objects.container_icons = 0;
    objects.image_chicken = 0;
    objects.image_duck = 0;
    objects.image_quail = 0;
    objects.image_dragon = 0;
}

void tick_screen_main() {
}

void create_screen_incubator() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.incubator = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 240, 240);
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0xff23180b), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj0 = obj;
            lv_obj_set_pos(obj, 136, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_set_style_radius(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff001a1b), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // Arc Humidty
            lv_obj_t *obj = lv_arc_create(parent_obj);
            objects.arc_humidty = obj;
            lv_obj_set_pos(obj, 136, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_arc_set_value(obj, 70);
            lv_arc_set_bg_start_angle(obj, 120);
            lv_arc_set_bg_end_angle(obj, 240);
            lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_set_style_arc_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xff25f5ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xff28f5ff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 5, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.obj1 = obj;
            lv_obj_set_pos(obj, -96, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_obj_set_style_radius(obj, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xff2d0808), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // Arc Temp
            lv_obj_t *obj = lv_arc_create(parent_obj);
            objects.arc_temp = obj;
            lv_obj_set_pos(obj, -95, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_arc_set_value(obj, 55);
            lv_arc_set_bg_start_angle(obj, 300);
            lv_arc_set_bg_end_angle(obj, 60);
            lv_arc_set_mode(obj, LV_ARC_MODE_REVERSE);
            lv_obj_set_style_arc_width(obj, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xffff2728), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 10, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xffff2828), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 5, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // Arc Temp Ideal
            lv_obj_t *obj = lv_arc_create(parent_obj);
            objects.arc_temp_ideal = obj;
            lv_obj_set_pos(obj, -95, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_arc_set_value(obj, 37);
            lv_arc_set_bg_start_angle(obj, 300);
            lv_arc_set_bg_end_angle(obj, 60);
            lv_arc_set_mode(obj, LV_ARC_MODE_REVERSE);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 5, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xffffffff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff20160a), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 2, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // Arc Humidty ideal
            lv_obj_t *obj = lv_arc_create(parent_obj);
            objects.arc_humidty_ideal = obj;
            lv_obj_set_pos(obj, 136, 20);
            lv_obj_set_size(obj, 200, 200);
            lv_arc_set_value(obj, 55);
            lv_arc_set_bg_start_angle(obj, 120);
            lv_arc_set_bg_end_angle(obj, 240);
            lv_obj_set_style_arc_width(obj, 5, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xff083f42), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_width(obj, 5, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_rounded(obj, false, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_color(obj, lv_color_hex(0xffffffff), LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_arc_opa(obj, 0, LV_PART_INDICATOR | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_left(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 3, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xffffffff), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_color(obj, lv_color_hex(0xff20160a), LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_opa(obj, 255, LV_PART_KNOB | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 2, LV_PART_KNOB | LV_STATE_DEFAULT);
        }
        {
            // label temp
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_temp = obj;
            lv_obj_set_pos(obj, 4, 95);
            lv_obj_set_size(obj, 88, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_li_40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xffff2728), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "100");
        }
        {
            // label humidity
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_humidity = obj;
            lv_obj_set_pos(obj, 154, 95);
            lv_obj_set_size(obj, 88, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_li_40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_color(obj, lv_color_hex(0xff25f5ff), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "100");
        }
        {
            // label dayes left
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_dayes_left = obj;
            lv_obj_set_pos(obj, 83, 32);
            lv_obj_set_size(obj, 74, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_me_40, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "99");
        }
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 79, 19);
            lv_obj_set_size(obj, 82, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Days Left");
        }
        {
            // egg icon
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.egg_icon = obj;
            lv_obj_set_pos(obj, 95, 174);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_egg_chicken);
        }
        {
            // label t
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_t = obj;
            lv_obj_set_pos(obj, 18, 61);
            lv_obj_set_size(obj, 60, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Temp°");
        }
        {
            // label h
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_h = obj;
            lv_obj_set_pos(obj, 168, 61);
            lv_obj_set_size(obj, 60, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "RH%");
        }
        {
            // Image Heater
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.image_heater = obj;
            lv_obj_set_pos(obj, 20, 134);
            lv_obj_set_size(obj, 50, 50);
            lv_image_set_src(obj, &img_heater);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE|LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_state(obj, LV_STATE_CHECKED);
            lv_obj_set_style_image_recolor(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_image_recolor_opa(obj, 150, LV_PART_MAIN | LV_STATE_CHECKED);
        }
        {
            // image Humidifier
            lv_obj_t *obj = lv_image_create(parent_obj);
            objects.image_humidifier = obj;
            lv_obj_set_pos(obj, 172, 134);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_image_set_src(obj, &img_humidifier);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE|LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_state(obj, LV_STATE_CHECKED);
            lv_obj_set_style_image_recolor(obj, lv_color_hex(0xff000000), LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_image_recolor_opa(obj, 150, LV_PART_MAIN | LV_STATE_CHECKED);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // label temp Ideal
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_temp_ideal = obj;
            lv_obj_set_pos(obj, 5, 79);
            lv_obj_set_size(obj, 87, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Ideal: 37.0");
        }
        {
            // label Hum Ideal
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.label_hum_ideal = obj;
            lv_obj_set_pos(obj, 159, 79);
            lv_obj_set_size(obj, 79, LV_SIZE_CONTENT);
            lv_obj_set_style_text_font(obj, &ui_font_rubik_re_15, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_align(obj, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_label_set_text(obj, "Ideal: 55");
        }
    }
    
    tick_screen_incubator();
}

void delete_screen_incubator() {
    lv_obj_delete(objects.incubator);
    objects.incubator = 0;
    objects.obj0 = 0;
    objects.arc_humidty = 0;
    objects.obj1 = 0;
    objects.arc_temp = 0;
    objects.arc_temp_ideal = 0;
    objects.arc_humidty_ideal = 0;
    objects.label_temp = 0;
    objects.label_humidity = 0;
    objects.label_dayes_left = 0;
    objects.egg_icon = 0;
    objects.label_t = 0;
    objects.label_h = 0;
    objects.image_heater = 0;
    objects.image_humidifier = 0;
    objects.label_temp_ideal = 0;
    objects.label_hum_ideal = 0;
}

void tick_screen_incubator() {
}



typedef void (*create_screen_func_t)();
create_screen_func_t create_screen_funcs[] = {
    create_screen_main,
    create_screen_incubator,
};
void create_screen(int screen_index) {
    create_screen_funcs[screen_index]();
}
void create_screen_by_id(enum ScreensEnum screenId) {
    create_screen_funcs[screenId - 1]();
}

typedef void (*delete_screen_func_t)();
delete_screen_func_t delete_screen_funcs[] = {
    delete_screen_main,
    delete_screen_incubator,
};
void delete_screen(int screen_index) {
    delete_screen_funcs[screen_index]();
}
void delete_screen_by_id(enum ScreensEnum screenId) {
    delete_screen_funcs[screenId - 1]();
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
    tick_screen_incubator,
};
void tick_screen(int screen_index) {
    tick_screen_funcs[screen_index]();
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen_funcs[screenId - 1]();
}

void create_screens() {
    lv_disp_t *dispp = lv_disp_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_disp_set_theme(dispp, theme);
    
    create_screen_main();
    create_screen_incubator();
}
