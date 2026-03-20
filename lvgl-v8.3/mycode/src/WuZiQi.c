#include "lvgl/lvgl.h"
#include "font_manager.h"
#include <stdio.h>
#include <stdlib.h>

#include "ui/ui.h"  // ★ 添加这个头文件（已包含 ui_font_Font2Simple 的声明）
#include "ui/ui_helpers.h"  // 用于 _ui_screen_change

// 游戏配置
#define BOARD_SIZE 15
#define CELL_SIZE 30
#define GAME_WIDTH (BOARD_SIZE * CELL_SIZE)
#define GAME_HEIGHT (BOARD_SIZE * CELL_SIZE)

// 棋子状态
#define EMPTY 0
#define BLACK 1
#define WHITE 2

// 游戏状态
static int board[BOARD_SIZE][BOARD_SIZE] = {0}; // 棋盘状态
static int current_player = BLACK; // 当前玩家
static int game_over = 0;
static int winner = EMPTY;
static int move_count = 0;

// LVGL 对象
static lv_obj_t *game_screen;
static lv_obj_t *game_area;
static lv_obj_t *board_grid[BOARD_SIZE][BOARD_SIZE];
static lv_obj_t *status_label;
static lv_obj_t *player_label;


// ★★★ 函数声明（在文件开头添加）★★★
static void init_game(void);
static void draw_board(void);
static void handle_click(int x, int y);
static int check_winner(int x, int y, int player);
static int check_line(int x, int y, int dx, int dy, int player);
static void game_click_handler(lv_event_t *event);
static void create_game_ui(void);
static void update_status(void);
static void gomoku_back_to_menu(lv_event_t *e);  // ★ 添加这个

// 延迟清理游戏资源的定时器回调
static void delayed_cleanup_cb(lv_timer_t *timer) {
    printf("[WuZiQi] 延迟清理游戏资源\n");
    wuziqi_stop();
    lv_timer_del(timer);
}

// ★ 添加返回菜单函数
static void gomoku_back_to_menu(lv_event_t *e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
        return;
    }
    
    printf("[WuZiQi] 返回主屏幕\n");
    
    // 先停止游戏逻辑
    game_over = 1;
    
    // 先切换屏幕（重要：在删除游戏屏幕之前）
    _ui_screen_change(&ui_mainScreen, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_mainScreen_screen_init);
    
    // 延迟删除游戏屏幕，避免在屏幕切换过程中删除导致段错误
    lv_timer_create(delayed_cleanup_cb, 600, NULL);
}

// 初始化游戏
static void init_game() {
    // 清空棋盘
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    
    current_player = BLACK;
    game_over = 0;
    winner = EMPTY;
    move_count = 0;
    
    // 更新状态
    update_status();
}

// 绘制棋盘
static void draw_board() {
    if (!game_area) return;
    
    // 清除游戏区域
    lv_obj_clean(game_area);
    
    // 绘制棋盘网格
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // 创建棋盘格子
            lv_obj_t *cell = lv_obj_create(game_area);
            lv_obj_set_size(cell, CELL_SIZE, CELL_SIZE);
            lv_obj_set_pos(cell, i * CELL_SIZE, j * CELL_SIZE);
            lv_obj_set_style_bg_color(cell, lv_color_hex(0x222222), 0);
            lv_obj_set_style_border_width(cell, 1, 0);
            lv_obj_set_style_border_color(cell, lv_color_hex(0x444444), 0);
            
            // 绘制棋子
            if (board[i][j] == BLACK) {
                lv_obj_t *stone = lv_obj_create(cell);
                lv_obj_set_size(stone, CELL_SIZE - 4, CELL_SIZE - 4);
                lv_obj_set_pos(stone, 2, 2);
                lv_obj_set_style_bg_color(stone, lv_color_hex(0x000000), 0);
                lv_obj_set_style_border_width(stone, 0, 0);
                lv_obj_set_style_radius(stone, (CELL_SIZE - 4) / 2, 0);
            } else if (board[i][j] == WHITE) {
                lv_obj_t *stone = lv_obj_create(cell);
                lv_obj_set_size(stone, CELL_SIZE - 4, CELL_SIZE - 4);
                lv_obj_set_pos(stone, 2, 2);
                lv_obj_set_style_bg_color(stone, lv_color_hex(0xFFFFFF), 0);
                lv_obj_set_style_border_width(stone, 1, 0);
                lv_obj_set_style_border_color(stone, lv_color_hex(0x000000), 0);
                lv_obj_set_style_radius(stone, (CELL_SIZE - 4) / 2, 0);
            }
            
            // 保存格子对象
            board_grid[i][j] = cell;
            
            // 添加点击事件
            lv_obj_add_event_cb(cell, game_click_handler, LV_EVENT_CLICKED, NULL);
            // 设置用户数据为坐标
            int *coords = malloc(sizeof(int) * 2);
            coords[0] = i;
            coords[1] = j;
            lv_obj_set_user_data(cell, coords);
        }
    }
}

// 处理点击事件
static void handle_click(int x, int y) {
    if (game_over || board[x][y] != EMPTY) {
        return;
    }
    
    // 落子
    board[x][y] = current_player;
    move_count++;
    
    // 检查胜负
    if (check_winner(x, y, current_player)) {
        game_over = 1;
        winner = current_player;
        update_status();
        draw_board();
        return;
    }
    
    // 检查平局
    if (move_count == BOARD_SIZE * BOARD_SIZE) {
        game_over = 1;
        winner = EMPTY;
        update_status();
        draw_board();
        return;
    }
    
    // 切换玩家
    current_player = (current_player == BLACK) ? WHITE : BLACK;
    update_status();
    draw_board();
}

// 检查胜负
static int check_winner(int x, int y, int player) {
    // 检查四个方向
    if (check_line(x, y, 1, 0, player) >= 5) return 1; // 水平
    if (check_line(x, y, 0, 1, player) >= 5) return 1; // 垂直
    if (check_line(x, y, 1, 1, player) >= 5) return 1; // 对角线
    if (check_line(x, y, 1, -1, player) >= 5) return 1; // 反对角线
    return 0;
}

// 检查某方向的连续棋子数
static int check_line(int x, int y, int dx, int dy, int player) {
    int count = 1;
    
    // 正方向
    int nx = x + dx;
    int ny = y + dy;
    while (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE && board[nx][ny] == player) {
        count++;
        nx += dx;
        ny += dy;
    }
    
    // 反方向
    nx = x - dx;
    ny = y - dy;
    while (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE && board[nx][ny] == player) {
        count++;
        nx -= dx;
        ny -= dy;
    }
    
    return count;
}

// 游戏点击事件处理
static void game_click_handler(lv_event_t *event) {
    lv_obj_t *target = lv_event_get_target(event);
    int *coords = lv_obj_get_user_data(target);
    
    if (coords) {
        int x = coords[0];
        int y = coords[1];
        handle_click(x, y);
    }
}

// 更新状态显示
static void update_status() {
    if (!status_label || !player_label) return;
    
    if (game_over) {
        if (winner == BLACK) {
            lv_label_set_text(status_label, "游戏结束！黑方获胜");
        } else if (winner == WHITE) {
            lv_label_set_text(status_label, "游戏结束！白方获胜");
        } else {
            lv_label_set_text(status_label, "游戏结束！平局");
        }
    } else {
        lv_label_set_text(status_label, "游戏进行中");
        lv_label_set_text(player_label, current_player == BLACK ? "当前玩家：黑方" : "当前玩家：白方");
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
    
    // 创建标题
    lv_obj_t *title = lv_label_create(game_screen);
    lv_label_set_text(title, "五子棋游戏");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(title, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建游戏区域
    game_area = lv_obj_create(game_screen);
    lv_obj_set_size(game_area, GAME_WIDTH, GAME_HEIGHT);
    lv_obj_align(game_area, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_color(game_area, lv_color_hex(0x8B4513), 0); // 木色棋盘
    lv_obj_set_style_border_width(game_area, 2, 0);
    lv_obj_set_style_border_color(game_area, lv_color_hex(0x000000), 0);
    
    // 创建状态标签
    status_label = lv_label_create(game_screen);
    lv_label_set_text(status_label, "游戏进行中");
    lv_obj_align(status_label, LV_ALIGN_BOTTOM_MID, 0, -50);
    lv_obj_set_style_text_color(status_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(status_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建玩家标签
    player_label = lv_label_create(game_screen);
    lv_label_set_text(player_label, "当前玩家：黑方");
    lv_obj_align(player_label, LV_ALIGN_BOTTOM_MID, 0, -80);
    lv_obj_set_style_text_color(player_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(player_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建控制提示
    lv_obj_t *hint = lv_label_create(game_screen);
    lv_label_set_text(hint, "控制：点击棋盘落子，黑方先行");
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_set_style_text_color(hint, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(hint, font ? font : &ui_font_Font2Simple, 0);
    // ★ 添加返回按钮
    lv_obj_t *back_btn = lv_btn_create(game_screen);
    lv_obj_set_size(back_btn, 80, 35);
    lv_obj_align(back_btn, LV_ALIGN_TOP_LEFT, 20, 60);
    
    lv_obj_t *back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, "返回");
    lv_obj_center(back_label);
    lv_obj_set_style_text_font(back_label, font ? font : &ui_font_Font2Simple, 0);
    
    lv_obj_add_event_cb(back_btn, gomoku_back_to_menu, LV_EVENT_CLICKED, NULL);
}



// 开始游戏
void wuziqi_start() {
    // 先创建游戏界面（标签需要先创建）
    create_game_ui();
    
    // 然后初始化游戏状态
    init_game();
    
    // 绘制初始棋盘
    draw_board();
    
    // 显示游戏屏幕
    lv_scr_load(game_screen);
}

// 停止游戏
void wuziqi_stop() {
    printf("[WuZiQi] 停止游戏，清理资源...\n");
    
    if (game_screen) {
        // 释放用户数据
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board_grid[i][j]) {
                    int *coords = lv_obj_get_user_data(board_grid[i][j]);
                    if (coords) {
                        free(coords);
                    }
                    board_grid[i][j] = NULL;
                }
            }
        }
        
        lv_obj_del(game_screen);
        game_screen = NULL;
        game_area = NULL;
        status_label = NULL;
        player_label = NULL;
    }
    
    printf("[WuZiQi] 游戏资源清理完成\n");
}

// 游戏启动函数（供娱乐模块调用）
void game4_launch() {
    wuziqi_start();
}
