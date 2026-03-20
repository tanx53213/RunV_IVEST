#ifndef FONT_MANAGER_H
#define FONT_MANAGER_H

#include "lvgl/lvgl.h"
#include "lvgl/src/extra/libs/freetype/lv_freetype.h"

void set_font(void);
lv_style_t *get_font_style(void);
lv_font_t *get_font(void);

#endif
