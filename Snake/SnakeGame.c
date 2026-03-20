/*
 * 贪吃蛇游戏 - 6818开发板版本
 * 功能：LVGL V8.3图形界面、游戏状态机、分数系统、保存/加载游戏
 * 支持触控输入和键盘输入
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"

// 游戏配置
#define GAME_WIDTH 30
#define GAME_HEIGHT 20
#define MAX_SNAKE_LENGTH 100
#define SAVE_FILE "/tmp/snake_save.dat"
#define INITIAL_SPEED 150000  // 微秒
#define SPEED_INCREMENT 5000   // 每次加速减少的微秒数

// LVGL配置
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 480
#define CELL_SIZE 20

// 触控配置
#define TOUCH_DEVICE "/dev/input/event2"  // 触控设备路径

// 方向定义
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// 游戏状态
typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_GAME_OVER,
    STATE_EXIT
} GameState;

// 坐标点结构
typedef struct {
    int x;
    int y;
} Point;

// 蛇结构
typedef struct {
    Point body[MAX_SNAKE_LENGTH];
    int length;
    int direction;
} Snake;

// 游戏数据结构
typedef struct {
    Snake snake;
    Point food;
    int score;
    int high_score;
    GameState state;
    int speed;
    int game_over_reason; // 0:正常, 1:撞墙, 2:撞自己
} GameData;

// 全局变量
GameData game;

// LVGL相关变量
lv_obj_t *screen_main;
lv_obj_t *game_container;
lv_obj_t *info_container;
lv_obj_t *snake_body[MAX_SNAKE_LENGTH];
lv_obj_t *food_obj;
lv_obj_t *score_label;
lv_obj_t *high_score_label;
lv_obj_t *length_label;
lv_obj_t *speed_label;
lv_obj_t *menu_screen;
lv_obj_t *game_over_screen;

// 触控相关变量
int touch_fd = -1;
int touch_pressed = 0;
int touch_start_x = 0;
int touch_start_y = 0;
int touch_end_x = 0;
int touch_end_y = 0;

// LVGL输入设备
static lv_indev_t *indev_touch;
static lv_indev_t *indev_keyboard;

// 函数声明
void init_game(void);
void init_lvgl(void);
void cleanup_lvgl(void);
void init_snake(void);
void generate_food(void);
void create_game_ui(void);
void update_game_ui(void);
void create_menu_ui(void);
void create_game_over_ui(void);
void update_snake(void);
int check_collision(void);
void handle_keyboard_input(lv_indev_drv_t *drv, lv_indev_data_t *data);
void handle_touch_input(lv_indev_data_t *data);
void save_game(void);
int load_game(void);
void load_high_score(void);
void save_high_score(void);
int get_opposite_direction(int dir);
void process_swipe(int start_x, int start_y, int end_x, int end_y);
static void btn_start_game_event_handler(lv_event_t * e);
static void btn_continue_game_event_handler(lv_event_t * e);
static void btn_help_event_handler(lv_event_t * e);
static void btn_exit_event_handler(lv_event_t * e);
static void btn_restart_event_handler(lv_event_t * e);
static void btn_back_to_menu_event_handler(lv_event_t * e);
static void btn_pause_event_handler(lv_event_t * e);
static void btn_save_event_handler(lv_event_t * e);

// 初始化LVGL
void init_lvgl(void) {
    // 初始化LVGL
    lv_init();
    
    // 初始化显示驱动
    fbdev_init();
    lv_disp_draw_buf_t draw_buf;
    static lv_color_t buf1[SCREEN_WIDTH * 100];
    static lv_color_t buf2[SCREEN_WIDTH * 100];
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, SCREEN_WIDTH * 100);
    
    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &draw_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res = SCREEN_WIDTH;
    disp_drv.ver_res = SCREEN_HEIGHT;
    lv_disp_drv_register(&disp_drv);
    
    // 初始化输入驱动
    evdev_init();
    lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = evdev_read;
    indev_touch = lv_indev_drv_register(&indev_drv);
    
    // 初始化键盘输入
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_KEYPAD;
    indev_drv.read_cb = handle_keyboard_input;
    indev_keyboard = lv_indev_drv_register(&indev_drv);
    
    printf("LVGL初始化成功!\n");
    printf("使用方法: 在屏幕上滑动手指来控制蛇的方向\n");
    printf("或使用键盘方向键控制\n");
}

// 清理LVGL
void cleanup_lvgl(void) {
    // 清理LVGL资源
    lv_deinit();
}

// 处理键盘输入
void handle_keyboard_input(lv_indev_drv_t *drv, lv_indev_data_t *data) {
    // 这里可以添加键盘输入处理逻辑
    // 暂时返回空实现
    data->key = 0;
    data->state = LV_INDEV_STATE_REL;
}

// 处理触控输入
void handle_touch_input(lv_indev_data_t *data) {
    // 触摸输入由evdev驱动处理
    // 这里可以添加额外的触摸处理逻辑
}

// 处理滑动手势
void process_swipe(int start_x, int start_y, int end_x, int end_y) {
    if (game.state != STATE_PLAYING) {
        return;
    }

    int dx = end_x - start_x;
    int dy = end_y - start_y;

    // 计算滑动距离
    int distance_x = abs(dx);
    int distance_y = abs(dy);

    // 确定滑动方向
    if (distance_x > distance_y && distance_x > 100) {
        // 水平滑动
        if (dx > 0) {
            // 向右滑动
            if (game.snake.direction != DIR_LEFT) {
                game.snake.direction = DIR_RIGHT;
            }
        } else {
            // 向左滑动
            if (game.snake.direction != DIR_RIGHT) {
                game.snake.direction = DIR_LEFT;
            }
        }
    } else if (distance_y > 100) {
        // 垂直滑动
        if (dy > 0) {
            // 向下滑动
            if (game.snake.direction != DIR_UP) {
                game.snake.direction = DIR_DOWN;
            }
        } else {
            // 向上滑动
            if (game.snake.direction != DIR_DOWN) {
                game.snake.direction = DIR_UP;
            }
        }
    }
}

// 获取相反方向
int get_opposite_direction(int dir) {
    return (dir + 2) % 4;
}

// 初始化蛇
void init_snake(void) {
    game.snake.length = 3;
    game.snake.direction = DIR_RIGHT;
    
    // 初始位置在中间偏左
    for (int i = 0; i < game.snake.length; i++) {
        game.snake.body[i].x = GAME_WIDTH / 2 - i;
        game.snake.body[i].y = GAME_HEIGHT / 2;
    }
}

// 生成食物
void generate_food(void) {
    int valid = 0;
    
    while (!valid) {
        game.food.x = rand() % GAME_WIDTH;
        game.food.y = rand() % GAME_HEIGHT;
        
        valid = 1;
        // 确保食物不在蛇身上
        for (int i = 0; i < game.snake.length; i++) {
            if (game.snake.body[i].x == game.food.x && 
                game.snake.body[i].y == game.food.y) {
                valid = 0;
                break;
            }
        }
    }
}

// 初始化游戏
void init_game(void) {
    srand(time(NULL));
    game.state = STATE_MENU;
    game.score = 0;
    game.speed = INITIAL_SPEED;
    game.game_over_reason = 0;
    
    load_high_score();
    
    init_snake();
    generate_food();
}

// 加载最高分
void load_high_score(void) {
    FILE *fp = fopen(SAVE_FILE ".high", "r");
    if (fp) {
        fscanf(fp, "%d", &game.high_score);
        fclose(fp);
    } else {
        game.high_score = 0;
    }
}

// 保存最高分
void save_high_score(void) {
    if (game.score > game.high_score) {
        game.high_score = game.score;
        FILE *fp = fopen(SAVE_FILE ".high", "w");
        if (fp) {
            fprintf(fp, "%d", game.high_score);
            fclose(fp);
        }
    }
}

// 保存游戏
void save_game(void) {
    FILE *fp = fopen(SAVE_FILE, "wb");
    if (fp) {
        fwrite(&game.snake, sizeof(Snake), 1, fp);
        fwrite(&game.food, sizeof(Point), 1, fp);
        fwrite(&game.score, sizeof(int), 1, fp);
        fwrite(&game.speed, sizeof(int), 1, fp);
        fclose(fp);
        
        // 显示保存成功提示
        static const char *btn_txts[] = {NULL};
        lv_obj_t *msgbox = lv_msgbox_create(screen_main, "保存游戏", "游戏已保存!", btn_txts, true);
        lv_obj_center(msgbox);
    }
}

// 加载游戏
int load_game(void) {
    FILE *fp = fopen(SAVE_FILE, "rb");
    if (fp) {
        fread(&game.snake, sizeof(Snake), 1, fp);
        fread(&game.food, sizeof(Point), 1, fp);
        fread(&game.score, sizeof(int), 1, fp);
        fread(&game.speed, sizeof(int), 1, fp);
        fclose(fp);
        return 1;
    }
    return 0;
}

// 创建游戏界面
void create_game_ui(void) {
    // 创建主屏幕
    screen_main = lv_obj_create(NULL);
    lv_obj_set_size(screen_main, SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_obj_set_style_bg_color(screen_main, lv_color_hex(0x1a1a1a), 0);
    
    // 创建游戏容器
    game_container = lv_obj_create(screen_main);
    lv_obj_set_size(game_container, GAME_WIDTH * CELL_SIZE, GAME_HEIGHT * CELL_SIZE);
    lv_obj_set_pos(game_container, 20, 20);
    lv_obj_set_style_bg_color(game_container, lv_color_hex(0x2d2d2d), 0);
    lv_obj_set_style_border_color(game_container, lv_color_hex(0x444444), 0);
    lv_obj_set_style_border_width(game_container, 2, 0);
    
    // 创建信息容器
    info_container = lv_obj_create(screen_main);
    lv_obj_set_size(info_container, 300, SCREEN_HEIGHT - 40);
    lv_obj_set_pos(info_container, SCREEN_WIDTH - 320, 20);
    lv_obj_set_style_bg_color(info_container, lv_color_hex(0x2d2d2d), 0);
    lv_obj_set_style_border_color(info_container, lv_color_hex(0x444444), 0);
    lv_obj_set_style_border_width(info_container, 2, 0);
    
    // 创建信息标签
    lv_obj_t *title_label = lv_label_create(info_container);
    lv_label_set_text(title_label, "游戏信息");
    lv_obj_set_pos(title_label, 20, 20);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_14, 0);
    
    score_label = lv_label_create(info_container);
    lv_obj_set_pos(score_label, 20, 60);
    lv_obj_set_style_text_color(score_label, lv_color_hex(0xffffff), 0);
    
    high_score_label = lv_label_create(info_container);
    lv_obj_set_pos(high_score_label, 20, 80);
    lv_obj_set_style_text_color(high_score_label, lv_color_hex(0xffffff), 0);
    
    length_label = lv_label_create(info_container);
    lv_obj_set_pos(length_label, 20, 100);
    lv_obj_set_style_text_color(length_label, lv_color_hex(0xffffff), 0);
    
    speed_label = lv_label_create(info_container);
    lv_obj_set_pos(speed_label, 20, 120);
    lv_obj_set_style_text_color(speed_label, lv_color_hex(0xffffff), 0);
    
    // 创建控制按钮
    lv_obj_t *pause_btn = lv_btn_create(info_container);
    lv_obj_set_size(pause_btn, 120, 40);
    lv_obj_set_pos(pause_btn, 20, 160);
    lv_obj_t *pause_btn_label = lv_label_create(pause_btn);
    lv_label_set_text(pause_btn_label, "暂停");
    lv_obj_center(pause_btn_label);
    lv_obj_add_event_cb(pause_btn, btn_pause_event_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *save_btn = lv_btn_create(info_container);
    lv_obj_set_size(save_btn, 120, 40);
    lv_obj_set_pos(save_btn, 160, 160);
    lv_obj_t *save_btn_label = lv_label_create(save_btn);
    lv_label_set_text(save_btn_label, "保存");
    lv_obj_center(save_btn_label);
    lv_obj_add_event_cb(save_btn, btn_save_event_handler, LV_EVENT_CLICKED, NULL);
    
    // 创建控制说明
    lv_obj_t *control_label = lv_label_create(info_container);
    lv_label_set_text(control_label, "控制方法:");
    lv_obj_set_pos(control_label, 20, 220);
    lv_obj_set_style_text_color(control_label, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_text_font(control_label, &lv_font_montserrat_14, 0);
    
    lv_obj_t *control_text = lv_label_create(info_container);
    lv_label_set_text(control_text, "- 滑动手指控制方向\n- 上: 向上移动\n- 下: 向下移动\n- 左: 向左移动\n- 右: 向右移动");
    lv_obj_set_pos(control_text, 20, 250);
    lv_obj_set_style_text_color(control_text, lv_color_hex(0xcccccc), 0);
}

// 创建菜单界面
void create_menu_ui(void) {
    menu_screen = lv_obj_create(NULL);
    lv_obj_set_size(menu_screen, SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_obj_set_style_bg_color(menu_screen, lv_color_hex(0x1a1a1a), 0);
    
    // 创建标题
    lv_obj_t *title_label = lv_label_create(menu_screen);
    lv_label_set_text(title_label, "贪吃蛇游戏");
    lv_obj_set_pos(title_label, SCREEN_WIDTH / 2 - 80, 80);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_14, 0);
    
    // 创建版本号
    lv_obj_t *version_label = lv_label_create(menu_screen);
    lv_label_set_text(version_label, "V1.0");
    lv_obj_set_pos(version_label, SCREEN_WIDTH / 2 - 20, 130);
    lv_obj_set_style_text_color(version_label, lv_color_hex(0xcccccc), 0);
    lv_obj_set_style_text_font(version_label, &lv_font_montserrat_14, 0);
    
    // 创建最高分显示
    char high_score_text[50];
    sprintf(high_score_text, "最高分: %d", game.high_score);
    lv_obj_t *high_score_label = lv_label_create(menu_screen);
    lv_label_set_text(high_score_label, high_score_text);
    lv_obj_set_pos(high_score_label, SCREEN_WIDTH / 2 - 60, 180);
    lv_obj_set_style_text_color(high_score_label, lv_color_hex(0xffff00), 0);
    lv_obj_set_style_text_font(high_score_label, &lv_font_montserrat_14, 0);
    
    // 创建按钮
    lv_obj_t *start_btn = lv_btn_create(menu_screen);
    lv_obj_set_size(start_btn, 200, 50);
    lv_obj_set_pos(menu_screen, SCREEN_WIDTH / 2 - 100, 240);
    lv_obj_t *start_btn_label = lv_label_create(start_btn);
    lv_label_set_text(start_btn_label, "开始新游戏");
    lv_obj_center(start_btn_label);
    lv_obj_add_event_cb(start_btn, btn_start_game_event_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *continue_btn = lv_btn_create(menu_screen);
    lv_obj_set_size(continue_btn, 200, 50);
    lv_obj_set_pos(continue_btn, SCREEN_WIDTH / 2 - 100, 300);
    lv_obj_t *continue_btn_label = lv_label_create(continue_btn);
    lv_label_set_text(continue_btn_label, "继续游戏");
    lv_obj_center(continue_btn_label);
    lv_obj_add_event_cb(continue_btn, btn_continue_game_event_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *help_btn = lv_btn_create(menu_screen);
    lv_obj_set_size(help_btn, 200, 50);
    lv_obj_set_pos(help_btn, SCREEN_WIDTH / 2 - 100, 360);
    lv_obj_t *help_btn_label = lv_label_create(help_btn);
    lv_label_set_text(help_btn_label, "查看帮助");
    lv_obj_center(help_btn_label);
    lv_obj_add_event_cb(help_btn, btn_help_event_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *exit_btn = lv_btn_create(menu_screen);
    lv_obj_set_size(exit_btn, 200, 50);
    lv_obj_set_pos(exit_btn, SCREEN_WIDTH / 2 - 100, 420);
    lv_obj_t *exit_btn_label = lv_label_create(exit_btn);
    lv_label_set_text(exit_btn_label, "退出游戏");
    lv_obj_center(exit_btn_label);
    lv_obj_add_event_cb(exit_btn, btn_exit_event_handler, LV_EVENT_CLICKED, NULL);
}

// 创建游戏结束界面
void create_game_over_ui(void) {
    game_over_screen = lv_obj_create(NULL);
    lv_obj_set_size(game_over_screen, SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_obj_set_style_bg_color(game_over_screen, lv_color_hex(0x1a1a1a), 0);
    
    // 创建标题
    lv_obj_t *title_label = lv_label_create(game_over_screen);
    lv_label_set_text(title_label, "游戏结束!");
    lv_obj_set_pos(title_label, SCREEN_WIDTH / 2 - 80, 100);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xff0000), 0);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_14, 0);
    
    // 创建原因
    lv_obj_t *reason_label = lv_label_create(game_over_screen);
    if (game.game_over_reason == 1) {
        lv_label_set_text(reason_label, "原因: 撞墙了!");
    } else if (game.game_over_reason == 2) {
        lv_label_set_text(reason_label, "原因: 咬到自己了!");
    }
    lv_obj_set_pos(reason_label, SCREEN_WIDTH / 2 - 80, 160);
    lv_obj_set_style_text_color(reason_label, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_text_font(reason_label, &lv_font_montserrat_14, 0);
    
    // 创建分数
    char score_text[50];
    sprintf(score_text, "最终分数: %d", game.score);
    lv_obj_t *score_label = lv_label_create(game_over_screen);
    lv_label_set_text(score_label, score_text);
    lv_obj_set_pos(score_label, SCREEN_WIDTH / 2 - 80, 200);
    lv_obj_set_style_text_color(score_label, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_text_font(score_label, &lv_font_montserrat_14, 0);
    
    // 创建最高分
    char high_score_text[50];
    sprintf(high_score_text, "最高分数: %d", game.high_score);
    lv_obj_t *high_score_label = lv_label_create(game_over_screen);
    lv_label_set_text(high_score_label, high_score_text);
    lv_obj_set_pos(high_score_label, SCREEN_WIDTH / 2 - 80, 230);
    lv_obj_set_style_text_color(high_score_label, lv_color_hex(0xffff00), 0);
    lv_obj_set_style_text_font(high_score_label, &lv_font_montserrat_14, 0);
    
    // 创建按钮
    lv_obj_t *restart_btn = lv_btn_create(game_over_screen);
    lv_obj_set_size(restart_btn, 150, 50);
    lv_obj_set_pos(restart_btn, SCREEN_WIDTH / 2 - 180, 300);
    lv_obj_t *restart_btn_label = lv_label_create(restart_btn);
    lv_label_set_text(restart_btn_label, "重新开始");
    lv_obj_center(restart_btn_label);
    lv_obj_add_event_cb(restart_btn, btn_restart_event_handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *menu_btn = lv_btn_create(game_over_screen);
    lv_obj_set_size(menu_btn, 150, 50);
    lv_obj_set_pos(menu_btn, SCREEN_WIDTH / 2 + 30, 300);
    lv_obj_t *menu_btn_label = lv_label_create(menu_btn);
    lv_label_set_text(menu_btn_label, "返回菜单");
    lv_obj_center(menu_btn_label);
    lv_obj_add_event_cb(menu_btn, btn_back_to_menu_event_handler, LV_EVENT_CLICKED, NULL);
}

// 更新游戏界面
void update_game_ui(void) {
    // 更新蛇的显示
    for (int i = 0; i < game.snake.length; i++) {
        if (snake_body[i] == NULL) {
            snake_body[i] = lv_obj_create(game_container);
            lv_obj_set_size(snake_body[i], CELL_SIZE - 2, CELL_SIZE - 2);
        }
        lv_obj_set_pos(snake_body[i], game.snake.body[i].x * CELL_SIZE + 1, game.snake.body[i].y * CELL_SIZE + 1);
        if (i == 0) {
            // 蛇头
            lv_obj_set_style_bg_color(snake_body[i], lv_color_hex(0xffff00), 0);
        } else {
            // 蛇身
            lv_obj_set_style_bg_color(snake_body[i], lv_color_hex(0x00ff00), 0);
        }
    }
    
    // 隐藏多余的蛇身
    for (int i = game.snake.length; i < MAX_SNAKE_LENGTH; i++) {
        if (snake_body[i]) {
            lv_obj_add_flag(snake_body[i], LV_OBJ_FLAG_HIDDEN);
        }
    }
    
    // 更新食物显示
    if (food_obj == NULL) {
        food_obj = lv_obj_create(game_container);
        lv_obj_set_size(food_obj, CELL_SIZE - 2, CELL_SIZE - 2);
        lv_obj_set_style_bg_color(food_obj, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_radius(food_obj, CELL_SIZE / 2, 0);
    }
    lv_obj_set_pos(food_obj, game.food.x * CELL_SIZE + 1, game.food.y * CELL_SIZE + 1);
    
    // 更新信息
    char score_text[50];
    sprintf(score_text, "分数: %d", game.score);
    lv_label_set_text(score_label, score_text);
    
    char high_score_text[50];
    sprintf(high_score_text, "最高分: %d", game.high_score);
    lv_label_set_text(high_score_label, high_score_text);
    
    char length_text[50];
    sprintf(length_text, "长度: %d", game.snake.length);
    lv_label_set_text(length_label, length_text);
    
    char speed_text[50];
    sprintf(speed_text, "速度: %d", (INITIAL_SPEED - game.speed) / SPEED_INCREMENT + 1);
    lv_label_set_text(speed_label, speed_text);
}

// 更新蛇的位置
void update_snake(void) {
    Point new_head = game.snake.body[0];
    
    // 根据方向计算新的头部位置
    switch (game.snake.direction) {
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
    
    // 检查是否吃到食物
    int ate_food = (new_head.x == game.food.x && new_head.y == game.food.y);
    
    // 移动蛇身
    if (!ate_food) {
        // 没吃到食物,移除尾部
        for (int i = game.snake.length - 1; i > 0; i--) {
            game.snake.body[i] = game.snake.body[i - 1];
        }
    } else {
        // 吃到食物,蛇变长
        for (int i = game.snake.length; i > 0; i--) {
            game.snake.body[i] = game.snake.body[i - 1];
        }
        game.snake.length++;
        game.score += 10;
        
        // 增加速度
        if (game.speed > 50000) {
            game.speed -= SPEED_INCREMENT;
        }
        
        generate_food();
    }
    
    // 更新头部位置
    game.snake.body[0] = new_head;
}

// 碰撞检测
int check_collision(void) {
    Point head = game.snake.body[0];
    
    // 检查是否撞墙
    if (head.x < 0 || head.x >= GAME_WIDTH || 
        head.y < 0 || head.y >= GAME_HEIGHT) {
        game.game_over_reason = 1;
        return 1;
    }
    
    // 检查是否撞到自己
    for (int i = 1; i < game.snake.length; i++) {
        if (head.x == game.snake.body[i].x && 
            head.y == game.snake.body[i].y) {
            game.game_over_reason = 2;
            return 1;
        }
    }
    
    return 0;
}

// 按钮事件处理函数
static void btn_start_game_event_handler(lv_event_t * e) {
    init_snake();
    generate_food();
    game.score = 0;
    game.speed = INITIAL_SPEED;
    game.state = STATE_PLAYING;
    create_game_ui();
    lv_scr_load(screen_main);
}

static void btn_continue_game_event_handler(lv_event_t * e) {
    if (load_game()) {
        game.state = STATE_PLAYING;
        create_game_ui();
        lv_scr_load(screen_main);
    } else {
        static const char *btn_txts[] = {NULL};
        lv_obj_t *msgbox = lv_msgbox_create(menu_screen, "提示", "没有保存的游戏!", btn_txts, true);
        lv_obj_center(msgbox);
    }
}

static void btn_help_event_handler(lv_event_t * e) {
    static const char *btn_txts[] = {"确定", NULL};
    lv_obj_t *msgbox = lv_msgbox_create(menu_screen, "游戏帮助", "使用方法:\n1. 滑动手指控制蛇的方向\n2. 吃到食物可以增加分数和长度\n3. 不要撞墙或咬到自己\n4. 点击暂停按钮可以暂停游戏\n5. 点击保存按钮可以保存游戏", btn_txts, true);
    lv_obj_center(msgbox);
}

static void btn_exit_event_handler(lv_event_t * e) {
    game.state = STATE_EXIT;
}

static void btn_restart_event_handler(lv_event_t * e) {
    init_snake();
    generate_food();
    game.score = 0;
    game.speed = INITIAL_SPEED;
    game.game_over_reason = 0;
    game.state = STATE_PLAYING;
    create_game_ui();
    lv_scr_load(screen_main);
}

static void btn_back_to_menu_event_handler(lv_event_t * e) {
    game.state = STATE_MENU;
    create_menu_ui();
    lv_scr_load(menu_screen);
}

static void btn_pause_event_handler(lv_event_t * e) {
    if (game.state == STATE_PLAYING) {
        game.state = STATE_PAUSED;
        static const char *btn_txts[] = {NULL};
        lv_obj_t *msgbox = lv_msgbox_create(screen_main, "游戏暂停", "游戏已暂停", btn_txts, true);
        lv_obj_center(msgbox);
    } else if (game.state == STATE_PAUSED) {
        game.state = STATE_PLAYING;
    }
}

static void btn_save_event_handler(lv_event_t * e) {
    save_game();
}

// 主函数
int main(void) {
    init_lvgl();
    init_game();
    
    // 创建菜单界面
    create_menu_ui();
    lv_scr_load(menu_screen);
    
    struct timeval last_update, current_time;
    gettimeofday(&last_update, NULL);
    
    while (game.state != STATE_EXIT) {
        // 处理LVGL事件
        lv_timer_handler();
        
        gettimeofday(&current_time, NULL);
        long elapsed = (current_time.tv_sec - last_update.tv_sec) * 1000000 +
                      (current_time.tv_usec - last_update.tv_usec);
        
        switch (game.state) {
            case STATE_MENU:
                usleep(50000);
                break;
                
            case STATE_PLAYING:
                if (elapsed >= game.speed) {
                    update_snake();
                    if (check_collision()) {
                        save_high_score();
                        game.state = STATE_GAME_OVER;
                        create_game_over_ui();
                        lv_scr_load(game_over_screen);
                    } else {
                        update_game_ui();
                    }
                    gettimeofday(&last_update, NULL);
                }
                usleep(10000);
                break;
                
            case STATE_PAUSED:
                usleep(50000);
                break;
                
            case STATE_GAME_OVER:
                usleep(50000);
                break;
                
            default:
                break;
        }
    }
    
    cleanup_lvgl();
    printf("感谢游玩!\n");
    
    return 0;
}
