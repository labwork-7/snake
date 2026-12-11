SRC = src/main.c src/init_interface.c \
      src/raylib-screens/raylib_common.c src/raylib-screens/menu_screen.c src/raylib-screens/game_screen.c
HDR = src/datatypes.h src/init_interface.h \
      src/raylib-screens/raylib_common.h src/raylib-screens/menu_screen.h src/raylib-screens/game_screen.h
CFLAGS = -Wall -Wextra -Isrc -Isrc/raylib-screens
LDLIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

build/snake: $(SRC) $(HDR)
	@mkdir -p build && gcc $(CFLAGS) $(SRC) -o $@ $(LDLIBS)
