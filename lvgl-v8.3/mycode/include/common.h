#ifndef COMMON_H
#define COMMON_H

#include "lvgl/lvgl.h"

// 系统状态枚举
typedef enum {
    SYS_STATE_INIT,
    SYS_STATE_READY,
    SYS_STATE_ERROR
} system_state_t;

// 消息类型枚举
typedef enum {
    MSG_TYPE_INFO,
    MSG_TYPE_WARNING,
    MSG_TYPE_ERROR,
    MSG_TYPE_SUCCESS
} message_type_t;

// 系统配置结构体
typedef struct {
    int volume;
    int brightness;
    int auto_login;
    char language[20];
} system_config_t;

// 初始化系统公共模块
void common_init(void);

// 获取系统状态
system_state_t common_get_system_state(void);

// 显示消息提示
void common_show_message(const char *message, message_type_t type, int duration);

// 获取系统配置
system_config_t *common_get_config(void);

// 保存系统配置
void common_save_config(void);

// 加载系统配置
void common_load_config(void);

// 延时函数
void common_delay_ms(int ms);

// 字符串工具函数
int common_strcmp(const char *str1, const char *str2);
char *common_strcpy(char *dest, const char *src);
char *common_strcat(char *dest, const char *src);
int common_strlen(const char *str);

// 文件操作函数
int common_file_exists(const char *path);
int common_read_file(const char *path, char *buffer, int size);
int common_write_file(const char *path, const char *buffer, int size);

#endif // COMMON_H