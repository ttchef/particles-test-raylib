
#include "darray.h"
#define STB_IMAGE_IMPLEMENTATION
#include "common.h"
#include "particle.h"

#include "darray.c"
#include "particle.c"
#include <raylib.h>

#define PHYSICS_SUBSTEPS (8)
#define FIXED_DT (1.0f / 120.0f)

Color getColorFromIndex(uint8_t* data, int width, int height, Vector2 pos, Vector2 center, float radius) {
    int x = (int)(pos.x * (float)width  / (float)WIDTH);
    int y = (int)(pos.y * (float)height / (float)HEIGHT);

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= width)  x = width  - 1;
    if (y >= height) y = height - 1;

    int idx = (y * width + x) * 4;

    return (Color){
        data[idx + 0],
        data[idx + 1],
        data[idx + 2],
        data[idx + 3]
    };
}

int32_t main(int32_t argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %%s -> filepath to image\n");
        return 0;
    }

    InitWindow(WIDTH, HEIGHT, "Particles");
    SetTargetFPS(120);

    Particle* particles = darrayCreate(Particle);

    Vector2 gravity = (Vector2){0.0f, 1000.0f};
    Vector2 constraintCenter = (Vector2){WIDTH / 2.0f, HEIGHT / 2.0f};
    float constraintRadius = 400.0f;

    float spawnAngle = 0.0f;
    Vector2 spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
    float time = 0.0f;
    while (darrayLength(particles) < 830) {
        time += FIXED_DT;

        if (time > 0.0001f) {
            time = 0.0f;
            spawnAngle += 0.1f;
            spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
            addRandomParticle(&particles, spawnPos, (Vector2){0, 0});
        }

        const uint32_t subSteps = PHYSICS_SUBSTEPS;
        const float subDt = FIXED_DT / (float)subSteps;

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

    //stbi_set_flip_vertically_on_load(1);
    int32_t width, height, channels;
    uint8_t* data = stbi_load(argv[1], &width, &height, &channels, 4);
    if (!data) {
        fprintf(stderr, "Failed to load image: %s\n", argv[1]);
        exit(1);
    }

    fprintf(stderr, "Loaded image: %s\n\t%dx%d\n\tChannels: %d\n", argv[1], width, height, channels);

    spawnAngle = 0.0f;
    spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
    Particle* particles2 = darrayCreate(Particle);
    time = 0.0f;

    while (darrayLength(particles2) < darrayLength(particles)) {
        time += FIXED_DT;

        if (time > 0.0001f) {
            time = 0.0f;
            spawnAngle += 0.1f;
            spawnPos = (Vector2){WIDTH / 2.0f + cosf(spawnAngle) * constraintRadius * 0.75f, HEIGHT / 2.0f + sinf(spawnAngle) * constraintRadius * 0.75f};
            int32_t idx = darrayLength(particles2);
            Particle p = particles[idx];
            p.pos = spawnPos;
            p.oldPos = spawnPos;
            p.color = getColorFromIndex(data, width, height, particles[idx].pos, constraintCenter, constraintRadius);
            darrayPush(particles2, p);
        }

        const uint32_t subSteps = PHYSICS_SUBSTEPS;
        const float subDt = FIXED_DT / (float)subSteps;

        for (int32_t i = subSteps; i--;) {
            applyGravity(particles2, gravity);
            applyCircleConstraint(particles2, constraintCenter, constraintRadius);
            applyCollision(particles2);
            updateParticles(particles2, subDt);
        }

        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangle(0, 0, WIDTH, HEIGHT, GRAY);
            DrawCircleV(constraintCenter, constraintRadius, BLACK);
            drawParticles(particles2);
        EndDrawing();
    }

    while (!WindowShouldClose()) {
        const uint32_t subSteps = PHYSICS_SUBSTEPS;
        const float subDt = FIXED_DT / (float)subSteps;

        for (int32_t i = subSteps; i--;) {
            applyGravity(particles2, gravity);
            applyCircleConstraint(particles2, constraintCenter, constraintRadius);
            applyCollision(particles2);
            updateParticles(particles2, subDt);
        }

        BeginDrawing();
            ClearBackground(BLACK);
            DrawRectangle(0, 0, WIDTH, HEIGHT, GRAY);
            DrawCircleV(constraintCenter, constraintRadius, BLACK);
            drawParticles(particles2);
        EndDrawing();
    }

    stbi_image_free(data);
    darrayDestroy(particles);
    darrayDestroy(particles2);
    CloseWindow();
}

