#include <stdio.h>
#include <unistd.h>
#include <inttypes.h>
#include <raylib.h>

typedef uint64_t u64;
typedef uint32_t u32;
typedef uint16_t u16;
typedef uint8_t u8;

typedef int64_t i64;
typedef int32_t i32;
typedef int16_t i16;
typedef int8_t i8;

#define SCREEN_W 540
#define SCREEN_H 360
#define FPS 60

#define INITIAL_COIL_EXTENSION 30
#define COIL_LEN 50
#define INITIAL_COIL_START (Vector2) {SCREEN_W/2-COIL_LEN/2, SCREEN_H-1}
#define INITIAL_COIL_END (Vector2) {SCREEN_W/2+COIL_LEN/2, SCREEN_H-1}
#define INITIAL_COIL_ANGLE 0

#define BALL_RADIUS 20.0f
#define INITIAL_BALL_START (Vector2) {SCREEN_W/2, 0}

// coefficient of restitution bounce model

/* BALL TODO:
- get the time it takes for the ball to hit the spring
use that time for the time pattern

(simulate a heavier ball)


*/

/* SPRING TODO:
    when the ball touches the spring's end, have the spring compress

    once the ball leaves the spring, have the spring decompress

    (based on ball's mass and velocity)

*/

/* future possible tiny physics engine project */

typedef struct {
    Vector2 pos;
    float radius;
    float y_velocity;
} Ball;

typedef struct {
    Vector2 start_pos;
    Vector2 end_pos;
} Line;

void draw_spring(Line *end_coil) {
    Vector2 coil_start = INITIAL_COIL_START;
    Vector2 coil_end = INITIAL_COIL_END;
    for (i8 i=0; i<11; ++i) {
        DrawLine(coil_start.x, coil_start.y-i, coil_end.x, coil_end.y-i, RED);
        if (i & 1) coil_end.y -= INITIAL_COIL_EXTENSION;
        else coil_start.y -= INITIAL_COIL_EXTENSION;
    }
    end_coil->start_pos = coil_start;
    end_coil->end_pos = coil_end;
}

void draw_ball(Ball *ball) {
    DrawCircleV(ball->pos, ball->radius, RED);
}

void update_ball(Ball *ball, Line *end_coil) {
    if (CheckCollisionCircleLine(ball->pos, ball->radius, end_coil->start_pos, end_coil->end_pos)) return;
    ball->pos.y += ball->y_velocity;
}

void sim() {
    SetTargetFPS(FPS);
    InitWindow(SCREEN_W, SCREEN_H, "Spring");
    Ball ball = {
        .pos = INITIAL_BALL_START,
        .radius = BALL_RADIUS,
        .y_velocity = 5.0f
    };
    Line end_coil = {0};

    while (!WindowShouldClose()) {
        // update
        update_ball(&ball, &end_coil);
        // draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw_ball(&ball);
        draw_spring(&end_coil);
        EndDrawing();
    }
    CloseWindow();
}

int main(void) {
    sim();
}
