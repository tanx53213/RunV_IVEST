#include "task_queue.h"
#include <string.h>
#include <errno.h>
#include <sys/time.h>

void task_queue_init(task_queue_t *queue) {
    memset(queue, 0, sizeof(task_queue_t));
    pthread_mutex_init(&queue->mutex, NULL);
    pthread_cond_init(&queue->cond_not_empty, NULL);
    pthread_cond_init(&queue->cond_not_full, NULL);
    queue->shutdown = false;
}

void task_queue_destroy(task_queue_t *queue) {
    pthread_mutex_destroy(&queue->mutex);
    pthread_cond_destroy(&queue->cond_not_empty);
    pthread_cond_destroy(&queue->cond_not_full);
}

bool task_queue_push(task_queue_t *queue, const task_t *task) {
    pthread_mutex_lock(&queue->mutex);
    
    if (queue->shutdown) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    // 队列满，返回失败
    if (queue->count >= TASK_QUEUE_SIZE) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    // 添加任务
    queue->tasks[queue->tail] = *task;
    queue->tail = (queue->tail + 1) % TASK_QUEUE_SIZE;
    queue->count++;
    
    // 通知等待线程
    pthread_cond_signal(&queue->cond_not_empty);
    pthread_mutex_unlock(&queue->mutex);
    
    return true;
}

bool task_queue_push_timeout(task_queue_t *queue, const task_t *task, int timeout_ms) {
    struct timespec ts;
    struct timeval tv;
    
    gettimeofday(&tv, NULL);
    ts.tv_sec = tv.tv_sec + timeout_ms / 1000;
    ts.tv_nsec = (tv.tv_usec + (timeout_ms % 1000) * 1000) * 1000;
    
    pthread_mutex_lock(&queue->mutex);
    
    if (queue->shutdown) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    // 等待队列有空间
    while (queue->count >= TASK_QUEUE_SIZE && !queue->shutdown) {
        int ret = pthread_cond_timedwait(&queue->cond_not_full, &queue->mutex, &ts);
        if (ret == ETIMEDOUT) {
            pthread_mutex_unlock(&queue->mutex);
            return false;
        }
    }
    
    if (queue->shutdown) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    // 添加任务
    queue->tasks[queue->tail] = *task;
    queue->tail = (queue->tail + 1) % TASK_QUEUE_SIZE;
    queue->count++;
    
    pthread_cond_signal(&queue->cond_not_empty);
    pthread_mutex_unlock(&queue->mutex);
    
    return true;
}

bool task_queue_pop(task_queue_t *queue, task_t *task) {
    pthread_mutex_lock(&queue->mutex);
    
    // 等待任务
    while (queue->count == 0 && !queue->shutdown) {
        pthread_cond_wait(&queue->cond_not_empty, &queue->mutex);
    }
    
    if (queue->shutdown && queue->count == 0) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    // 取出任务
    *task = queue->tasks[queue->head];
    queue->head = (queue->head + 1) % TASK_QUEUE_SIZE;
    queue->count--;
    
    // 通知等待线程
    pthread_cond_signal(&queue->cond_not_full);
    pthread_mutex_unlock(&queue->mutex);
    
    return true;
}

bool task_queue_try_pop(task_queue_t *queue, task_t *task) {
    pthread_mutex_lock(&queue->mutex);
    
    if (queue->count == 0) {
        pthread_mutex_unlock(&queue->mutex);
        return false;
    }
    
    *task = queue->tasks[queue->head];
    queue->head = (queue->head + 1) % TASK_QUEUE_SIZE;
    queue->count--;
    
    pthread_cond_signal(&queue->cond_not_full);
    pthread_mutex_unlock(&queue->mutex);
    
    return true;
}

bool task_queue_is_empty(task_queue_t *queue) {
    pthread_mutex_lock(&queue->mutex);
    bool empty = (queue->count == 0);
    pthread_mutex_unlock(&queue->mutex);
    return empty;
}

bool task_queue_is_full(task_queue_t *queue) {
    pthread_mutex_lock(&queue->mutex);
    bool full = (queue->count >= TASK_QUEUE_SIZE);
    pthread_mutex_unlock(&queue->mutex);
    return full;
}

void task_queue_shutdown(task_queue_t *queue) {
    pthread_mutex_lock(&queue->mutex);
    queue->shutdown = true;
    pthread_cond_broadcast(&queue->cond_not_empty);
    pthread_cond_broadcast(&queue->cond_not_full);
    pthread_mutex_unlock(&queue->mutex);
}
