#include "test.h"

void test(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展
    // lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_align(obj, LV_ALIGN_CENTER); // 画布居中显示
    // lv_scr_act函数： 获取当前屏幕
    // 这个时候，画布是空白的

    // 方法二不推荐
    // lv_obj_t *obj = lv_obj_create(NULL);    // 创建了画布，但是没有指定显示的位置是屏幕
    // 因此，即使我们设置了控件，但是屏幕依旧不会显示

    lv_obj_t * btn1 = lv_btn_create(obj); // 在画布的基础上创建了一个按钮
    lv_obj_set_size(btn1, 100, 50);       // 设置按钮大小 100*50
    // lv_obj_set_pos(btn1, 350, 215);   // 通过坐标，设置按钮位置
    lv_obj_set_align(btn1, LV_ALIGN_CENTER); // 通过对齐方式，设置按钮位置

    lv_obj_t * label1 = lv_label_create(btn1); // 在按钮上创建一个标签
    lv_obj_set_size(label1, 80, 40);           // 设置标签大小 100*50
    lv_obj_set_align(label1, LV_ALIGN_CENTER); // 通过对齐方式，设置标签位置
    // lv_obj_set_pos(label1, 40, 20);
    lv_label_set_text(label1, "button"); // 设置标签内容
    /*
    LV_ALIGN_TOP_LEFT,
    LV_ALIGN_TOP_MID,
    LV_ALIGN_TOP_RIGHT,
    LV_ALIGN_BOTTOM_LEFT,
    LV_ALIGN_BOTTOM_MID,
    LV_ALIGN_BOTTOM_RIGHT,
    LV_ALIGN_LEFT_MID,
    LV_ALIGN_RIGHT_MID,
    LV_ALIGN_CENTER,
    */

    // lv_scr_load(obj);
}

void set_style(void)
{
    // 1. 初始化样式
    static lv_style_t style;
    lv_style_init(&style);

    // 2. 设置样式
    lv_style_set_radius(&style, 10);                                       // 设置圆角
    lv_style_set_bg_opa(&style, LV_OPA_COVER);                             // 设置背景透明度
    lv_style_set_bg_color(&style, lv_palette_lighten(LV_PALETTE_GREY, 1)); // 设置背景颜色
    lv_style_set_shadow_width(&style, 55);                                 // 设置阴影宽度
    lv_style_set_shadow_color(&style, lv_palette_main(LV_PALETTE_BLUE));   // 设置阴影扩散

    // 3. 应用样式
    lv_obj_t * btn1 = lv_btn_create(lv_scr_act());
    lv_obj_set_align(btn1, LV_ALIGN_CENTER); // 通过对齐方式，设置按钮位置
    lv_obj_set_size(btn1, 300, 200);         // 设置按钮大小 100*50
    lv_obj_add_style(btn1, &style, 0);
}

// 在屏幕上创建两个按钮， 第一个按钮设置背景颜色、圆角、阴影、边框属性
// 第二个按钮在一个按钮的基础上，更改背景颜色、圆角、阴影、边框属性
// 自己去看https://docs.lvgl.io/8.3/ 学习其他控件的操作

void btn_event_test(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    lv_obj_t * btn1 = lv_btn_create(obj);    // 在画布的基础上创建了一个按钮
    lv_obj_set_size(btn1, 100, 50);          // 设置按钮大小 100*50
    lv_obj_set_align(btn1, LV_ALIGN_CENTER); // 通过对齐方式，设置按钮位置

    lv_obj_t * label1 = lv_label_create(btn1); // 在按钮上创建一个标签
    lv_obj_set_size(label1, 80, 40);           // 设置标签大小 100*50
    lv_obj_set_align(label1, LV_ALIGN_CENTER); // 通过对齐方式，设置标签位置
    lv_label_set_text(label1, "button");       // 设置标签内容
    // 当我们点击了这个按钮的时候，就会调用btn_event_cb函数
    // char *p = malloc(sizeof(char)*12);
    // strcpy(p, "hello world");
    // lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_CLICKED, (void *)p); // 添加事件回调函数
    lv_obj_add_event_cb(btn1, btn_event_cb, LV_EVENT_CLICKED, NULL);
}

void btn_event_cb(lv_event_t * e)
{
    /*
    lv_obj_t * label = (lv_obj_t * )lv_event_get_user_data(e);
    lv_event_code_t code =  lv_event_get_code(e);   // 获取当前具体的事件

    switch (code)
    {
        case LV_EVENT_PRESSED:
            lv_label_set_text(label, "this button is pressed");
            break;
        case LV_EVENT_CLICKED:
            lv_label_set_text(label, "this button is clicked");
            break;
        case LV_EVENT_LONG_PRESSED:
            lv_label_set_text(label, "this button is long pressed");
            break;
        default:
            break;
    }*/
    lv_obj_t * btn1      = lv_event_get_target(e);
    lv_obj_t * label     = lv_obj_get_child(btn1, 0);
    static int data      = 1;
    lv_event_code_t code = lv_event_get_code(e); // 获取当前具体的事件
    if(LV_EVENT_CLICKED == code) {

        lv_label_set_text_fmt(label, "%d", data);
        data++;
        // sprintf
        // lv_label_set_text
    }
}

void test_show_jpg(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    // lv_obj_t * img =  lv_img_create(obj);
    lv_obj_t * gif = lv_gif_create(obj);
    lv_gif_set_src(gif, "A:4.gif");
    lv_obj_set_align(gif, LV_ALIGN_CENTER); // 通过对齐方式，设置按钮位置
}
/*
void test_show_chinese1(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    lv_obj_t *label = lv_label_create(obj);
    lv_label_set_text(label, "嵌入式");
    lv_obj_set_style_text_font(label, &lv_font_simsun_16_cjk, 0);
    lv_obj_set_align(label, LV_ALIGN_CENTER);
}

void test_show_chinese2(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    LV_FONT_DECLARE(lv_font_sunti_24);    // 导入字体
    lv_obj_t *label = lv_label_create(obj);
    lv_label_set_text(label,
"微光爬上窗棂鸟鸣啄破寂静\n院角的野菊沾着露风一碰便抖落几滴晶莹\n老槐树下蚂蚁搬着碎屑像赶早市的商贩\n母亲在灶前添柴炊烟斜斜把天色染成淡青\n日子原是这般轻\n");
    lv_obj_set_style_text_font(label, &lv_font_sunti_24, 0);
    lv_obj_set_align(label, LV_ALIGN_CENTER);
}*/

void test_show_chinese3(void)
{
    /*创建字体信息结构体*/
    static lv_ft_info_t info;
    /*FreeType使用C标准文件系统，因此不需要驱动器号*/
    info.name   = "./simfang.ttf";      // 字体文件路径
    info.weight = 36;                   // 字体大小
    info.style  = FT_FONT_STYLE_NORMAL; // 字体样式：正常
    info.mem    = NULL;                 // 不使用内存字体

    /*初始化FreeType字体*/
    if(!lv_ft_font_init(&info)) {
        LV_LOG_ERROR("create failed."); // 初始化失败时记录错误
    }

    /*创建使用新字体的样式*/
    static lv_style_t style;
    lv_style_init(&style);                                 // 初始化样式
    lv_style_set_text_font(&style, info.font);             // 设置样式使用新字体
    lv_style_set_text_align(&style, LV_TEXT_ALIGN_CENTER); // 设置文本居中对齐

    /*创建应用新样式的标签*/
    lv_obj_t * label = lv_label_create(lv_scr_act());                   // 在当前屏幕创建标签
    lv_obj_add_style(label, &style, 0);                                 // 为标签应用样式
    lv_label_set_text(label, "你好\n这里是仿宋字体。 \n123456789！\n"); // 设置标签文本，包含中文、数字和符号
    lv_obj_center(label);                                               // 将标签居中显示
}

static void btnmatrix_event_cb(lv_event_t * e)
{
    lv_obj_t * target    = lv_event_get_target(e); // 是为了获取被点击的对象
    lv_event_code_t code = lv_event_get_code(e);   // 获取事件的代码--》具体哪种事件
    if(code == LV_EVENT_VALUE_CHANGED) // 当按钮被按下/松开，或者在长按后重复触发动作时发送该事件。事件参数被设置为被按下/松开按钮的ID。
    {
        uint32_t id = lv_btnmatrix_get_selected_btn(target); // 返回的是选中的按钮的id
        char * p    = lv_btnmatrix_get_btn_text(target, id); // 根据id来获取按钮的文本信息
        printf("%s 被按下\n", p);
    }
}

void test_buttonmatrix(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    lv_obj_t * btnm           = lv_btnmatrix_create(obj);
    static const char * map[] = {"1", "2", "3", "\n", "4", "5", "6", "\n", "7", "8", "9", ""};
    lv_btnmatrix_set_map(btnm, map);
    lv_btnmatrix_set_btn_width(btnm, 10, 2);

    lv_obj_set_align(btnm, LV_ALIGN_CENTER); // 通过对齐方式，设置标签位置
    lv_obj_add_event_cb(btnm, btnmatrix_event_cb, LV_EVENT_ALL, NULL);
}

// 用来处理文本框触发事件
void  ta_event_cb(lv_event_t *e)
{
    lv_obj_t *target =  lv_event_get_target(e);  // 是为了获取被点击的对象
    lv_event_code_t code = lv_event_get_code(e);  // 获取事件的代码
    lv_obj_t *kb =  lv_event_get_user_data(e);  // 获取键盘

    if(code == LV_EVENT_FOCUSED) // 焦点事件
    {
        lv_keyboard_set_textarea(kb, target); // 让键盘跟输入框关联
        lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN); // 让键盘显示出来
    }

    if(code == LV_EVENT_DEFOCUSED) // 失去焦点事件
    {
        lv_keyboard_set_textarea(kb, NULL); // 让键盘跟输入框取消关联
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);// 让键盘隐藏
    }

    if(code == LV_EVENT_READY) // 按下了确定键
    {
        printf("确定\n");
        char *p =  lv_textarea_get_text(target);    // 获取当前文本框内的数据
        puts(p);    // 打印出来
    }
}
void test_keyboard(void)
{
    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    lv_obj_t *kb = lv_keyboard_create(obj);
    lv_obj_t *ta = lv_textarea_create(obj);
    lv_obj_set_size(ta, 300, 40);
    lv_obj_set_pos(ta, 200, 100);
    lv_obj_add_event_cb(ta, ta_event_cb, LV_EVENT_ALL, kb);
}

void ta_event_cb1(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * ta = lv_event_get_target(e);
    lv_obj_t * kb = lv_event_get_user_data(e);

    if(code == LV_EVENT_FOCUSED) {
        if(lv_indev_get_type(lv_indev_get_act()) != LV_INDEV_TYPE_KEYPAD) {
            lv_keyboard_set_textarea(kb, ta);
            lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
        }
    }
    else if(code == LV_EVENT_CANCEL) {
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_state(ta, LV_STATE_FOCUSED);
        lv_indev_reset(NULL, ta);   /*To forget the last clicked object to make it focusable again*/
    }
}

void test_pinyin(void)
{   
    /*创建字体信息结构体*/
    static lv_ft_info_t info;
    /*FreeType使用C标准文件系统，因此不需要驱动器号*/
    info.name   = "./simfang.ttf";      // 字体文件路径
    info.weight = 36;                   // 字体大小
    info.style  = FT_FONT_STYLE_NORMAL; // 字体样式：正常
    info.mem    = NULL;                 // 不使用内存字体

    /*初始化FreeType字体*/
    if(!lv_ft_font_init(&info)) {
        LV_LOG_ERROR("create failed."); // 初始化失败时记录错误
    }

    lv_obj_t * obj = lv_obj_create(lv_scr_act());
    lv_obj_set_size(obj, 800, 480); // 画布原始大小很小，所以需要我们手动去延展

    lv_obj_t * pinyin_ime = lv_ime_pinyin_create(obj);
    lv_obj_set_style_text_font(pinyin_ime, info.font, 0);
    //lv_ime_pinyin_set_dict(pinyin_ime, your_dict); // Use a custom dictionary. If it is not set, the built-in dictionary will be used.

    /* ta1 */
    lv_obj_t * ta1 = lv_textarea_create(obj);
    lv_textarea_set_one_line(ta1, true);
    lv_obj_set_style_text_font(ta1, info.font, 0);
    lv_obj_align(ta1, LV_ALIGN_TOP_LEFT, 0, 0);

    /*Create a keyboard and add it to ime_pinyin*/
    lv_obj_t * kb = lv_keyboard_create(obj);
    lv_ime_pinyin_set_keyboard(pinyin_ime, kb);
    lv_keyboard_set_textarea(kb, ta1);

    lv_obj_add_event_cb(ta1, ta_event_cb, LV_EVENT_ALL, kb);

    /*Get the cand_panel, and adjust its size and position*/
    lv_obj_t * cand_panel = lv_ime_pinyin_get_cand_panel(pinyin_ime);
    lv_obj_set_size(cand_panel, LV_PCT(100), LV_PCT(10));
    lv_obj_align_to(cand_panel, kb, LV_ALIGN_OUT_TOP_MID, 0, 0);

    /*Try using ime_pinyin to output the Chinese below in the ta1 above*/
    lv_obj_t * cz_label = lv_label_create(obj);
    lv_label_set_text(cz_label,
                      "嵌入式系统（Embedded System），\n是一种嵌入机械或电气系统内部、具有专一功能和实时计算性能的计算机系统。");
    lv_obj_set_style_text_font(cz_label, info.font, 0);
    lv_obj_set_width(cz_label, 310);
    lv_obj_align_to(cz_label, ta1, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 0);
}

/*Set in lv_conf.h as `LV_TICK_CUSTOM_SYS_TIME_EXPR`*/
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}
