//此为游戏界面

#include "../ui.h"

void ui_entertainmentScreen_screen_init(void)
{
    ui_entertainmentScreen = lv_obj_create(NULL);
    lv_obj_clear_flag(ui_entertainmentScreen, LV_OBJ_FLAG_SCROLLABLE);      /// Flags
    lv_obj_set_style_bg_img_src(ui_entertainmentScreen, &ui_img_1_png, LV_PART_MAIN | LV_STATE_DEFAULT);

    ui_TextArea7 = lv_textarea_create(ui_entertainmentScreen);
    lv_obj_set_width(ui_TextArea7, 79);
    lv_obj_set_height(ui_TextArea7, LV_SIZE_CONTENT);    /// 62
    lv_obj_set_x(ui_TextArea7, 333);
    lv_obj_set_y(ui_TextArea7, -169);
    lv_obj_set_align(ui_TextArea7, LV_ALIGN_CENTER);
    lv_textarea_set_text(ui_TextArea7, " 返回\n主界面");
    lv_textarea_set_placeholder_text(ui_TextArea7, "Placeholder...");
    lv_textarea_set_one_line(ui_TextArea7, true);
    lv_obj_set_style_text_font(ui_TextArea7, &ui_font_Font2Simple, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui_TextArea7, &ui_img_1_png, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui_TextArea7, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui_TextArea7, 255, LV_PART_MAIN | LV_STATE_DEFAULT);



    ui_Dropdown1 = lv_dropdown_create(ui_entertainmentScreen);
    lv_dropdown_set_options(ui_Dropdown1, "贪吃蛇\n俄罗斯方块\n弹跳球\n五子棋");
    lv_dropdown_set_text(ui_Dropdown1, "游戏选项");
    lv_obj_set_width(ui_Dropdown1, 125);
    lv_obj_set_height(ui_Dropdown1, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_Dropdown1, 145);
    lv_obj_set_y(ui_Dropdown1, -71);
    lv_obj_set_align(ui_Dropdown1, LV_ALIGN_CENTER);
    lv_obj_add_flag(ui_Dropdown1, LV_OBJ_FLAG_SCROLL_ON_FOCUS);     /// Flags
    lv_obj_set_style_text_font(ui_Dropdown1, &ui_font_Font2Simple, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_img_src(ui_Dropdown1, &ui_img_4_png, LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_text_font(ui_Dropdown1, &ui_font_Font2Simple, LV_PART_INDICATOR | LV_STATE_DEFAULT);

    lv_obj_set_style_text_font(lv_dropdown_get_list(ui_Dropdown1), &ui_font_Font2Simple,  LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_text_font(lv_dropdown_get_list(ui_Dropdown1), &ui_font_Font2Simple,
                               LV_PART_SELECTED | LV_STATE_DEFAULT);

    ui_Slider1 = lv_slider_create(ui_entertainmentScreen);
    lv_slider_set_range(ui_Slider1, 0, 100);
    lv_slider_set_value(ui_Slider1, 0, LV_ANIM_OFF);
    if(lv_slider_get_mode(ui_Slider1) == LV_SLIDER_MODE_RANGE) lv_slider_set_left_value(ui_Slider1, 0, LV_ANIM_OFF);
    lv_obj_set_width(ui_Slider1, 393);
    lv_obj_set_height(ui_Slider1, 10);
    lv_obj_set_x(ui_Slider1, 4);
    lv_obj_set_y(ui_Slider1, 130);
    lv_obj_set_align(ui_Slider1, LV_ALIGN_CENTER);
    /* 仅作加载进度展示，不可拖动 */
    lv_obj_clear_flag(ui_Slider1, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(ui_Slider1, LV_OBJ_FLAG_HIDDEN);

    ui_Label6 = lv_label_create(ui_entertainmentScreen);
    lv_obj_set_width(ui_Label6, LV_SIZE_CONTENT);   /// 1
    lv_obj_set_height(ui_Label6, LV_SIZE_CONTENT);    /// 1
    lv_obj_set_x(ui_Label6, 26);
    lv_obj_set_y(ui_Label6, 104);
    lv_obj_set_align(ui_Label6, LV_ALIGN_CENTER);
    lv_label_set_text(ui_Label6, "游戏加载中");
    lv_obj_set_style_text_color(ui_Label6, lv_color_hex(0xBD5DC2), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui_Label6, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Label6, &ui_font_Font2Simple, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_flag(ui_Label6, LV_OBJ_FLAG_HIDDEN);

    lv_obj_add_event_cb(ui_TextArea7, ui_event_TextArea7, LV_EVENT_ALL, NULL);

}
