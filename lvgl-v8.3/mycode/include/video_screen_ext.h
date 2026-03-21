#ifndef VIDEO_SCREEN_EXT_H
#define VIDEO_SCREEN_EXT_H

/**
 * 在 ui_init() 之后、ui_videoScreen 已存在时调用一次：
 * - 底部「播放器」按钮条（播放/暂停/继续/快退/快进/返回）
 * - 顶部说明；隐藏 SquareLine 的 ui_TextArea6；「返回」= 停播并切主界面
 */
void video_screen_setup_controls(void);

#endif
