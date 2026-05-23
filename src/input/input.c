#include "input.h"
#include <ncurses.h>
void input_init(InputQueue *q) { q->head = 0; q->tail = 0; q->size = 0; }
static bool is_opposite(Direction d1, Direction d2) {
    if (d1 == DIR_UP && d2 == DIR_DOWN) return true;
    if (d1 == DIR_DOWN && d2 == DIR_UP) return true;
    if (d1 == DIR_LEFT && d2 == DIR_RIGHT) return true;
    if (d1 == DIR_RIGHT && d2 == DIR_LEFT) return true;
    return false;
}
void input_push(InputQueue *q, Direction dir, Direction current_dir) {
    if (dir == DIR_NONE) return;
    Direction last_queued = (q->size > 0) ? q->queue[(q->tail - 1 + 2) % 2] : current_dir;
    if (!is_opposite(dir, last_queued)) {
        if (q->size < 2) {
            q->queue[q->tail] = dir;
            q->tail = (q->tail + 1) % 2;
            q->size++;
        }
    }
}
Direction input_pop(InputQueue *q) {
    if (q->size == 0) return DIR_NONE;
    Direction dir = q->queue[q->head];
    q->head = (q->head + 1) % 2;
    q->size--;
    return dir;
}
void input_process_key(InputQueue *q, int ch, Direction current_dir) {
    if (ch == ERR) return;
    switch (ch) {
        case KEY_UP:    case 'w': case 'W': input_push(q, DIR_UP, current_dir); break;
        case KEY_DOWN:  case 's': case 'S': input_push(q, DIR_DOWN, current_dir); break;
        case KEY_LEFT:  case 'a': case 'A': input_push(q, DIR_LEFT, current_dir); break;
        case KEY_RIGHT: case 'd': case 'D': input_push(q, DIR_RIGHT, current_dir); break;
        default: break;
    }
}
