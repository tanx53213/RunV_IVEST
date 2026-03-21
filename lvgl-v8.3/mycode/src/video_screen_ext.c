/**
 * 视频界面扩展：底部控制条 + 与全屏 mplayer 共存的说明
 *
 * 原理说明（同一块 /dev/fb0）：
 * - mplayer -vo fbdev2 全屏时每一帧都会往 framebuffer 里画图，会「盖住」LVGL 画过的像素，
 *   所以播放期间你往往「看不见」LVGL 的按钮，但触摸坐标仍可能由 LVGL 的 indev 读到，
 *   底部固定区域的按钮在部分板子上仍可点到（属于盲操作，体验一般）。
 * - 点底部「返回」会 video_stop() 并切回主界面；原 SquareLine 的 ui_TextArea6 已隐藏，避免挡画面、误触重绘。
 * - 尽量少让 LVGL 在播放区 invalidate（见下方：去掉周期 invalidate、屏体不设可点击），减轻手指/刷新盖住视频帧。
 */

#include "video_screen_ext.h"
#include "video.h"
#include "font_manager.h"

#include "ui/ui.h"

#include <stdint.h>

static lv_obj_t *s_toolbar;

static void video_toolbar_btn_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
        return;
    }
    int cmd = (int)(intptr_t)lv_event_get_user_data(e);
    switch (cmd) {
    case 1:
        video_play(NULL, NULL, NULL);
        break;
    case 2:
        video_pause();
        break;
    case 3:
        video_resume();
        break;
    case 4:
        video_seek_backward(10);
        break;
    case 5:
        video_seek_forward(10);
        break;
    case 6:
        /* 原「停止」+ 原 TextArea6：结束播放并回主界面 */
        video_stop();
        _ui_screen_change(&ui_mainScreen, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_mainScreen_screen_init);
        break;
    default:
        break;
    }
}

static lv_obj_t *add_toolbar_btn(lv_obj_t *parent, const char *txt, int cmd, lv_font_t *font)
{
    lv_obj_t *b = lv_btn_create(parent);
    lv_obj_set_size(b, LV_SIZE_CONTENT, 36);
    lv_obj_t *lb = lv_label_create(b);
    lv_label_set_text(lb, txt);
    /* FreeType 失败时 get_font() 为 NULL，必须用 SquareLine 内置中文字体，否则默认 Montserrat 无中文 */
    lv_obj_set_style_text_font(lb, font, 0);
    lv_obj_center(lb);
    lv_obj_add_event_cb(b, video_toolbar_btn_cb, LV_EVENT_CLICKED, (void *)(intptr_t)cmd);
    return b;
}

void video_screen_setup_controls(void)
{
    static int s_done;
    if (s_done || !ui_videoScreen) {
        return;
    }
    s_done = 1;

    lv_obj_clear_flag(ui_videoScreen, LV_OBJ_FLAG_SCROLLABLE);
    /* 触摸空白区域不要落到「整屏可点」上，否则 LVGL 容易局部重绘盖住 mplayer 已画的帧 */
    lv_obj_clear_flag(ui_videoScreen, LV_OBJ_FLAG_CLICKABLE);
    /* 屏背景尽量透明，减少整屏不透明刷新把视频「刷没」（是否生效取决于驱动与 LVGL 配置） */
    lv_obj_set_style_bg_opa(ui_videoScreen, LV_OPA_TRANSP, 0);

    lv_font_t *ft = get_font();
    lv_font_t *font = ft ? ft : &ui_font_Font2Simple;

    /* 顶部说明 */
    lv_obj_t *hint = lv_label_create(ui_videoScreen);
    lv_label_set_text(hint,
                      "视频由 mplayer 输出到帧缓冲。\n"
                      "全屏播放时会盖住本界面；点底部「返回」结束播放并回主界面。\n"
                      "尽量少点画面区域，以免 LVGL 重绘盖住当前视频帧。");
    lv_obj_set_width(hint, LV_HOR_RES - 24);
    lv_label_set_long_mode(hint, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_color(hint, lv_color_hex(0xCCCCCC), 0);
    lv_obj_set_style_text_font(hint, font, 0);
    lv_obj_clear_flag(hint, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_align(hint, LV_ALIGN_TOP_MID, 0, 42);

    /* 底部工具条 */
    s_toolbar = lv_obj_create(ui_videoScreen);
    lv_obj_set_size(s_toolbar, LV_HOR_RES, 92);
    lv_obj_align(s_toolbar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(s_toolbar, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_bg_opa(s_toolbar, LV_OPA_90, 0);
    lv_obj_set_style_border_width(s_toolbar, 1, 0);
    lv_obj_set_style_border_color(s_toolbar, lv_color_hex(0x555555), 0);
    lv_obj_set_style_pad_all(s_toolbar, 6, 0);
    lv_obj_set_flex_flow(s_toolbar, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(s_toolbar, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(s_toolbar, 6, 0);
    lv_obj_set_style_pad_row(s_toolbar, 6, 0);
    lv_obj_move_foreground(s_toolbar);

    add_toolbar_btn(s_toolbar, "播放", 1, font);
    add_toolbar_btn(s_toolbar, "暂停", 2, font);
    add_toolbar_btn(s_toolbar, "继续", 3, font);
    add_toolbar_btn(s_toolbar, "-10s", 4, font);
    add_toolbar_btn(s_toolbar, "+10s", 5, font);
    add_toolbar_btn(s_toolbar, "返回", 6, font);

    /* 不再使用 SquareLine 的「返回主界面」文本框，避免与工具条重叠/被盖住后无法返回；逻辑已合并到「返回」按钮 */
    if (ui_TextArea6) {
        lv_obj_add_flag(ui_TextArea6, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(ui_TextArea6, LV_OBJ_FLAG_CLICKABLE);
    }
}
