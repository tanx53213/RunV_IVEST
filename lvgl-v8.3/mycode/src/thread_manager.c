#include "thread_manager.h"

task_queue_t g_media_queue;
task_queue_t g_fileio_queue;
task_queue_t g_business_queue;

void thread_manager_init(void) {
    task_queue_init(&g_media_queue);
    task_queue_init(&g_fileio_queue);
    task_queue_init(&g_business_queue);
}

void thread_manager_deinit(void) {
    task_queue_shutdown(&g_media_queue);
    task_queue_shutdown(&g_fileio_queue);
    task_queue_shutdown(&g_business_queue);
    
    task_queue_destroy(&g_media_queue);
    task_queue_destroy(&g_fileio_queue);
    task_queue_destroy(&g_business_queue);
}
