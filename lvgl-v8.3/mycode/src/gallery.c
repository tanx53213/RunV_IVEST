#include "gallery.h"
#include "font_manager.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>

#include "ui/ui.h"  // ★ 添加这个头文件
// 图片列表
#define MAX_IMAGES 100
static image_info_t images[MAX_IMAGES];
static int image_count = 0;
static int current_image_index = 0;

// 图库界面相关变量
static lv_obj_t *gallery_screen;
static lv_obj_t *image_container;
static lv_obj_t *image_display;
static lv_obj_t *image_canvas;  // Canvas对象用于显示图片
static lv_color_t *canvas_buffer = NULL;  // Canvas缓冲区
static lv_obj_t *prev_button;
static lv_obj_t *next_button;
static lv_obj_t *exit_button;

// 图片路径
#define GALLERY_PATH "./mycode/data/gallery"
#define BMP_SIZE 800 * 480 * 3
#define LCD_SIZE 800 * 480 * 4
//#define BOOT_ANIM_PATH "./mycode/data/RunV_OpBoot_Anim/runv%d.bmp"
// BMP文件头结构
typedef struct tagBITMAPFILEHEADER {
    unsigned short bfType;     // 位图文件的类型，必须为BM(1-2字节）
    unsigned int   bfSize;     // 位图文件的大小，以字节为单位（3-6字节）
    unsigned short bfReserved1;// 位图文件保留字，必须为0(7-8字节）
    unsigned short bfReserved2;// 位图文件保留字，必须为0(9-10字节）
    unsigned int   bfOffBits;  // 位图数据的起始位置，以相对于位图（11-14字节）
                               // 文件头的偏移量表示，以字节为单位
} __attribute__((packed)) BITMAPFILEHEADER;

// BMP信息头结构
typedef struct tagBITMAPINFOHEADER {
    unsigned int   biSize;          // 本结构所占用字节数（15-18字节）
    unsigned int   biWidth;         // 位图的宽度，以像素为单位（19-22字节）
    unsigned int   biHeight;        // 位图的高度，以像素为单位（23-26字节）
    unsigned short biPlanes;        // 目标设备的级别，必须为1(27-28字节）
    unsigned short biBitCount;      // 每个像素所需的位数，必须是1（双色），（29-30字节）
    unsigned int   biCompression;   // 位图压缩类型，必须是 0（不压缩），（31-34字节）
    unsigned int   biSizeImage;     // 位图的大小，以字节为单位（35-38字节）
    unsigned int   biXPelsPerMeter; // 位图水平分辨率，每米像素数（39-42字节）
    unsigned int   biYPelsPerMeter; // 位图垂直分辨率，每米像素数（43-46字节)
    unsigned int   biClrUsed;       // 位图实际使用的颜色表中的颜色数（47-50字节）
    unsigned int   biClrImportant;  // 位图显示过程中重要的颜色数（51-54字节）
} __attribute__((packed)) BITMAPINFOHEADER;

// 初始化图库模块
void gallery_init(void) {
    // 初始化图库模块
    image_count = 0;
    memset(images, 0, sizeof(images));
    current_image_index = 0;
    
    // 扫描图库路径下的图片文件
    printf("Scanning gallery path: %s\n", GALLERY_PATH);
    
    // 打开图库目录
    DIR *dir = opendir(GALLERY_PATH);
    if (dir == NULL) {
        perror("Failed to open gallery directory");
        printf("Gallery module initialized with %d images\n", image_count);
        return;
    }
    
    // 读取目录中的文件
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL && image_count < MAX_IMAGES) {
        // 跳过.和..目录
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        // 检查文件扩展名是否为bmp
        char *ext = strrchr(entry->d_name, '.');
        if (ext && strcasecmp(ext, ".bmp") == 0) {
            char full_path[512];
            sprintf(full_path, "%s/%s", GALLERY_PATH, entry->d_name);
            
            // 打开图片文件，读取图片信息
            int bmp_fd = open(full_path, O_RDONLY);
            if (bmp_fd != -1) {
                BITMAPFILEHEADER bfh;
                BITMAPINFOHEADER bih;
                
                // 读取文件头和信息头
                if (read(bmp_fd, &bfh, sizeof(bfh)) == sizeof(bfh) &&
                    read(bmp_fd, &bih, sizeof(bih)) == sizeof(bih)) {
                    
                    // 检查是否为BMP文件
                    if (bfh.bfType == 0x4D42) { // BM
                        strcpy(images[image_count].filename, full_path);
                        strcpy(images[image_count].title, entry->d_name);
                        images[image_count].width = bih.biWidth;
                        images[image_count].height = bih.biHeight;
                        images[image_count].size = bih.biSizeImage + sizeof(bfh) + sizeof(bih);
                        images[image_count].timestamp = time(NULL);
                        image_count++;
                        
                        printf("Found BMP image: %s (W:%d, H:%d)\n", entry->d_name, bih.biWidth, bih.biHeight);
                    }
                }
                
                close(bmp_fd);
            }
        }
    }
    
    closedir(dir);
    
    printf("Gallery module initialized with %d images\n", image_count);
}

// 加载并显示图片
void gallery_show_image(const char *filename, lv_obj_t *container) {
    // 这里可以实现加载并显示图片的逻辑
    printf("Showing image: %s in container\n", filename);
    
    // 打开图片文件
    int bmp_fd = open(filename, O_RDONLY);
    if (bmp_fd == -1) {
        perror("Failed to open BMP file");
        if (image_display) {
            lv_label_set_text(image_display, "Failed to open image");
        }
        return;
    }
    
    // 读取BMP文件头
    BITMAPFILEHEADER bfh;
    if (read(bmp_fd, &bfh, sizeof(bfh)) != sizeof(bfh)) {
        perror("Failed to read BMP file header");
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Invalid BMP file");
        }
        return;
    }
    
    // 检查是否为BMP文件
    if (bfh.bfType != 0x4D42) { // BM
        printf("Not a BMP file: %s\n", filename);
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Not a BMP file");
        }
        return;
    }
    
    // 读取BMP信息头
    BITMAPINFOHEADER bih;
    if (read(bmp_fd, &bih, sizeof(bih)) != sizeof(bih)) {
        perror("Failed to read BMP info header");
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Invalid BMP file");
        }
        return;
    }
    
    // 打印图片信息
    printf("Image width: %d, height: %d, bit depth: %d\n", 
           bih.biWidth, bih.biHeight, bih.biBitCount);
    
    // 检查图片格式是否支持
    if (bih.biBitCount != 24) {
        printf("Only 24-bit BMP files are supported\n");
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Unsupported BMP format");
        }
        return;
    }
    
    // 计算每行的字节数（BMP文件要求每行字节数是4的倍数）
    int line_byte = ((bih.biWidth * bih.biBitCount + 31) / 32) * 4;
    
    // 分配内存存储BMP数据
    char *bmp_buf = (char *)malloc(line_byte * bih.biHeight);
    if (bmp_buf == NULL) {
        perror("Failed to allocate memory for BMP data");
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Memory allocation failed");
        }
        return;
    }
    
    // 读取BMP数据
    lseek(bmp_fd, bfh.bfOffBits, SEEK_SET);
    if (read(bmp_fd, bmp_buf, line_byte * bih.biHeight) != line_byte * bih.biHeight) {
        perror("Failed to read BMP data");
        free(bmp_buf);
        close(bmp_fd);
        if (image_display) {
            lv_label_set_text(image_display, "Failed to read image data");
        }
        return;
    }
    
    // 关闭图片文件
    close(bmp_fd);
    
    // 分配内存存储转换后的数据
    int *lcd_buf = (int *)malloc(bih.biWidth * bih.biHeight * sizeof(int));
    if (lcd_buf == NULL) {
        perror("Failed to allocate memory for LCD data");
        free(bmp_buf);
        if (image_display) {
            lv_label_set_text(image_display, "Memory allocation failed");
        }
        return;
    }
    
    // 转换BMP数据为LCD格式（BGR -> ARGB）
    for (int y = 0; y < bih.biHeight; y++) {
        for (int x = 0; x < bih.biWidth; x++) {
            int bmp_index = y * line_byte + x * 3;
            int lcd_index = (bih.biHeight - 1 - y) * bih.biWidth + x;
            
            // BMP是BGR格式，LCD需要ARGB格式
            unsigned char b = bmp_buf[bmp_index];
            unsigned char g = bmp_buf[bmp_index + 1];
            unsigned char r = bmp_buf[bmp_index + 2];
            
            // 转换为ARGB格式（A=0xFF表示不透明）
            lcd_buf[lcd_index] = (0xFF << 24) | (r << 16) | (g << 8) | b;
        }
    }
    
    // 释放BMP缓冲区
    free(bmp_buf);
    
    // 如果Canvas不存在，创建它
    if (!image_canvas) {
        if (container) {
            image_canvas = lv_canvas_create(container);
            if (!image_canvas) {
                printf("Failed to create canvas\n");
                free(lcd_buf);
                return;
            }
            lv_obj_center(image_canvas);
        } else {
            printf("Container not available for canvas\n");
            free(lcd_buf);
            return;
        }
    }
    
    // 释放旧的canvas缓冲区
    if (canvas_buffer != NULL) {
        free(canvas_buffer);
        canvas_buffer = NULL;
    }
    
    // 分配新的canvas缓冲区
    canvas_buffer = (lv_color_t *)malloc(bih.biWidth * bih.biHeight * sizeof(lv_color_t));
    if (canvas_buffer == NULL) {
        perror("Failed to allocate canvas buffer");
        free(lcd_buf);
        return;
    }
    
    // 将ARGB数据转换为LVGL颜色格式
    for (int i = 0; i < bih.biWidth * bih.biHeight; i++) {
        uint32_t argb = lcd_buf[i];
        uint8_t r = (argb >> 16) & 0xFF;
        uint8_t g = (argb >> 8) & 0xFF;
        uint8_t b = argb & 0xFF;
        canvas_buffer[i] = lv_color_make(r, g, b);
    }
    
    // 释放LCD缓冲区
    free(lcd_buf);
    
    // 设置Canvas缓冲区
    lv_canvas_set_buffer(image_canvas, canvas_buffer, bih.biWidth, bih.biHeight, LV_IMG_CF_TRUE_COLOR);
    
    // 调整Canvas大小以适应容器
    int container_width = LV_HOR_RES - 200;  // 留出按钮空间
    int container_height = LV_VER_RES - 100;
    
    float scale = 1.0f;
    if (bih.biWidth > container_width || bih.biHeight > container_height) {
        float scale_w = (float)container_width / bih.biWidth;
        float scale_h = (float)container_height / bih.biHeight;
        scale = (scale_w < scale_h) ? scale_w : scale_h;
    }
    
    int canvas_width = (int)(bih.biWidth * scale);
    int canvas_height = (int)(bih.biHeight * scale);
    lv_obj_set_size(image_canvas, canvas_width, canvas_height);
    lv_obj_center(image_canvas);
    
    // 更新图片信息标签
    if (image_display) {
        const char *filename_only = strrchr(filename, '/');
        filename_only = filename_only ? filename_only + 1 : filename;
        
        char info[256];
        sprintf(info, "%s\n%dx%d", filename_only, bih.biWidth, bih.biHeight);
        lv_label_set_text(image_display, info);
    }
    
    printf("Image displayed successfully: %s (%dx%d)\n", filename, bih.biWidth, bih.biHeight);
}

// 扫描图片文件
void gallery_scan_files(void) {
    // 这里可以实现扫描图片文件的逻辑
    printf("Scanning image files\n");
}

// 获取图片文件列表
int gallery_get_file_list(image_info_t **images_ptr, int *count) {
    *images_ptr = images;
    *count = image_count;
    return 0;
}

// 获取图片缩略图
lv_img_dsc_t *gallery_get_thumbnail(const char *filename, int max_width, int max_height) {
    // 这里可以实现获取图片缩略图的逻辑
    printf("Getting thumbnail for: %s\n", filename);
    return NULL;
}

// 向前翻页回调
static void prev_button_cb(lv_event_t *event) {
    if (current_image_index > 0) {
        current_image_index--;
        gallery_show_image(images[current_image_index].filename, image_container);
    }
}

// 向后翻页回调
static void next_button_cb(lv_event_t *event) {
    if (current_image_index < image_count - 1) {
        current_image_index++;
        gallery_show_image(images[current_image_index].filename, image_container);
    }
}

// 退出回调
static void exit_button_cb(lv_event_t *event) {
    if (gallery_screen) {
        lv_obj_del(gallery_screen);
        gallery_screen = NULL;
    }
}

// 初始化图库显示（在ui_galleryScreen上）
void gallery_init_display(lv_obj_t *screen) {
    static int s_inited;
    if (!screen) {
        return;
    }
    /* ui_init 后只挂载一次，避免重复创建容器 */
    if (s_inited) {
        return;
    }
    s_inited = 1;

    // 使用传入的screen作为gallery_screen
    gallery_screen = screen;
    
    // 创建图片容器
    image_container = lv_obj_create(gallery_screen);
    lv_obj_set_size(image_container, LV_HOR_RES - 200, LV_VER_RES - 100);
    lv_obj_align(image_container, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(image_container, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(image_container, 0, 0);
    
    // 创建Canvas对象用于显示图片
    image_canvas = lv_canvas_create(image_container);
    if (image_canvas) {
        lv_obj_center(image_canvas);
    }
    
    // 创建图片信息显示区域 (放在左上角)
    image_display = lv_label_create(image_container);
    lv_obj_set_size(image_display, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_align(image_display, LV_ALIGN_TOP_LEFT, 10, 10);
    lv_obj_set_style_text_color(image_display, lv_color_hex(0xFFFFFF), 0);
    lv_font_t *font = get_font();
    if (font) {
        lv_obj_set_style_text_font(image_display, font, 0);
    }
    lv_obj_set_style_bg_color(image_display, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(image_display, 128, 0);
    lv_obj_set_style_pad_all(image_display, 5, 0);
    
    // 显示第一张图片
    if (image_count > 0) {
        gallery_show_image(images[current_image_index].filename, image_container);
    }
}

// 显示图库界面
void gallery_show_ui(void) {
    // 创建图库屏幕
    gallery_screen = lv_obj_create(lv_scr_act());
    lv_obj_set_size(gallery_screen, LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_bg_color(gallery_screen, lv_color_hex(0x000000), 0);
    
    // 创建图片容器
    image_container = lv_obj_create(gallery_screen);
    lv_obj_set_size(image_container, LV_HOR_RES - 100, LV_VER_RES - 100);
    lv_obj_align(image_container, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(image_container, lv_color_hex(0x222222), 0);
    
    // 创建Canvas对象用于显示图片
    image_canvas = lv_canvas_create(image_container);
    if (image_canvas) {
        lv_obj_center(image_canvas);
    }
    
    // 创建图片信息显示区域 (放在左上角)
    image_display = lv_label_create(image_container);
    lv_obj_set_size(image_display, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_align(image_display, LV_ALIGN_TOP_LEFT, 10, 10);
    lv_obj_set_style_text_color(image_display, lv_color_hex(0xFFFFFF), 0);
    lv_font_t *font = get_font();
    if (font) {
        lv_obj_set_style_text_font(image_display, font, 0);
    }
    lv_obj_set_style_bg_color(image_display, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(image_display, 128, 0);
    lv_obj_set_style_pad_all(image_display, 5, 0);
    
    // 创建向前翻页按钮
    prev_button = lv_btn_create(gallery_screen);
    lv_obj_set_size(prev_button, 80, 40);
    lv_obj_align(prev_button, LV_ALIGN_LEFT_MID, 10, 0);
    lv_obj_set_style_bg_color(prev_button, lv_color_hex(0x333333), 0);
    
    lv_obj_t *prev_label = lv_label_create(prev_button);
    lv_label_set_text(prev_label, "向前翻页");
    lv_obj_center(prev_label);
    lv_obj_set_style_text_color(prev_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(prev_label, get_font(), 0);
    
    // 创建向后翻页按钮
    next_button = lv_btn_create(gallery_screen);
    lv_obj_set_size(next_button, 80, 40);
    lv_obj_align(next_button, LV_ALIGN_RIGHT_MID, -10, 0);
    lv_obj_set_style_bg_color(next_button, lv_color_hex(0x333333), 0);
    
    lv_obj_t *next_label = lv_label_create(next_button);
    lv_label_set_text(next_label, "向后翻页");
    lv_obj_center(next_label);
    lv_obj_set_style_text_color(next_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(next_label, get_font(), 0);
    
    // 创建退出按钮
    exit_button = lv_btn_create(gallery_screen);
    lv_obj_set_size(exit_button, 60, 30);
    lv_obj_align(exit_button, LV_ALIGN_TOP_RIGHT, -10, 10);
    lv_obj_set_style_bg_color(exit_button, lv_color_hex(0x444444), 0);
    
    lv_obj_t *exit_label = lv_label_create(exit_button);
    lv_label_set_text(exit_label, "退出");
    lv_obj_center(exit_label);
    lv_obj_set_style_text_color(exit_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(exit_label, get_font(), 0);
    
    // 添加事件回调
    lv_obj_add_event_cb(prev_button, prev_button_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(next_button, next_button_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(exit_button, exit_button_cb, LV_EVENT_CLICKED, NULL);
    
    // 显示第一张图片
    if (image_count > 0) {
        gallery_show_image(images[current_image_index].filename, image_container);
    }
    
    // 显示图库屏幕
    lv_scr_load(gallery_screen);
}

// 显示上一张图片
void gallery_prev_image(void) {
    if (current_image_index > 0) {
        current_image_index--;
        if (image_container) {
            gallery_show_image(images[current_image_index].filename, image_container);
        }
        printf("Showing previous image: %s\n", images[current_image_index].filename);
    } else {
        printf("Already at first image\n");
    }
}

// 显示下一张图片
void gallery_next_image(void) {
    if (current_image_index < image_count - 1) {
        current_image_index++;
        if (image_container) {
            gallery_show_image(images[current_image_index].filename, image_container);
        }
        printf("Showing next image: %s\n", images[current_image_index].filename);
    } else {
        printf("Already at last image\n");
    }
}

// 释放缩略图内存
void gallery_free_thumbnail(lv_img_dsc_t *thumbnail) {
    // 这里可以实现释放缩略图内存的逻辑
    if (thumbnail) {
        printf("Freeing thumbnail\n");
        // 实际项目中需要释放内存
    }
}