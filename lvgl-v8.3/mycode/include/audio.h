#ifndef AUDIO_H
#define AUDIO_H

#include "lvgl/lvgl.h"

// 音频状态枚举
typedef enum {
    AUDIO_STATE_STOPPED,
    AUDIO_STATE_PLAYING,
    AUDIO_STATE_PAUSED,
    AUDIO_STATE_ERROR
} audio_state_t;

// 音频信息结构体
typedef struct {
    char filename[256];
    char title[100];
    char artist[100];
    int duration; // 时长（秒）
    int samplerate;
    int channels;
} audio_info_t;

// 音频回调函数类型
typedef void (*audio_callback_t)(audio_state_t state, const char *message);

// 初始化音频模块
void audio_init(void);

// 播放音频文件
void audio_play(const char *filename, audio_callback_t callback);

// 暂停音频播放
void audio_pause(void);

// 恢复音频播放
void audio_resume(void);

// 停止音频播放
void audio_stop(void);

// 调整音量
void audio_set_volume(int volume);

// 获取音量
int audio_get_volume(void);

// 获取音频状态
audio_state_t audio_get_state(void);

// 获取当前音频信息
audio_info_t *audio_get_current_info(void);

// 扫描音频文件
void audio_scan_files(void);

// 获取音频文件列表
int audio_get_file_list(char ***file_list, int *count);

#endif // AUDIO_H