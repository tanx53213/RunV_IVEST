#ifndef VIDEO_H
#define VIDEO_H

#include "lvgl/lvgl.h"

// 视频状态枚举
typedef enum {
    VIDEO_STATE_STOPPED,
    VIDEO_STATE_PLAYING,
    VIDEO_STATE_PAUSED,
    VIDEO_STATE_ERROR
} video_state_t;

// 视频信息结构体
typedef struct {
    char filename[256];
    char title[100];
    int duration; // 时长（秒）
    int width;
    int height;
    int fps;
} video_info_t;

// 视频回调函数类型
typedef void (*video_callback_t)(video_state_t state, const char *message);

// 初始化视频模块
void video_init(void);

// 播放视频文件
void video_play(const char *filename, lv_obj_t *container, video_callback_t callback);

// 暂停视频播放
void video_pause(void);

// 恢复视频播放
void video_resume(void);

// 停止视频播放
void video_stop(void);

// 调整音量
void video_set_volume(int volume);

// 获取音量
int video_get_volume(void);

// 获取视频状态
video_state_t video_get_state(void);

// 获取当前视频信息
video_info_t *video_get_current_info(void);

// 扫描视频文件
void video_scan_files(void);

// 获取视频文件列表
int video_get_file_list(char ***file_list, int *count);

// 快进（秒）
void video_seek_forward(int seconds);

// 快退（秒）
void video_seek_backward(int seconds);

// 清理资源
void video_cleanup(void);

#endif // VIDEO_H