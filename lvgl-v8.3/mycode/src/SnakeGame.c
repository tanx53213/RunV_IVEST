#include "lvgl/lvgl.h"
#include "font_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ui/ui.h"  // ★ 添加这个头文件（已包含 ui_font_Font2Simple 的声明）
#include "ui/ui_helpers.h"  // 用于 _ui_screen_change

// 贪吃蛇游戏相关定义
#define SNAKE_MAX_LENGTH 100
#define GAME_WIDTH 20
#define GAME_HEIGHT 15
/* 略小于 20，使 800x480 下一屏内完整显示且不易触发父对象滚动 */
#define CELL_SIZE 18

// 方向枚举
typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} snake_direction_t;

// 坐标结构体
typedef struct {
    int x;
    int y;
} position_t;

// 游戏状态结构体
typedef struct {
    position_t snake[SNAKE_MAX_LENGTH];
    int snake_length;
    snake_direction_t direction;
    snake_direction_t next_direction;
    position_t food;
    int score;
    int game_over;
    int running;
    lv_obj_t *game_screen;
    lv_obj_t *game_area;
    lv_obj_t *score_label;
    lv_obj_t *status_label;
    lv_timer_t *game_timer;
    // 触摸控制按钮
    lv_obj_t *btn_up;
    lv_obj_t *btn_down;
    lv_obj_t *btn_left;
    lv_obj_t *btn_right;
} snake_game_t;

// 全局游戏实例
static snake_game_t g_snake_game;


// ★★★ 函数声明（在文件开头添加）★★★
static void snake_generate_food(void);
static int snake_check_collision(position_t pos);
static void snake_update_game(void);
static void snake_render_game(void);
static void snake_game_timer_cb(lv_timer_t *timer);
static void snake_game_start(void);
static void snake_game_stop(void);
static void snake_game_init(void);
static void snake_back_to_menu(lv_event_t *e);
// 触摸按钮事件处理
static void snake_btn_up_cb(lv_event_t *e);
static void snake_btn_down_cb(lv_event_t *e);
static void snake_btn_left_cb(lv_event_t *e);
static void snake_btn_right_cb(lv_event_t *e);
static void snake_btn_restart_cb(lv_event_t *e);


// 延迟清理游戏资源的定时器回调
static void delayed_cleanup_cb(lv_timer_t *timer) {
    printf("[SnakeGame] 延迟清理游戏资源\n");
    snake_game_stop();
    lv_timer_del(timer);
}

// ★ 添加返回菜单函数（放在其他函数之前）
static void snake_back_to_menu(lv_event_t *e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
        return;
    }
    
    printf("[SnakeGame] 返回主屏幕\n");
    
    // 先停止定时器，防止游戏继续运行
    if (g_snake_game.game_timer) {
        lv_timer_del(g_snake_game.game_timer);
        g_snake_game.game_timer = NULL;
    }
    g_snake_game.running = 0;
    
    // 先切换屏幕（重要：在删除游戏屏幕之前）
    _ui_screen_change(&ui_mainScreen, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_mainScreen_screen_init);
    
    // 延迟删除游戏屏幕，避免在屏幕切换过程中删除导致段错误
    lv_timer_create(delayed_cleanup_cb, 600, NULL);
}
// 初始化游戏
static void snake_game_init(void) {
    // 初始化蛇
    g_snake_game.snake_length = 3;
    g_snake_game.snake[0] = (position_t){GAME_WIDTH / 2, GAME_HEIGHT / 2};
    g_snake_game.snake[1] = (position_t){GAME_WIDTH / 2 - 1, GAME_HEIGHT / 2};
    g_snake_game.snake[2] = (position_t){GAME_WIDTH / 2 - 2, GAME_HEIGHT / 2};
    g_snake_game.direction = DIR_RIGHT;
    g_snake_game.next_direction = DIR_RIGHT;
    g_snake_game.score = 0;
    g_snake_game.game_over = 0;
    g_snake_game.running = 1;
    
    // 生成初始食物
    srand(time(NULL));
    snake_generate_food();
}

// 生成食物
static void snake_generate_food(void) {
    int valid = 0;
    while (!valid) {
        g_snake_game.food.x = rand() % GAME_WIDTH;
        g_snake_game.food.y = rand() % GAME_HEIGHT;
        
        // 检查是否与蛇身重叠
        valid = 1;
        for (int i = 0; i < g_snake_game.snake_length; i++) {
            if (g_snake_game.snake[i].x == g_snake_game.food.x && 
                g_snake_game.snake[i].y == g_snake_game.food.y) {
                valid = 0;
                break;
            }
        }
    }
}

// 检查碰撞
static int snake_check_collision(position_t pos) {
    // 检查边界碰撞
    if (pos.x < 0 || pos.x >= GAME_WIDTH || pos.y < 0 || pos.y >= GAME_HEIGHT) {
        return 1;
    }
    
    // 检查自身碰撞
    for (int i = 1; i < g_snake_game.snake_length; i++) {
        if (pos.x == g_snake_game.snake[i].x && pos.y == g_snake_game.snake[i].y) {
            return 1;
        }
    }
    
    return 0;
}

// 更新游戏状态
static void snake_update_game(void) {
    if (g_snake_game.game_over || !g_snake_game.running) {
        return;
    }
    
    // 更新方向
    g_snake_game.direction = g_snake_game.next_direction;
    
    // 计算新头部位置
    position_t new_head = g_snake_game.snake[0];
    switch (g_snake_game.direction) {
        case DIR_UP:
            new_head.y--;
            break;
        case DIR_DOWN:
            new_head.y++;
            break;
        case DIR_LEFT:
            new_head.x--;
            break;
        case DIR_RIGHT:
            new_head.x++;
            break;
    }
    
    // 检查碰撞
    if (snake_check_collision(new_head)) {
        g_snake_game.game_over = 1;
        if (g_snake_game.status_label) {
            lv_label_set_text(g_snake_game.status_label, "游戏结束！点击重新开始");
        }
        return;
    }
    
    // 检查是否吃到食物
    if (new_head.x == g_snake_game.food.x && new_head.y == g_snake_game.food.y) {
        // 增加分数
        g_snake_game.score += 10;
        if (g_snake_game.score_label) {
            char score_str[32];
            sprintf(score_str, "分数" LVGL_CN_COLON " %d", g_snake_game.score);
            lv_label_set_text(g_snake_game.score_label, score_str);
        }
        
        // 蛇长度增加
        if (g_snake_game.snake_length < SNAKE_MAX_LENGTH) {
            g_snake_game.snake_length++;
        }
        
        // 生成新食物
        snake_generate_food();
    } else {
        // 移动蛇身
        for (int i = g_snake_game.snake_length - 1; i > 0; i--) {
            g_snake_game.snake[i] = g_snake_game.snake[i - 1];
        }
    }
    
    // 更新头部位置
    g_snake_game.snake[0] = new_head;
    
    // 重绘游戏
    snake_render_game();
}

// 渲染游戏
static void snake_render_game(void) {
    if (!g_snake_game.game_area) {
        return;
    }
    
    // 清除游戏区域
    lv_obj_clean(g_snake_game.game_area);
    
    // 绘制游戏边界
    lv_obj_t *border = lv_obj_create(g_snake_game.game_area);
    lv_obj_set_size(border, GAME_WIDTH * CELL_SIZE + 2, GAME_HEIGHT * CELL_SIZE + 2);
    lv_obj_set_style_border_width(border, 2, 0);
    lv_obj_set_style_border_color(border, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(border, 0, 0);
    
    // 绘制蛇身
    for (int i = 0; i < g_snake_game.snake_length; i++) {
        lv_obj_t *cell = lv_obj_create(g_snake_game.game_area);
        lv_obj_set_size(cell, CELL_SIZE - 2, CELL_SIZE - 2);
        lv_obj_set_pos(cell, g_snake_game.snake[i].x * CELL_SIZE + 1,
                      g_snake_game.snake[i].y * CELL_SIZE + 1);
        if (i == 0) {
            // 蛇头
            lv_obj_set_style_bg_color(cell, lv_color_hex(0x00FF00), 0);
        } else {
            // 蛇身
            lv_obj_set_style_bg_color(cell, lv_color_hex(0x00CC00), 0);
        }
        lv_obj_set_style_border_width(cell, 0, 0);
    }
    
    // 绘制食物
    lv_obj_t *food = lv_obj_create(g_snake_game.game_area);
    lv_obj_set_size(food, CELL_SIZE - 2, CELL_SIZE - 2);
    lv_obj_set_pos(food, g_snake_game.food.x * CELL_SIZE + 1,
                  g_snake_game.food.y * CELL_SIZE + 1);
    lv_obj_set_style_bg_color(food, lv_color_hex(0xFF0000), 0);
    lv_obj_set_style_border_width(food, 0, 0);
}

// 游戏定时器回调
static void snake_game_timer_cb(lv_timer_t *timer) {
    snake_update_game();
}

// 触摸按钮事件处理
static void snake_btn_up_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!g_snake_game.game_over && g_snake_game.direction != DIR_DOWN) {
            g_snake_game.next_direction = DIR_UP;
        }
    }
}

static void snake_btn_down_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!g_snake_game.game_over && g_snake_game.direction != DIR_UP) {
            g_snake_game.next_direction = DIR_DOWN;
        }
    }
}

static void snake_btn_left_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!g_snake_game.game_over && g_snake_game.direction != DIR_RIGHT) {
            g_snake_game.next_direction = DIR_LEFT;
        }
    }
}

static void snake_btn_right_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!g_snake_game.game_over && g_snake_game.direction != DIR_LEFT) {
            g_snake_game.next_direction = DIR_RIGHT;
        }
    }
}

static void snake_btn_restart_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        snake_game_init();
        if (g_snake_game.status_label) {
            lv_label_set_text(g_snake_game.status_label, "游戏进行中...");
        }
        snake_render_game();
    }
}

// 启动贪吃蛇游戏
static void snake_game_start(void) {
    printf("[SnakeGame] 开始启动游戏...\n");
    
    // 确保字体已初始化
    extern void set_font(void);
    set_font();
    
    // 获取中文字体
    lv_font_t *font = get_font();
    
    // 创建游戏屏幕
    g_snake_game.game_screen = lv_obj_create(NULL);
    if (!g_snake_game.game_screen) {
        printf("[SnakeGame] 错误: 无法创建游戏屏幕\n");
        return;
    }
    printf("[SnakeGame] 游戏屏幕创建成功\n");
    
    lv_obj_set_size(g_snake_game.game_screen, LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_bg_color(g_snake_game.game_screen, lv_color_hex(0x111111), 0);
    /* 防止整屏像「可滑动文本区」一样上下拖动 */
    lv_obj_clear_flag(g_snake_game.game_screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(g_snake_game.game_screen, 0, 0);

    // 创建标题
    lv_obj_t *title = lv_label_create(g_snake_game.game_screen);
    lv_label_set_text(title, "贪吃蛇");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(title, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建分数标签
    g_snake_game.score_label = lv_label_create(g_snake_game.game_screen);
    lv_label_set_text(g_snake_game.score_label, "分数" LVGL_CN_COLON " 0");
    lv_obj_align(g_snake_game.score_label, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_obj_set_style_text_color(g_snake_game.score_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(g_snake_game.score_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建状态标签
    g_snake_game.status_label = lv_label_create(g_snake_game.game_screen);
    lv_label_set_text(g_snake_game.status_label, "游戏进行中...");
    lv_obj_align(g_snake_game.status_label, LV_ALIGN_TOP_RIGHT, -20, 60);  // 调整位置避免与返回按钮重叠
    lv_obj_set_style_text_color(g_snake_game.status_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(g_snake_game.status_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建游戏区域（左侧）
    g_snake_game.game_area = lv_obj_create(g_snake_game.game_screen);
    lv_obj_set_size(g_snake_game.game_area, GAME_WIDTH * CELL_SIZE + 4, GAME_HEIGHT * CELL_SIZE + 4);
    lv_obj_align(g_snake_game.game_area, LV_ALIGN_LEFT_MID, 16, 0);
    lv_obj_set_style_bg_color(g_snake_game.game_area, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(g_snake_game.game_area, 0, 0);
    lv_obj_set_style_pad_all(g_snake_game.game_area, 0, 0);
    lv_obj_clear_flag(g_snake_game.game_area, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_update_layout(g_snake_game.game_screen); /* 确保 get_y/get_height 已生效 */

    // ★★★ 触摸方向键：放在游戏区右侧留白之后，与游戏区垂直居中对齐 ★★★
    const int btn_size = 64;
    const int btn_spacing = 10;
    const int pad_left = 16;
    const int gap_after_game = 48; /* 游戏区右缘到方向键左缘的间隙 */
    /* 整体再右移约 3cm，减少挡游戏区：px ≈ cm * LV_DPI_DEF / 2.54，用整数 (cm*DPI*100)/254 */
    const lv_coord_t dpad_shift_right = (lv_coord_t)((3 * LV_DPI_DEF * 100) / 254);
    lv_coord_t ga_w = lv_obj_get_width(g_snake_game.game_area);
    lv_coord_t ga_y = lv_obj_get_y(g_snake_game.game_area);
    lv_coord_t ga_h = lv_obj_get_height(g_snake_game.game_area);
    int up_btn_left = pad_left + (int)ga_w + gap_after_game + (int)dpad_shift_right;
    int mid_y = (int)(ga_y + ga_h / 2 - btn_size / 2);
    int up_y = mid_y - btn_size - btn_spacing;
    int down_y = mid_y + btn_size + btn_spacing;

    // 上方向按钮
    g_snake_game.btn_up = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(g_snake_game.btn_up, btn_size, btn_size);
    lv_obj_set_pos(g_snake_game.btn_up, up_btn_left, up_y);
    lv_obj_set_style_bg_color(g_snake_game.btn_up, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_up = lv_label_create(g_snake_game.btn_up);
    lv_label_set_text(label_up, "上");
    lv_obj_center(label_up);
    lv_obj_set_style_text_color(label_up, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_up, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(g_snake_game.btn_up, snake_btn_up_cb, LV_EVENT_CLICKED, NULL);
    
    // 左方向按钮
    g_snake_game.btn_left = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(g_snake_game.btn_left, btn_size, btn_size);
    lv_obj_set_pos(g_snake_game.btn_left, up_btn_left - (btn_size + btn_spacing), mid_y);
    lv_obj_set_style_bg_color(g_snake_game.btn_left, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_left = lv_label_create(g_snake_game.btn_left);
    lv_label_set_text(label_left, "左");
    lv_obj_center(label_left);
    lv_obj_set_style_text_color(label_left, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_left, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(g_snake_game.btn_left, snake_btn_left_cb, LV_EVENT_CLICKED, NULL);
    
    // 右方向按钮
    g_snake_game.btn_right = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(g_snake_game.btn_right, btn_size, btn_size);
    lv_obj_set_pos(g_snake_game.btn_right, up_btn_left + (btn_size + btn_spacing), mid_y);
    lv_obj_set_style_bg_color(g_snake_game.btn_right, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_right = lv_label_create(g_snake_game.btn_right);
    lv_label_set_text(label_right, "右");
    lv_obj_center(label_right);
    lv_obj_set_style_text_color(label_right, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_right, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(g_snake_game.btn_right, snake_btn_right_cb, LV_EVENT_CLICKED, NULL);
    
    // 下方向按钮
    g_snake_game.btn_down = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(g_snake_game.btn_down, btn_size, btn_size);
    lv_obj_set_pos(g_snake_game.btn_down, up_btn_left, down_y);
    lv_obj_set_style_bg_color(g_snake_game.btn_down, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_down = lv_label_create(g_snake_game.btn_down);
    lv_label_set_text(label_down, "下");
    lv_obj_center(label_down);
    lv_obj_set_style_text_color(label_down, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_down, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(g_snake_game.btn_down, snake_btn_down_cb, LV_EVENT_CLICKED, NULL);
    
    // 重新开始按钮
    lv_obj_t *btn_restart = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(btn_restart, 100, 40);
    lv_obj_align(btn_restart, LV_ALIGN_BOTTOM_RIGHT, -20, -80);
    lv_obj_set_style_bg_color(btn_restart, lv_color_hex(0x00CC66), 0);
    lv_obj_t *label_restart = lv_label_create(btn_restart);
    lv_label_set_text(label_restart, "重新开始");
    lv_obj_center(label_restart);
    lv_obj_set_style_text_font(label_restart, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_restart, snake_btn_restart_cb, LV_EVENT_CLICKED, NULL);
    
    // 返回按钮
    lv_obj_t *back_btn = lv_btn_create(g_snake_game.game_screen);
    lv_obj_set_size(back_btn, 100, 40);
    lv_obj_align(back_btn, LV_ALIGN_BOTTOM_RIGHT, -20, -20);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(0xCC0000), 0);
    lv_obj_t *back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, "返回");
    lv_obj_center(back_label);
    lv_obj_set_style_text_font(back_label, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(back_btn, snake_back_to_menu, LV_EVENT_CLICKED, NULL);
     
    
    printf("[SnakeGame] UI创建完成，开始初始化游戏...\n");
    
    // 初始化游戏
    snake_game_init();
    printf("[SnakeGame] 游戏初始化完成\n");
    
    // 渲染初始游戏状态
    printf("[SnakeGame] 开始渲染游戏...\n");
    snake_render_game();
    printf("[SnakeGame] 游戏渲染完成\n");
    
    // 创建游戏定时器 (150ms per frame)
    g_snake_game.game_timer = lv_timer_create(snake_game_timer_cb, 150, NULL);
    if (!g_snake_game.game_timer) {
        printf("[SnakeGame] 错误: 无法创建游戏定时器\n");
        return;
    }
    printf("[SnakeGame] 游戏定时器创建成功\n");
    
    // ★ 加载游戏屏幕
    printf("[SnakeGame] 准备加载游戏屏幕...\n");
    lv_scr_load(g_snake_game.game_screen);
    printf("[SnakeGame] 游戏屏幕加载完成\n");
}


// 停止贪吃蛇游戏
static void snake_game_stop(void) {
    printf("[SnakeGame] 停止游戏，清理资源...\n");
    
    // 停止定时器
    if (g_snake_game.game_timer) {
        lv_timer_del(g_snake_game.game_timer);
        g_snake_game.game_timer = NULL;
    }
    
    // 清理游戏屏幕和所有子对象
    if (g_snake_game.game_screen) {
        lv_obj_del(g_snake_game.game_screen);
        g_snake_game.game_screen = NULL;
        g_snake_game.game_area = NULL;
        g_snake_game.score_label = NULL;
        g_snake_game.status_label = NULL;
        // 清理按钮指针
        g_snake_game.btn_up = NULL;
        g_snake_game.btn_down = NULL;
        g_snake_game.btn_left = NULL;
        g_snake_game.btn_right = NULL;
    }
    
    g_snake_game.running = 0;
    printf("[SnakeGame] 游戏资源清理完成\n");
}

// 启动游戏1（贪吃蛇）
void game1_launch(void) {
    snake_game_start();
}
