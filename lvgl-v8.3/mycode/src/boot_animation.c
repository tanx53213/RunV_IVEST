/******************************
 *      @name   boot_animation.c
 *      @brief  开机动画实现文件，使用BMP图像编解码技术实现动画效果
 *      @date   2026/02/03
 *      @author Trae AI
 *      @note
 *          1. ARM平台搭载的是Linux系统，采用面向对象的思想“一切皆文件”，BMP图像属于规则文件
 *          2. BMP图像由2部分组成：图像属性54字节(14字节的文件头+40字节的信息头) + 图像的颜色分量
 *          3. 只打算在LCD上显示固定大小的BMP图像，打开BMP图像之后可以选择把文件光标向后偏移54字节
 *          4. 对于BMP图像采用的是小端存储，所以BMP图像的每个像素点在文件中都是以BGR的顺序存储
 *          5. BMP图像的像素点的存储顺序是从下到上，从左到右
 *          6. LCD屏的像素点采用的是ARGB格式存储，所以BMP像素点BGR进行转换  B | G<<8 | R<<16
 *          7. 由于是在ARM开发板的LCD上显示BMP，所以BMP图像是需要下载到ARM开发板
 *          8. 如果想要实现开机动画的效果，则需要若干帧BMP图像，图像的命名0.bmp ~ 81.bmp
 *          9. 确保FPS>=24HZ 所以调用usleep 以微妙为单位  1ms = 1000us
 ******************************/

#include "boot_animation.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>


/**
 * @brief  打开LCD设备并进行内存映射
 * @return LCD内存映射的起始地址，失败返回NULL
 */
unsigned int *boot_animation_init_lcd(void)
{
    int lcd_fd;
    unsigned int *lcd_mp;

    // 打开LCD设备
    lcd_fd = open(LCD_DEV, O_RDWR);
    if (lcd_fd == -1)
    {
        fprintf(stderr, "open lcd error, errno = %d, %s\n", errno, strerror(errno));
        return NULL;
    }

    // 进行内存映射
    lcd_mp = (unsigned int *)mmap(
        NULL,
        MMAP_SIZE,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        lcd_fd,
        0
    );

    // 关闭文件描述符，内存映射仍然有效
    close(lcd_fd);

    if (lcd_mp == MAP_FAILED)
    {
        fprintf(stderr, "mmap for lcd error, errno = %d, %s\n", errno, strerror(errno));
        return NULL;
    }

    return lcd_mp;
}

/**
 * @brief  关闭LCD设备并释放内存映射
 * @param  lcd_mp: LCD内存映射的起始地址
 */
void boot_animation_deinit_lcd(unsigned int *lcd_mp)
{
    if (lcd_mp != NULL)
    {
        munmap(lcd_mp, MMAP_SIZE);
    }
}

/**
 * @brief  BMP格式图像的解码接口，会把解码图像显示在LCD上
 * @param  bmp_path: 待解码的bmp图像的路径
 * @param  lcd_mp: LCD内存映射的起始地址
 * @return 解码成功返回true，失败返回false
 */
bool boot_animation_decode_bmp(const char *bmp_path, unsigned int *lcd_mp)
{
    // 打开BMP图像  以二进制只读的方式打开 "rb"
    FILE *bmp_fp = fopen(bmp_path, "rb");

    if (NULL == bmp_fp)
    {
        fprintf(stderr, "fopen [%s] error, errno=%d, %s\n", bmp_path, errno, strerror(errno));
        return false;
    }

    // 由于不需要读取图像的属性信息，所以把文件的位置指示器进行设置，向后偏移54字节
    fseek(bmp_fp, 54, SEEK_SET);

    // 循环从BMP图像中读取一行数据并转化为ARGB格式，写入到LCD对应的像素点
    char bufline[800 * 3] = {0}; // 用于存储一行像素点的颜色分量

    for (size_t y = 0; y < 480; y++)
    {
        // 读取BMP图像的一行数据
        fread(bufline, 800 * 3, 1, bmp_fp);

        // BMP图片的像素点是24bit色深，所以应该把bufline中存储的颜色分量以3个字节为一组,循环处理
        for (size_t x = 0; x < 800; x++)
        {
            int data = 0; // 用于存储转换之后的像素点

            // BMP是小端存储，所以3个字节的颜色分量的顺序是BGR,需要转换为LCD像素点的存储格式ARGB
            data |= bufline[3 * x + 0];     // B 蓝色分量
            data |= bufline[3 * x + 1] << 8;  // G 绿色分量
            data |= bufline[3 * x + 2] << 16; // R 红色分量

            // 把转换之后的像素点的颜色分量写入到LCD的映射内存，从下向上，从左向右的顺序
            *(lcd_mp + (800 * (479 - y)) + x) = data;
        }
    }

    // 关闭文件
    fclose(bmp_fp);

    return true;
}

/**
 * @brief  显示开机动画
 * @return 成功返回true，失败返回false
 */
bool boot_animation_show(void)
{
    char bmp_path[256] = {0}; // 用于存储转换好的图像路径
    unsigned int *lcd_mp = NULL;
    bool result = false;

    // 1. 初始化LCD
    lcd_mp = boot_animation_init_lcd();
    if (lcd_mp == NULL)
    {
        fprintf(stderr, "Failed to initialize LCD\n");
        return false;
    }

    // 2. 在LCD显示开机动画
    for (size_t i = 1; i <= MAX_FRAMES; i++)
    {
        // 构造图像路径
        sprintf(bmp_path, BOOT_ANIM_PATH, i);
        
        // 显示图像
        if (!boot_animation_decode_bmp(bmp_path, lcd_mp))
        {
            fprintf(stderr, "Failed to decode frame %zu\n", i);
            goto cleanup;
        }
        
        // 控制帧率
        usleep(FRAME_DELAY_US);
    }

    result = true;

cleanup:
    // 3. 清理资源
    boot_animation_deinit_lcd(lcd_mp);

    return result;
}
