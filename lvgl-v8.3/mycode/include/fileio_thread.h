#ifndef FILEIO_THREAD_H
#define FILEIO_THREAD_H

#include <pthread.h>
#include <stdint.h>

// 图片加载结果
typedef struct {
    uint8_t *data;
    int width;
    int height;
    int format;  // LVGL 颜色格式
} image_data_t;

// 用户数据
typedef struct {
    char username[32];
    char password[64];  // SHA256 哈希
    char email[64];
    uint32_t login_count;
} user_data_t;

// 图片加载 (异步)
void fileio_load_image_async(const char *filename, 
                             void (*callback)(image_data_t *img, void *user_data),
                             void *user_data);

// 保存用户数据 (异步)
void fileio_save_user_async(const user_data_t *user,
                            void (*callback)(int success, void *user_data),
                            void *user_data);

// 加载用户数据 (异步)
void fileio_load_user_async(const char *username,
                            void (*callback)(user_data_t *user, void *user_data),
                            void *user_data);

// 文件 I/O 线程主函数
void *fileio_thread_func(void *arg);

#endif
