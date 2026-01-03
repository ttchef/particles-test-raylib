
#include "common.h"
#include "particle.h"

#include "darray.c"
#include "particle.c"
#include <raylib.h>

#define PHYSICS_SUBSTEPS (8)
#define RAND_COLOR_VAL (rand() % 200 + 55)

int main() {
    InitWindow(WIDTH, HEIGHT, "Particles");
    SetTargetFPS(60);

    Particle* particles = darrayCreate(Particle);
    for (int32_t i = 0; i < 100; i++) {
        Particle p = {
            .pos.x = rand() % WIDTH,
            .pos.y = rand() % HEIGHT,
            .radius = rand() % 20 + 5,
            .color = (Color){RAND_COLOR_VAL, RAND_COLOR_VAL, RAND_COLOR_VAL, 255},
        };
        p.oldPos = p.pos;
        darrayPush(particles, p);
    }

    Vector2 gravity = (Vector2){0.0f, 1000.0f};
    Vector2 constraintCenter = (Vector2){WIDTH / 2, HEIGHT / 2};
    float constraintRadius = 400.0f;

    float dt = 0.0f;
    while (!WindowShouldClose()) {
        dt = GetFrameTime();

        const uint32_t subSteps = PHYSICS_SUBSTEPS;
        const float subDt = dt / (float)subSteps;

        for (int32_t i = subSteps; i--;) {
            applyGravity(particles, gravity);
            applyCircleConstraint(particles, constraintCenter, constraintRadius);
            applyCollision(particles);
            updateParticles(particles, subDt);
        }

        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangle(0, 0, WIDTH, HEIGHT, GRAY);
            DrawCircleV(constraintCenter, constraintRadius, BLACK);
            drawParticles(particles);
        EndDrawing();
    }

    CloseWindow();
}

