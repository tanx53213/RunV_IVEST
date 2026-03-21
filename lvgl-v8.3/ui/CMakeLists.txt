SET(SOURCES components/ui_comp_button1.c
    components/ui_comp.c
    screens/ui_loginScreen.c
    screens/ui_mainScreen.c
    screens/ui_controllerScreen.c
    screens/ui_videoScreen.c
    screens/ui_entertainmentScreen.c
    screens/ui_registerScreen.c
    screens/ui_galleryScreen.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    ui_events.c
    images/ui_img_runv0_ui_png.c
    images/ui_img_4_png.c
    images/ui_img_1940007592.c
    images/ui_img_102226718.c
    images/ui_img_2089561184.c
    images/ui_img_1517218513.c
    images/ui_img_1_png.c
    images/ui_img_505361653.c
    images/ui_img_761463273.c
    fonts/ui_font_Font1.c
    fonts/ui_font_Font2Simple.c
    fonts/ui_font_Font25addSign.c)

add_library(ui ${SOURCES})
