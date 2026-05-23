#ifndef CORE_H
#define CORE_H

#include "common.h"
#include "config.h"
#include <stdint.h>
#include <stddef.h>

typedef struct {
    Vector2 *segments;
    int length;
    size_t capacity;
    Direction dir;
} Snake;

typedef struct {
    Vector2 pos;
} Food;

typedef struct {
    Snake snake;
    Food food;
    int score;
    uint64_t tick_ms;
    bool game_over;
} GameWorld;

Result core_init_world(GameWorld *world);
Result core_spawn_food(GameWorld *world);
Result core_update(GameWorld *world, Direction next_dir);
void core_reset_world(GameWorld *world);
void core_cleanup_world(GameWorld *world);

#endif
