#ifndef GALLERY_H
#define GALLERY_H

#include "lvgl/lvgl.h"
#include <time.h>

// 图片信息结构体
typedef struct {
    char filename[256];
    char title[100];
    int width;
    int height;
    long size; // 文件大小（字节）
    time_t timestamp; // 拍摄时间
} image_info_t;

// 初始化图片显示模块
void gallery_init(void);

// 加载并显示图片
void gallery_show_image(const char *filename, lv_obj_t *container);

// 扫描图片文件
void gallery_scan_files(void);

// 获取图片文件列表
int gallery_get_file_list(image_info_t **images, int *count);

// 获取图片缩略图
lv_img_dsc_t *gallery_get_thumbnail(const char *filename, int max_width, int max_height);

// 释放缩略图内存
void gallery_free_thumbnail(lv_img_dsc_t *thumbnail);

// 显示图库界面
void gallery_show_ui(void);

// 显示上一张图片
void gallery_prev_image(void);

// 显示下一张图片
void gallery_next_image(void);

// 初始化图库显示（在ui_galleryScreen上）
void gallery_init_display(lv_obj_t *screen);

#endif // GALLERY_H