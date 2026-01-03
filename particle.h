
#ifndef PARTICLE_H
#define PARTICLE_H

#include "common.h"
#include <raylib.h>

typedef struct Particle {
    Vector2 oldPos;
    Vector2 pos;
    Vector2 acc;
    float radius;
    Color color;
} Particle;

void addRandomParticle(Particle** particles, Vector2 spawn, Vector2 acc);
void updateParticles(Particle* particles, float dt);
void applyGravity(Particle* particles, Vector2 gravity);
void applyCircleConstraint(Particle* particles, Vector2 center, float radius);
void applyCollision(Particle* particles);
void drawParticles(Particle* particles);

#endif // PARTICLE_H
