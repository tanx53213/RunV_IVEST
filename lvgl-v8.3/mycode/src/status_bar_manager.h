#ifndef STATUS_BAR_MANAGER_H
#define STATUS_BAR_MANAGER_H

#include "lvgl/lvgl.h"

// 状态栏管理器结构体
typedef struct {
    lv_obj_t *weather_label;
    lv_obj_t *time_label;
    lv_timer_t *update_timer;
    char current_weather[20];
    int weather_index;
} status_bar_manager_t;

// 函数声明
void status_bar_manager_init(status_bar_manager_t *manager, lv_obj_t *weather_label, lv_obj_t *time_label);
void status_bar_manager_start(status_bar_manager_t *manager);
void status_bar_manager_stop(status_bar_manager_t *manager);
void status_bar_manager_update_time(status_bar_manager_t *manager);
void status_bar_manager_update_weather(status_bar_manager_t *manager);

#endif // STATUS_BAR_MANAGER_H
