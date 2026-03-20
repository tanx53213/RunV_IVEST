#include "entertainment.h"
#include "font_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>  // ★ 添加这个，用于 strcpy

#include "ui/ui.h"  // ★ 添加这个头文件

// 游戏模块引用
// 贪吃蛇
void game1_launch();
// 俄罗斯方块
void game2_launch();
// 弹跳球
void game3_launch();
// 五子棋
void game4_launch();

static entertainment_item_t g_entertainment_items[10];
static int g_item_count = 0;

// 初始化娱乐模块
void entertainment_init(void) {
    // 静态变量，确保初始化只执行一次
    static int initialized = 0;
    if (initialized) {
        return;
    }
    
    // 初始化FreeType字体
    set_font();
    
    // 重置游戏项目计数
    g_item_count = 0;
    
    // 初始化游戏项目
    g_entertainment_items[g_item_count++] = (
    entertainment_item_t){
        .name = "贪吃蛇",
        .description = "经典的贪吃蛇游戏",
        .type = ENT_TYPE_GAME,
        .launch_func = game1_launch
    };
    
    // 添加俄罗斯方块游戏
    g_entertainment_items[g_item_count++] = (
    entertainment_item_t){
        .name = "俄罗斯方块",
        .description = "经典的俄罗斯方块游戏",
        .type = ENT_TYPE_GAME,
        .launch_func = game2_launch
    };
    
    // 添加弹跳球游戏
    g_entertainment_items[g_item_count++] = (
    entertainment_item_t){
        .name = "弹跳球",
        .description = "经典的弹跳球游戏",
        .type = ENT_TYPE_GAME,
        .launch_func = game3_launch
    };
    
    // 添加五子棋游戏
    g_entertainment_items[g_item_count++] = (
    entertainment_item_t){
        .name = "五子棋",
        .description = "经典的五子棋游戏",
        .type = ENT_TYPE_GAME,
        .launch_func = game4_launch
    };
    
    printf("Entertainment module initialized with %d items\n", g_item_count);
    initialized = 1;
}

// 退出按钮回调
static void exit_button_cb(lv_event_t *event) {
    lv_obj_t *btn = lv_event_get_target(event);
    // 关闭对话框
    lv_obj_t *dialog = lv_obj_get_parent(btn);
    if (dialog) {
        lv_obj_del(dialog);
    }
}

// 游戏选择对话框回调
static void game_select_cb(lv_event_t *event) {
    lv_obj_t *dropdown = lv_event_get_user_data(event);
    
    if (dropdown) {
        // 获取选中的游戏名称
        const char *selected = lv_dropdown_get_text(dropdown);
        
        if (selected && strlen(selected) > 0) {
            // 启动选中的游戏
            entertainment_launch(selected);
            
            // 关闭对话框
            lv_obj_t *dialog = lv_obj_get_parent(lv_obj_get_parent(dropdown));
            if (dialog) {
                lv_obj_del(dialog);
            }
        }
    }
}

// 显示游戏选择界面
void entertainment_show_game_selection(void) {
    // 创建对话框
    lv_obj_t *dialog = lv_obj_create(lv_scr_act());
    lv_obj_set_size(dialog, 400, 300);
    lv_obj_align(dialog, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(dialog, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(dialog, 2, 0);
    lv_obj_set_style_border_color(dialog, lv_color_hex(0xFFFFFF), 0);
    
    // 创建标题
    lv_obj_t *title = lv_label_create(dialog);
    lv_label_set_text(title, "选择游戏");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_add_style(title, get_font_style(), 0);
    
    // 创建退出按钮
    lv_obj_t *exit_btn = lv_btn_create(dialog);
    lv_obj_set_size(exit_btn, 60, 30);
    lv_obj_align(exit_btn, LV_ALIGN_TOP_RIGHT, -10, 10);
    lv_obj_set_style_bg_color(exit_btn, lv_color_hex(0x444444), 0);
    
    lv_obj_t *exit_btn_label = lv_label_create(exit_btn);
    lv_label_set_text(exit_btn_label, "退出");
    lv_obj_center(exit_btn_label);
    lv_obj_add_style(exit_btn_label, get_font_style(), 0);
    
    // 添加退出按钮事件
    lv_obj_add_event_cb(exit_btn, exit_button_cb, LV_EVENT_CLICKED, NULL);
    
    // 创建游戏列表
    char game_list[512] = "";
    for (int i = 0; i < g_item_count; i++) {
        if (i > 0) {
            strcat(game_list, "\n");
        }
        strcat(game_list, g_entertainment_items[i].name);
    }
    
    // 创建下拉选择框
    lv_obj_t *dropdown = lv_dropdown_create(dialog);
    lv_dropdown_set_options(dropdown, game_list);
    lv_obj_set_size(dropdown, 200, 50);
    lv_obj_align(dropdown, LV_ALIGN_CENTER, 0, 0);
    
    // 设置下拉选择框主样式
    lv_obj_set_style_bg_color(dropdown, lv_color_hex(0x333333), 0);
    lv_obj_set_style_text_color(dropdown, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(dropdown, get_font(), 0);
    
    // 设置下拉菜单样式
    lv_obj_t *list = lv_dropdown_get_list(dropdown);
    if (list) {
        lv_obj_set_style_bg_color(list, lv_color_hex(0x333333), 0);
        lv_obj_set_style_text_color(list, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(list, get_font(), 0);
        lv_obj_set_style_border_width(list, 1, 0);
        lv_obj_set_style_border_color(list, lv_color_hex(0x555555), 0);
    }
    
    // 创建确认按钮
    lv_obj_t *btn = lv_btn_create(dialog);
    lv_obj_set_size(btn, 100, 40);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -20);
    
    lv_obj_t *btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "开始游戏");
    lv_obj_center(btn_label);
    lv_obj_add_style(btn_label, get_font_style(), 0);
    
    // 添加事件
    lv_obj_add_event_cb(btn, game_select_cb, LV_EVENT_CLICKED, dropdown);
    
    // 创建输入组并添加可交互对象
    lv_group_t *group = lv_group_create();
    lv_group_add_obj(group, dropdown);
    lv_group_add_obj(group, btn);
    lv_group_add_obj(group, exit_btn);
    
    // 将输入组关联到活动输入设备
    lv_indev_t *indev = lv_indev_get_act();
    if (indev) {
        lv_indev_set_group(indev, group);
    }
}

// 启动娱乐项目
void entertainment_launch(const char *name) {
    printf("\n========================================\n");
    printf("[DEBUG] entertainment_launch 被调用\n");
    printf("[DEBUG] 要启动的游戏名称: '%s'\n", name);
    printf("[DEBUG] 当前游戏总数: %d\n", g_item_count);
    printf("========================================\n");
    
    for (int i = 0; i < g_item_count; i++) {
        printf("[DEBUG] 游戏 %d: '%s'\n", i, g_entertainment_items[i].name);
        
        if (strcmp(g_entertainment_items[i].name, name) == 0) {
            printf("[DEBUG] ✓ 找到匹配的游戏: %s\n", name);
            
            if (g_entertainment_items[i].launch_func) {
                printf("[DEBUG] ✓ 启动函数存在，正在调用...\n");
                g_entertainment_items[i].launch_func();
                printf("[SUCCESS] 游戏启动成功: %s\n", name);
            } else {
                printf("[ERROR] ✗ 启动函数不存在: %s\n", name);
            }
            printf("========================================\n\n");
            return;
        }
    }
    
    printf("[ERROR] ✗ 未找到游戏: '%s'\n", name);
    printf("========================================\n\n");
}

// 获取娱乐项目列表
int entertainment_get_item_list(entertainment_item_t **items, int *count) {
    *items = g_entertainment_items;
    *count = g_item_count;
    return 0;
}

// 添加自定义娱乐项目
int entertainment_add_item(entertainment_item_t *item) {
    if (g_item_count >= 10) {
        return -1;
    }
    
    g_entertainment_items[g_item_count++] = *item;
    return 0;
}

// 移除娱乐项目
int entertainment_remove_item(const char *name) {
    for (int i = 0; i < g_item_count; i++) {
        if (strcmp(g_entertainment_items[i].name, name) == 0) {
            // 移动后续项目
            for (int j = i; j < g_item_count - 1; j++) {
                g_entertainment_items[j] = g_entertainment_items[j + 1];
            }
            g_item_count--;
            return 0;
        }
    }
    return -1;
}