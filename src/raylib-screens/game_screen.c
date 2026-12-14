#include <raylib.h>
#include <stdio.h>
#include "game_screen.h"

void raylib_draw_game_screen(Grid *map, GameState state){
    int cw = GetScreenWidth()  / map->size.x;
    int ch = GetScreenHeight() / map->size.y;

    for (int y = 0; y < map->size.y; y++){
        for (int x = 0; x < map->size.x; x++){
            Color c = ((x + y) % 2) ? LIGHTGRAY : RAYWHITE;
            int v = map->values[y][x];
            if (v == 1) c = DARKGREEN;
            else if (v == 2) c = RED;
            DrawRectangle(x * cw, y * ch, cw, ch, c);
        }
    }

    char buf[32];
    snprintf(buf, sizeof buf, "Score: %d", state.score);
    DrawText(buf, 10, 10, 20, BLACK);

    if (state.mode == 3){
        const char *text = "GAME OVER - press any key";
        const int font_size = 30;
        int text_w = MeasureText(text, font_size);
        DrawText(text, GetScreenWidth() / 2 - text_w / 2,
                 GetScreenHeight() / 2 - font_size / 2, font_size, MAROON);
    }
}