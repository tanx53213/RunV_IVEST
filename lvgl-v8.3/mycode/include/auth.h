#ifndef AUTH_H
#define AUTH_H

#include "lvgl/lvgl.h"

// 用户信息结构体
typedef struct {
    char username[50];
    char password[50];
    char email[100];
} user_info_t;

// 认证状态枚举
typedef enum {
    AUTH_STATE_LOGGED_OUT,
    AUTH_STATE_LOGGED_IN,
    AUTH_STATE_REGISTERING,
    AUTH_STATE_ERROR
} auth_state_t;

// 认证结果回调函数类型
typedef void (*auth_callback_t)(auth_state_t state, const char *message);

// 初始化认证模块
void auth_init(void);

// 注册新用户
void auth_register(user_info_t *user, auth_callback_t callback);

// 用户登录
void auth_login(const char *username, const char *password, auth_callback_t callback);

// 用户登出
void auth_logout(void);

// 获取当前认证状态
auth_state_t auth_get_state(void);

// 获取当前登录用户信息
user_info_t *auth_get_current_user(void);

#endif // AUTH_H