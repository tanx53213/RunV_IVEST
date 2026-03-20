# Makefile for Snake Game on 6818 Board
# 支持触控输入和键盘输入双重控制方式
# 触控控制: 在屏幕上滑动手指来控制蛇的方向
# 键盘控制: 使用方向键控制蛇的移动
# 使用LVGL V8.3图形库

# 编译器配置
CC = gcc
ARM_CC = arm-linux-gnueabihf-gcc

# LVGL路径配置
LVGL_DIR = ../lvgl-v8.3
LVGL_INC = -I$(LVGL_DIR) -I$(LVGL_DIR)/lvgl/src -I$(LVGL_DIR)/lv_drivers

# LVGL核心源文件
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_disp.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_group.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_indev.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_indev_scroll.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_class.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_draw.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_pos.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_scroll.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_style.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_style_gen.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_tree.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_event.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_refr.c
LVGL_CORE_SRCS += $(LVGL_DIR)/lvgl/src/core/lv_theme.c

# 绘制相关文件
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_arc.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_img.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_label.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_line.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_mask.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_rect.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_transform.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_layer.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_triangle.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_buf.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_cache.c
LVGL_DRAW_SRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_decoder.c

# 软件渲染器
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_arc.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_blend.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_dither.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_gradient.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_img.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_letter.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_line.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_polygon.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_rect.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_transform.c
LVGL_SW_SRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_layer.c

# 字体相关文件
LVGL_FONT_SRCS += $(LVGL_DIR)/lvgl/src/font/lv_font.c
LVGL_FONT_SRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_fmt_txt.c
LVGL_FONT_SRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_loader.c
LVGL_FONT_SRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_montserrat_14.c
LVGL_FONT_SRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_simsun_16_cjk.c

# 其他核心文件
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_disp.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_indev.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_tick.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_anim.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_anim_timeline.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_area.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_async.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_bidi.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_color.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_fs.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_gc.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_ll.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_log.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_lru.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_math.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_mem.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_printf.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_style.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_style_gen.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_timer.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_tlsf.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_txt.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_txt_ap.c
LVGL_OTHER_SRCS += $(LVGL_DIR)/lvgl/src/misc/lv_utils.c

# 布局文件
LVGL_LAYOUT_SRCS += $(LVGL_DIR)/lvgl/src/extra/layouts/flex/lv_flex.c
LVGL_LAYOUT_SRCS += $(LVGL_DIR)/lvgl/src/extra/layouts/grid/lv_grid.c

# 主题文件
LVGL_THEME_SRCS += $(LVGL_DIR)/lvgl/src/extra/themes/basic/lv_theme_basic.c
LVGL_THEME_SRCS += $(LVGL_DIR)/lvgl/src/extra/themes/default/lv_theme_default.c

# 工具库
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/png/lv_png.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/png/lodepng.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/freetype/lv_freetype.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/sjpg/lv_sjpg.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/sjpg/tjpgd.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/gif/lv_gif.c
LVGL_UTIL_SRCS += $(LVGL_DIR)/lvgl/src/extra/libs/gif/gifdec.c

# IME 拼音输入法
LVGL_IME_SRCS += $(LVGL_DIR)/lvgl/src/extra/others/ime/lv_ime_pinyin.c

# 小部件
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_arc.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_bar.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_btn.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_btnmatrix.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_canvas.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_checkbox.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_dropdown.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_img.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_label.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_line.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_roller.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_slider.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_switch.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_table.c
LVGL_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_textarea.c

# 额外核心文件
LVGL_EXTRA_SRCS += $(LVGL_DIR)/lvgl/src/extra/lv_extra.c

# 额外小部件
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/animimg/lv_animimg.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar_header_arrow.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar_header_dropdown.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/chart/lv_chart.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/colorwheel/lv_colorwheel.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/imgbtn/lv_imgbtn.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/keyboard/lv_keyboard.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/led/lv_led.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/list/lv_list.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/menu/lv_menu.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/meter/lv_meter.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/msgbox/lv_msgbox.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/span/lv_span.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/spinbox/lv_spinbox.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/spinner/lv_spinner.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/tabview/lv_tabview.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/tileview/lv_tileview.c
LVGL_EXTRA_WIDGETS_SRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/win/lv_win.c

# 驱动文件
LVGL_DRIVER_SRCS += $(LVGL_DIR)/lv_drivers/display/fbdev.c
LVGL_DRIVER_SRCS += $(LVGL_DIR)/lv_drivers/indev/evdev.c

# 合并所有LVGL源文件
LVGL_SRCS = $(LVGL_CORE_SRCS) $(LVGL_DRAW_SRCS) $(LVGL_SW_SRCS) $(LVGL_FONT_SRCS) $(LVGL_OTHER_SRCS) $(LVGL_LAYOUT_SRCS) $(LVGL_THEME_SRCS) $(LVGL_UTIL_SRCS) $(LVGL_IME_SRCS) $(LVGL_WIDGETS_SRCS) $(LVGL_EXTRA_SRCS) $(LVGL_EXTRA_WIDGETS_SRCS) $(LVGL_DRIVER_SRCS)

# 编译选项
CFLAGS = -Wall -O2 $(LVGL_INC)
LIBS = -ldl -lm

# 目标文件
#TARGET = snake_game
TARGET = SnakeGame
ARM_TARGET = SnakeGame_arm

# 源文件
SRC = SnakeGame.c

# 默认目标
all: $(TARGET)

# 编译本地版本
$(TARGET): $(SRC) $(LVGL_SRCS)
	@echo "正在编译本地版本..."
	$(CC) $(CFLAGS) $(SRC) $(LVGL_SRCS) -o $(TARGET) $(LIBS)
	@echo "编译完成: $(TARGET)"

# 编译ARM版本(交叉编译)
arm: $(SRC) $(LVGL_SRCS)
	@echo "正在交叉编译ARM版本..."
	$(ARM_CC) $(CFLAGS) $(SRC) $(LVGL_SRCS) -o $(ARM_TARGET) $(LIBS)
	@echo "编译完成: $(ARM_TARGET)"

# 运行游戏
run: $(TARGET)
	@echo "启动游戏..."
	./$(TARGET)

# 安装到系统
install: $(TARGET)
	@echo "安装游戏到 /usr/local/bin..."
	sudo cp $(TARGET) /usr/local/bin/
	@echo "安装完成"

# 卸载
uninstall:
	@echo "卸载游戏..."
	sudo rm -f /usr/local/bin/$(TARGET)
	@echo "卸载完成"

# 清理编译文件
clean:
	@echo "清理编译文件..."
	rm -f $(TARGET) $(ARM_TARGET)
	rm -f *.o
	@echo "清理完成"

# 清理游戏数据
clean-data:
	@echo "清理游戏数据..."
	rm -f /tmp/snake_save.dat*
	@echo "数据清理完成"

# 完全清理
distclean: clean clean-data
	@echo "完全清理完成"

# 调试编译
debug: CFLAGS += -g -DDEBUG
debug: clean $(TARGET)
	@echo "调试版本编译完成"

# 检查依赖
check-deps:
	@echo "检查LVGL库..."
	@if [ -d "$(LVGL_DIR)" ]; then echo "✓ LVGL目录存在"; else echo "✗ LVGL目录不存在,请检查路径配置"; fi

# 显示帮助
help:
	@echo "可用的make目标:"
	@echo "  make          - 编译本地版本"
	@echo "  make arm      - 交叉编译ARM版本"
	@echo "  make run      - 编译并运行游戏"
	@echo "  make install  - 安装到系统"
	@echo "  make uninstall- 从系统卸载"
	@echo "  make clean    - 清理编译文件"
	@echo "  make clean-data - 清理游戏数据"
	@echo "  make distclean - 完全清理"
	@echo "  make debug    - 编译调试版本"
	@echo "  make check-deps - 检查依赖库"
	@echo "  make help     - 显示此帮助信息"

.PHONY: all arm run install uninstall clean clean-data distclean debug check-deps help
