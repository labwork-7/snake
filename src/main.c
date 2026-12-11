#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

#include "datatypes.h"
#include "menu_screen.h"
#include "game_screen.h"
#include "raylib_common.h"
#include "init_interface.h"

//flexibility
int *get_block(int **values, int x, int y);
void **calloc_grid(Grid *map, Vector2d grid_size); //init grid by 0

//move snake
int add_in_front(Grid *map, SnakeNode *head, int direction); // direction: 0 - up, 1 - right, 2 - down, 3 - left
int remove_tail(Grid *map, SnakeNode *tail);


int main(){
    //consts
    const Vector2d screen_size = {800, 600}, grid_size = {20, 15}; //.x = width, .y = height
    const Vector2d startPosition = {grid_size.x/2, grid_size.y/2};
    const int applesNumber = 1;

    
    //assist variables
    int i, j;
    
    //grid
    Grid map;
    calloc_grid(map);
    
    //player
    SnakeNode *tail, *head;
    int score;
    
    head = malloc(sizeof(SnakeNode));
    *head = {startPosition, NULL};
    
    tail = head;
    
    
    
}

int *get_block(int **values, int x, int y){
    return values[x]+y;
}

void **calloc_grid(Grid *map, Vector2d grid_size){
    int i, j;
    map->height = grid_size.y;
    map->width = grid_size.x;
    map->values = malloc(map->height * sizeof(int *));
    for(i = 0 ; i < map->height ; i++) {
        map->values[i] = malloc(map->width * sizeof(int));
        for(j = 0 ; j < map->width ; j++) *get_block(map->values, i, j) = 0;
    }
}



int add_in_front(Grid *map, SnakeNode *head, int direction){ 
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
    
    if(next_coordinates.x < 0 || next_coordinates.x >= map.width || 
       next_coordinates.y < 0 || next_coordinates.y >= map.height) return -1;
    
    *get_block(map.values, next_coordinates.x, next_coordinates.y) = 1; //put new head to map
    
    SnakeNode *next_node = malloc(sizeof(SnakeNode));
    (*next_node).next = NULL;
    (*next_node).coordinates = next_coordinates;
    (*head).next = new;
    
    return 0;
}
