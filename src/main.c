#include <stdio.h>
#include <stdlib.h>

#include "datatypes.h"
#include "menu_screen.h"
#include "game_screen.h"
#include "raylib_common.h"
#include "init_interface.h"

//flexibility
int *get_block(int **values, int x, int y);
void calloc_grid(Grid *map, Vector2d grid_size); //init grid by 0
void free_grid(Grid *map);
void free_snake(SnakeNode *tail);

//move snake
int add_in_front(Grid *map, SnakeNode *head, int direction); // direction: 0 - up, 1 - right, 2 - down, 3 - left
int remove_tail(Grid *map, SnakeNode *tail);
SnakeNode *move_snake(Grid *map, SnakeNode *head, SnakeNode *tail, int direction);

//game
int game();

int main(){
    /*
    init_window();
    */
    return 0;
}

int *get_block(int **values, int x, int y){
    return values[y]+x;
}

void calloc_grid(Grid *map, Vector2d grid_size){
    int i, j;
    map->height = grid_size.y;
    map->width = grid_size.x;
    map->values = malloc(map->height * sizeof(int *));
    for(i = 0 ; i < map->height ; i++) {
        map->values[i] = malloc(map->width * sizeof(int));
        for(j = 0 ; j < map->width ; j++) *get_block(map->values, i, j) = 0;
    }
}

void free_grid(Grid *map){
    int i, j;
    for(i = 0 ; i < map->height ; i++){
        free(map->values[i]);
    }
}

void free_snake(SnakeNode *tail){
    while (tail != NULL){
        tmp = tail->next;
        free(tail);
        tail = tmp;
    }
}


int add_in_front(Grid *map, SnakeNode *head, int direction){ // 0 = ok, 1 = obstacle, -1 = error
    Vector2d next_coordinates;
    if(direction == 0){
        next_coordinates = {(*head).coordinates.x, (*head).coordinates.y-1};
    } if(direction == 1){
        next_coordinates = {(*head).coordinates.x+1, (*head).coordinates.y};
    } if(direction == 2){
        next_coordinates = {(*head).coordinates.x, (*head).coordinates.y+1};
    } if(direction == 3){
        next_coordinates = {(*head).coordinates.x-1, (*head).coordinates.y};
    }
    
    if(next_coordinates.x < 0 || next_coordinates.x >= map.width  || 
       next_coordinates.y < 0 || next_coordinates.y >= map.height ||
       *get_block(map.values, next_coordinates.x, next_coordinates.y) != 0) return 1;
    
    *get_block(map.values, next_coordinates.x, next_coordinates.y) = 1; //put new head to map
    
    SnakeNode *next_node = malloc(sizeof(SnakeNode));
    (*next_node).next = NULL;
    (*next_node).coordinates = next_coordinates;
    (*head).next = new;
    
    return 0;
}

int remove_tail(Grid *map, SnakeNode *tail){
    *get_block(map->values, tail->coordinates.x, tail->coordinates.y) = 0;
    free(tail);
    return 0;
}

SnakeNode *move_snake(Grid *map, SnakeNode *head, SnakeNode *tail, int direction){
    int code = add_in_front(map, head, direction);
    if(code == -1 || code == 1) return NULL;
    SnakeNode *new_tail = tail->next;
    code = remove_tail(map, tail);
    if(code == -1 || code == 1) return NULL;
    return new_tail;
}


int game(){
    //consts
    const Vector2d screen_size = {800, 600}, grid_size = {20, 15}; //.x = width, .y = height
    const Vector2d startPosition = {grid_size.x/2, grid_size.y/2};
    const int iterationTime = 1, applesNumber = 1, targetFPS = 60;
    const double frameTime = 1.0 / targetFPS;

    
    //assist variables
    int i, j;
    
    //grid
    Grid map;
    calloc_grid(map);
    
    //player
    SnakeNode *tail, *head, *tmp;
    int direction = 0;
    GameState state = {0, 1};
    
    head = malloc(sizeof(SnakeNode));
    *head = {startPosition, NULL};
    tail = head;
    
    //game cycle
    SetTargetFPS(60);
    i = 0;
    while (!WindowShouldClose()){
        if(i > FPS) i = 0;
        
        // check keypress
        if (IsKeyDown(KEY_UP)) direction = 0;
        if (IsKeyDown(KEY_RIGHT)) direction = 1;
        if (IsKeyDown(KEY_DOWN)) direction = 2;
        if (IsKeyDown(KEY_LEFT)) direction = 3;

        // Draw
        if((i % FPS) == 0){
            BeginDrawing();

                ClearBackground(RAYWHITE);

                raylib_draw_game_screen(Grid *map, state);
                
                tmp = move_snake(map, head, tail, direction);
                
                if(tmp == NULL) state.mode = 
                
                tail = tmp;
                head = head->next;

            EndDrawing();
        }
        i++;
    }
    
    //end
    free_grid(map);
    free_snake(tail);
    
    return 0;
}
