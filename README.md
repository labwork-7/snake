# Snakeholic

A classic Snake game written in C.

## Prerequisites

* GCC(or MinGW for Windows)
* Make
* Raylib

## Building

Clone the repository and compile the project using `make`:

```bash
make
```

## Launch

**Linux:**
```bash
./build/snake
```

**Windows:**
```cmd
build\snake.exe
```

## Memory Check (Valgrind)

The project has been tested with Valgrind:

```text
==11221== LEAK SUMMARY:
==11221==    definitely lost: 0 bytes in 0 blocks
==11221==    indirectly lost: 0 bytes in 0 blocks
==11221==      possibly lost: 0 bytes in 0 blocks
==11221==    still reachable: 306,608 bytes in 3,318 blocks
==11221==         suppressed: 32 bytes in 1 blocks
```


# Team

Creciun Nikita FAF-263\
Tiscenco Leonid FAF-263
