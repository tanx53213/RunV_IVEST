#ifndef THREAD_MANAGER_H
#define THREAD_MANAGER_H

#include "task_queue.h"

// 全局任务队列
extern task_queue_t g_media_queue;
extern task_queue_t g_fileio_queue;
extern task_queue_t g_business_queue;

// 初始化线程管理器
void thread_manager_init(void);

// 销毁线程管理器
void thread_manager_deinit(void);

#endif