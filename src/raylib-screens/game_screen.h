#pragma once

#include "datatypes.h"

void raylib_load_game_textures(void);
void raylib_unload_game_textures(void);
void raylib_draw_game_screen(Grid *map, const Snake *snake, GameState state, int best_score);
