#include "datatypes.h"
#include <raylib.h>


int init_window(Vector2d screen_size){
    InitWindow(screen_size.x, screen_size.y, "Snake");
    return 0;
}
