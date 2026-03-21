#include "auth.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "ui/ui.h"  // ★ 添加这个头文件

/* 明文账号库：每行 username\tpassword\temail
 * 从 lvgl-v8.3 目录运行 demo 时，路径对应源码树下的 mycode/src/Account_key.txt */
#define AUTH_USERS_FILE "mycode/src/Account_key.txt"
#define MAX_USERS 32
//该文件存储账号信息，包括用户名、密码、邮箱
static user_info_t users[MAX_USERS];
static int user_count = 0;
static auth_state_t current_state = AUTH_STATE_LOGGED_OUT;
static user_info_t *current_user = NULL;

static bool username_exists(const char *username);

static bool auth_append_user_file(const user_info_t *u)
{
    FILE *fp = fopen(AUTH_USERS_FILE, "a");
    if (!fp) {
        printf("[Auth] 无法追加写入 %s\n", AUTH_USERS_FILE);
        return false;
    }
    fprintf(fp, "%s\t%s\t%s\n", u->username, u->password, u->email);
    fclose(fp);
    return true;
}

static void auth_load_from_file(void)
{
    FILE *fp = fopen(AUTH_USERS_FILE, "r");
    if (!fp) {
        return;
    }
    char buf[320];
    while (fgets(buf, sizeof(buf), fp) != NULL && user_count < MAX_USERS) {
        char *save = NULL;
        char *u = strtok_r(buf, "\t\n", &save);
        char *p = strtok_r(NULL, "\t\n", &save);
        char *em = strtok_r(NULL, "\t\n", &save);
        if (!u || !p || u[0] == '\0') {
            continue;
        }
        if (username_exists(u)) {
            continue;
        }
        strncpy(users[user_count].username, u, sizeof(users[user_count].username) - 1);
        users[user_count].username[sizeof(users[user_count].username) - 1] = '\0';
        strncpy(users[user_count].password, p, sizeof(users[user_count].password) - 1);
        users[user_count].password[sizeof(users[user_count].password) - 1] = '\0';
        if (em) {
            strncpy(users[user_count].email, em, sizeof(users[user_count].email) - 1);
            users[user_count].email[sizeof(users[user_count].email) - 1] = '\0';
        } else {
            users[user_count].email[0] = '\0';
        }
        user_count++;
    }
    fclose(fp);
}

// Initialize authentication module
void auth_init(void)
{
    user_count = 0;
    current_state = AUTH_STATE_LOGGED_OUT;
    current_user = NULL;

    auth_load_from_file();

    /* 若文件不存在或为空，创建默认管理员并写入首行 */
    if (user_count == 0) {
        strcpy(users[user_count].username, "admin");
        strcpy(users[user_count].password, "admin123");
        strcpy(users[user_count].email, "admin@example.com");
        user_count++;
        if (!auth_append_user_file(&users[0])) {
            printf("[Auth] 警告：默认账号仅保存在内存，未写入 %s\n", AUTH_USERS_FILE);
        }
    }
}

// Check if username exists
static bool username_exists(const char *username)
{
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return true;
        }
    }
    return false;
}

// Register new user
void auth_register(user_info_t *user, auth_callback_t callback) {
    if (user_count >= MAX_USERS) {
        if (callback) {
            callback(AUTH_STATE_ERROR, "Maximum number of users reached");
        }
        return;
    }
    
    if (username_exists(user->username)) {
        if (callback) {
            callback(AUTH_STATE_ERROR, "Username already exists");
        }
        return;
    }
    
    // Validate input
    if (strlen(user->username) < 3 || strlen(user->password) < 6) {
        if (callback) {
            callback(AUTH_STATE_ERROR, "Username must be at least 3 characters, password at least 6 characters");
        }
        return;
    }
    
    // Add new user
    strcpy(users[user_count].username, user->username);
    strcpy(users[user_count].password, user->password);
    strcpy(users[user_count].email, user->email);
    user_count++;

    if (!auth_append_user_file(&users[user_count - 1])) {
        user_count--;
        if (callback) {
            callback(AUTH_STATE_ERROR, "无法写入账号文件");
        }
        return;
    }

    current_state = AUTH_STATE_LOGGED_IN;
    current_user = &users[user_count - 1];

    if (callback) {
        callback(AUTH_STATE_LOGGED_IN, "Registration successful");
    }
}

// User login
void auth_login(const char *username, const char *password, auth_callback_t callback) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (strcmp(users[i].password, password) == 0) {
                current_state = AUTH_STATE_LOGGED_IN;
                current_user = &users[i];
                if (callback) {
                    callback(AUTH_STATE_LOGGED_IN, "Login successful");
                }
                return;
            } else {
                if (callback) {
                    callback(AUTH_STATE_ERROR, "Password error");
                }
                return;
            }
        }
    }
    
    if (callback) {
        callback(AUTH_STATE_ERROR, "Username does not exist");
    }
}

// User logout
void auth_logout(void) {
    current_state = AUTH_STATE_LOGGED_OUT;
    current_user = NULL;
}

// Get current authentication state
auth_state_t auth_get_state(void) {
    return current_state;
}

// Get current logged-in user information
user_info_t *auth_get_current_user(void) {
    return current_user;
}