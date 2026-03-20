#include "auth.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "ui/ui.h"  // ★ 添加这个头文件
// Simulated user storage
#define MAX_USERS 10
static user_info_t users[MAX_USERS];
static int user_count = 0;
static auth_state_t current_state = AUTH_STATE_LOGGED_OUT;
static user_info_t *current_user = NULL;

// Initialize authentication module
void auth_init(void) {
    // Initialize user storage
    user_count = 0;
    current_state = AUTH_STATE_LOGGED_OUT;
    current_user = NULL;
    
    // Add default test user
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].username, "admin");
        strcpy(users[user_count].password, "admin123");
        strcpy(users[user_count].email, "admin@example.com");
        user_count++;
    }
}

// Check if username exists
static bool username_exists(const char *username) {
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