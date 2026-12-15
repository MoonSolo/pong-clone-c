#ifndef DATA_H
#define DATA_H

#include <stdbool.h>

struct Vec2 {
    float x;
    float y;
};

struct Paddle {
    float x;
    float y;
    float width;
    float height;
    float speed;
    int score;
};

struct Ball {
    float x;
    float y;
    float vx;
    float vy;
    float radius;
    float base_speed;
    float max_speed;
};

struct GameState {
    int screen_w;
    int screen_h;
    struct Paddle left_paddle;
    struct Paddle right_paddle;
    struct Ball ball;
    bool is_paused;
    bool is_running;
};

#endif
