#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
//#include <time.h>

#include "datatypes.h"
#include "menu_screen.h"
#include "game_screen.h"
#include "raylib_common.h"
#include "init_interface.h"

//flexibility
int *get_block(int **values, Vector2d coordinates);
void calloc_grid(Grid *map, Vector2d grid_size); //init grid by 0
void free_grid(Grid *map);
void free_snake(SnakeNode *tail);

//move snake
int add_in_front(Grid *map, SnakeNode *head, int direction); // direction: 0 - up, 1 - right, 2 - down, 3 - left
void remove_tail(Grid *map, SnakeNode *tail);

#define HIGHSCORE_FILE "highscore.txt"

//game
Settings menu(Settings settings, int best_score);
int game(Settings settings, int *best_score);
void spawn_apples(Grid *map, int count);
int load_high_score(const char *path);
void save_high_score(const char *path, int score);

int main(){
    srand(0);//(unsigned int)time(NULL));
    const Vector2d screen_size = {800, 600};
    Settings settings = {5.0};
    int best_score = load_high_score(HIGHSCORE_FILE);
    init_window(screen_size);
    raylib_load_game_textures();
    
    while(!WindowShouldClose()){
        settings = menu(settings, best_score);
        if (!WindowShouldClose()) game(settings, &best_score);
    }
    raylib_unload_game_textures();
    CloseWindow();
    return 0;
}

int *get_block(int **values, Vector2d coordinates){
    return values[coordinates.y]+coordinates.x;
}

void calloc_grid(Grid *map, Vector2d grid_size){
    int i, j;
    map->size.y = grid_size.y;
    map->size.x = grid_size.x;
    map->values = malloc(map->size.y * sizeof(int *));
    if (map->values == NULL) return;
    
    for(i = 0 ; i < map->size.y ; i++) {
        map->values[i] = malloc(map->size.x * sizeof(int));
        if (map->values[i] == NULL) {
            for (j = 0; j < i; j++) free(map->values[j]);
            free(map->values);
            map->values = NULL;
            return;
        }
        for(j = 0 ; j < map->size.x ; j++) *get_block(map->values, (Vector2d){j, i}) = 0;
    }
}

void free_grid(Grid *map){
    int i;
    for(i = 0 ; i < map->size.y ; i++){
        free(map->values[i]);
    }
    free(map->values);
}

void free_snake(SnakeNode *tail){
    SnakeNode *tmp;
    while (tail != NULL){
        tmp = tail->next;
        free(tail);
        tail = tmp;
    }
}


int add_in_front(Grid *map, SnakeNode *head, int direction){ // 0/1/2(what is in front of snake) = ok, -1 = obstacle
    Vector2d next_coordinates;
    if(direction == 0){
        next_coordinates = (Vector2d){(*head).coordinates.x, (*head).coordinates.y-1};
    } if(direction == 1){
        next_coordinates = (Vector2d){(*head).coordinates.x+1, (*head).coordinates.y};
    } if(direction == 2){
        next_coordinates = (Vector2d){(*head).coordinates.x, (*head).coordinates.y+1};
    } if(direction == 3){
        next_coordinates = (Vector2d){(*head).coordinates.x-1, (*head).coordinates.y};
    }
    
    if(next_coordinates.x < 0 || next_coordinates.x >= map->size.x  || 
       next_coordinates.y < 0 || next_coordinates.y >= map->size.y) return -1;
    
    SnakeNode *next_node = malloc(sizeof(SnakeNode));
    if (next_node == NULL) return -1;
    (*next_node).next = NULL;
    (*next_node).coordinates = next_coordinates;
    (*head).next = next_node;
    
    int *p = get_block(map->values, next_coordinates), v;
    v = *p;
    *p = 1; //put new head to map
    return v;
}

void remove_tail(Grid *map, SnakeNode *tail){
    *get_block(map->values, tail->coordinates) = 0;
    free(tail);
}

Settings menu(Settings settings, int best_score){
    //consts
    const int targetFPS = 60;

    //menu cycle
    SetTargetFPS(targetFPS);
    while (!WindowShouldClose()){
        if(raylib_check_menu_button_pressed(&settings)) break;

        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            raylib_draw_menu_screen(settings, best_score);

        EndDrawing();
    }
    
    return settings;
}

int game(Settings settings, int *best_score){
    //consts
    const Vector2d grid_size = {20, 15}; //.x = width, .y = height
    const Vector2d startPosition = {grid_size.x/2, grid_size.y/2};
    const int targetFPS = 60, startLength = 3;
    double iterationTime = 1.0 / settings.speed;

    
    //assist variables
    int i, code;
    
    //grid
    Grid map;
    calloc_grid(&map, grid_size);
    if (map.values == NULL) return 1;
    
    //player
    SnakeNode *tail, *head, *tmp;
    int direction = 0, prev = 0;
    GameState state = {startLength, 1};
    
    head = malloc(sizeof(SnakeNode));
    if (head == NULL) {
        free_grid(&map);
        return 1;
    }
    *head = (SnakeNode){startPosition, NULL};
    tail = head;

    *get_block(map.values, startPosition) = 1;
    
    for (int i = 0; i < startLength - 1; i++){
        if (add_in_front(&map, head, direction) == -1) {
            free_grid(&map);
            free_snake(tail);
            return 1;
        }
        head  = head->next;
    }

    spawn_apples(&map, 1);

    //game cycle
    SetTargetFPS(targetFPS);
    i = 0;
    while (!WindowShouldClose()){
        // Draw
        BeginDrawing();

            ClearBackground(RAYWHITE);

            raylib_draw_game_screen(&map, tail, state, *best_score);

        EndDrawing();
        
        //check game status
        if(state.mode == 4) {
            //you won
            if (GetKeyPressed() != 0) break;
        } else if(state.mode == 3) {
            //you losed
            if (GetKeyPressed() != 0) break;
        } else if (state.mode == 2) {
            //pause
            if (IsKeyPressed(KEY_SPACE)) {
                state.mode = 1;
            }
            
        } else if (state.mode == 1) {
            //game mode
            
            //increment i
            if(i >= targetFPS*iterationTime) i = 0;
            
            // check keypress
            if (IsKeyDown(KEY_UP)) direction = 0;
            if (IsKeyDown(KEY_RIGHT)) direction = 1;
            if (IsKeyDown(KEY_DOWN)) direction = 2;
            if (IsKeyDown(KEY_LEFT)) direction = 3;
            if (IsKeyPressed(KEY_SPACE)) {
                state.mode = 2;
                continue;
            }

            if((prev+direction) % 2 == 0) direction = prev; 
            
            //if((direction == 0 && head->coordinates.y > 0            && *get_block(map.values, (Vector2d){head->coordinates.x, head->coordinates.y-1}) == 1) || 
            //   (direction == 2 && head->coordinates.y < map.size.y-1 && *get_block(map.values, (Vector2d){head->coordinates.x, head->coordinates.y+1}) == 1) ||
            //   (direction == 3 && head->coordinates.x > 0            && *get_block(map.values, (Vector2d){head->coordinates.x-1, head->coordinates.y}) == 1) || 
            //   (direction == 1 && head->coordinates.x < map.size.x-1 && *get_block(map.values, (Vector2d){head->coordinates.x+1, head->coordinates.y}) == 1)) direction = prev;
               
            if(i == 0){
                prev = direction;
                code = add_in_front(&map, head, direction);
                
                if(code == -1) {
                    state.mode = 3;
                    continue;
                } else if (code == 1 && (head->next->coordinates.x != tail->coordinates.x || head->next->coordinates.y != tail->coordinates.y)) {
                    state.mode = 3;
                    head = head->next;
                    tmp = tail->next;
                    remove_tail(&map, tail);
                    tail = tmp;
                    continue;                    
                } else if (code == 1) {
                    tmp = tail->next;
                    remove_tail(&map, tail);
                    tail = tmp;
                    *get_block(map.values, head->next->coordinates) = 1;
                } 
                
                head = head->next;
                
                if (code == 2) {
                    state.score++;
                    if (state.score > *best_score) {
                        *best_score = state.score;
                        save_high_score(HIGHSCORE_FILE, *best_score);
                    }
                    if(state.score == map.size.x*map.size.y) {
                        state.mode = 4;
                        continue;
                    }
                    spawn_apples(&map, 1);
                    iterationTime = 1.0 / settings.speed - state.score / 200.0;
                    if(iterationTime < 0.08) iterationTime = 0.08;
                } else if (code == 0) {
                    tmp = tail->next;
                    remove_tail(&map, tail);
                    tail = tmp;
                }
            }
            i++;

        }
    }
    
    //end
    free_grid(&map);
    free_snake(tail);
    
    return 0;
}



void spawn_apples(Grid *map, int count){
    Vector2d coordinates;
    for(int i = 0 ; i < count ; i++){
        coordinates = (Vector2d){rand() % map->size.x, rand() % map->size.y};
        while(*get_block(map->values, coordinates) != 0) coordinates = (Vector2d){rand() % map->size.x, rand() % map->size.y};
        *get_block(map->values, coordinates) = 2;
    }
}

int load_high_score(const char *path){
    FILE *f = fopen(path, "r");
    if (!f) return 0;

    int best = 0;
    if (fscanf(f, "%d", &best) != 1 || best < 0) best = 0;
    fclose(f);
    return best;
}

void save_high_score(const char *path, int score){
    FILE *f = fopen(path, "w");
    if (!f) return;

    fprintf(f, "%d\n", score);
    fclose(f);
}
