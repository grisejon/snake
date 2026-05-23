#ifndef RENDER_H
#define RENDER_H

#include "core.h"

Result render_init(void);
void render_draw(const GameWorld *world, int state);
void render_cleanup(void);
void render_clear(void);

#endif
