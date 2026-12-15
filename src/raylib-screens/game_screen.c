#include <raylib.h>
#include <stdbool.h>
#include <stdio.h>
#include "game_screen.h"

static Texture2D head_tex;
static Texture2D tail_tex;
static Texture2D apple_tex;
static Texture2D body_tex[4][4];
static bool textures_loaded = false;

static Vector2d last_single_pos = { -1, -1 };
static int single_dir = 0;
static int last_mode = 0;

static Texture2D load_asset_texture(const char *filename){
    char p0[512], p1[512], p2[512], p3[512];
    const char *app_dir = GetApplicationDirectory();

    snprintf(p0, sizeof p0, "assets/%s", filename);
    snprintf(p1, sizeof p1, "%sassets/%s", app_dir, filename);
    snprintf(p2, sizeof p2, "%s../assets/%s", app_dir, filename);
    snprintf(p3, sizeof p3, "snake/assets/%s", filename);

    const char *candidates[4] = { p0, p1, p2, p3 };
    const char *chosen = NULL;
    for (int i = 0; i < 4; i++){
        if (FileExists(candidates[i])){
            chosen = candidates[i];
            break;
        }
    }
    if (chosen == NULL) return (Texture2D){ 0 };

    Texture2D tex = LoadTexture(chosen);
    if (tex.id != 0){
        GenTextureMipmaps(&tex);
        SetTextureFilter(tex, TEXTURE_FILTER_TRILINEAR);
        SetTextureWrap(tex, TEXTURE_WRAP_CLAMP);
    }
    return tex;
}

void raylib_load_game_textures(void){
    if (textures_loaded) return;

    const char dirs[4] = { 'u', 'r', 'd', 'l' };
    head_tex  = load_asset_texture("head.png");
    tail_tex  = load_asset_texture("tail.png");
    apple_tex = load_asset_texture("apple.png");

    for (int d_in = 0; d_in < 4; d_in++){
        for (int d_out = 0; d_out < 4; d_out++){
            if ((d_in + 2) % 4 == d_out){
                body_tex[d_in][d_out] = (Texture2D){ 0 };
                continue;
            }
            char name[16];
            snprintf(name, sizeof name, "%c%c.png", dirs[d_in], dirs[d_out]);
            body_tex[d_in][d_out] = load_asset_texture(name);
        }
    }

    textures_loaded = true;
}

void raylib_unload_game_textures(void){
    if (!textures_loaded) return;

    if (head_tex.id != 0) UnloadTexture(head_tex);
    if (tail_tex.id != 0) UnloadTexture(tail_tex);
    if (apple_tex.id != 0) UnloadTexture(apple_tex);
    head_tex  = (Texture2D){ 0 };
    tail_tex  = (Texture2D){ 0 };
    apple_tex = (Texture2D){ 0 };

    for (int d_in = 0; d_in < 4; d_in++){
        for (int d_out = 0; d_out < 4; d_out++){
            if (body_tex[d_in][d_out].id != 0){
                UnloadTexture(body_tex[d_in][d_out]);
                body_tex[d_in][d_out] = (Texture2D){ 0 };
            }
        }
    }

    textures_loaded = false;
}

static int get_direction(Vector2d from, Vector2d to){
    if (to.y < from.y) return 0; // up
    if (to.x > from.x) return 1; // right
    if (to.y > from.y) return 2; // down
    return 3;                    // left
}

static void draw_cell_texture(Texture2D tex, Vector2d pos, int cw, int ch, int quarter_turns, Color fallback){
    if (tex.id == 0){
        DrawRectangle(pos.x * cw, pos.y * ch, cw, ch, fallback);
        return;
    }

    Rectangle src = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
    float cx = pos.x * cw + cw / 2.0f;
    float cy = pos.y * ch + ch / 2.0f;
    bool swapped = (quarter_turns % 2) != 0;
    float dw = swapped ? (float)ch : (float)cw;
    float dh = swapped ? (float)cw : (float)ch;
    Rectangle dst = { cx, cy, dw, dh };
    Vector2 origin = { dw / 2.0f, dh / 2.0f };

    DrawTexturePro(tex, src, dst, origin, quarter_turns * 90.0f, WHITE);
}

void raylib_draw_game_screen(Grid *map, SnakeNode *tail, GameState state, int best_score){
    if (!textures_loaded){
        raylib_load_game_textures();
    }

    if (last_mode == 3 && state.mode != 3){
        last_single_pos = (Vector2d){ -1, -1 };
        single_dir = 0;
    }
    last_mode = state.mode;

    int cw = GetScreenWidth()  / map->size.x;
    int ch = GetScreenHeight() / map->size.y;

    for (int y = 0; y < map->size.y; y++){
        for (int x = 0; x < map->size.x; x++){
            Color c = ((x + y) % 2) ? LIGHTGRAY : RAYWHITE;
            DrawRectangle(x * cw, y * ch, cw, ch, c);
            if (map->values[y][x] == 2){
                draw_cell_texture(apple_tex, (Vector2d){ x, y }, cw, ch, 0, RED);
            }
        }
    }

    SnakeNode *prev = NULL;
    for (SnakeNode *cur = tail; cur != NULL; cur = cur->next){
        if (prev == NULL && cur->next == NULL){
            int dx = cur->coordinates.x - last_single_pos.x;
            int dy = cur->coordinates.y - last_single_pos.y;
            if (dx < 0) dx = -dx;
            if (dy < 0) dy = -dy;

            if (dx + dy == 1){
                single_dir = get_direction(last_single_pos, cur->coordinates);
            } else if (dx + dy > 1){
                single_dir = 0;
            }
            last_single_pos = cur->coordinates;
            draw_cell_texture(head_tex, cur->coordinates, cw, ch, single_dir, DARKGREEN);
        } else if (prev == NULL){
            last_single_pos = (Vector2d){ -1, -1 };
            int d_out = get_direction(cur->coordinates, cur->next->coordinates);
            draw_cell_texture(tail_tex, cur->coordinates, cw, ch, (d_out + 2) % 4, DARKGREEN);
        } else if (cur->next == NULL){
            int d_in = get_direction(prev->coordinates, cur->coordinates);
            draw_cell_texture(head_tex, cur->coordinates, cw, ch, d_in, DARKGREEN);
        } else {
            int d_in  = get_direction(prev->coordinates, cur->coordinates);
            int d_out = get_direction(cur->coordinates, cur->next->coordinates);
            draw_cell_texture(body_tex[d_in][d_out], cur->coordinates, cw, ch, 0, DARKGREEN);
        }
        prev = cur;
    }

    char buf[64];
    snprintf(buf, sizeof buf, "Score: %d   Best: %d", state.score, best_score);
    DrawText(buf, 10, 10, 20, BLACK);

    if (state.mode == 2){
        const char *text = "PAUSED - press SPACE to resume";
        const int font_size = 30;
        int text_w = MeasureText(text, font_size);
        DrawText(text, GetScreenWidth() / 2 - text_w / 2,
                 GetScreenHeight() / 2 - font_size / 2, font_size, MAROON);
    }
    
    if (state.mode == 3){
        const char *text = "GAME OVER - press any key";
        const int font_size = 30;
        int text_w = MeasureText(text, font_size);
        DrawText(text, GetScreenWidth() / 2 - text_w / 2,
                 GetScreenHeight() / 2 - font_size / 2, font_size, MAROON);
    }

    if (state.mode == 4){
        const char *text = "YOU WIN - press any key";
        const int font_size = 30;
        int text_w = MeasureText(text, font_size);
        DrawText(text, GetScreenWidth() / 2 - text_w / 2,
                 GetScreenHeight() / 2 - font_size / 2, font_size, MAROON);
    }
}