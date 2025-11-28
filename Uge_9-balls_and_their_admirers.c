#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 400
#define TITLE "Orbiters Balls"
#define BALL_COUNT 100
#define FPS 60
#define VEL_MAX 5
#define RADIUS_MAX 20
#define RADIUS_MIN 5

static Color COLORS[] = {
    RED, GREEN, BLUE, YELLOW, ORANGE, PURPLE, PINK, SKYBLUE, MAROON, LIME
    
};

typedef struct Ball {
    int posx, posy;
    int velx, vely;
    int radius;
    Color color;
    struct Ball *follows;   // Den bold denne bold følger
} Ball;

static Ball balls[BALL_COUNT];

// Init én bold med tilfældige værdier
static Ball *init_ball_random(Ball *p) {
    p->posx = rand() % WIDTH;
    p->posy = rand() % HEIGHT;

    p->velx = -VEL_MAX + (rand() % (2 * VEL_MAX + 1));
    p->vely = -VEL_MAX + (rand() % (2 * VEL_MAX + 1));

    p->radius = RADIUS_MIN + (rand() % (RADIUS_MAX - RADIUS_MIN + 1));

    size_t colors_count = sizeof(COLORS) / sizeof(COLORS[0]);
    p->color = COLORS[rand() % colors_count];

    p->follows = NULL;  // C: brug NULL (ikke nullptr)
    return p;
}

// Init alle bolde og få hver til at følge en anden (ikke sig selv)
static void init_balls_random(void) {
    for (size_t i = 0; i < BALL_COUNT; i++) {
        init_ball_random(&balls[i]);

        Ball *target = &balls[i];
        while (target == &balls[i]) {
            target = &balls[rand() % BALL_COUNT];
        }
        balls[i].follows = target;
    }
}

static Ball *draw_ball(Ball *p) {
    DrawCircle(p->posx, p->posy, p->radius, p->color);
    return p;
}

static Ball *update_pos(Ball *p) {
    p->posx = (WIDTH  + p->posx + p->velx) % WIDTH;
    p->posy = (HEIGHT + p->posy + p->vely) % HEIGHT;
    return p;
}

static Ball *update_vel_for_following(Ball *p) {
    int errx = p->follows->posx - p->posx;
    int erry = p->follows->posy - p->posy;
    p->velx = (errx >= 0) ? 1 : -1;
    p->vely = (erry >= 0) ? 1 : -1;
    return p;
}

static void update_elements(void) {
    for (size_t i = 0; i < BALL_COUNT; ++i) {
        draw_ball(update_pos(update_vel_for_following(&balls[i])));
    }
}

int main(void) {
    InitWindow(WIDTH, HEIGHT, TITLE);
    SetTargetFPS(FPS);

    srand((unsigned)time(NULL));  // seed RNG én gang
    init_balls_random();

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE); // ryd først
        update_elements();         // tegn bagefter
        EndDrawing();
    }

    CloseWindow();
    return 0;
}