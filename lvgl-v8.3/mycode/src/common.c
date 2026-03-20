#include "common.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

// 系统状态
static system_state_t system_state = SYS_STATE_INIT;

// 系统配置
static system_config_t system_config = {
    .volume = 50,
    .brightness = 80,
    .auto_login = 0,
    .language = "zh-CN"
};

// 初始化通用模块
void common_init(void) {
    system_state = SYS_STATE_READY;
    
    // 初始化系统配置
    system_config.volume = 50;
    system_config.brightness = 80;
    system_config.auto_login = 0;
    strcpy(system_config.language, "zh-CN");
}

// 获取系统状态
system_state_t common_get_system_state(void) {
    return system_state;
}

// 显示消息提示
void common_show_message(const char *message, message_type_t type, int duration) {
    switch (type) {
        case MSG_TYPE_INFO:
            printf("[INFO] %s\n", message);
            break;
        case MSG_TYPE_WARNING:
            printf("[WARNING] %s\n", message);
            break;
        case MSG_TYPE_ERROR:
            printf("[ERROR] %s\n", message);
            break;
        case MSG_TYPE_SUCCESS:
            printf("[SUCCESS] %s\n", message);
            break;
    }
    
    // 这里可以实现实际的消息显示逻辑
    if (duration > 0) {
        common_delay_ms(duration);
    }
}

// 获取系统配置
system_config_t *common_get_config(void) {
    return &system_config;
}

// 保存系统配置
void common_save_config(void) {
    // 这里可以实现配置保存到文件的逻辑
    printf("Configuration saved\n");
}

// 加载系统配置
void common_load_config(void) {
    // 这里可以实现从文件加载配置的逻辑
    printf("Configuration loaded\n");
}

// 延时函数
void common_delay_ms(int ms) {
    usleep(ms * 1000);
}

// 字符串工具函数
int common_strcmp(const char *str1, const char *str2) {
    return strcmp(str1, str2);
}

char *common_strcpy(char *dest, const char *src) {
    return strcpy(dest, src);
}

char *common_strcat(char *dest, const char *src) {
    return strcat(dest, src);
}

int common_strlen(const char *str) {
    return strlen(str);
}

// 文件操作函数
int common_file_exists(const char *path) {
    struct stat st;
    return stat(path, &st) == 0;
}

int common_read_file(const char *path, char *buffer, int size) {
    FILE *file = fopen(path, "r");
    if (!file) return -1;
    
    int read_size = fread(buffer, 1, size - 1, file);
    buffer[read_size] = '\0';
    fclose(file);
    return read_size;
}

int common_write_file(const char *path, const char *buffer, int size) {
    FILE *file = fopen(path, "w");
    if (!file) return -1;
    
    int write_size = fwrite(buffer, 1, size, file);
    fclose(file);
    return write_size;
}