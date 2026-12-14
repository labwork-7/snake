SRC = src/main.c src/init_interface.c \
      src/raylib-screens/raylib_common.c src/raylib-screens/menu_screen.c src/raylib-screens/game_screen.c
HDR = src/datatypes.h src/init_interface.h \
      src/raylib-screens/raylib_common.h src/raylib-screens/menu_screen.h src/raylib-screens/game_screen.h
CFLAGS = -Wall -Wextra -Isrc -Isrc/raylib-screens

ifeq ($(OS),Windows_NT)
# Windows (w64devkit). Override with: make RAYLIB_PATH=D:/path/to/raylib/src
RAYLIB_PATH ?= C:/raylib/raylib/src
CFLAGS += -I$(RAYLIB_PATH)
LDLIBS = -L$(RAYLIB_PATH) -lraylib -lopengl32 -lgdi32 -lwinmm
TARGET = build/snake.exe
else
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
TARGET = build/snake
endif

$(TARGET): $(SRC) $(HDR)
	@mkdir -p build && gcc $(CFLAGS) $(SRC) -o $@ $(LDLIBS)
