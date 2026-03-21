#include "status_bar_manager.h"
#include "lvgl/lvgl.h"
#include <stdio.h>
#include <time.h>

// 天气类型数组
static const char *weather_types[] = {
    "晴",
    "多云",
    "阴",
    "小雨",
    "中雨",
    "大雨",
    "雷阵雨",
    "小雪",
    "中雪",
    "大雪"
};

static const int WEATHER_COUNT = sizeof(weather_types) / sizeof(weather_types[0]);

// 定时器回调函数，用于定期更新状态栏
static void status_bar_update_timer_cb(lv_timer_t *timer) {
    status_bar_manager_t *manager = (status_bar_manager_t *)timer->user_data;
    
    // 更新时间
    status_bar_manager_update_time(manager);
    
    // 每10秒更新一次天气
    static int count = 0;
    if (count % 10 == 0) {
        status_bar_manager_update_weather(manager);
    }
    count++;
}

// 初始化状态栏管理器
void status_bar_manager_init(status_bar_manager_t *manager, lv_obj_t *weather_label, lv_obj_t *time_label) {
    if (!manager) {
        return;
    }
    
    manager->weather_label = weather_label;
    manager->time_label = time_label;
    manager->update_timer = NULL;
    manager->weather_index = 0;
    
    // 初始化当前天气
    strcpy(manager->current_weather, weather_types[0]);
    
    // 初始更新
    status_bar_manager_update_time(manager);
    status_bar_manager_update_weather(manager);
}

// 启动状态栏管理器
void status_bar_manager_start(status_bar_manager_t *manager) {
    if (!manager || manager->update_timer) {
        return;
    }
    
    // 创建定时器，每秒更新一次
    manager->update_timer = lv_timer_create(status_bar_update_timer_cb, 1000, manager);
}

// 停止状态栏管理器
void status_bar_manager_stop(status_bar_manager_t *manager) {
    if (!manager || !manager->update_timer) {
        return;
    }
    
    // 删除定时器
    lv_timer_del(manager->update_timer);
    manager->update_timer = NULL;
}

// 更新时间显示
void status_bar_manager_update_time(status_bar_manager_t *manager) {
    if (!manager || !manager->time_label) {
        return;
    }
    
    // 获取当前时间
    time_t now;
    struct tm *time_info;
    char time_str[30];
    
    time(&now);
    time_info = localtime(&now);
    
    // 格式化时间字符串
    /* 不用半角冒号，避免与游戏界面相同：Font2Simple 等下 ':' 可能不显示 */
    strftime(time_str, sizeof(time_str), "%Y年%m月%d日 %H时%M分%S秒", time_info);
    
    // 更新时间标签
    lv_label_set_text(manager->time_label, time_str);
}

// 更新天气显示
void status_bar_manager_update_weather(status_bar_manager_t *manager) {
    if (!manager || !manager->weather_label) {
        return;
    }
    
    // 循环更新天气类型
    manager->weather_index = (manager->weather_index + 1) % WEATHER_COUNT;
    strcpy(manager->current_weather, weather_types[manager->weather_index]);
    
    // 更新天气标签
    lv_label_set_text(manager->weather_label, manager->current_weather);
}
