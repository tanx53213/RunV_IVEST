#include "lvgl/lvgl.h"
#include "font_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ui/ui.h"  // ★ 添加这个头文件（已包含 ui_font_Font2Simple 的声明）
#include "ui/ui_helpers.h"  // 用于 _ui_screen_change

// 游戏配置
#define GAME_WIDTH 10
#define GAME_HEIGHT 20
#define CELL_SIZE 20

// 定义全局变量
static int game_board[GAME_WIDTH][GAME_HEIGHT] = {0}; // 0: 空, 1: 方块, 2: 边界
static int current_piece[4][2]; // 当前方块的四个坐标
static int next_piece_type;
static int score = 0;
static int level = 1;
static int speed = 500; // 初始速度(ms)
static int game_over = 0;
static int paused = 0;

// LVGL 对象
static lv_obj_t *game_screen;
static lv_obj_t *game_area;
static lv_obj_t *next_piece_area;
static lv_obj_t *score_label;
static lv_obj_t *level_label;
static lv_obj_t *speed_label;
static lv_obj_t *status_label;
static lv_timer_t *game_timer;

// 方块类型定义 (共7种基本类型)
typedef enum {
    PIECE_I,
    PIECE_J,
    PIECE_L,
    PIECE_O,
    PIECE_S,
    PIECE_T,
    PIECE_Z
} piece_type_t;

// 方块形状定义
static const int piece_shapes[7][4][2] = {
    // I型
    {{0, 0}, {-1, 0}, {1, 0}, {2, 0}},
    // J型
    {{0, 0}, {0, -1}, {0, 1}, {-1, 1}},
    // L型
    {{0, 0}, {0, -1}, {0, 1}, {1, 1}},
    // O型
    {{0, 0}, {0, -1}, {1, 0}, {1, -1}},
    // S型
    {{0, 0}, {-1, 0}, {0, -1}, {1, -1}},
    // T型
    {{0, 0}, {-1, 0}, {0, -1}, {1, 0}},
    // Z型
    {{0, 0}, {-1, -1}, {0, -1}, {1, 0}}
};


// ★★★ 函数声明（在文件开头添加）★★★
static void init_game(void);
static void update_game_labels(void);
static void generate_piece(int x, int y, int type);
static void rotate_piece(void);
static int check_collision(int dx, int dy, int piece[4][2]);
static void lock_piece(void);
static void clear_lines(void);
static void draw_game(void);
static void game_timer_cb(lv_timer_t *timer);
static void create_game_ui(void);
static void eluosifangkuai_back_to_menu(lv_event_t *e);
// 触摸按钮事件处理
static void tetris_btn_left_cb(lv_event_t *e);
static void tetris_btn_right_cb(lv_event_t *e);
static void tetris_btn_down_cb(lv_event_t *e);
static void tetris_btn_rotate_cb(lv_event_t *e);
static void tetris_btn_restart_cb(lv_event_t *e);

// 外部函数声明
void eluosifangkuai_start(void);
void eluosifangkuai_stop(void);
void game2_launch(void);

// 延迟清理游戏资源的定时器回调
static void delayed_cleanup_cb(lv_timer_t *timer) {
    printf("[ELuoSIFangKuai] 延迟清理游戏资源\n");
    eluosifangkuai_stop();
    lv_timer_del(timer);
}

// ★ 添加返回菜单函数（放在其他函数之前）
static void eluosifangkuai_back_to_menu(lv_event_t *e) {
    if (lv_event_get_code(e) != LV_EVENT_CLICKED) {
        return;
    }
    
    printf("[ELuoSIFangKuai] 返回主屏幕\n");
    
    // 先停止定时器，防止游戏继续运行
    if (game_timer) {
        lv_timer_del(game_timer);
        game_timer = NULL;
    }
    game_over = 1;
    paused = 1;
    
    // 先切换屏幕（重要：在删除游戏屏幕之前）
    _ui_screen_change(&ui_mainScreen, LV_SCR_LOAD_ANIM_FADE_ON, 500, 0, &ui_mainScreen_screen_init);
    
    // 延迟删除游戏屏幕，避免在屏幕切换过程中删除导致段错误
    lv_timer_create(delayed_cleanup_cb, 600, NULL);
}

// 初始化游戏
static void init_game() {
    // 初始化游戏板
    for (int i = 0; i < GAME_WIDTH; i++) {
        for (int j = 0; j < GAME_HEIGHT; j++) {
            game_board[i][j] = 0;
        }
    }
    
    // 设置边界
    for (int i = 0; i < GAME_WIDTH; i++) {
        game_board[i][GAME_HEIGHT - 1] = 2;
    }
    
    score = 0;
    level = 1;
    speed = 500;
    game_over = 0;
    paused = 0;
    
    // 生成第一个方块
    srand(time(NULL));
    generate_piece(GAME_WIDTH / 2, 0, rand() % 7);
    next_piece_type = rand() % 7;
}

// 更新游戏标签（在UI创建后调用）
static void update_game_labels() {
    if (score_label) {
        char buf[32];
        sprintf(buf, "分数" LVGL_CN_COLON "%d", score);
        lv_label_set_text(score_label, buf);
    }
    if (level_label) {
        char buf[32];
        sprintf(buf, "等级" LVGL_CN_COLON "%d", level);
        lv_label_set_text(level_label, buf);
    }
    if (speed_label) {
        char buf[32];
        sprintf(buf, "速度" LVGL_CN_COLON "%dms", speed);
        lv_label_set_text(speed_label, buf);
    }
    if (status_label) {
        lv_label_set_text(status_label, "游戏进行中");
    }
}

// 生成方块
static void generate_piece(int x, int y, int type) {
    for (int i = 0; i < 4; i++) {
        current_piece[i][0] = x + piece_shapes[type][i][0];
        current_piece[i][1] = y + piece_shapes[type][i][1];
    }
}

// 旋转方块
static void rotate_piece() {
    if (paused || game_over) return;
    
    int temp_piece[4][2];
    int center_x = current_piece[0][0];
    int center_y = current_piece[0][1];
    
    // 计算旋转后的位置
    for (int i = 0; i < 4; i++) {
        int dx = current_piece[i][0] - center_x;
        int dy = current_piece[i][1] - center_y;
        temp_piece[i][0] = center_x - dy;
        temp_piece[i][1] = center_y + dx;
    }
    
    // 检查碰撞
    if (!check_collision(0, 0, temp_piece)) {
        // 旋转成功
        for (int i = 0; i < 4; i++) {
            current_piece[i][0] = temp_piece[i][0];
            current_piece[i][1] = temp_piece[i][1];
        }
        draw_game();
    }
}

// 检查碰撞
static int check_collision(int dx, int dy, int piece[4][2]) {
    for (int i = 0; i < 4; i++) {
        int x = piece[i][0] + dx;
        int y = piece[i][1] + dy;
        
        if (x < 0 || x >= GAME_WIDTH || y >= GAME_HEIGHT) {
            return 1; // 边界碰撞
        }
        
        if (y >= 0 && game_board[x][y] == 1) {
            return 1; // 方块碰撞
        }
    }
    return 0;
}

// 锁定方块
static void lock_piece() {
    for (int i = 0; i < 4; i++) {
        int x = current_piece[i][0];
        int y = current_piece[i][1];
        
        if (y < 0) {
            game_over = 1;
            lv_label_set_text(status_label, "游戏结束！");
            return;
        }
        
        if (x >= 0 && x < GAME_WIDTH && y >= 0 && y < GAME_HEIGHT) {
            game_board[x][y] = 1;
        }
    }
    
    // 清除满行
    clear_lines();
    
    // 生成新方块
    generate_piece(GAME_WIDTH / 2, 0, next_piece_type);
    next_piece_type = rand() % 7;
    
    // 检查游戏结束
    if (check_collision(0, 0, current_piece)) {
        game_over = 1;
        lv_label_set_text(status_label, "游戏结束！");
    }
}

// 清除满行
static void clear_lines() {
    int lines_cleared = 0;
    
    for (int y = GAME_HEIGHT - 2; y >= 0; y--) {
        int full = 1;
        for (int x = 0; x < GAME_WIDTH; x++) {
            if (game_board[x][y] != 1) {
                full = 0;
                break;
            }
        }
        
        if (full) {
            // 清除该行
            for (int yy = y; yy > 0; yy--) {
                for (int x = 0; x < GAME_WIDTH; x++) {
                    game_board[x][yy] = game_board[x][yy - 1];
                }
            }
            
            // 顶部行清空
            for (int x = 0; x < GAME_WIDTH; x++) {
                game_board[x][0] = 0;
            }
            
            lines_cleared++;
            y++; // 重新检查当前行
        }
    }
    
    // 更新分数和等级
    if (lines_cleared > 0) {
        score += lines_cleared * 100 * level;
        
        // 每1000分升级
        int new_level = score / 1000 + 1;
        if (new_level > level) {
            level = new_level;
            speed = 500 - (level - 1) * 50;
            if (speed < 100) speed = 100;
        }
        
        // 更新标签
        char buf[32];
        sprintf(buf, "分数" LVGL_CN_COLON "%d", score);
        lv_label_set_text(score_label, buf);
        sprintf(buf, "等级" LVGL_CN_COLON "%d", level);
        lv_label_set_text(level_label, buf);
        sprintf(buf, "速度" LVGL_CN_COLON "%dms", speed);
        lv_label_set_text(speed_label, buf);
    }
}

// 绘制游戏
static void draw_game() {
    if (!game_area) return;
    
    // 清除游戏区域
    lv_obj_clean(game_area);
    
    // 绘制游戏板
    for (int y = 0; y < GAME_HEIGHT; y++) {
        for (int x = 0; x < GAME_WIDTH; x++) {
            if (game_board[x][y] == 1) {
                lv_obj_t *cell = lv_obj_create(game_area);
                lv_obj_set_size(cell, CELL_SIZE - 2, CELL_SIZE - 2);
                lv_obj_set_pos(cell, x * CELL_SIZE + 1, y * CELL_SIZE + 1);
                lv_obj_set_style_bg_color(cell, lv_color_hex(0x00FF00), 0);
                lv_obj_set_style_border_width(cell, 0, 0);
            }
        }
    }
    
    // 绘制当前方块
    for (int i = 0; i < 4; i++) {
        int x = current_piece[i][0];
        int y = current_piece[i][1];
        
        if (x >= 0 && x < GAME_WIDTH && y >= 0 && y < GAME_HEIGHT) {
            lv_obj_t *cell = lv_obj_create(game_area);
            lv_obj_set_size(cell, CELL_SIZE - 2, CELL_SIZE - 2);
            lv_obj_set_pos(cell, x * CELL_SIZE + 1, y * CELL_SIZE + 1);
            lv_obj_set_style_bg_color(cell, lv_color_hex(0x00CC00), 0);
            lv_obj_set_style_border_width(cell, 0, 0);
        }
    }
    
    // 绘制下一个方块
    if (next_piece_area) {
        lv_obj_clean(next_piece_area);
        
        int preview_piece[4][2];
        for (int i = 0; i < 4; i++) {
            preview_piece[i][0] = 2 + piece_shapes[next_piece_type][i][0];
            preview_piece[i][1] = 2 + piece_shapes[next_piece_type][i][1];
        }
        
        for (int i = 0; i < 4; i++) {
            int x = preview_piece[i][0];
            int y = preview_piece[i][1];
            
            lv_obj_t *cell = lv_obj_create(next_piece_area);
            lv_obj_set_size(cell, CELL_SIZE - 4, CELL_SIZE - 4);
            lv_obj_set_pos(cell, x * (CELL_SIZE - 2), y * (CELL_SIZE - 2));
            lv_obj_set_style_bg_color(cell, lv_color_hex(0x009900), 0);
            lv_obj_set_style_border_width(cell, 0, 0);
        }
    }
}

// 游戏定时器回调
static void game_timer_cb(lv_timer_t *timer) {
    if (game_over || paused) return;
    
    // 尝试下移
    if (!check_collision(0, 1, current_piece)) {
        for (int i = 0; i < 4; i++) {
            current_piece[i][1]++;
        }
        draw_game();
    } else {
        lock_piece();
        draw_game();
    }
}

// 触摸按钮事件处理
static void tetris_btn_left_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!game_over && !paused) {
            if (!check_collision(-1, 0, current_piece)) {
                for (int i = 0; i < 4; i++) {
                    current_piece[i][0]--;
                }
                draw_game();
            }
        }
    }
}

static void tetris_btn_right_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!game_over && !paused) {
            if (!check_collision(1, 0, current_piece)) {
                for (int i = 0; i < 4; i++) {
                    current_piece[i][0]++;
                }
                draw_game();
            }
        }
    }
}

static void tetris_btn_down_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!game_over && !paused) {
            if (!check_collision(0, 1, current_piece)) {
                for (int i = 0; i < 4; i++) {
                    current_piece[i][1]++;
                }
                draw_game();
            }
        }
    }
}

static void tetris_btn_rotate_cb(lv_event_t *e) {
    if (lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if (!game_over && !paused) {
            rotate_piece();
        }
    }
}

static void tetris_btn_restart_cb(lv_event_t *e) {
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
    lv_label_set_text(title, "俄罗斯方块");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(title, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建游戏区域
    game_area = lv_obj_create(game_screen);
    lv_obj_set_size(game_area, GAME_WIDTH * CELL_SIZE, GAME_HEIGHT * CELL_SIZE);
    lv_obj_align(game_area, LV_ALIGN_LEFT_MID, 20, 0);
    lv_obj_set_style_bg_color(game_area, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(game_area, 2, 0);
    lv_obj_set_style_border_color(game_area, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_pad_all(game_area, 0, 0);
    lv_obj_clear_flag(game_area, LV_OBJ_FLAG_SCROLLABLE);

    // 创建右侧信息区域
    lv_obj_t *info_area = lv_obj_create(game_screen);
    lv_obj_set_size(info_area, 200, LV_VER_RES - 80);
    lv_obj_align(info_area, LV_ALIGN_RIGHT_MID, -20, 0);
    lv_obj_set_style_bg_opa(info_area, 0, 0);
    lv_obj_set_style_pad_all(info_area, 0, 0);
    lv_obj_clear_flag(info_area, LV_OBJ_FLAG_SCROLLABLE);

    // 创建下一个方块区域
    lv_obj_t *next_piece_label = lv_label_create(info_area);
    /* 不加全角冒号，避免后面无数字时像「空一格」 */
    lv_label_set_text(next_piece_label, "下一个方块");
    lv_obj_align(next_piece_label, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_style_text_color(next_piece_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(next_piece_label, font ? font : &ui_font_Font2Simple, 0);
    
    next_piece_area = lv_obj_create(info_area);
    lv_obj_set_size(next_piece_area, 100, 100);
    lv_obj_align(next_piece_area, LV_ALIGN_TOP_LEFT, 0, 30);
    lv_obj_set_style_bg_color(next_piece_area, lv_color_hex(0x222222), 0);
    lv_obj_set_style_border_width(next_piece_area, 1, 0);
    lv_obj_set_style_border_color(next_piece_area, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_pad_all(next_piece_area, 0, 0);
    lv_obj_clear_flag(next_piece_area, LV_OBJ_FLAG_SCROLLABLE);

    // 创建分数标签
    score_label = lv_label_create(info_area);
    lv_label_set_text(score_label, "分数" LVGL_CN_COLON "0");
    lv_obj_align(score_label, LV_ALIGN_TOP_LEFT, 0, 140);
    lv_obj_set_style_text_color(score_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(score_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建等级标签
    level_label = lv_label_create(info_area);
    lv_label_set_text(level_label, "等级" LVGL_CN_COLON "1");
    lv_obj_align(level_label, LV_ALIGN_TOP_LEFT, 0, 170);
    lv_obj_set_style_text_color(level_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(level_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建速度标签
    speed_label = lv_label_create(info_area);
    lv_label_set_text(speed_label, "速度" LVGL_CN_COLON "500ms");
    lv_obj_align(speed_label, LV_ALIGN_TOP_LEFT, 0, 200);
    lv_obj_set_style_text_color(speed_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(speed_label, font ? font : &ui_font_Font2Simple, 0);
    
    // 创建状态标签
    status_label = lv_label_create(info_area);
    lv_label_set_text(status_label, "游戏进行中");
    lv_obj_align(status_label, LV_ALIGN_TOP_LEFT, 0, 230);
    lv_obj_set_style_text_color(status_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(status_label, font ? font : &ui_font_Font2Simple, 0);
    
    // ★★★ 创建触摸控制按钮区域（信息区域下方）★★★
    int btn_size = 60;
    int btn_spacing = 10;
    int control_y = 280;  // 信息区域下方
    
    // 左移按钮
    lv_obj_t *btn_left = lv_btn_create(info_area);
    lv_obj_set_size(btn_left, btn_size, btn_size);
    lv_obj_set_pos(btn_left, 0, control_y);
    lv_obj_set_style_bg_color(btn_left, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_left = lv_label_create(btn_left);
    lv_label_set_text(label_left, "左移");
    lv_obj_center(label_left);
    lv_obj_set_style_text_color(label_left, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_left, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_left, tetris_btn_left_cb, LV_EVENT_CLICKED, NULL);
    
    // 右移按钮
    lv_obj_t *btn_right = lv_btn_create(info_area);
    lv_obj_set_size(btn_right, btn_size, btn_size);
    lv_obj_set_pos(btn_right, btn_size + btn_spacing, control_y);
    lv_obj_set_style_bg_color(btn_right, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_right = lv_label_create(btn_right);
    lv_label_set_text(label_right, "右移");
    lv_obj_center(label_right);
    lv_obj_set_style_text_color(label_right, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_right, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_right, tetris_btn_right_cb, LV_EVENT_CLICKED, NULL);
    
    // 下移按钮
    lv_obj_t *btn_down = lv_btn_create(info_area);
    lv_obj_set_size(btn_down, btn_size, btn_size);
    lv_obj_set_pos(btn_down, (btn_size + btn_spacing) * 2, control_y);
    lv_obj_set_style_bg_color(btn_down, lv_color_hex(0x0066CC), 0);
    lv_obj_t *label_down = lv_label_create(btn_down);
    lv_label_set_text(label_down, "下移");
    lv_obj_center(label_down);
    lv_obj_set_style_text_color(label_down, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(label_down, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_down, tetris_btn_down_cb, LV_EVENT_CLICKED, NULL);
    
    // 旋转按钮
    lv_obj_t *btn_rotate = lv_btn_create(info_area);
    lv_obj_set_size(btn_rotate, 80, 50);
    lv_obj_set_pos(btn_rotate, 0, control_y + btn_size + btn_spacing);
    lv_obj_set_style_bg_color(btn_rotate, lv_color_hex(0x00CC66), 0);
    lv_obj_t *label_rotate = lv_label_create(btn_rotate);
    lv_label_set_text(label_rotate, "旋转");
    lv_obj_center(label_rotate);
    lv_obj_set_style_text_font(label_rotate, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_rotate, tetris_btn_rotate_cb, LV_EVENT_CLICKED, NULL);
    
    // 重新开始按钮
    lv_obj_t *btn_restart = lv_btn_create(info_area);
    lv_obj_set_size(btn_restart, 80, 50);
    lv_obj_set_pos(btn_restart, 90, control_y + btn_size + btn_spacing);
    lv_obj_set_style_bg_color(btn_restart, lv_color_hex(0x00CC66), 0);
    lv_obj_t *label_restart = lv_label_create(btn_restart);
    lv_label_set_text(label_restart, "重新开始");
    lv_obj_center(label_restart);
    lv_obj_set_style_text_font(label_restart, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(btn_restart, tetris_btn_restart_cb, LV_EVENT_CLICKED, NULL);
    
    // 返回按钮
    lv_obj_t *back_btn = lv_btn_create(game_screen);
    lv_obj_set_size(back_btn, 100, 40);
    lv_obj_align(back_btn, LV_ALIGN_TOP_RIGHT, -20, 20);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(0xCC0000), 0);
    lv_obj_t *back_label = lv_label_create(back_btn);
    lv_label_set_text(back_label, "返回");
    lv_obj_center(back_label);
    lv_obj_set_style_text_font(back_label, font ? font : &ui_font_Font2Simple, 0);
    lv_obj_add_event_cb(back_btn, eluosifangkuai_back_to_menu, LV_EVENT_CLICKED, NULL);
}



// 开始游戏
void eluosifangkuai_start() {
    // 先创建游戏界面（标签需要先创建）
    create_game_ui();
    
    // 然后初始化游戏状态
    init_game();
    
    // 更新标签显示
    update_game_labels();
    
    // 启动游戏定时器
    game_timer = lv_timer_create(game_timer_cb, speed, NULL);
    
    // 绘制初始游戏状态
    draw_game();
    
    // 显示游戏屏幕
    lv_scr_load(game_screen);
}

// 停止游戏
void eluosifangkuai_stop() {
    printf("[ELuoSIFangKuai] 停止游戏，清理资源...\n");
    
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
        next_piece_area = NULL;
        score_label = NULL;
        level_label = NULL;
        speed_label = NULL;
        status_label = NULL;
    }
    
    printf("[ELuoSIFangKuai] 游戏资源清理完成\n");
}

// 游戏启动函数（供娱乐模块调用）
void game2_launch() {
    eluosifangkuai_start();
}