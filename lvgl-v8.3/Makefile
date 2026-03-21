#
# Makefile
#
CC = arm-linux-gcc
LVGL_DIR_NAME ?= lvgl
LVGL_DIR ?= ${shell pwd}

CFLAGS ?= -O3 -g0 -I$(LVGL_DIR)/ -I$(LVGL_DIR)/mycode/include/ -I$(LVGL_DIR)/ui/ -I/freetype-2.13.3/include/ -Wall -Wshadow -Wundef -Wmissing-prototypes -Wno-discarded-qualifiers -Wall -Wextra -Wno-unused-function -Wno-error=strict-prototypes -Wpointer-arith -fno-strict-aliasing -Wno-error=cpp -Wuninitialized -Wmaybe-uninitialized -Wno-unused-parameter -Wno-missing-field-initializers -Wtype-limits -Wsizeof-pointer-memaccess -Wno-format-nonliteral -Wno-cast-qual -Wunreachable-code -Wno-switch-default -Wreturn-type -Wmultichar -Wformat-security -Wno-ignored-qualifiers -Wno-error=pedantic -Wno-sign-compare -Wno-error=missing-prototypes -Wdouble-promotion -Wclobbered -Wdeprecated -Wempty-body -Wtype-limits -Wstack-usage=2048 -Wno-unused-value -Wno-unused-parameter -Wno-missing-field-initializers -Wuninitialized -Wmaybe-uninitialized -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers -Wtype-limits -Wsizeof-pointer-memaccess -Wno-format-nonliteral -Wpointer-arith -Wno-cast-qual -Wmissing-prototypes -Wunreachable-code -Wno-switch-default -Wreturn-type -Wmultichar -Wno-discarded-qualifiers -Wformat-security -Wno-ignored-qualifiers -Wno-sign-compare -pthread
LDFLAGS = -lm -L/freetype-2.13.3/build/ -lfreetype -pthread
BIN = demo

#Collect the files to compile
MAINSRC = ./main.c

# 核心LVGL文件 (直接指定路径)
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_disp.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_group.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_indev.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_indev_scroll.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_class.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_draw.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_pos.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_scroll.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_style.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_style_gen.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_obj_tree.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_event.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_refr.c
CSRCS += $(LVGL_DIR)/lvgl/src/core/lv_theme.c

# 绘制相关文件
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_arc.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_img.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_label.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_line.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_mask.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_rect.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_transform.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_layer.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_draw_triangle.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_buf.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_cache.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/lv_img_decoder.c

# 软件渲染器
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_arc.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_blend.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_dither.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_gradient.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_img.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_letter.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_line.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_polygon.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_rect.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_transform.c
CSRCS += $(LVGL_DIR)/lvgl/src/draw/sw/lv_draw_sw_layer.c

# 字体相关文件
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font.c
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_fmt_txt.c
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_loader.c
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_montserrat_14.c
# ui_controllerScreen 等界面使用 &lv_font_montserrat_18
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_montserrat_18.c
CSRCS += $(LVGL_DIR)/lvgl/src/font/lv_font_simsun_16_cjk.c

# 其他核心文件
CSRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_disp.c
CSRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_indev.c
CSRCS += $(LVGL_DIR)/lvgl/src/hal/lv_hal_tick.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_anim.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_anim_timeline.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_area.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_async.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_bidi.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_color.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_fs.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_gc.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_ll.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_log.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_lru.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_math.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_mem.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_printf.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_style.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_style_gen.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_timer.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_tlsf.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_txt.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_txt_ap.c
CSRCS += $(LVGL_DIR)/lvgl/src/misc/lv_utils.c

# 布局文件
CSRCS += $(LVGL_DIR)/lvgl/src/extra/layouts/flex/lv_flex.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/layouts/grid/lv_grid.c

# 主题文件
CSRCS += $(LVGL_DIR)/lvgl/src/extra/themes/basic/lv_theme_basic.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/themes/default/lv_theme_default.c

# 工具库
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/png/lv_png.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/png/lodepng.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/freetype/lv_freetype.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/sjpg/lv_sjpg.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/sjpg/tjpgd.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/gif/lv_gif.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/libs/gif/gifdec.c

# IME 拼音输入法
CSRCS += $(LVGL_DIR)/lvgl/src/extra/others/ime/lv_ime_pinyin.c

# 小部件
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_arc.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_bar.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_btn.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_btnmatrix.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_canvas.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_checkbox.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_dropdown.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_img.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_label.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_line.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_roller.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_slider.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_switch.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_table.c
CSRCS += $(LVGL_DIR)/lvgl/src/widgets/lv_textarea.c

# 额外核心文件
CSRCS += $(LVGL_DIR)/lvgl/src/extra/lv_extra.c

# 额外小部件
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/animimg/lv_animimg.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar_header_arrow.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/calendar/lv_calendar_header_dropdown.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/chart/lv_chart.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/colorwheel/lv_colorwheel.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/imgbtn/lv_imgbtn.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/keyboard/lv_keyboard.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/led/lv_led.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/list/lv_list.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/menu/lv_menu.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/meter/lv_meter.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/msgbox/lv_msgbox.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/span/lv_span.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/spinbox/lv_spinbox.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/spinner/lv_spinner.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/tabview/lv_tabview.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/tileview/lv_tileview.c
CSRCS += $(LVGL_DIR)/lvgl/src/extra/widgets/win/lv_win.c

# 驱动文件
CSRCS += $(LVGL_DIR)/lv_drivers/display/fbdev.c
CSRCS += $(LVGL_DIR)/lv_drivers/indev/evdev.c

# 项目文件
CSRCS += $(LVGL_DIR)/mouse_cursor_icon.c
CSRCS += $(shell find $(LVGL_DIR)/mycode/ -name "*.c") 
# 新 UI 源文件
CSRCS += $(LVGL_DIR)/ui/ui.c
CSRCS += $(LVGL_DIR)/ui/ui_events.c
CSRCS += $(LVGL_DIR)/ui/ui_helpers.c
CSRCS += $(shell find $(LVGL_DIR)/ui/screens/ -name "*.c")
CSRCS += $(shell find $(LVGL_DIR)/ui/images/ -name "*.c")
CSRCS += $(shell find $(LVGL_DIR)/ui/fonts/ -name "*.c")
CSRCS += $(shell find $(LVGL_DIR)/ui/components/ -name "*.c") 

OBJEXT ?= .o

AOBJS = $(ASRCS:.S=$(OBJEXT))
COBJS = $(CSRCS:.c=$(OBJEXT))

MAINOBJ = $(MAINSRC:.c=$(OBJEXT))

SRCS = $(ASRCS) $(CSRCS) $(MAINSRC)
OBJS = $(AOBJS) $(COBJS)

## MAINOBJ -> OBJFILES

all: default

%.o: %.c
	@$(CC)  $(CFLAGS) -c $< -o $@
	@echo "CC $<"
    
default: $(AOBJS) $(COBJS) $(MAINOBJ)
	$(CC) -o $(BIN) $(MAINOBJ) $(AOBJS) $(COBJS) $(LDFLAGS)

clean: 
	rm -f $(BIN) $(AOBJS) $(COBJS) $(MAINOBJ)
