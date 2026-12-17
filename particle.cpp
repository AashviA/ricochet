#include <raylib.h>
#include <cmath>
#include "particle.h"
void drawParticle(const Particle& p){
    DrawCircleV(Vector2{(float)p.x,(float)p.y},p.rad, p.color);
}
void updateParticle(Particle& p, float dt){
    p.vy += (p.g)*dt;
    p.x += (p.vx)*dt;
    p.y += (p.vy)*dt;
    if (p.y + p.rad > screenHeight){
        p.y = screenHeight - p.rad;
        p.vy = -p.vy * p.e;
        if (std::abs(p.vy) < 30.0f) p.vy = 0.0f;
    }
    if (p.x + p.rad > screenWidth){
        p.x = screenWidth - p.rad;
        p.vx = -p.vx * p.e;
    }
    if (p.x - p.rad < 0){
        p.x = p.rad;
        p.vx = -p.vx * p.e;
    }
    if (p.y - p.rad < 0){
        p.y = p.rad;
        p.vy = -p.vy * p.e;
    }
}
