#include "media_thread.h"
#include "task_queue.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// 全局任务队列和运行标志
extern task_queue_t g_media_queue;
extern volatile sig_atomic_t g_running;

// 全局媒体播放器
static media_player_t g_player;

void media_player_init(media_player_t *player) {
    memset(player, 0, sizeof(media_player_t));
    player->state = MEDIA_IDLE;
    player->volume = 50;
    pthread_mutex_init(&player->mutex, NULL);
}

void media_player_destroy(media_player_t *player) {
    pthread_mutex_destroy(&player->mutex);
}

bool media_player_play(media_player_t *player, const char *filename) {
    pthread_mutex_lock(&player->mutex);
    
    // 停止当前播放
    if (player->state == MEDIA_PLAYING || player->state == MEDIA_PAUSED) {
        // TODO: 停止解码器
    }
    
    // 设置新文件
    strncpy(player->filename, filename, sizeof(player->filename) - 1);
    player->position = 0;
    player->state = MEDIA_LOADING;
    
    pthread_mutex_unlock(&player->mutex);
    
    // TODO: 启动解码器
    // 这里应该调用 FFmpeg 或其他解码库
    
    printf("[Media] Playing: %s\n", filename);
    
    pthread_mutex_lock(&player->mutex);
    player->state = MEDIA_PLAYING;
    pthread_mutex_unlock(&player->mutex);
    
    if (player->on_state_changed) {
        player->on_state_changed(MEDIA_PLAYING);
    }
    
    return true;
}

void media_player_pause(media_player_t *player) {
    pthread_mutex_lock(&player->mutex);
    
    if (player->state == MEDIA_PLAYING) {
        player->state = MEDIA_PAUSED;
        pthread_mutex_unlock(&player->mutex);
        
        // TODO: 暂停解码器
        printf("[Media] Paused\n");
        
        if (player->on_state_changed) {
            player->on_state_changed(MEDIA_PAUSED);
        }
    } else {
        pthread_mutex_unlock(&player->mutex);
    }
}

void media_player_resume(media_player_t *player) {
    pthread_mutex_lock(&player->mutex);
    
    if (player->state == MEDIA_PAUSED) {
        player->state = MEDIA_PLAYING;
        pthread_mutex_unlock(&player->mutex);
        
        // TODO: 恢复解码器
        printf("[Media] Resumed\n");
        
        if (player->on_state_changed) {
            player->on_state_changed(MEDIA_PLAYING);
        }
    } else {
        pthread_mutex_unlock(&player->mutex);
    }
}

void media_player_stop(media_player_t *player) {
    pthread_mutex_lock(&player->mutex);
    
    if (player->state != MEDIA_IDLE && player->state != MEDIA_STOPPED) {
        player->state = MEDIA_STOPPED;
        player->position = 0;
        pthread_mutex_unlock(&player->mutex);
        
        // TODO: 停止解码器
        printf("[Media] Stopped\n");
        
        if (player->on_state_changed) {
            player->on_state_changed(MEDIA_STOPPED);
        }
    } else {
        pthread_mutex_unlock(&player->mutex);
    }
}

void media_player_set_volume(media_player_t *player, int volume) {
    pthread_mutex_lock(&player->mutex);
    player->volume = volume < 0 ? 0 : (volume > 100 ? 100 : volume);
    pthread_mutex_unlock(&player->mutex);
    
    // TODO: 设置音频输出音量
    printf("[Media] Volume: %d\n", player->volume);
}

void media_player_seek(media_player_t *player, uint64_t position_ms) {
    pthread_mutex_lock(&player->mutex);
    player->position = position_ms;
    pthread_mutex_unlock(&player->mutex);
    
    // TODO: 解码器跳转
    printf("[Media] Seek to: %llu ms\n", position_ms);
}

media_state_t media_player_get_state(media_player_t *player) {
    pthread_mutex_lock(&player->mutex);
    media_state_t state = player->state;
    pthread_mutex_unlock(&player->mutex);
    return state;
}

// 处理媒体任务
static void handle_media_task(const task_t *task) {
    switch (task->type) {
        case TASK_PLAY_AUDIO:
        case TASK_PLAY_VIDEO: {
            const char *filename = (const char *)task->data;
            media_player_play(&g_player, filename);
            
            if (task->callback) {
                task->callback(NULL, task->user_data);
            }
            break;
        }
        
        case TASK_PAUSE_MEDIA:
            media_player_pause(&g_player);
            break;
        
        case TASK_RESUME_MEDIA:
            media_player_resume(&g_player);
            break;
        
        case TASK_STOP_MEDIA:
            media_player_stop(&g_player);
            break;
        
        default:
            printf("[Media] Unknown task type: %d\n", task->type);
            break;
    }
}

// 媒体线程主函数
void *media_thread_func(void *arg) {
    printf("[Media Thread] Started\n");
    
    media_player_init(&g_player);
    
    task_t task;
    
    while (g_running) {
        // 等待任务
        if (task_queue_pop(&g_media_queue, &task)) {
            handle_media_task(&task);
        }
        
        // 更新播放进度 (如果正在播放)
        media_state_t state = media_player_get_state(&g_player);
        if (state == MEDIA_PLAYING) {
            // TODO: 从解码器获取当前位置
            // 这里简单模拟进度更新
            pthread_mutex_lock(&g_player.mutex);
            g_player.position += 100;  // 假设每100ms更新一次
            
            if (g_player.on_progress_update) {
                g_player.on_progress_update(g_player.position, g_player.duration);
            }
            pthread_mutex_unlock(&g_player.mutex);
        }
        
        usleep(100000);  // 100ms
    }
    
    media_player_destroy(&g_player);
    
    printf("[Media Thread] Stopped\n");
    return NULL;
}
