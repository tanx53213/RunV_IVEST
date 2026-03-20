#include "lvgl/lvgl.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <sched.h>
#include <signal.h>

#include "mycode/include/test.h"
#include "mycode/include/auth.h"
#include "mycode/include/audio.h"
#include "mycode/include/video.h"
#include "mycode/include/entertainment.h"
#include "mycode/include/gallery.h"
#include "mycode/include/common.h"
#include "mycode/include/boot_animation.h"
#include "mycode/include/thread_manager.h"
#include "mycode/include/media_thread.h"
#include "mycode/include/fileio_thread.h"
#include "mycode/include/business_thread.h"
#include "ui/ui.h"

#define DISP_BUF_SIZE (4 * 1024 * 1024)

// 全局停止标志
volatile sig_atomic_t g_running = 1;

// 设置线程优先级
static void set_thread_priority(pthread_t thread, int policy, int priority, int cpu_core) {
    struct sched_param param;
    
    // 设置调度策略和优先级
    param.sched_priority = priority;
    pthread_setschedparam(thread, policy, &param);
    
    // 注意：CPU亲和性设置暂时注释掉，以避免链接错误
    // 在目标平台上可能需要特定的库支持
    /*
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(cpu_core, &cpuset);
    pthread_setaffinity_np(thread, sizeof(cpu_set_t), &cpuset);
    */
}



int main(void)
{
    // 显示开机动画
    boot_animation_show();
   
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
    // 初始化系统模块
 // ★★★ 添加调试日志 ★★★
 printf("\n========================================\n");
 printf("开始初始化系统模块...\n");
 printf("========================================\n");
 
 // 初始化系统模块
 printf("[INIT] common_init()...\n");
 common_init();
 
 printf("[INIT] auth_init()...\n");
 auth_init();
 
 printf("[INIT] audio_init()...\n");
 audio_init();
 
 printf("[INIT] video_init()...\n");
 video_init();
 
 printf("[INIT] entertainment_init()...\n");
 entertainment_init();  // 这里会打印 "Entertainment module initialized with 4 items"
 
 printf("[INIT] gallery_init()...\n");
 gallery_init();
 
 printf("[INIT] ui_init()...\n");
 ui_init();  // 这里会初始化所有UI屏幕，包括娱乐屏幕
 
 printf("\n========================================\n");
 printf("所有模块初始化完成!\n");
 printf("系统启动成功，进入主循环...\n");
 printf("========================================\n\n");
    
    // 初始化线程管理器
    thread_manager_init();
    
    // 创建工作线程
    pthread_t media_thread, fileio_thread, business_thread;
    
    pthread_create(&media_thread, NULL, media_thread_func, NULL);
    pthread_create(&fileio_thread, NULL, fileio_thread_func, NULL);
    pthread_create(&business_thread, NULL, business_thread_func, NULL);
    
    // 设置线程优先级
    set_thread_priority(pthread_self(), SCHED_FIFO, 90, 0);       // GUI线程
    set_thread_priority(media_thread, SCHED_FIFO, 80, 1);         // 媒体线程
    set_thread_priority(fileio_thread, SCHED_OTHER, 0, 3);        // 文件线程
    set_thread_priority(business_thread, SCHED_OTHER, 0, 3);      // 业务线程

   // 处理LittlevGL任务（无节拍模式）
    while(g_running) {
        lv_timer_handler();//处理LittlevGL定时器任务
        usleep(5000);  // 5ms, 保证 200fps
    }
    
    // 等待线程退出
    pthread_join(media_thread, NULL);
    pthread_join(fileio_thread, NULL);
    pthread_join(business_thread, NULL);
    
    // 清理资源
    video_cleanup();
    thread_manager_deinit();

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

// 自定义 tick 获取函数
uint32_t custom_tick_get(void) {
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        start_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
    }
    
    struct timeval tv;
    gettimeofday(&tv, NULL);
    uint64_t now_ms = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
    return (uint32_t)(now_ms - start_ms);
}