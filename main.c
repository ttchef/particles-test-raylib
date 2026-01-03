
#include "common.h"
#include "particle.h"

#include "darray.c"
#include "particle.c"
#include <raylib.h>

#define PHYSICS_SUBSTEPS (8)

int main() {
    InitWindow(WIDTH, HEIGHT, "Particles");
    SetTargetFPS(60);

    Particle* particles = darrayCreate(Particle);

    Vector2 gravity = (Vector2){0.0f, 1000.0f};
    Vector2 constraintCenter = (Vector2){WIDTH / 2, HEIGHT / 2};
    float constraintRadius = 400.0f;

    float spawnAngle = 0.0f;
    Vector2 spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
    float dt = 0.0f;
    float time = 0.0f;
    while (!WindowShouldClose()) {
        dt = GetFrameTime();
        time += dt;

        if (time > 0.1f) {
            time = 0.0f;
            spawnAngle += 0.1f;
            spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
            addRandomParticle(&particles, spawnPos, (Vector2){0, 0});
        }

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

    darrayDestroy(particles);

    CloseWindow();
}

