#include "font_manager.h"
#include <stdio.h>

/* 字体信息结构体和样式全局变量 */
static lv_ft_info_t info;
static lv_style_t style;

void set_font(void)
{
    /* FreeType 使用 C 标准文件系统 */
    info.name = "./MicrosoftYaHeiUILight-02.ttf";          // 字体文件路径
    info.weight = 36;                     // 字号大小
    info.style = FT_FONT_STYLE_NORMAL;    // 正常样式
    info.mem = NULL;                      // 不使用内存字体

    /* 初始化 FreeType 字体 */
    if (!lv_ft_font_init(&info)) {
        LV_LOG_ERROR("FreeType font init failed.");
        printf("[FontManager] Warning: Font initialization failed, font file may not exist\n");
        // 如果字体初始化失败，info.font 会是 NULL，不要设置到 style 中
        info.font = NULL;
    }

    /* 初始化并配置文本样式 */
    lv_style_init(&style);
    // 只有当字体初始化成功时才设置字体
    if (info.font != NULL) {
        lv_style_set_text_font(&style, info.font);
        lv_style_set_text_align(&style, LV_TEXT_ALIGN_CENTER);
        printf("[FontManager] Font initialized successfully: %p\n", info.font);
    } else {
        printf("[FontManager] Font not available, style will not contain font\n");
        // 不设置字体，只设置对齐方式
        lv_style_set_text_align(&style, LV_TEXT_ALIGN_CENTER);
    }
}

lv_style_t *get_font_style(void)
{
    return &style;
}

lv_font_t *get_font(void)
{
    return info.font;
}
