#ifndef PHYSICS_H
#define PHYSICS_H

#include "data.h"

bool aabb_circle_overlap(float cx, float cy, float radius,
                         float rx, float ry, float rw, float rh);
void bounce_off_paddle(struct Ball *ball, const struct Paddle *paddle, bool hit_from_left);
void update_physics(struct GameState *state, float dt);

#endif
