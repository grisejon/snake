#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include "common.h"
#include "config.h"
#include "core.h"
#include "input.h"
#include "render.h"
#include "timer.h"

typedef enum { STATE_MENU, STATE_PLAYING, STATE_GAME_OVER, STATE_QUIT } GameState;

int main(void) {
    srand((unsigned int)time(NULL));
    if (render_init() != RESULT_OK) return EXIT_FAILURE;
    GameWorld world;
    InputQueue input_q;
    GameState state = STATE_MENU;
    input_init(&input_q);
    core_init_world(&world);
    uint64_t last_tick = timer_now_ms();
    while (state != STATE_QUIT) {
        int ch = getch();
        if (state == STATE_MENU) {
            if (ch != ERR) state = STATE_PLAYING;
        } else if (state == STATE_PLAYING) {
            if (ch == 'q' || ch == 'Q' || ch == 27) state = STATE_QUIT;
            else input_process_key(&input_q, ch, world.snake.dir);
        } else if (state == STATE_GAME_OVER) {
            if (ch == 'r' || ch == 'R') {
                core_reset_world(&world);
                state = STATE_PLAYING;
            } else if (ch == 'q' || ch == 'Q') {
                state = STATE_QUIT;
            }
        }
        uint64_t now = timer_now_ms();
        if (state == STATE_PLAYING && (now - last_tick >= world.tick_ms)) {
            Direction next_dir = input_pop(&input_q);
            core_update(&world, next_dir);
            if (world.game_over) state = STATE_GAME_OVER;
            last_tick = now;
        }
        render_draw(&world, state);
        timer_sleep_ms(16); 
    }
    core_cleanup_world(&world);
    render_cleanup();
    return EXIT_SUCCESS;
}
