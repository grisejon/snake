#ifndef COMMON_H
#define COMMON_H
#include <stdbool.h>
#include <stddef.h>
typedef enum { RESULT_OK = 0, RESULT_ERR_MEM, RESULT_ERR_INIT, RESULT_ERR_BOUNDS, RESULT_ERR_NULL } Result;
typedef struct { int x; int y; } Vector2;
typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT, DIR_NONE } Direction;
#endif
