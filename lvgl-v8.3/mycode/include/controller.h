#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "lvgl/lvgl.h"

// 控制器模块：负责 LED/蜂鸣器/温湿度读取与 UI 联动
void ui_events_init(void);
void ui_events_deinit(void);

// 事件回调函数（由 ui_events_init() 注册到对应控件）
void ui_event_Button2(lv_event_t *e);
void ui_event_Button1(lv_event_t *e);
void ui_event_SwitchAlarm(lv_event_t *e);

// 供 ui/ui.c 的 ui_event_TextArea5 调用：
// 点击返回主界面前，先关闭蜂鸣器并恢复“警报”默认样式。
void controller_alarm_off(void);

#endif // CONTROLLER_H

