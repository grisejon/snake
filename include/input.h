#ifndef INPUT_H
#define INPUT_H
#include "common.h"
typedef struct { Direction queue[2]; int head; int tail; int size; } InputQueue;
void input_init(InputQueue *q);
void input_push(InputQueue *q, Direction dir, Direction current_dir);
Direction input_pop(InputQueue *q);
void input_process_key(InputQueue *q, int ch, Direction current_dir);
#endif
