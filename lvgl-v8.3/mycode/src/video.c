#include "video.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>
#include "font_manager.h"
#include "ui/ui.h"  // ★ 添加这个头文件
// FIFO路径（使用 /tmp 避免权限问题）
#define FIFO_PATH "/tmp/movie_fifo"
/* 板子上请在运行目录下放好文件，或 export VIDEO_PATH=/path/to/file.avi */
#define DEFAULT_VIDEO_PATH "./mycode/data/video/TheBestResult.avi"

// 视频播放状态
static video_state_t playback_state = VIDEO_STATE_STOPPED;
static video_info_t current_video = {
    .filename = "",
    .title = "",
    .duration = 0,
    .width = 0,
    .height = 0,
    .fps = 30
};
static int current_volume = 50;
static pid_t mplayer_pid = -1;
static int fifo_fd = -1;
static video_callback_t state_callback = NULL;

// 发送命令到mplayer
static void send_command_to_mplayer(const char *cmd) {
    if (fifo_fd < 0) {
        printf("[Video] FIFO not open, cannot send command: %s\n", cmd);
        return;
    }
    
    char buf[128];
    snprintf(buf, sizeof(buf), "%s\n", cmd);
    if (write(fifo_fd, buf, strlen(buf)) == -1) {
        perror("[Video] write fifo failed");
    } else {
        printf("[Video] Sent command: %s", buf);
    }
}

// 初始化FIFO
static int init_fifo(void) {
    // 创建/打开 FIFO
    if (access(FIFO_PATH, F_OK) != 0) {
        printf("[Video] Creating FIFO: %s\n", FIFO_PATH);
        if (mkfifo(FIFO_PATH, 0666) == -1) {
            perror("[Video] mkfifo");
            return -1;
        }
    }

    fifo_fd = open(FIFO_PATH, O_RDWR | O_NONBLOCK);
    if (fifo_fd == -1) {
        perror("[Video] open fifo");
        return -2;
    }
    
    printf("[Video] FIFO opened successfully\n");
    return 0;
}

// 启动mplayer进程
static int start_mplayer(const char *video_path) {
    if (mplayer_pid > 0) {
        printf("[Video] mplayer already running (PID: %d)\n", mplayer_pid);
        return 0;
    }
    
    pid_t pid = fork();
    if (pid == 0) {  // 子进程
        // 关闭标准输入输出，避免干扰
        close(STDIN_FILENO);
        close(STDOUT_FILENO);
        close(STDERR_FILENO);
        
        /*
         * 不用 -fs：部分板子上画面高度缩到 390，底部约 90px 仍可能被 LVGL 控件占用；
         * 若视频被裁切或仍全屏，请改回 scale=800:480 并自行接受「播放时盖住界面」。
         */
        execlp("mplayer", "mplayer",
               "-slave", "-input", "file=" FIFO_PATH,
               "-quiet",
               "-vo", "fbdev2",
               "-vf", "scale=800:390",
               video_path,
               NULL);
        perror("[Video] execlp mplayer");
        exit(1);
    } else if (pid < 0) {
        perror("[Video] fork");
        return -1;
    }
    
    mplayer_pid = pid;
    printf("[Video] mplayer started, video: %s (PID %d)\n", video_path, pid);
    
    // 给mplayer一点启动时间
    sleep(2);
    
    return 0;
}

// 停止mplayer进程
static void stop_mplayer(void) {
    if (mplayer_pid > 0) {
        printf("[Video] Stopping mplayer (PID: %d)\n", mplayer_pid);
        send_command_to_mplayer("quit");
        sleep(1);
        
        // 强制杀死进程
        if (kill(mplayer_pid, SIGTERM) == -1) {
            printf("[Video] Failed to kill mplayer, trying SIGKILL\n");
            kill(mplayer_pid, SIGKILL);
        }
        
        // 等待进程结束
        waitpid(mplayer_pid, NULL, 0);
        mplayer_pid = -1;
        
        // 清理所有mplayer进程
        system("killall -9 mplayer 2>/dev/null");
    }
}

// 初始化视频模块
void video_init(void) {
    playback_state = VIDEO_STATE_STOPPED;
    memset(&current_video, 0, sizeof(video_info_t));
    current_video.fps = 30;
    current_volume = 50;
    mplayer_pid = -1;
    fifo_fd = -1;
    state_callback = NULL;
    
    // 确保字体已初始化（如果还没有）
    extern void set_font(void);
    set_font();
    
    // 初始化FIFO
    init_fifo();
    
    printf("[Video] Video module initialized\n");
}

// 播放视频
void video_play(const char *filename, lv_obj_t *container, video_callback_t callback) {
    const char *env_path = getenv("VIDEO_PATH");
    if (env_path && env_path[0]) {
        filename = env_path;
    } else if (!filename || strlen(filename) == 0) {
        filename = DEFAULT_VIDEO_PATH;
    }
    
    printf("[Video] Playing video: %s\n", filename);
    
    // 如果已经在播放，先停止
    if (playback_state == VIDEO_STATE_PLAYING || playback_state == VIDEO_STATE_PAUSED) {
        video_stop();
    }
    
    // 保存回调函数
    state_callback = callback;
    
    // 初始化FIFO（如果还没初始化）
    if (fifo_fd < 0) {
        if (init_fifo() != 0) {
            playback_state = VIDEO_STATE_ERROR;
            if (callback) {
                callback(VIDEO_STATE_ERROR, "无法创建FIFO管道");
            }
            return;
        }
    }
    
    // 启动mplayer
    if (start_mplayer(filename) != 0) {
        playback_state = VIDEO_STATE_ERROR;
        if (callback) {
            callback(VIDEO_STATE_ERROR, "无法启动mplayer");
        }
        return;
    }
    
    // 更新状态
    playback_state = VIDEO_STATE_PLAYING;
    strncpy(current_video.filename, filename, sizeof(current_video.filename) - 1);
    
    // 设置初始音量
    char vol_cmd[32];
    snprintf(vol_cmd, sizeof(vol_cmd), "volume %d 1", current_volume);
    send_command_to_mplayer(vol_cmd);
    
    if (callback) {
        callback(VIDEO_STATE_PLAYING, "视频播放中");
    }
}

// 暂停视频
void video_pause(void) {
    if (playback_state == VIDEO_STATE_PLAYING) {
        send_command_to_mplayer("pause");
        playback_state = VIDEO_STATE_PAUSED;
        printf("[Video] Video paused\n");
        if (state_callback) {
            state_callback(VIDEO_STATE_PAUSED, "视频已暂停");
        }
    }
}

// 恢复视频
void video_resume(void) {
    if (playback_state == VIDEO_STATE_PAUSED) {
        send_command_to_mplayer("pause");
        playback_state = VIDEO_STATE_PLAYING;
        printf("[Video] Video resumed\n");
        if (state_callback) {
            state_callback(VIDEO_STATE_PLAYING, "视频播放中");
        }
    }
}

// 停止视频
void video_stop(void) {
    stop_mplayer();
    playback_state = VIDEO_STATE_STOPPED;
    printf("[Video] Video stopped\n");
    if (state_callback) {
        state_callback(VIDEO_STATE_STOPPED, "视频已停止");
    }
}

// 调整音量
void video_set_volume(int volume) {
    if (volume < 0) volume = 0;
    if (volume > 100) volume = 100;
    
    current_volume = volume;
    
    // mplayer的volume命令：volume <value> <abs>
    // value: 0-100, abs: 0=相对调整, 1=绝对设置
    char vol_cmd[32];
    snprintf(vol_cmd, sizeof(vol_cmd), "volume %d 1", volume);
    send_command_to_mplayer(vol_cmd);
    
    printf("[Video] Volume set to: %d\n", volume);
}

// 获取音量
int video_get_volume(void) {
    return current_volume;
}

// 获取视频状态
video_state_t video_get_state(void) {
    return playback_state;
}

// 获取当前视频信息
video_info_t *video_get_current_info(void) {
    return &current_video;
}

// 快进（秒）
void video_seek_forward(int seconds) {
    char seek_cmd[32];
    snprintf(seek_cmd, sizeof(seek_cmd), "seek %d 0", seconds);
    send_command_to_mplayer(seek_cmd);
    printf("[Video] Seek forward %d seconds\n", seconds);
}

// 快退（秒）
void video_seek_backward(int seconds) {
    char seek_cmd[32];
    snprintf(seek_cmd, sizeof(seek_cmd), "seek -%d 0", seconds);
    send_command_to_mplayer(seek_cmd);
    printf("[Video] Seek backward %d seconds\n", seconds);
}

// 扫描视频文件
void video_scan_files(void) {
    printf("[Video] Scanning video files\n");
}

// 获取视频文件列表
int video_get_file_list(char ***file_list, int *count) {
    static char *files[] = {"TheBestResult.avi"};
    *file_list = files;
    *count = 1;
    return 0;
}

// 清理资源
void video_cleanup(void) {
    video_stop();
    
    if (fifo_fd >= 0) {
        close(fifo_fd);
        fifo_fd = -1;
    }
    
    // 可选：删除FIFO文件
    // unlink(FIFO_PATH);
}
