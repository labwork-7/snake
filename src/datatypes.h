#pragma once

typedef struct {
    int x, y;
} Vector2d;

typedef struct {
    int height, width;
    int **values; // 0 - empty, 1 - snake, 2 - apple
} Grid;

typedef struct SnakeNode{
    Vector2 coordinates;
    SnakeNode *next;
} SnakeNode;

typedef struct { 
    int score;
    int mode; // 0 - game haven't started yet; 1 - resume mode; 2 - pause mode; 3 - game terminated

} GameState;
