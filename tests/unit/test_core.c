#include <assert.h>
#include <stdio.h>
#include "core.h"
#include "common.h"

static void test_snake_initialization(void) {
    GameWorld world;
    core_init_world(&world);
    assert(world.snake.length == INITIAL_SNAKE_LEN);
    assert(world.score == 0);
    assert(!world.game_over);
    core_cleanup_world(&world);
    printf("test_snake_initialization: PASSED\n");
}

static void test_snake_collision_wall(void) {
    GameWorld world;
    core_init_world(&world);
    world.snake.segments[0].x = 0;
    core_update(&world, DIR_LEFT);
    assert(world.game_over == true);
    core_cleanup_world(&world);
    printf("test_snake_collision_wall: PASSED\n");
}

static void test_snake_eating_food(void) {
    GameWorld world;
    core_init_world(&world);
    Vector2 head = world.snake.segments[0];
    world.food.pos.x = head.x + 1;
    world.food.pos.y = head.y;
    int prev_len = world.snake.length;
    core_update(&world, DIR_RIGHT);
    assert(world.snake.length == prev_len + 1);
    assert(world.score == SCORE_PER_FOOD);
    core_cleanup_world(&world);
    printf("test_snake_eating_food: PASSED\n");
}

int main(void) {
    printf("Running core tests...\n");
    test_snake_initialization();
    test_snake_collision_wall();
    test_snake_eating_food();
    printf("All core tests passed successfully!\n");
    return 0;
}
