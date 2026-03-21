#include "controller.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <stddef.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>

#include "ui/ui.h"
#include "entertainment.h"
#include "video.h"
#include "gallery.h"
#include "video_screen_ext.h"

// ─────────────────────────────────────────────
// LED 设备宏定义
// ─────────────────────────────────────────────
#define LED_ON  0
#define LED_OFF 1

#define TEST_NAGIC 'x'
#define LED1 _IO(TEST_NAGIC, 0)
#define LED2 _IO(TEST_NAGIC, 1)
#define LED3 _IO(TEST_NAGIC, 2)
#define LED4 _IO(TEST_NAGIC, 3)

// ─────────────────────────────────────────────
// 蜂鸣器设备宏定义
// ─────────────────────────────────────────────
#define BEEP_ON  0
#define BEEP_OFF 1

// ─────────────────────────────────────────────
// 设备路径 & 传感器数据路径
// ─────────────────────────────────────────────
#define LED_DEV_PATH    "/dev/Led"
#define BEEP_DEV_PATH   "/dev/beep"

// 文件格式示例（UTF-8）：
//   温度:32
//   湿度:40
// 注意：“温度:”“湿度:”在 UTF-8 下各为 2 个汉字(3+3 字节)+ 英文冒号(1 字节)= 7 字节，数值从 line+7 开始。
//
// 路径说明：开发板通常在工程目录下执行 ./demo（cwd = lvgl-v8.3），应使用 mycode/src/recvfrom.txt。
// 也可在运行前 export SENSOR_DATA_PATH=/你的路径/recvfrom.txt
static const char *const k_sensor_path_candidates[] = {
    "mycode/src/recvfrom.txt",           /* 开发板在 lvgl-v8.3 目录下 ./demo 时 */
    "./mycode/src/recvfrom.txt",
    "lvgl-v8.3/mycode/src/recvfrom.txt", /* PC 从仓库根目录运行时 */
    "/tmp/recvfrom.txt",                 /* 可由其它进程写入 */
};
static int g_sensor_open_warned = 0;

// ─────────────────────────────────────────────
// 全局设备文件描述符
// ─────────────────────────────────────────────
static int g_led_fd  = -1;
static int g_beep_fd = -1;

// 用于标记 LED/蜂鸣器当前状态（避免重复操作）
static int g_light_on = 0; // 0: 灯灭, 1: 灯亮
static int g_alarm_on = 0; // 0: 警报关, 1: 警报开

// 后台刷新线程句柄
static pthread_t g_sensor_thread;
static volatile int g_sensor_thread_running = 0;
static int g_sensor_thread_created = 0;

static int g_ui_events_inited = 0;

// ─────────────────────────────────────────────
// 工具函数：LED 控制
// ─────────────────────────────────────────────
static int led_control_on(int fd, int led_cmd)
{
    if (fd < 0) return -1;
    return ioctl(fd, led_cmd, LED_ON);
}

static int led_control_off(int fd, int led_cmd)
{
    if (fd < 0) return -1;
    return ioctl(fd, led_cmd, LED_OFF);
}

// ─────────────────────────────────────────────
// 工具函数：蜂鸣器控制
// ─────────────────────────────────────────────
static int beep_control_on(int fd)
{
    if (fd < 0) return -1;
    return ioctl(fd, BEEP_ON, 1);
}

static int beep_control_off(int fd)
{
    if (fd < 0) return -1;
    return ioctl(fd, BEEP_OFF, 1);
}

// ─────────────────────────────────────────────
// 工具函数：从文件读取温湿度数据
// ─────────────────────────────────────────────
static int read_sensor_data(float *temperature, float *humidity)
{
    FILE *fp = NULL;

    const char *env_path = getenv("SENSOR_DATA_PATH");
    if (env_path && env_path[0])
        fp = fopen(env_path, "r");

    if (!fp) {
        for (size_t i = 0; i < sizeof(k_sensor_path_candidates) / sizeof(k_sensor_path_candidates[0]); i++) {
            fp = fopen(k_sensor_path_candidates[i], "r");
            if (fp)
                break;
        }
    }

    if (!fp) {
        if (!g_sensor_open_warned) {
            g_sensor_open_warned = 1;
            fprintf(stderr,
                    "[SENSOR] 无法打开传感器数据文件（已尝试 SENSOR_DATA_PATH、mycode/src/recvfrom.txt 等）。"
                    " errno=%d (%s)。请将 recvfrom.txt 放到上述路径之一，或: export SENSOR_DATA_PATH=/绝对路径/recvfrom.txt\n",
                    errno, strerror(errno));
        }
        return -1;
    }

    char line[64];
    int found_temp = 0, found_humi = 0;

    while (fgets(line, sizeof(line), fp)) {
        // 去除末尾换行
        line[strcspn(line, "\r\n")] = '\0';

        if (strncmp(line, "温度:", 7) == 0) { // UTF-8: 温3 + 度3 + ':'1 = 7
            *temperature = atof(line + 7);
            found_temp = 1;
        } else if (strncmp(line, "湿度:", 7) == 0) { // UTF-8: 湿3 + 度3 + ':'1 = 7
            *humidity = atof(line + 7);
            found_humi = 1;
        }
    }

    fclose(fp);

    if (!found_temp || !found_humi) {
        fprintf(stderr, "[SENSOR] 数据文件格式错误，未找到温度或湿度字段\n");
        return -1;
    }

    return 0;
}

// ─────────────────────────────────────────────
// 刷新 UI 上的温湿度标签
// ─────────────────────────────────────────────
static void update_sensor_labels(void)
{
    float temperature = 0.0f, humidity = 0.0f;

    if (read_sensor_data(&temperature, &humidity) != 0) {
        // 读取失败时显示 "--"，不会崩溃
        lv_label_set_text(ui_NumberTemperature, "--");
        lv_label_set_text(ui_NumberHumidity, "--");
        return;
    }

    // 格式化为整数显示（如需小数可改为 "%.1f"）
    char temp_buf[16];
    char humi_buf[16];
    snprintf(temp_buf, sizeof(temp_buf), "%.0f", temperature);
    snprintf(humi_buf, sizeof(humi_buf), "%.0f", humidity);

    lv_label_set_text(ui_NumberTemperature, temp_buf);
    lv_label_set_text(ui_NumberHumidity, humi_buf);

    printf("[SENSOR] 温度: %s°C  湿度: %s%%\n", temp_buf, humi_buf);
}

// ─────────────────────────────────────────────
// 后台线程：定时读取传感器数据并更新 UI
// 每 2 秒刷新一次
// ─────────────────────────────────────────────
static void *sensor_update_thread(void *arg)
{
    (void)arg;
    while (g_sensor_thread_running) {
        update_sensor_labels();
        sleep(2);
    }
    return NULL;
}

// ─────────────────────────────────────────────
// 警报 UI 样式恢复/切换
// ─────────────────────────────────────────────
static void controller_alarm_restore_default_style(void)
{
    lv_obj_set_style_text_color(
        ui_TextAlarm,
        lv_color_hex(0xE83838),
        LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_bg_opa(
        ui_TextAlarm,
        12,
        LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_textarea_set_text(ui_TextAlarm, "警报");
}

static void controller_alarm_apply_on_style(void)
{
    lv_obj_set_style_text_color(
        ui_TextAlarm,
        lv_color_hex(0xFF0000),
        LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_obj_set_style_bg_opa(
        ui_TextAlarm,
        80,
        LV_PART_MAIN | LV_STATE_DEFAULT);

    lv_textarea_set_text(ui_TextAlarm, "警报 !");
}

static void controller_alarm_apply_state(int on)
{
    if (on) {
        if (!g_alarm_on) {
            beep_control_on(g_beep_fd);
            g_alarm_on = 1;
        }
        controller_alarm_apply_on_style();
    } else {
        if (g_alarm_on) {
            beep_control_off(g_beep_fd);
            g_alarm_on = 0;
        }
        controller_alarm_restore_default_style();
    }
}

void controller_alarm_off(void)
{
    controller_alarm_apply_state(0);
}

// ─────────────────────────────────────────────
// 事件处理：开灯按钮 (ui_Button2 / ui_LabelOnlight)
// ─────────────────────────────────────────────
void ui_event_Button2(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED) {
        if (!g_light_on) {
            // 开灯：点亮 LED1 ~ LED4
            led_control_on(g_led_fd, LED1);
            led_control_on(g_led_fd, LED2);
            led_control_on(g_led_fd, LED3);
            led_control_on(g_led_fd, LED4);
            g_light_on = 1;

            // 视觉反馈：按钮高亮
            lv_obj_set_style_bg_opa(ui_Button2, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(ui_Button1, 80,  LV_PART_MAIN | LV_STATE_DEFAULT);

            printf("[LED] 开灯\n");
        }
    }
}

// ─────────────────────────────────────────────
// 事件处理：关灯按钮 (ui_Button1 / ui_LabelOfflingt)
// ─────────────────────────────────────────────
void ui_event_Button1(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_CLICKED) {
        if (g_light_on) {
            // 关灯：熄灭 LED1 ~ LED4
            led_control_off(g_led_fd, LED1);
            led_control_off(g_led_fd, LED2);
            led_control_off(g_led_fd, LED3);
            led_control_off(g_led_fd, LED4);
            g_light_on = 0;

            // 视觉反馈：按钮恢复
            lv_obj_set_style_bg_opa(ui_Button1, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(ui_Button2, 80,  LV_PART_MAIN | LV_STATE_DEFAULT);

            printf("[LED] 关灯\n");
        }
    }
}

// ─────────────────────────────────────────────
// 事件处理：警报开关 (ui_SwitchAlarm)
// 打开：蜂鸣器响 + 文字变红加感叹号
// 关闭：蜂鸣器静止 + 恢复原样式
// ─────────────────────────────────────────────
void ui_event_SwitchAlarm(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);

    if (code == LV_EVENT_VALUE_CHANGED) {
        bool checked = lv_obj_has_state(ui_SwitchAlarm, LV_STATE_CHECKED);
        controller_alarm_apply_state(checked ? 1 : 0);

        if (checked) {
            printf("[ALARM] 警报已开启，蜂鸣器响\n");
        } else {
            printf("[ALARM] 警报已关闭，蜂鸣器静止\n");
        }
    }
}

// ─────────────────────────────────────────────
// 视频 / 游戏 / 图库：与 SquareLine 界面挂钩
// ─────────────────────────────────────────────

/* 娱乐屏：选游戏后先显示滑块“加载”动画，再启动游戏 */
static lv_timer_t *s_ent_load_timer;
static char s_ent_pending_name[64];
static int s_ent_load_progress;

static void entertainment_cancel_loading_ui(void)
{
    if (s_ent_load_timer) {
        lv_timer_del(s_ent_load_timer);
        s_ent_load_timer = NULL;
    }
    s_ent_load_progress = 0;
    s_ent_pending_name[0] = '\0';
    if (ui_Dropdown1) {
        lv_obj_clear_state(ui_Dropdown1, LV_STATE_DISABLED);
    }
    if (ui_Slider1) {
        lv_slider_set_value(ui_Slider1, 0, LV_ANIM_OFF);
        lv_obj_add_flag(ui_Slider1, LV_OBJ_FLAG_HIDDEN);
    }
    if (ui_Label6) {
        lv_obj_add_flag(ui_Label6, LV_OBJ_FLAG_HIDDEN);
    }
}

static void entertainment_loading_timer_cb(lv_timer_t *t)
{
    (void)t;

    /* 已离开娱乐屏则取消，避免野指针或误启动 */
    if (!ui_entertainmentScreen || lv_scr_act() != ui_entertainmentScreen) {
        entertainment_cancel_loading_ui();
        return;
    }

    s_ent_load_progress += 7;
    if (s_ent_load_progress >= 100) {
        s_ent_load_progress = 100;
        if (ui_Slider1) {
            lv_slider_set_value(ui_Slider1, 100, LV_ANIM_OFF);
        }
        lv_timer_del(s_ent_load_timer);
        s_ent_load_timer = NULL;

        if (ui_Dropdown1) {
            lv_obj_clear_state(ui_Dropdown1, LV_STATE_DISABLED);
        }
        if (ui_Slider1) {
            lv_obj_add_flag(ui_Slider1, LV_OBJ_FLAG_HIDDEN);
        }
        if (ui_Label6) {
            lv_obj_add_flag(ui_Label6, LV_OBJ_FLAG_HIDDEN);
        }

        entertainment_launch(s_ent_pending_name);
        s_ent_pending_name[0] = '\0';
        s_ent_load_progress = 0;
        return;
    }

    if (ui_Slider1) {
        lv_slider_set_value(ui_Slider1, s_ent_load_progress, LV_ANIM_OFF);
    }
}

static void cb_entertainment_dropdown(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_VALUE_CHANGED) {
        return;
    }
    if (s_ent_load_timer) {
        return; /* 正在加载中，忽略新的选择 */
    }

    lv_obj_t *dd = lv_event_get_target(e);
    char name[100];
    lv_dropdown_get_selected_str(dd, name, sizeof(name));
    if (name[0] == '\0') {
        return;
    }

    printf("[UI] 下拉选择游戏: %s（加载中…）\n", name);

    strncpy(s_ent_pending_name, name, sizeof(s_ent_pending_name) - 1);
    s_ent_pending_name[sizeof(s_ent_pending_name) - 1] = '\0';
    s_ent_load_progress = 0;

    if (ui_Label6) {
        lv_label_set_text(ui_Label6, "游戏加载中…");
        lv_obj_clear_flag(ui_Label6, LV_OBJ_FLAG_HIDDEN);
    }
    if (ui_Slider1) {
        lv_slider_set_range(ui_Slider1, 0, 100);
        lv_slider_set_value(ui_Slider1, 0, LV_ANIM_OFF);
        lv_obj_clear_flag(ui_Slider1, LV_OBJ_FLAG_HIDDEN);
    }
    if (ui_Dropdown1) {
        lv_obj_add_state(ui_Dropdown1, LV_STATE_DISABLED);
    }

    s_ent_load_timer = lv_timer_create(entertainment_loading_timer_cb, 40, NULL);
}

// ─────────────────────────────────────────────
// 初始化函数：打开设备、注册事件、启动传感器线程
// 在 ui_controllerScreen_screen_init() 之后调用
// ─────────────────────────────────────────────
void ui_events_init(void)
{
    if (g_ui_events_inited) return;
    g_ui_events_inited = 1;

    // 1. 打开 LED 设备
    g_led_fd = open(LED_DEV_PATH, O_RDWR);
    if (g_led_fd < 0) {
        perror("[INIT] 打开 LED 设备失败");
    } else {
        // 初始化：全部熄灭
        led_control_off(g_led_fd, LED1);
        led_control_off(g_led_fd, LED2);
        led_control_off(g_led_fd, LED3);
        led_control_off(g_led_fd, LED4);
        printf("[INIT] LED 设备已打开\n");
    }

    // 2. 打开蜂鸣器设备
    g_beep_fd = open(BEEP_DEV_PATH, O_RDWR);
    if (g_beep_fd < 0) {
        perror("[INIT] 打开蜂鸣器设备失败");
    } else {
        // 初始化：静音 + 恢复样式
        beep_control_off(g_beep_fd);
        g_alarm_on = 0;
        controller_alarm_restore_default_style();
        printf("[INIT] 蜂鸣器设备已打开\n");
    }

    // 状态初始化：灯灭
    g_light_on = 0;
    lv_obj_set_style_bg_opa(ui_Button1, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_Button2, 80,  LV_PART_MAIN | LV_STATE_DEFAULT);

    // 3. 注册 UI 按钮与开关事件回调
    lv_obj_add_event_cb(ui_Button1,    ui_event_Button1,    LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(ui_Button2,    ui_event_Button2,    LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(ui_SwitchAlarm, ui_event_SwitchAlarm, LV_EVENT_ALL, NULL);
    // ui_TextArea5 已由 ui/ui.c 定义并在 ui_controllerScreen.c 中注册

    // 4. 立即读取一次传感器数据，初始化显示
    update_sensor_labels();

    // 5. 启动后台传感器刷新线程
    g_sensor_thread_running = 1;
    g_sensor_thread_created = 0;
    if (pthread_create(&g_sensor_thread, NULL, sensor_update_thread, NULL) != 0) {
        perror("[INIT] 启动传感器线程失败");
        g_sensor_thread_running = 0;
    } else {
        g_sensor_thread_created = 1;
        printf("[INIT] 传感器刷新线程已启动（每 2 秒更新）\n");
    }

    // 6. 图库：在 ui_galleryScreen 上创建 BMP 显示区域（与 ui_last / ui_last2 翻页配合）
    gallery_init_display(ui_galleryScreen);

    // 7. 视频：底部控制条 + 说明；需用户点「播放」再 video_play（避免一进界面就全屏盖住）
    video_screen_setup_controls();

    // 8. 游戏：娱乐屏下拉框选中即启动对应 launch 函数
    lv_obj_add_event_cb(ui_Dropdown1, cb_entertainment_dropdown, LV_EVENT_VALUE_CHANGED, NULL);

    printf("[INIT] 已绑定 图库 / 视频屏 / 游戏下拉框\n");
}

// ─────────────────────────────────────────────
// 清理函数：退出前释放资源
// ─────────────────────────────────────────────
void ui_events_deinit(void)
{
    if (!g_ui_events_inited) return;
    g_ui_events_inited = 0;

    // 停止传感器线程
    g_sensor_thread_running = 0;
    if (g_sensor_thread_created) {
        pthread_join(g_sensor_thread, NULL);
        g_sensor_thread_created = 0;
    }

    // 关灯：全部熄灭
    if (g_led_fd >= 0) {
        led_control_off(g_led_fd, LED1);
        led_control_off(g_led_fd, LED2);
        led_control_off(g_led_fd, LED3);
        led_control_off(g_led_fd, LED4);
        close(g_led_fd);
        g_led_fd = -1;
    }

    // 关蜂鸣器：静音
    if (g_beep_fd >= 0) {
        beep_control_off(g_beep_fd);
        close(g_beep_fd);
        g_beep_fd = -1;
    }

    g_alarm_on = 0;
    // 尽量恢复 UI 状态（避免 UI 停留在“警报开启”外观）
    if (ui_TextAlarm) {
        controller_alarm_restore_default_style();
    }

    entertainment_cancel_loading_ui();

    printf("[DEINIT] 所有设备已关闭\n");
}

