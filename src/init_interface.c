#include "datatypes.h"
#include <raylib.h>


int init_window(Vector2d screen_size){
    InitWindow(screen_size.x, screen_size.y, "raylib [core] example - input keys");
    return 0;
}
