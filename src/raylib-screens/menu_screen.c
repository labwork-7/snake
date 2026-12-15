#include <math.h>
#include <raylib.h>
#include <stdio.h>
#include "menu_screen.h"

#define SPEED_COUNT 3

static const double SPEED_VALUES[SPEED_COUNT] = { 3.0, 5.0, 10.0 };
static const char  *SPEED_LABELS[SPEED_COUNT] = { "SLOW", "NORMAL", "FAST" };

static int get_speed_index(double speed){
    int best = 1;
    double best_diff = fabs(speed - SPEED_VALUES[1]);
    for (int i = 0; i < SPEED_COUNT; i++){
        double diff = fabs(speed - SPEED_VALUES[i]);
        if (diff < best_diff){
            best_diff = diff;
            best = i;
        }
    }
    return best;
}

static Rectangle get_speed_button_rect(int idx){
    const float btn_w = 130.0f;
    const float btn_h = 48.0f;
    const float gap = 16.0f;
    const float total_w = SPEED_COUNT * btn_w + (SPEED_COUNT - 1) * gap;
    const float start_x = (GetScreenWidth() - total_w) / 2.0f;
    const float y = GetScreenHeight() / 2.0f - 40.0f;

    return (Rectangle){
        start_x + idx * (btn_w + gap),
        y,
        btn_w,
        btn_h
    };
}

static Rectangle get_start_button_rect(void){
    const float btn_w = 220.0f;
    const float btn_h = 60.0f;
    return (Rectangle){
        (GetScreenWidth()  - btn_w) / 2.0f,
        GetScreenHeight() / 2.0f + 55.0f,
        btn_w,
        btn_h
    };
}

int raylib_check_menu_button_pressed(Settings *settings){
    Vector2 mouse = GetMousePosition();
    int cur = get_speed_index(settings->speed);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        for (int i = 0; i < SPEED_COUNT; i++){
            if (CheckCollisionPointRec(mouse, get_speed_button_rect(i))){
                settings->speed = SPEED_VALUES[i];
                return 0;
            }
        }
        if (CheckCollisionPointRec(mouse, get_start_button_rect())){
            return 1;
        }
    }

    if (IsKeyPressed(KEY_LEFT) && cur > 0){
        settings->speed = SPEED_VALUES[cur - 1];
    } else if (IsKeyPressed(KEY_RIGHT) && cur < SPEED_COUNT - 1){
        settings->speed = SPEED_VALUES[cur + 1];
    } else if (IsKeyPressed(KEY_ONE)){
        settings->speed = SPEED_VALUES[0];
    } else if (IsKeyPressed(KEY_TWO)){
        settings->speed = SPEED_VALUES[1];
    } else if (IsKeyPressed(KEY_THREE)){
        settings->speed = SPEED_VALUES[2];
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)){
        return 1;
    }

    return 0;
}

void raylib_draw_menu_screen(Settings settings, int best_score){
    const int sw = GetScreenWidth();
    const int sh = GetScreenHeight();
    Vector2 mouse = GetMousePosition();

    const char *title = "SNAKE";
    const int title_size = 60;
    int title_w = MeasureText(title, title_size);
    DrawText(title, sw / 2 - title_w / 2, sh / 2 - 165, title_size, DARKGREEN);

    const char *speed_title = "SPEED";
    const int speed_title_size = 22;
    int speed_title_w = MeasureText(speed_title, speed_title_size);
    DrawText(speed_title, sw / 2 - speed_title_w / 2, sh / 2 - 75, speed_title_size, DARKGRAY);

    int selected = get_speed_index(settings.speed);
    for (int i = 0; i < SPEED_COUNT; i++){
        Rectangle r = get_speed_button_rect(i);
        bool is_sel = (i == selected);
        bool hovered = CheckCollisionPointRec(mouse, r);

        Color bg = is_sel ? DARKGREEN : (hovered ? GREEN : LIGHTGRAY);
        Color fg = (is_sel || hovered) ? RAYWHITE : BLACK;

        DrawRectangleRec(r, bg);
        DrawRectangleLinesEx(r, is_sel ? 3.0f : 1.5f, BLACK);

        const int font_size = 22;
        int tw = MeasureText(SPEED_LABELS[i], font_size);
        int tx = (int)(r.x + (r.width  - tw) / 2.0f);
        int ty = (int)(r.y + (r.height - font_size) / 2.0f);
        DrawText(SPEED_LABELS[i], tx, ty, font_size, fg);
    }

    Rectangle btn = get_start_button_rect();
    bool hovered = CheckCollisionPointRec(mouse, btn);

    DrawRectangleRec(btn, hovered ? GREEN : DARKGREEN);
    DrawRectangleLinesEx(btn, 2.0f, BLACK);

    const char *label = "START";
    const int label_size = 28;
    int label_w = MeasureText(label, label_size);
    int label_x = (int)(btn.x + (btn.width  - label_w) / 2.0f);
    int label_y = (int)(btn.y + (btn.height - label_size) / 2.0f);
    DrawText(label, label_x, label_y, label_size, RAYWHITE);

    char best_buf[32];
    snprintf(best_buf, sizeof best_buf, "BEST SCORE: %d", best_score);
    const int best_size = 22;
    int best_w = MeasureText(best_buf, best_size);
    DrawText(best_buf, sw / 2 - best_w / 2, sh / 2 + 140, best_size, DARKGRAY);
}
