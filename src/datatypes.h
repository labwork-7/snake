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
    struct SnakeNode *next;
} SnakeNode;

typedef struct {
    Vector2d coordinates;
} SnakeSegment;

typedef struct {
    SnakeSegment *segments; // [0] - tail, [count - 1] - head
    int count;
    int capacity;
} Snake;

typedef struct { 
    int score;
    int mode; // 0 - game haven't started yet; 1 - resume mode; 2 - pause mode; 3 - loose(game over); 4 - win(game over)

} GameState;

typedef struct {
    double speed;
} Settings;
