#include <stdio.h>
#include <raylib.h>

typedef struct {
    int x, y;
} Vector;

typedef struct {
    int height, width;
    int **map;
} Grid;

typedef struct {
    int value;
    Vector coordinates;
    Snake_node *next;
} Snake_node;

Snake_node *move(Snake_node *head, int direction){ // direction: 0 - up, 1 - right, 2 - down, 3 - left
    Snake_node *new = malloc(sizeof(Snake_node));
    (*new).next = NULL;
    (*new).value = 1; // value: 0 - empty, 1 - snake, 2 - apple
    if(direction == 0){
        (*new).coordinates = {(*head).coordinates.x, (*head).coordinates.y-1};
    } if(direction == 1){
        (*new).coordinates = {(*head).coordinates.x+1, (*head).coordinates.y};
    } if(direction == 2){
        (*new).coordinates = {(*head).coordinates.x, (*head).coordinates.y+1};
    } if(direction == 3){
        (*new).coordinates = {(*head).coordinates.x-1, (*head).coordinates.y};
    }
    (*head).next = new;
    return new;
}

int main(){
}
