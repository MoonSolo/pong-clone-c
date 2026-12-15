#include "physics.h"

#include <math.h>

#include "init.h"

static float clampf(float value, float min, float max)
{
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

bool aabb_circle_overlap(float cx, float cy, float radius,
                         float rx, float ry, float rw, float rh)
{
    float closest_x = clampf(cx, rx, rx + rw);
    float closest_y = clampf(cy, ry, ry + rh);

    float dx = cx - closest_x;
    float dy = cy - closest_y;

    return (dx * dx + dy * dy) <= (radius * radius);
}

void bounce_off_paddle(struct Ball *ball, const struct Paddle *paddle, bool hit_from_left)
{
    const float max_bounce_angle = 1.05f;

    float paddle_center_y = paddle->y + paddle->height / 2.0f;
    float relative_y = (ball->y - paddle_center_y) / (paddle->height / 2.0f);
    relative_y = clampf(relative_y, -1.0f, 1.0f);

    float bounce_angle = relative_y * max_bounce_angle;

    float current_speed = sqrtf(ball->vx * ball->vx + ball->vy * ball->vy);
    float new_speed = current_speed * 1.05f;
    if (new_speed > ball->max_speed) {
        new_speed = ball->max_speed;
    }

    float dir_x = hit_from_left ? 1.0f : -1.0f;
    ball->vx = dir_x * new_speed * cosf(bounce_angle);
    ball->vy = new_speed * sinf(bounce_angle);
}

void update_physics(struct GameState *state, float dt)
{
    if (state->is_paused) {
        return;
    }

    struct Ball *ball = &state->ball;

    ball->x += ball->vx * dt;
    ball->y += ball->vy * dt;

    if (ball->y - ball->radius <= 0.0f) {
        ball->y = ball->radius;
        ball->vy = fabsf(ball->vy);
    } else if (ball->y + ball->radius >= (float)state->screen_h) {
        ball->y = (float)state->screen_h - ball->radius;
        ball->vy = -fabsf(ball->vy);
    }

    if (ball->vx < 0.0f && aabb_circle_overlap(ball->x, ball->y, ball->radius,
            state->left_paddle.x, state->left_paddle.y,
            state->left_paddle.width, state->left_paddle.height)) {
        ball->x = state->left_paddle.x + state->left_paddle.width + ball->radius;
        bounce_off_paddle(ball, &state->left_paddle, true);
    }

    if (ball->vx > 0.0f && aabb_circle_overlap(ball->x, ball->y, ball->radius,
            state->right_paddle.x, state->right_paddle.y,
            state->right_paddle.width, state->right_paddle.height)) {
        ball->x = state->right_paddle.x - ball->radius;
        bounce_off_paddle(ball, &state->right_paddle, false);
    }

    if (ball->x + ball->radius < 0.0f) {
        state->right_paddle.score += 1;
        reset_ball(state, -1);
    } else if (ball->x - ball->radius > (float)state->screen_w) {
        state->left_paddle.score += 1;
        reset_ball(state, 1);
    }
}
