SET(SOURCES components/ui_comp_button1.c
    components/ui_comp.c
    screens/ui_MainScreen.c
    screens/ui_Screen2.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_runv0_ui_png.c
    images/ui_img_1940007592.c
    images/ui_img_1428296745.c
    images/ui_img_2089561184.c
    images/ui_img_1517218513.c
    fonts/ui_font_Font1.c
    fonts/ui_font_Font2Simple.c)

add_library(ui ${SOURCES})
