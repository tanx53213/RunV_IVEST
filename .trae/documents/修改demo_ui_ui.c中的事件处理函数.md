# 修改demo_ui/ui.c中的事件处理函数

## 问题分析
当点击车载娱乐系统界面的功能按钮时，系统执行的是demo_ui/ui.c中的测试逻辑，而不是mycode目录下的真正功能逻辑。这导致只显示测试消息（如"Gallery Module"标题和"Gallery module activated. Showing test image."），而不是进入真正的功能界面。

## 修改计划

### 1. 修改ui_event_AudioButton函数（第341-355行）
- 删除测试逻辑和消息框
- 替换为调用mycode目录下的真正音频功能

### 2. 修改ui_event_VideoButton函数（第357-371行）
- 删除测试逻辑和消息框
- 替换为调用mycode目录下的真正视频功能

### 3. 保留ui_event_EntertainmentButton函数（第373-380行）
- 该函数已经正确调用了entertainment_show_game_selection()，不需要修改

### 4. 修改ui_event_GalleryButton函数（第382-396行）
- 删除测试逻辑和消息框
- 替换为调用mycode目录下的真正图库功能，特别是gallery_show_ui()函数

## 修改目标
确保点击功能按钮时，系统执行的是mycode目录下的真正功能逻辑，而不是测试逻辑，从而进入正确的功能界面。