#include "lvgl/lvgl.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#include "mycode/include/test.h"
#include "demo_ui/ui.h"

#define DISP_BUF_SIZE (4 * 1024 * 1024)

int main(void)
{
   
    lv_init(); //初始化LittlevGL

    fbdev_init();//初始化Linux frame buffer设备

    static lv_color_t buf[DISP_BUF_SIZE];//创建一个用于LittlevGL绘制屏幕内容的小缓冲区
    
    static lv_disp_draw_buf_t disp_buf;//创建一个用于LittlevGL绘制缓冲区的描述符
    
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);//初始化绘制缓冲区描述符

   
    static lv_disp_drv_t disp_drv;//创建一个用于LittlevGL显示驱动的描述符
    lv_disp_drv_init(&disp_drv);//初始化显示驱动描述符
    disp_drv.draw_buf = &disp_buf;//将绘制缓冲区描述符与显示驱动关联
    disp_drv.flush_cb = fbdev_flush;//设置显示驱动的刷新回调函数
    disp_drv.hor_res  = 800;//设置显示驱动的水平分辨率
    disp_drv.ver_res  = 480;//设置显示驱动的垂直分辨率
    lv_disp_drv_register(&disp_drv);//注册显示驱动

    evdev_init();//初始化Linux evdev输入设备驱动
    static lv_indev_drv_t indev_drv_1;//创建一个用于LittlevGL输入设备驱动的描述符
    lv_indev_drv_init(&indev_drv_1); //初始化输入设备驱动描述符
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;//设置输入设备驱动类型为指针类型

    //设置输入设备驱动的读取回调函数为evdev_read
    indev_drv_1.read_cb      = evdev_read;
    lv_indev_t * mouse_indev = lv_indev_drv_register(&indev_drv_1);//注册输入设备驱动并返回输入设备对象指针


    LV_IMG_DECLARE(mouse_cursor_icon);//声明鼠标光标图标图像源
    lv_obj_t * cursor_obj = lv_img_create(lv_scr_act()); //创建一个用于LittlevGL鼠标光标图像对象
    lv_img_set_src(cursor_obj, &mouse_cursor_icon);     //将鼠标光标图标图像源设置为mouse_cursor_icon
    lv_indev_set_cursor(mouse_indev, cursor_obj);       //将鼠标光标图像对象与输入设备驱动关联

 //附加my_code于此
    ui_init();//初始化用户界面

   // 处理LittlevGL任务（无节拍模式）
    while(1) {
        lv_timer_handler();//处理LittlevGL定时器任务
        usleep(5000);
    }

    return 0;
}

   // test();
    // set_style();
    // btn_event_test();
    // test_show_jpg();
    // test_show_chinese3();
    // test_buttonmatrix();
    // test_keyboard();
    // test_pinyin();