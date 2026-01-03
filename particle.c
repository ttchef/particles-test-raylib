
#include "particle.h"

#define RAND_COLOR_VAL (rand() % 200 + 55)

void addRandomParticle(Particle **particles, Vector2 spawn, Vector2 acc) {
    if (!*particles) return;
    Particle p = {
        .pos = spawn,
        .acc = acc,
        .radius = rand() % 20 + 5,
        .color = (Color){RAND_COLOR_VAL, RAND_COLOR_VAL, RAND_COLOR_VAL, 255},
    };
    p.oldPos = p.pos;
    Particle* tmp = *particles;
    darrayPush(tmp, p);
    *particles = tmp;
}

void updateParticles(Particle* particles, float dt) {
    if (!particles) return;
    for (int32_t i = 0; i < darrayLength(particles); i++) {
        Particle* p = &particles[i];
        const Vector2 vel = Vector2Subtract(p->pos, p->oldPos);
        p->oldPos = p->pos;
        p->pos = Vector2Add(Vector2Add(vel, p->pos), Vector2Scale(p->acc, dt * dt));
        p->acc = (Vector2){0, 0};
    }
}

void applyGravity(Particle* particles, Vector2 gravity) {
    if (!particles) return;
    for (int32_t i = 0; i < darrayLength(particles); i++) {
        Particle* p = &particles[i];
        p->acc = Vector2Add(p->acc, gravity);
    }
}

void applyCircleConstraint(Particle *particles, Vector2 center, float radius) {
    if (!particles) return;
    for (int32_t i = 0; i < darrayLength(particles); i++) {
        Particle* p = &particles[i];
        const Vector2 toObj = Vector2Subtract(p->pos, center);
        const float dist = Vector2Length(toObj);

        if (dist > radius - p->radius) {
            Vector2 n = Vector2Normalize(toObj);
            p->pos = Vector2Add(center, Vector2Scale(n, radius - p->radius));
        }
    }
}

void applyCollision(Particle *particles) {
    if (!particles) return;
    for (int32_t i = 0; i < darrayLength(particles); i++) {
        Particle* a = &particles[i];
        for (int32_t j = i + 1; j < darrayLength(particles); j++) {
            Particle* b = &particles[j];
            const Vector2 collisionAxis = Vector2Subtract(b->pos, a->pos);
            const float dist = Vector2Length(collisionAxis);
            const float minDist = a->radius + b->radius;

            if (dist < minDist) {
                const Vector2 n = Vector2Normalize(collisionAxis);
                const float delta = minDist - dist;
                a->pos = Vector2Subtract(a->pos, Vector2Scale(n, 0.5f * delta));
                b->pos = Vector2Add(b->pos, Vector2Scale(n, 0.5f * delta));
            }
        }
    }
}

void drawParticles(Particle* particles) {
    if (!particles) return;
    for (int32_t i = 0; i < darrayLength(particles); i++) {
        Particle* p = &particles[i];
        DrawCircle(p->pos.x, p->pos.y, p->radius, p->color);
    }
}

