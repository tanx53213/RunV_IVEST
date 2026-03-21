#ifndef GALLERY_H
#define GALLERY_H

#include "lvgl/lvgl.h"

/* 图库与 SquareLine「图库屏」配合使用：
 * - 画面与控件：ui/screens/ui_galleryScreen.c（上一页/下一页/返回主界面）
 * - 挂载显示区：mycode/src/controller.c → gallery_init_display(ui_galleryScreen)
 * - 翻页：ui/ui_events.c → change_last / change_next → gallery_prev_image / gallery_next_image
 * - BMP 解码与 Canvas：mycode/src/gallery.c
 */

void gallery_init(void);
void gallery_init_display(lv_obj_t *screen);
void gallery_prev_image(void);
void gallery_next_image(void);

#endif /* GALLERY_H */
