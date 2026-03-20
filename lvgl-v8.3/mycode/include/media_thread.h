#ifndef MEDIA_THREAD_H
#define MEDIA_THREAD_H

#include <pthread.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    MEDIA_IDLE,
    MEDIA_LOADING,
    MEDIA_PLAYING,
    MEDIA_PAUSED,
    MEDIA_STOPPED,
    MEDIA_ERROR
} media_state_t;

typedef struct {
    media_state_t state;
    char filename[256];
    uint64_t duration;       // 总时长 (ms)
    uint64_t position;       // 当前位置 (ms)
    int volume;              // 音量 0-100
    pthread_mutex_t mutex;
    
    // 回调函数
    void (*on_state_changed)(media_state_t state);
    void (*on_progress_update)(uint64_t position, uint64_t duration);
    void (*on_error)(const char *error_msg);
} media_player_t;

// 初始化媒体播放器
void media_player_init(media_player_t *player);

// 销毁媒体播放器
void media_player_destroy(media_player_t *player);

// 播放文件
bool media_player_play(media_player_t *player, const char *filename);

// 暂停
void media_player_pause(media_player_t *player);

// 恢复播放
void media_player_resume(media_player_t *player);

// 停止
void media_player_stop(media_player_t *player);

// 设置音量
void media_player_set_volume(media_player_t *player, int volume);

// 跳转
void media_player_seek(media_player_t *player, uint64_t position_ms);

// 获取状态
media_state_t media_player_get_state(media_player_t *player);

// 媒体线程主函数
void *media_thread_func(void *arg);

#endif