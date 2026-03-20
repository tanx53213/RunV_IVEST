#include "audio.h"
#include <stdio.h>
#include <string.h>

#include "ui/ui.h"  // ★ 添加这个头文件

// 音频播放状态
static audio_state_t playback_state = AUDIO_STATE_STOPPED;
static audio_info_t current_audio = {
    .filename = "",
    .title = "",
    .artist = "",
    .duration = 0,
    .samplerate = 44100,
    .channels = 2
};
static int current_volume = 50;

// 初始化音频模块
void audio_init(void) {
    playback_state = AUDIO_STATE_STOPPED;
    memset(&current_audio, 0, sizeof(audio_info_t));
    current_audio.samplerate = 44100;
    current_audio.channels = 2;
    current_volume = 50;
}

// 播放音频
void audio_play(const char *filename, audio_callback_t callback) {
    playback_state = AUDIO_STATE_PLAYING;
    strncpy(current_audio.filename, filename, sizeof(current_audio.filename) - 1);
    // 这里可以实现实际的音频播放逻辑
    printf("Playing audio: %s\n", filename);
    if (callback) {
        callback(AUDIO_STATE_PLAYING, "音频播放中");
    }
}

// 暂停音频
void audio_pause(void) {
    if (playback_state == AUDIO_STATE_PLAYING) {
        playback_state = AUDIO_STATE_PAUSED;
        printf("Audio paused\n");
    }
}

// 恢复音频
void audio_resume(void) {
    if (playback_state == AUDIO_STATE_PAUSED) {
        playback_state = AUDIO_STATE_PLAYING;
        printf("Audio resumed\n");
    }
}

// 停止音频
void audio_stop(void) {
    playback_state = AUDIO_STATE_STOPPED;
    printf("Audio stopped\n");
}

// 调整音量
void audio_set_volume(int volume) {
    if (volume >= 0 && volume <= 100) {
        current_volume = volume;
        printf("Volume set to: %d\n", volume);
    }
}

// 获取音量
int audio_get_volume(void) {
    return current_volume;
}

// 获取音频状态
audio_state_t audio_get_state(void) {
    return playback_state;
}

// 获取当前音频信息
audio_info_t *audio_get_current_info(void) {
    return &current_audio;
}

// 扫描音频文件
void audio_scan_files(void) {
    // 这里可以实现扫描音频文件的逻辑
    printf("Scanning audio files\n");
}

// 获取音频文件列表
int audio_get_file_list(char ***file_list, int *count) {
    // 这里可以实现获取音频文件列表的逻辑
    static char *files[] = {"song1.mp3", "song2.mp3", "song3.mp3"};
    *file_list = files;
    *count = 3;
    return 0;
}