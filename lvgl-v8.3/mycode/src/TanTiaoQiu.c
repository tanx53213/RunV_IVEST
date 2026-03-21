#include "lvgl/lvgl.h"
#include "font_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ui/ui.h"  // ★ 添加这个头文件（已包含 ui_font_Font2Simple 的声明）
#include "ui/ui_helpers.h"  // 用于 _ui_screen_change
// 游戏配置
#define GAME_WIDTH 300
#define GAME_HEIGHT 400
#define BALL_SIZE 20
#define PADDLE_WIDTH 80
#define PADDLE_HEIGHT 10
#define PADDLE_SPEED 10
#define BALL_SPEED 5

// 游戏状态
static int ball_x = GAME_WIDTH / 2;
static int ball_y = GAME_HEIGHT / 2;
static int ball_dx = BALL_SPEED;
static int ball_dy = BALL_SPEED;
static int paddle_x = (GAME_WIDTH - PADDLE_WIDTH) / 2;
static int score = 0;
static int lives = 3;
static int game_over = 0;
static int paused = 0;
static int game_running = 0;  // 游戏运行标志

// LVGL 对象
static lv_obj_t *game_screen;
static lv_obj_t *game_area;
static lv_obj_t *ball;
static lv_obj_t *paddle;
static lv_obj_t *score_label;
static lv_obj_t *lives_label;
static lv_obj_t *status_label;
static lv_timer_t *game_timer;


// ★★★ 函数声明（在文件开头添加）★★★
static void init_game(void);
static void update_game_labels(void);
static void update_game(void);
static void draw_game(void);
static void handle_collision(void);
static void game_timer_cb(lv_timer_t *timer);
static void create_game_ui(void);
static void move_paddle(int direction);
static void ball_back_to_menu(lv_event_t *e);
// 在游戏区内触摸/拖动移动挡板（替代底部滑块）
static void game_area_paddle_drag_cb(lv_event_t *e);
static void ball_btn_pause_cb(lv_event_t *e);
static void ball_btn_restart_cb(lv_event_t *e);

// 外部函数声明
void tantiaoqiu_start(void);
void tantiaoqiu_stop(void);
void game3_launch(void);

// 延迟清理游戏资源的定时器回调
static void delayed_cleanup_cb(lv_timer_t *timer) {
    printf("[TanTiaoQiu] 延迟清理游戏资源\n");
    tantiaoqiu_stop();
    lv_timer_del(timer);
}

// ★ 添加返回菜单函数
static void ball_back_to_menu(lv_event_t *e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
        return;
    }
    
    printf("[TanTiaoQiu] 返回主屏幕\n");
    
    // 先停止定时器，防止游戏继续运行
    if (game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }
    game_running = 0;
    
    // 先切换屏幕（重要：在删除游戏屏幕之前）
    _ui_screen_change(&ui_mainScreen, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_mainScreen_screen_init);
    
    // 延迟删除游戏屏幕，避免在屏幕切换过程中删除导致段错误
    lv_timer_create(delayed_cleanup_cb, 600, NULL);
}

// 初始化游戏
static void init_game() {
    // 重置游戏状态
    ball_x = GAME_WIDTH / 2;
    ball_y = GAME_HEIGHT / 2;
    
    // 随机方向
    srand(time(NULL));
    ball_dx = (rand() % 2 == 0) ? BALL_SPEED : -BALL_SPEED;
    ball_dy = BALL_SPEED;
    
    paddle_x = (GAME_WIDTH - PADDLE_WIDTH) / 2;
    score = 0;
    lives = 3;
    game_over = 0;
    paused = 0;
}

// 更新游戏标签（在UI创建后调用）
static void update_game_labels() {
    if (score_label) {
        char buf[32];
        sprintf(buf, "分数" LVGL_CN_COLON " %d", score);
        lv_label_set_text(score_label, buf);
    }
    if (lives_label) {
        char buf[32];
        sprintf(buf, "生命" LVGL_CN_COLON " %d", lives);
        lv_label_set_text(lives_label, buf);
    }
    if (status_label) {
        lv_label_set_text(status_label, "游戏进行中");
    }
}

// 更新游戏状态
static void update_game() {
    if (game_over || paused) return;
    
    // 更新球的位置
    ball_x += ball_dx;
    ball_y += ball_dy;
    
    // 检测碰撞
    handle_collision();
    
    // 绘制游戏
    draw_game();
}

// 处理碰撞
static void handle_collision() {
    // 左右边界碰撞
    if (ball_x <= 0 || ball_x >= GAME_WIDTH - BALL_SIZE) {
        ball_dx = -ball_dx;
        // 调整位置以避免卡住
        if (ball_x <= 0) ball_x = 0;
        if (ball_x >= GAME_WIDTH - BALL_SIZE) ball_x = GAME_WIDTH - BALL_SIZE;
    }
    
    // 上边界碰撞
    if (ball_y <= 0) {
        ball_dy = -ball_dy;
        ball_y = 0;
    }
    
    // 下边界碰撞（失去生命）
    if (ball_y >= GAME_HEIGHT - BALL_SIZE) {
        lives--;
        if (lives <= 0) {
            game_over = 1;
            lv_label_set_text(status_label, "游戏结束！");
            return;
        }
        
        // 重置球的位置
        ball_x = GAME_WIDTH / 2;
        ball_y = GAME_HEIGHT / 2;
        ball_dx = (rand() % 2 == 0) ? BALL_SPEED : -BALL_SPEED;
        ball_dy = BALL_SPEED;
        
        // 更新生命标签
        char buf[32];
        sprintf(buf, "生命" LVGL_CN_COLON " %d", lives);
        lv_label_set_text(lives_label, buf);
    }
    
    //  paddle碰撞
    if (ball_y >= GAME_HEIGHT - BALL_SIZE - PADDLE_HEIGHT &&
        ball_x >= paddle_x &&
        ball_x <= paddle_x + PADDLE_WIDTH - BALL_SIZE) {
        ball_dy = -ball_dy;
        ball_y = GAME_HEIGHT - BALL_SIZE - PADDLE_HEIGHT;
        score++;
        
        // 更新分数标签
        char buf[32];
        sprintf(buf, "分数" LVGL_CN_COLON " %d", score);
        lv_label_set_text(score_label, buf);
    }
}

// 绘制游戏
static void draw_game() {
    if (!game_area) return;
    
    // 更新球的位置
    if (ball) {
        lv_obj_set_pos(ball, ball_x, ball_y);
    }
    
    // 更新 paddle的位置
    if (paddle) {
        lv_obj_set_pos(paddle, paddle_x, GAME_HEIGHT - PADDLE_HEIGHT);
    }
}

// 移动 paddle
static void move_paddle(int direction) {
    if (game_over || paused) return;
    
    paddle_x += direction * PADDLE_SPEED;
    
    // 边界检查
    if (paddle_x < 0) {
        paddle_x = 0;
    }
    if (paddle_x > GAME_WIDTH - PADDLE_WIDTH) {
        paddle_x = GAME_WIDTH - PADDLE_WIDTH;
    }
    
    draw_game();
}

// 游戏定时器回调
static void game_timer_cb(lv_timer_t *timer) {
    update_game();
}

static void game_area_paddle_drag_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code != LV_EVENT_PRESSED && code != LV_EVENT_PRESSING) {
        return;
    }
    if (game_over || paused) {
        return;
    }

    lv_indev_t *indev = lv_indev_get_act();
    if (!indev) {
        return;
    }

    lv_point_t p;
    lv_indev_get_point(indev, &p);

    lv_area_t a;
    lv_obj_get_coords(game_area, &a);

    lv_coord_t rel_x = p.x - a.x1;
    rel_x -= PADDLE_WIDTH / 2;
    if (rel_x < 0) {
        rel_x = 0;
    }
    if (rel_x > GAME_WIDTH - PADDLE_WIDTH) {
        rel_x = GAME_WIDTH - PADDLE_WIDTH;
    }
    paddle_x = rel_x;
    draw_game();
}

static void ball_btn_pause_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!game_over) {
            paused = !paused;
            if (status_label) {
                lv_label_set_text(status_label, paused ? "游戏暂停" : "游戏进行中");
            }
        }
    }
}

static void ball_btn_restart_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        init_game();
        update_game_labels();
        draw_game();
    }
}

// 创建游戏界面
static void create_game_ui() {
    // 确保字体已初始化
    extern void set_font(void);
    set_font();
    
    // 获取中文字体
    lv_font_t *font = get_font();
    
    // ★ 修改：创建顶级屏幕
    game_screen = lv_obj_create(NULL);  // ← 改这里
    lv_obj_set_size(game_screen, LV_HOR_RES, LV_VER_RES);
    lv_obj_set_style_bg_color(game_screen, lv_color_hex(0x111111), 0);
    lv_obj_clear_flag(game_screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(game_screen, 0, 0);

    // 创建标题
    lv_obj_t *title = lv_label_create(game_screen);
    lv_label_set_text(title, "弹跳球游戏");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(title, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建游戏区域
    game_area = lv_obj_create(game_screen);
    lv_obj_set_size(game_area, GAME_WIDTH, GAME_HEIGHT);
    lv_obj_align(game_area, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(game_area, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(game_area, 2, 0);
    lv_obj_set_style_border_color(game_area, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_pad_all(game_area, 0, 0);
    lv_obj_clear_flag(game_area, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(game_area, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(game_area, game_area_paddle_drag_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(game_area, game_area_paddle_drag_cb, LV_EVENT_PRESSING, NULL);

    // 创建球
    ball = lv_obj_create(game_area);
    lv_obj_set_size(ball, BALL_SIZE, BALL_SIZE);
    lv_obj_set_style_bg_color(ball, lv_color_hex(0x00FF00), 0);
    lv_obj_set_style_border_width(ball, 0, 0);
    lv_obj_set_style_radius(ball, BALL_SIZE / 2, 0);
    lv_obj_clear_flag(ball, LV_OBJ_FLAG_CLICKABLE); /* 触摸穿透到 game_area，统一用场内坐标移挡板 */

    // 创建 paddle
    paddle = lv_obj_create(game_area);
    lv_obj_set_size(paddle, PADDLE_WIDTH, PADDLE_HEIGHT);
    lv_obj_set_style_bg_color(paddle, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_border_width(paddle, 0, 0);
    lv_obj_clear_flag(paddle, LV_OBJ_FLAG_CLICKABLE);
    
    // 创建分数标签
    score_label = lv_label_create(game_screen);
    lv_label_set_text(score_label, "分数" LVGL_CN_COLON " 0");
    lv_obj_align(score_label, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_obj_set_style_text_color(score_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(score_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建生命标签
    lives_label = lv_label_create(game_screen);
    lv_label_set_text(lives_label, "生命" LVGL_CN_COLON " 3");
    lv_obj_align(lives_label, LV_ALIGN_TOP_RIGHT, -20, 20);
    lv_obj_set_style_text_color(lives_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(lives_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建状态标签
    status_label = lv_label_create(game_screen);
    lv_label_set_text(status_label, "游戏进行中");
    lv_obj_align(status_label, LV_ALIGN_BOTTOM_MID, 0, -55);
    lv_obj_set_style_text_color(status_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(status_label, font ? font : &ui_font_Font2Simple, 0);

    // 暂停/继续按钮
    lv_obj_t *btn_pause = lv_btn_create(game_screen);
    lv_obj_set_size(btn_pause, 80, 40);
    lv_obj_align(btn_pause, LV_ALIGN_BOTTOM_LEFT, 20, -10);
    lv_obj_set_style_bg_color(btn_pause, lv_color_hex(0x00CC66), 0);
    lv_obj_t *label_pause = lv_label_create(btn_pause);
    lv_label_set_text(label_pause, "暂停");
    lv_obj_center(label_pause);
    lv_obj_set_style_text_font(label_pause, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_pause, ball_btn_pause_cb, LV_EVENT_CLICKED, NULL);
    
    // 重新开始按钮
    lv_obj_t *btn_restart = lv_btn_create(game_screen);
    lv_obj_set_size(btn_restart, 80, 40);
    lv_obj_align(btn_restart, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_set_style_bg_color(btn_restart, lv_color_hex(0x00CC66), 0);
    lv_obj_t *label_restart = lv_label_create(btn_restart);
    lv_label_set_text(label_restart, "重新开始");
    lv_obj_center(label_restart);
    lv_obj_set_style_text_font(label_restart, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_restart, ball_btn_restart_cb, LV_EVENT_CLICKED, NULL);
    
    // 返回按钮
    lv_obj_t *back_btn = lv_btn_create(game_screen);
    lv_obj_set_size(back_btn, 80, 40);
    lv_obj_align(back_btn, LV_ALIGN_BOTTOM_RIGHT, -20, -10);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(0xCC0000), 0);
    lv_obj_t *back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, "返回");
    lv_obj_center(back_label);
    lv_obj_set_style_text_font(back_label, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(back_btn, ball_back_to_menu, LV_EVENT_CLICKED, NULL);
}



// 开始游戏
void tantiaoqiu_start() {
    // 先创建游戏界面（标签需要先创建）
    create_game_ui();
    
    // 然后初始化游戏状态
    init_game();
    
    // 更新标签显示
    update_game_labels();
    
    // 启动游戏定时器
    game_timer = lv_timer_create(game_timer_cb, 30, NULL);
    game_running = 1;  // 设置游戏运行标志
    
    // 绘制初始游戏状态
    draw_game();
    
    // 显示游戏屏幕
    lv_scr_load(game_screen);
}

// 停止游戏
void tantiaoqiu_stop() {
    printf("[TanTiaoQiu] 停止游戏，清理资源...\n");
    
    // 停止定时器
    if (game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }
    
    // 清理游戏屏幕和所有子对象
    if (game_screen) {
        lv_obj_del(game_screen);
        game_screen = NULL;
        game_area = NULL;
        ball = NULL;
        paddle = NULL;
        score_label = NULL;
        lives_label = NULL;
        status_label = NULL;
    }
    
    printf("[TanTiaoQiu] 游戏资源清理完成\n");
}

// 游戏启动函数（供娱乐模块调用）
void game3_launch() {
    tantiaoqiu_start();
}
