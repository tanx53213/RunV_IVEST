#ifndef _TEST_H
#define _TEST_H

#include "lvgl/lvgl.h"
#include <time.h>
#include <sys/time.h>
extern const lv_img_dsc_t ggbond;

void test(void);
void set_style(void);
void btn_event_cb(lv_event_t * e);
void btn_event_test(void);
void test_show_jpg(void);
// void test_show_chinese1(void);
// void test_show_chinese2(void);
void test_show_chinese3(void);
void buttonmatrix_event_cb(lv_event_t * e);
void test_buttonmatrix(void);

void ta_event_cb(lv_event_t * e);
void test_keyboard(void);

void ta_event_cb1(lv_event_t * e);
void test_pinyin(void);

#endif