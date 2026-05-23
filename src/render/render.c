#include "render.h"
#include <ncurses.h>

Result render_init(void) {
    initscr();
    clear();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    curs_set(0);
    return RESULT_OK;
}

void render_draw(const GameWorld *world, int state) {
    erase();

    for (int x = 0; x <= BOARD_WIDTH + 1; x++) {
        mvaddch(0, x, (chtype)CHAR_WALL);
        mvaddch(BOARD_HEIGHT + 1, x, (chtype)CHAR_WALL);
    }
    for (int y = 0; y <= BOARD_HEIGHT + 1; y++) {
        mvaddch(y, 0, (chtype)CHAR_WALL);
        mvaddch(y, BOARD_WIDTH + 1, (chtype)CHAR_WALL);
    }

    if (state == 0) { // MENU
        mvprintw(BOARD_HEIGHT / 2 + 1, BOARD_WIDTH / 2 - 5, "SNAKE GAME");
        mvprintw(BOARD_HEIGHT / 2 + 2, BOARD_WIDTH / 2 - 12, "Press any key to start");
    } else if (state == 1) { // PLAYING
        mvaddch(world->food.pos.y + 1, world->food.pos.x + 1, (chtype)CHAR_FOOD);
        
        for (int i = 0; i < world->snake.length; i++) {
            char c = (i == 0) ? CHAR_SNAKE_HEAD : CHAR_SNAKE_BODY;
            mvaddch(world->snake.segments[i].y + 1, world->snake.segments[i].x + 1, (chtype)c);
        }
        mvprintw(1, BOARD_WIDTH + 3, "Score: %d", world->score);
    } else if (state == 2) { // GAME OVER
        mvprintw(BOARD_HEIGHT / 2 + 1, BOARD_WIDTH / 2 - 5, "GAME OVER!");
        mvprintw(BOARD_HEIGHT / 2 + 2, BOARD_WIDTH / 2 - 10, "Score: %d", world->score);
        mvprintw(BOARD_HEIGHT / 2 + 3, BOARD_WIDTH / 2 - 11, "Press 'R' to Restart");
    }

    refresh();
}

void render_cleanup(void) {
    endwin();
}

void render_clear(void) {
    clear();
}
