#ifndef ENTERTAINMENT_H
#define ENTERTAINMENT_H

#include "lvgl/lvgl.h"

// 娱乐功能类型枚举
typedef enum {
    ENT_TYPE_GAME,
    ENT_TYPE_BROWSER,
    ENT_TYPE_OTHER
} entertainment_type_t;

// 娱乐项目结构体
typedef struct {
    char name[100];          // 注意：这里是数组，不是指针
    char description[200];   // 注意：这里是数组，不是指针
    entertainment_type_t type;
    void (*launch_func)(void);
} entertainment_item_t;

// 初始化娱乐模块
void entertainment_init(void);

// 启动娱乐项目
void entertainment_launch(const char *name);  // ★ 只保留一个声明

// 获取娱乐项目列表
int entertainment_get_item_list(entertainment_item_t **items, int *count);

// 添加自定义娱乐项目
int entertainment_add_item(entertainment_item_t *item);

// 移除娱乐项目
int entertainment_remove_item(const char *name);

// 显示游戏选择界面
void entertainment_show_game_selection(void);

#endif // ENTERTAINMENT_H