#include <raylib.h>
#include "menu_screen.h"

static Rectangle get_start_button_rect(void){
    const float btn_w = 220.0f;
    const float btn_h = 60.0f;
    return (Rectangle){
        (GetScreenWidth()  - btn_w) / 2.0f,
        (GetScreenHeight() - btn_h) / 2.0f + 30.0f,
        btn_w,
        btn_h
    };
}

int raylib_check_menu_button_pressed(){
    Rectangle btn = get_start_button_rect();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(GetMousePosition(), btn)) {
        return 1;
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        return 1;
    }
    return 0;
}

void raylib_draw_menu_screen(){
    const int sw = GetScreenWidth();
    const int sh = GetScreenHeight();

    const char *title = "SNAKE";
    const int title_size = 60;
    int title_w = MeasureText(title, title_size);
    DrawText(title, sw / 2 - title_w / 2, sh / 2 - 110, title_size, DARKGREEN);

    Rectangle btn = get_start_button_rect();
    bool hovered = CheckCollisionPointRec(GetMousePosition(), btn);

    DrawRectangleRec(btn, hovered ? GREEN : DARKGREEN);
    DrawRectangleLinesEx(btn, 2.0f, BLACK);

    const char *label = "START";
    const int label_size = 28;
    int label_w = MeasureText(label, label_size);
    int label_x = (int)(btn.x + (btn.width  - label_w) / 2.0f);
    int label_y = (int)(btn.y + (btn.height - label_size) / 2.0f);
    DrawText(label, label_x, label_y, label_size, RAYWHITE);
}
