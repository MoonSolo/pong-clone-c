#ifndef INIT_H
#define INIT_H

#include "data.h"

#define BOT_SPEED 720.0f

void reset_ball(struct GameState *state, int serve_direction);
void init_game(struct GameState *state, int width, int height);

#endif
