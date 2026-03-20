#include "mycode/include/thread_manager.h"
#include "mycode/include/task_queue.h"
#include "mycode/include/business_thread.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// 全局任务队列和运行标志
extern task_queue_t g_business_queue;
extern volatile sig_atomic_t g_running;

// 用户认证任务数据
typedef struct {
    char username[32];
    char password[64];
    void (*callback)(bool success, void *user_data);
    void *user_data;
} auth_task_data_t;

// 用户注册任务数据
typedef struct {
    char username[32];
    char password[64];
    char email[64];
    void (*callback)(bool success, void *user_data);
    void *user_data;
} register_task_data_t;

// 用户认证 (同步实现)
static bool auth_user_sync(const char *username, const char *password) {
    printf("[Business] Authenticating user: %s\n", username);
    
    // TODO: 实际的认证逻辑
    // 这里简单模拟认证过程
    usleep(100000);  // 模拟处理延迟 100ms
    
    // 简单的演示：用户名不为空即成功
    return strlen(username) > 0;
}

// 用户注册 (同步实现)
static bool register_user_sync(const char *username, const char *password, const char *email) {
    printf("[Business] Registering user: %s\n", username);
    
    // TODO: 实际的注册逻辑
    // 这里简单模拟注册过程
    usleep(150000);  // 模拟处理延迟 150ms
    
    // 简单的演示：用户名不为空即成功
    return strlen(username) > 0;
}

// 内容索引 (同步实现)
static void index_content_sync(void) {
    printf("[Business] Indexing content\n");
    
    // TODO: 实际的内容索引逻辑
    usleep(200000);  // 模拟处理延迟 200ms
}

// 数据统计 (同步实现)
static void statistics_data_sync(void) {
    printf("[Business] Statistics data\n");
    
    // TODO: 实际的数据统计逻辑
    usleep(100000);  // 模拟处理延迟 100ms
}

// 处理业务任务
static void handle_business_task(const task_t *task) {
    switch (task->type) {
        case TASK_USER_AUTH: {
            auth_task_data_t *data = (auth_task_data_t *)task->data;
            bool success = auth_user_sync(data->username, data->password);
            
            if (data->callback) {
                data->callback(success, data->user_data);
            }
            
            free(data);
            break;
        }
        
        case TASK_USER_REGISTER: {
            register_task_data_t *data = (register_task_data_t *)task->data;
            bool success = register_user_sync(data->username, data->password, data->email);
            
            if (data->callback) {
                data->callback(success, data->user_data);
            }
            
            free(data);
            break;
        }
        
        case TASK_CONTENT_INDEX:
            index_content_sync();
            break;
        
        case TASK_DATA_STATISTICS:
            statistics_data_sync();
            break;
        
        default:
            printf("[Business] Unknown task type: %d\n", task->type);
            break;
    }
}

// 业务线程主函数
void *business_thread_func(void *arg) {
    printf("[Business Thread] Started\n");
    
    task_t task;
    
    while (g_running) {
        if (task_queue_pop(&g_business_queue, &task)) {
            handle_business_task(&task);
        }
        
        usleep(100000);  // 100ms
    }
    
    printf("[Business Thread] Stopped\n");
    return NULL;
}

// 异步接口
void business_auth_user_async(const char *username, const char *password,
                              void (*callback)(bool success, void *user_data),
                              void *user_data) {
    auth_task_data_t *data = malloc(sizeof(auth_task_data_t));
    strncpy(data->username, username, sizeof(data->username) - 1);
    strncpy(data->password, password, sizeof(data->password) - 1);
    data->callback = callback;
    data->user_data = user_data;
    
    task_t task = {
        .type = TASK_USER_AUTH,
        .data = data,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_business_queue, &task);
}

void business_register_user_async(const char *username, const char *password, const char *email,
                                  void (*callback)(bool success, void *user_data),
                                  void *user_data) {
    register_task_data_t *data = malloc(sizeof(register_task_data_t));
    strncpy(data->username, username, sizeof(data->username) - 1);
    strncpy(data->password, password, sizeof(data->password) - 1);
    strncpy(data->email, email, sizeof(data->email) - 1);
    data->callback = callback;
    data->user_data = user_data;
    
    task_t task = {
        .type = TASK_USER_REGISTER,
        .data = data,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_business_queue, &task);
}

void business_index_content_async(void) {
    task_t task = {
        .type = TASK_CONTENT_INDEX,
        .data = NULL,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_business_queue, &task);
}

void business_statistics_data_async(void) {
    task_t task = {
        .type = TASK_DATA_STATISTICS,
        .data = NULL,
        .callback = NULL,
        .user_data = NULL
    };
    
    task_queue_push(&g_business_queue, &task);
}
