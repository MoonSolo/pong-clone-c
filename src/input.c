#include "input.h"

#include <SDL.h>
#include <math.h>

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

static void clamp_paddle(struct Paddle *paddle, int screen_h)
{
    paddle->y = clampf(paddle->y, 0.0f, (float)screen_h - paddle->height);
}

static void update_bot(struct GameState *state, float dt)
{
    struct Paddle *bot = &state->right_paddle;
    float bot_center_y = bot->y + bot->height / 2.0f;
    float diff = state->ball.y - bot_center_y;

    if (fabsf(diff) <= 2.0f) {
        return;
    }

    float max_step = bot->speed * dt;
    bot->y += clampf(diff, -max_step, max_step);
}

void handle_input(struct GameState *state, float dt)
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            state->is_running = false;
            return;
        }
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                state->is_running = false;
                return;
            }
            if (event.key.keysym.sym == SDLK_SPACE || event.key.keysym.sym == SDLK_p) {
                state->is_paused = !state->is_paused;
            }
        }
    }

    if (state->is_paused) {
        return;
    }

    const Uint8 *keys = SDL_GetKeyboardState(NULL);
    if (keys[SDL_SCANCODE_UP]) {
        state->left_paddle.y -= state->left_paddle.speed * dt;
    }
    if (keys[SDL_SCANCODE_DOWN]) {
        state->left_paddle.y += state->left_paddle.speed * dt;
    }
    clamp_paddle(&state->left_paddle, state->screen_h);

    update_bot(state, dt);
    clamp_paddle(&state->right_paddle, state->screen_h);
}
