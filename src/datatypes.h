#pragma once

typedef struct {
    int x, y;
} Vector2d;

typedef struct {
    double x, y;
} Vector2f;

typedef struct {
    Vector2d size;
    int **values; // 0 - empty, 1 - snake, 2 - apple
} Grid;

typedef struct SnakeNode{
    Vector2d coordinates;
    int direction; // 0 - up, 1 - right, 2 - down, 3 - left
    struct SnakeNode *next;
} SnakeNode;

typedef struct { 
    int score;
    int mode; // 0 - game haven't started yet; 1 - resume mode; 2 - pause mode; 3 - game terminated

} GameState;
