#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include <pthread.h>
#include <stdbool.h>

#define TASK_QUEUE_SIZE 128

typedef enum {
    TASK_LOAD_IMAGE,
    TASK_PLAY_AUDIO,
    TASK_PLAY_VIDEO,
    TASK_STOP_MEDIA,
    TASK_PAUSE_MEDIA,
    TASK_RESUME_MEDIA,
    TASK_SAVE_USER_DATA,
    TASK_LOAD_USER_DATA,
    TASK_USER_AUTH,
    TASK_USER_REGISTER,
    TASK_CONTENT_INDEX,
    TASK_DATA_STATISTICS
} task_type_t;

typedef struct {
    task_type_t type;
    void *data;
    void (*callback)(void *result, void *user_data);
    void *user_data;
} task_t;

typedef struct {
    task_t tasks[TASK_QUEUE_SIZE];
    int head;
    int tail;
    int count;
    pthread_mutex_t mutex;
    pthread_cond_t cond_not_empty;
    pthread_cond_t cond_not_full;
    bool shutdown;
} task_queue_t;

// 初始化任务队列
void task_queue_init(task_queue_t *queue);

// 销毁任务队列
void task_queue_destroy(task_queue_t *queue);

// 添加任务 (非阻塞)
bool task_queue_push(task_queue_t *queue, const task_t *task);

// 添加任务 (阻塞，带超时)
bool task_queue_push_timeout(task_queue_t *queue, const task_t *task, int timeout_ms);

// 取出任务 (阻塞)
bool task_queue_pop(task_queue_t *queue, task_t *task);

// 取出任务 (非阻塞)
bool task_queue_try_pop(task_queue_t *queue, task_t *task);

// 队列是否为空
bool task_queue_is_empty(task_queue_t *queue);

// 队列是否已满
bool task_queue_is_full(task_queue_t *queue);

// 停止队列
void task_queue_shutdown(task_queue_t *queue);

#endif