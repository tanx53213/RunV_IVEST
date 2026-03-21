#include "lvgl/lvgl.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <sched.h>
#include <signal.h>

#include "mycode/include/test.h"
#include "mycode/include/auth.h"
#include "mycode/include/controller.h"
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

    evdev_init();//初始化 Linux evdev（默认设备见 lv_drv_conf.h 里 EVDEV_NAME，常为 /dev/input/event0）
    /* 若触摸屏不是 event0，可在板子上运行前指定： export LV_EVDEV=/dev/input/event1 */
    {
        const char *ev = getenv("LV_EVDEV");
        if (ev && ev[0]) {
            if (!evdev_set_file((char *)ev))
                fprintf(stderr, "[INDEV] 警告: 无法打开 LV_EVDEV=%s，仍使用 evdev_init 默认设备\n", ev);
            else
                printf("[INDEV] 使用触摸/指针设备: %s\n", ev);
        }
    }
    if (!evdev_is_open()) {
        fprintf(stderr,
                "[INDEV] 致命: 未能打开 evdev 设备（默认见 lv_drv_conf.h 的 EVDEV_NAME）。"
                "触摸将无效。请确认节点存在、有读权限，或 export LV_EVDEV=/dev/input/eventX 后重试。\n");
    } else {
        printf("[INDEV] evdev 已打开；若光标仍不动，多半是 event0 不是触摸屏，请用 evtest 核对 ABS_X/ABS_Y。\n");
    }

    static lv_indev_drv_t indev_drv_1;//创建一个用于LittlevGL输入设备驱动的描述符
    lv_indev_drv_init(&indev_drv_1); //初始化输入设备驱动描述符
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;//设置输入设备驱动类型为指针类型
    indev_drv_1.disp = lv_disp_get_default(); /* 与 framebuffer 显示关联，供坐标映射 */

    //设置输入设备驱动的读取回调函数为evdev_read
    indev_drv_1.read_cb      = evdev_read;
    lv_indev_t * mouse_indev = lv_indev_drv_register(&indev_drv_1);//注册输入设备驱动并返回输入设备对象指针
    if (mouse_indev == NULL) {
        fprintf(stderr, "[INDEV] lv_indev_drv_register 失败（无 display？），指针输入不可用。\n");
    }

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
 
 printf("[INIT] video_init()...\n");
 video_init();
 
 printf("[INIT] entertainment_init()...\n");
 entertainment_init();  // 这里会打印 "Entertainment module initialized with 4 items"
 
 printf("[INIT] gallery_init()...\n");
 gallery_init();
 
 printf("[INIT] ui_init()...\n");
 ui_init();  // 内部会 lv_disp_load_scr(login)，换掉启动时的默认屏

    /* 鼠标/触摸光标：必须在 ui_init() 之后创建。
     * 若在 ui_init 前用 lv_scr_act() 创建，对象挂在「旧默认屏」上，load_scr 后该屏不再显示，
     * 光标会看不见或表现像「没载入」；坐标仍由 evdev_read 决定，与图片是否链接进程序无关
     * （mouse_cursor_icon 在 mouse_cursor_icon.c 里静态编译进 demo，不是运行时读文件）。 */
    LV_IMG_DECLARE(mouse_cursor_icon);
    lv_obj_t * cursor_obj = lv_img_create(lv_layer_top());
    lv_obj_clear_flag(cursor_obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_img_set_src(cursor_obj, &mouse_cursor_icon);
    if (mouse_indev)
        lv_indev_set_cursor(mouse_indev, cursor_obj);

 printf("[INIT] ui_events_init()...\n");
 ui_events_init();  // 这里注册 controllerScreen 的 LED/蜂鸣器/温湿度逻辑
 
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