#include "init.h"

#include <math.h>
#include <stdlib.h>
#include <time.h>

static float random_float_in_range(float min, float max)
{
    float t = (float)rand() / (float)RAND_MAX;
    return min + t * (max - min);
}

static int random_sign(void)
{
    return (rand() % 2 == 0) ? -1 : 1;
}

void reset_ball(struct GameState *state, int serve_direction)
{
    struct Ball *ball = &state->ball;

    ball->x = state->screen_w / 2.0f;
    ball->y = state->screen_h / 2.0f;

    float angle = random_float_in_range(-0.35f, 0.35f);
    float speed = ball->base_speed;

    ball->vx = serve_direction * speed * cosf(angle);
    ball->vy = speed * sinf(angle);
}

void init_game(struct GameState *state, int width, int height)
{
    srand((unsigned int)time(NULL));

    state->screen_w = width;
    state->screen_h = height;
    state->is_paused = false;
    state->is_running = true;

    const float paddle_w = 15.0f;
    const float paddle_h = 90.0f;
    const float margin = 30.0f;
    const float paddle_y = height / 2.0f - paddle_h / 2.0f;

    state->left_paddle = (struct Paddle){margin, paddle_y, paddle_w, paddle_h, 420.0f, 0};
    state->right_paddle = (struct Paddle){width - margin - paddle_w, paddle_y, paddle_w, paddle_h, BOT_SPEED, 0};

    state->ball.radius = 8.0f;
    state->ball.base_speed = 380.0f;
    state->ball.max_speed = 850.0f;

    reset_ball(state, random_sign());
}
