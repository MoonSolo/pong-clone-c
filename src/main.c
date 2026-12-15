#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include <SDL.h>

#include "data.h"
#include "init.h"
#include "input.h"
#include "physics.h"

#define SCREEN_W 800
#define SCREEN_H 600

struct Glyph {
    char c;
    unsigned char rows[7];
};

static const struct Glyph FONT[] = {
    {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
    {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'2', {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}},
    {'3', {0x0E, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0E}},
    {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
    {'5', {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}},
    {'6', {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}},
    {'7', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}},
    {'8', {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}},
    {'9', {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}},
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'D', {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}},
    {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
    {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
};

static const unsigned char *find_glyph(char c)
{
    size_t count = sizeof(FONT) / sizeof(FONT[0]);
    for (size_t i = 0; i < count; i++) {
        if (FONT[i].c == c) {
            return FONT[i].rows;
        }
    }
    return NULL;
}

static float text_width(const char *text, float pixel)
{
    float chars = (float)strlen(text);
    if (chars == 0.0f) {
        return 0.0f;
    }
    return (chars * 6.0f - 1.0f) * pixel;
}

static void draw_text(SDL_Renderer *renderer, const char *text,
                      float center_x, float y, float pixel)
{
    float x = center_x - text_width(text, pixel) / 2.0f;

    for (const char *p = text; *p != '\0'; p++) {
        const unsigned char *rows = find_glyph(*p);
        if (rows != NULL) {
            for (int r = 0; r < 7; r++) {
                for (int c = 0; c < 5; c++) {
                    if (rows[r] & (1 << (4 - c))) {
                        SDL_FRect rect = {x + (float)c * pixel, y + (float)r * pixel, pixel, pixel};
                        SDL_RenderFillRectF(renderer, &rect);
                    }
                }
            }
        }
        x += 6.0f * pixel;
    }
}

static void draw_filled_circle(SDL_Renderer *renderer, float cx, float cy, float radius)
{
    int r = (int)radius;
    for (int dy = -r; dy <= r; dy++) {
        float half = sqrtf(radius * radius - (float)(dy * dy));
        SDL_FRect rect = {cx - half, cy + (float)dy, half * 2.0f, 1.0f};
        SDL_RenderFillRectF(renderer, &rect);
    }
}

static void render(SDL_Renderer *renderer, const struct GameState *state)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    const float dash_h = 12.0f;
    const float gap = 10.0f;
    const float line_w = 4.0f;
    for (float y = 0.0f; y < (float)state->screen_h; y += dash_h + gap) {
        SDL_FRect dash = {state->screen_w / 2.0f - line_w / 2.0f, y, line_w, dash_h};
        SDL_RenderFillRectF(renderer, &dash);
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    char left_text[16];
    char right_text[16];
    SDL_snprintf(left_text, sizeof(left_text), "%d", state->left_paddle.score);
    SDL_snprintf(right_text, sizeof(right_text), "%d", state->right_paddle.score);
    draw_text(renderer, left_text, state->screen_w * 0.25f, 40.0f, 4.0f);
    draw_text(renderer, right_text, state->screen_w * 0.75f, 40.0f, 4.0f);

    SDL_FRect left = {state->left_paddle.x, state->left_paddle.y,
                      state->left_paddle.width, state->left_paddle.height};
    SDL_FRect right = {state->right_paddle.x, state->right_paddle.y,
                       state->right_paddle.width, state->right_paddle.height};
    SDL_RenderFillRectF(renderer, &left);
    SDL_RenderFillRectF(renderer, &right);

    draw_filled_circle(renderer, state->ball.x, state->ball.y, state->ball.radius);

    if (state->is_paused) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        draw_text(renderer, "PAUSED", state->screen_w / 2.0f, state->screen_h / 2.0f - 21.0f, 6.0f);
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Pong",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          SCREEN_W, SCREEN_H, 0);
    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1,
                                                SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    struct GameState state;
    init_game(&state, SCREEN_W, SCREEN_H);

    Uint64 freq = SDL_GetPerformanceFrequency();
    Uint64 last_time = SDL_GetPerformanceCounter();

    while (state.is_running) {
        Uint64 now = SDL_GetPerformanceCounter();
        float dt = (float)(now - last_time) / (float)freq;
        last_time = now;

        if (dt > 0.05f) {
            dt = 0.05f;
        }

        handle_input(&state, dt);
        update_physics(&state, dt);
        render(renderer, &state);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
