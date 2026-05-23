#include "core.h"
#include "common.h"
#include <stdlib.h>
#include <string.h>

static bool is_collision(const GameWorld *world, Vector2 pos) {
    if (pos.x < 0 || pos.x >= BOARD_WIDTH || pos.y < 0 || pos.y >= BOARD_HEIGHT) {
        return true;
    }
    for (int i = 1; i < world->snake.length; i++) {
        if (world->snake.segments[i].x == pos.x && world->snake.segments[i].y == pos.y) {
            return true;
        }
    }
    return false;
}

Result core_init_world(GameWorld *world) {
    if (!world) return RESULT_ERR_NULL;

    world->snake.capacity = BOARD_WIDTH * BOARD_HEIGHT;
    world->snake.segments = malloc(sizeof(Vector2) * world->snake.capacity);
    if (!world->snake.segments) return RESULT_ERR_MEM;

    world->snake.length = INITIAL_SNAKE_LEN;
    world->snake.dir = DIR_RIGHT;
    
    Vector2 start_pos = { BOARD_WIDTH / 2, BOARD_HEIGHT / 2 };
    for (int i = 0; i < INITIAL_SNAKE_LEN; i++) {
        world->snake.segments[i].x = start_pos.x - i;
        if (world->snake.segments[i].x < 0) world->snake.segments[i].x = 0;
        world->snake.segments[i].y = start_pos.y;
    }

    world->score = 0;
    world->tick_ms = START_TICK_MS;
    world->game_over = false;

    return core_spawn_food(world);
}

Result core_spawn_food(GameWorld *world) {
    int attempts = 0;
    do {
        world->food.pos.x = rand() % BOARD_WIDTH;
        world->food.pos.y = rand() % BOARD_HEIGHT;
        attempts++;
    } while (is_collision(world, world->food.pos) && attempts < 100);
    
    return RESULT_OK;
}

Result core_update(GameWorld *world, Direction next_dir) {
    if (world->game_over) return RESULT_OK;

    if (next_dir != DIR_NONE) {
        world->snake.dir = next_dir;
    }
    
    Vector2 head = world->snake.segments[0];
    
    switch (world->snake.dir) {
        case DIR_UP:    head.y--; break;
        case DIR_DOWN:  head.y++; break;
        case DIR_LEFT:  head.x--; break;
        case DIR_RIGHT: head.x++; break;
        default: return RESULT_OK;
    }

    if (is_collision(world, head)) {
        world->game_over = true;
        return RESULT_OK;
    }

    for (int i = world->snake.length - 1; i > 0; i--) {
        world->snake.segments[i] = world->snake.segments[i - 1];
    }
    world->snake.segments[0] = head;

    if (head.x == world->food.pos.x && head.y == world->food.pos.y) {
        world->score += SCORE_PER_FOOD;
        world->snake.length++;
        
        if (world->score % SCORE_SPEED_STEP == 0 && world->tick_ms > MIN_TICK_MS) {
            world->tick_ms -= SPEED_INCREMENT_MS;
        }
        
        if (world->snake.length >= BOARD_WIDTH * BOARD_HEIGHT) {
            world->game_over = true;
        } else {
            core_spawn_food(world);
        }
    }

    return RESULT_OK;
}

void core_cleanup_world(GameWorld *world) {
    if (world && world->snake.segments) {
        free(world->snake.segments);
        world->snake.segments = NULL;
    }
}

void core_reset_world(GameWorld *world) {
    core_cleanup_world(world);
    core_init_world(world);
}
