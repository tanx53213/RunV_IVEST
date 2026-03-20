/******************************
 *      @name   boot_animation.h
 *      @brief  开机动画头文件，定义相关函数和常量
 *      @date   2026/02/03
 *      @author Trae AI
 *      @note
 *          1. 实现开机动画功能，使用BMP图像编解码技术
 *          2. 支持显示指定路径下的BMP格式图像序列
 *          3. 与主程序解耦，提供独立的函数接口
 ******************************/

#ifndef BOOT_ANIMATION_H
#define BOOT_ANIMATION_H

#include <stdbool.h>
#include <stdint.h>

// 常量定义
#define LCD_DEV     "/dev/fb0"
#define MMAP_SIZE   (800 * 480 * 4)  // 800x480分辨率，每个像素4字节
#define BOOT_ANIM_PATH "./mycode/data/RunV_OpBoot_Anim/runv%d.bmp"
#define FPS 24  // 帧率
#define FRAME_DELAY_US (1000000 / FPS)  // 每帧延迟时间（微秒）
#define MAX_FRAMES 104  // 最大帧数（1-104）

// 函数声明

/**
 * @brief  打开LCD设备并进行内存映射
 * @return LCD内存映射的起始地址，失败返回NULL
 */
unsigned int *boot_animation_init_lcd(void);

/**
 * @brief  关闭LCD设备并释放内存映射
 * @param  lcd_mp: LCD内存映射的起始地址
 */
void boot_animation_deinit_lcd(unsigned int *lcd_mp);

/**
 * @brief  BMP格式图像的解码接口，会把解码图像显示在LCD上
 * @param  bmp_path: 待解码的bmp图像的路径
 * @param  lcd_mp: LCD内存映射的起始地址
 * @return 解码成功返回true，失败返回false
 */
bool boot_animation_decode_bmp(const char *bmp_path, unsigned int *lcd_mp);

/**
 * @brief  显示开机动画
 * @return 成功返回true，失败返回false
 */
bool boot_animation_show(void);

#endif /* BOOT_ANIMATION_H */
