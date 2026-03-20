#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define FIFO_PATH "./movie_fifo"
#define VIDEO_PATH "./lvgl-v8.3/mycode/data/video/TheBestResult.avi"

void send_command(int fd, const char *cmd) {
    char buf[128];
    snprintf(buf, sizeof(buf), "%s\n", cmd);
    if (write(fd, buf, strlen(buf)) == -1) {
        perror("write fifo failed");
    } else {
        printf("Sent: %s", buf);
    }
}

int main() {
    // 创建/打开 FIFO
    if (access(FIFO_PATH, F_OK) != 0) {
        printf("Creating FIFO...\n");
        if (mkfifo(FIFO_PATH, 0666) == -1) {
            perror("mkfifo");
            return 1;
        }
    }

    int fifo_fd = open(FIFO_PATH, O_RDWR);
    if (fifo_fd == -1) {
        perror("open fifo");
        return 2;
    }

    // 启动 mplayer（后台）
    pid_t pid = fork();
    if (pid == 0) {  // 子进程
        execlp("mplayer", "mplayer",
               "-slave", "-input", "file=./movie_fifo",
               "-quiet",
               "-vo", "fbdev2",
               "-vf", "scale=800:480",
               "-fs", "-zoom",
               VIDEO_PATH,
               NULL);
        perror("execlp mplayer");
        exit(1);
    } else if (pid < 0) {
        perror("fork");
        close(fifo_fd);
        return 3;
    }

    printf("mplayer 启动了，视频：%s (PID %d)\n", VIDEO_PATH, pid);
    sleep(2);  // 给 mplayer 一点启动时间

    // 这里你可以加自己的控制逻辑，比如循环读按键
    // 下面是手动测试示例，按回车发一个命令
    printf("按回车暂停/继续，按 q 退出程序...\n");

    while (1) {
        char c = getchar();
        if (c == '\n') {
            send_command(fifo_fd, "pause");  // 暂停/继续
        } else if (c == 'q' || c == 'Q') {
            break;
        } else if (c == '+') {
            send_command(fifo_fd, "volume 10");
        } else if (c == '-') {
            send_command(fifo_fd, "volume -10");
        } else if (c == 'f') {
            send_command(fifo_fd, "seek 10");   // 快进10秒
        } else if (c == 'b') {
            send_command(fifo_fd, "seek -10");  // 快退10秒
        }
    }

    // 退出时优雅停止
    send_command(fifo_fd, "quit");
    sleep(1);
    system("killall -9 mplayer 2>/dev/null");

    close(fifo_fd);
    // unlink(FIFO_PATH);  // 可选，删除管道文件
    printf("播放结束\n");
    return 0;
}