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
        DrawText("GAME OVER - press any key", 150, 280, 30, MAROON);
    }
}