#ifndef FONT_MANAGER_H
#define FONT_MANAGER_H

/*
 * 说明：SquareLine 导出的 ui_font_Font25addSign 等会把「温度:」整段编入字模；
 * mycode 里常用「中文 + 半角冒号 ':' + 数字」时，若回退到 ui_font_Font2Simple 或部分
 * FreeType 路径，半角冒号可能不显示。中文界面请用全角冒号 「：」(U+FF1A)。
 * 传感器文件 recvfrom.txt 仍用半角 "温度:" 以保持 controller 解析不变。
 */
#define LVGL_CN_COLON "："

#include "lvgl/lvgl.h"
#include "lvgl/src/extra/libs/freetype/lv_freetype.h"

void set_font(void);
lv_style_t *get_font_style(void);
lv_font_t *get_font(void);

#endif
