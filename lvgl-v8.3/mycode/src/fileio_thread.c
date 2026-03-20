#include "fileio_thread.h"
#include "task_queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

// 全局任务队列和运行标志
extern task_queue_t g_fileio_queue;
extern volatile sig_atomic_t g_running;

// 图片加载任务数据
typedef struct {
    char filename[256];
    void (*callback)(image_data_t *img, void *user_data);
    void *user_data;
} load_image_task_data_t;

// 用户保存任务数据
typedef struct {
    user_data_t user;
    void (*callback)(int success, void *user_data);
    void *user_data;
} save_user_task_data_t;

// 用户加载任务数据
typedef struct {
    char username[32];
    void (*callback)(user_data_t *user, void *user_data);
    void *user_data;
} load_user_task_data_t;

// 加载图片 (同步实现)
static image_data_t *load_image_sync(const char *filename) {
    // TODO: 使用 stb_image 或 libjpeg 加载图片
    printf("[FileIO] Loading image: %s\n", filename);
    
    image_data_t *img = (image_data_t *)malloc(sizeof(image_data_t));
    if (!img) return NULL;
    
    // 这里应该实际加载图片
    // 示例代码仅分配内存
    img->width = 800;
    img->height = 600;
    img->format = 0;  // LVGL 格式
    img->data = (uint8_t *)malloc(img->width * img->height * 4);
    
    usleep(50000);  // 模拟I/O延迟 50ms
    
    return img;
}

// 保存用户数据 (同步实现)
static int save_user_sync(const user_data_t *user) {
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/root/xx/nfs_share/users/%s.dat", user->username);
    
    FILE *fp = fopen(filepath, "wb");
    if (!fp) {
        printf("[FileIO] Failed to save user: %s\n", user->username);
        return 0;
    }
    
    fwrite(user, sizeof(user_data_t), 1, fp);
    fclose(fp);
    
    printf("[FileIO] Saved user: %s\n", user->username);
    return 1;
}

// 加载用户数据 (同步实现)
static user_data_t *load_user_sync(const char *username) {
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/root/xx/nfs_share/users/%s.dat", username);
    
    FILE *fp = fopen(filepath, "rb");
    if (!fp) {
        printf("[FileIO] User not found: %s\n", username);
        return NULL;
    }
    
    user_data_t *user = (user_data_t *)malloc(sizeof(user_data_t));
    if (!user) {
        fclose(fp);
        return NULL;
    }
    
    fread(user, sizeof(user_data_t), 1, fp);
    fclose(fp);
    
    printf("[FileIO] Loaded user: %s\n", username);
    return user;
}

// 处理文件 I/O 任务
static void handle_fileio_task(const task_t *task) {
    switch (task->type) {
        case TASK_LOAD_IMAGE: {
            load_image_task_data_t *data = (load_image_task_data_t *)task->data;
            image_data_t *img = load_image_sync(data->filename);
            
            if (data->callback) {
                data->callback(img, data->user_data);
            }
            
            free(data);
            break;
        }
        
        case TASK_SAVE_USER_DATA: {
            save_user_task_data_t *data = (save_user_task_data_t *)task->data;
            bool success = save_user_sync(&data->user);
            
            if (data->callback) {
                data->callback(success, data->user_data);
            }
            
            free(data);
            break;
        }
        
        case TASK_LOAD_USER_DATA: {
            load_user_task_data_t *data = (load_user_task_data_t *)task->data;
            user_data_t *user = load_user_sync(data->username);
            
            if (data->callback) {
                data->callback(user, data->user_data);
            }
            
            free(data);
            break;
        }
        
        default:
            printf("[FileIO] Unknown task type: %d\n", task->type);
            break;
    }
}

// 文件 I/O 线程主函数
void *fileio_thread_func(void *arg) {
    printf("[FileIO Thread] Started\n");
    
    task_t task;
    
    while (g_running) {
        if (task_queue_pop(&g_fileio_queue, &task)) {
            handle_fileio_task(&task);
        }
    }
    
    printf("[FileIO Thread] Stopped\n");
    return NULL;
}

// 异步接口实现
void fileio_load_image_async(const char *filename,
                             void (*callback)(image_data_t *img, void *user_data),
                             void *user_data) {
    load_image_task_data_t *data = malloc(sizeof(load_image_task_data_t));
    strncpy(data->filename, filename, sizeof(data->filename) - 1);
    data->callback = callback;
    data->user_data = user_data;
    
    task_t task = {
        .type = TASK_LOAD_IMAGE,
        .data = data,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_fileio_queue, &task);
}

void fileio_save_user_async(const user_data_t *user,
                            void (*callback)(int success, void *user_data),
                            void *user_data) {
    save_user_task_data_t *data = malloc(sizeof(save_user_task_data_t));
    data->user = *user;
    data->callback = callback;
    data->user_data = user_data;
    
    task_t task = {
        .type = TASK_SAVE_USER_DATA,
        .data = data,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_fileio_queue, &task);
}

void fileio_load_user_async(const char *username,
                            void (*callback)(user_data_t *user, void *user_data),
                            void *user_data) {
    load_user_task_data_t *data = malloc(sizeof(load_user_task_data_t));
    strncpy(data->username, username, sizeof(data->username) - 1);
    data->callback = callback;
    data->user_data = user_data;
    
    task_t task = {
        .type = TASK_LOAD_USER_DATA,
        .data = data,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_fileio_queue, &task);
}
