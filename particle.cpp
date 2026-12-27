#include <raylib.h>
#include <cmath>
#include "particle.h"
void drawParticle(const Particle& p){
    DrawCircleV(Vector2{(float)p.x,(float)p.y},p.rad, p.color);
}
void updateParticle(Particle& p, float dt){
    p.vy += (p.g)*dt;
    float maxSpeed = 1200.0f;
    float speed = std::sqrt(p.vx * p.vx + p.vy * p.vy);
    if (speed > maxSpeed) {
        p.vx = (p.vx / speed) * maxSpeed;
        p.vy = (p.vy / speed) * maxSpeed;
    }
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
void resolvePair(Particle& a, Particle& b){
    float dx = b.x-a.x;
    float dy = b.y-a.y;
    float dSq= (dx*dx)+(dy*dy);
    if (dSq < (a.rad+b.rad)*(a.rad+b.rad)){
        float d = std::sqrt(dSq);
        Vector2 n;
        if (d==0){
            n={1.0f,0.0f};
        }
        else {n={dx / d, dy / d};}
        float overlap = (a.rad + b.rad) - d;
        a.x-=((n.x)*overlap/2.0f);
        a.y-=((n.y)*overlap/2.0f);
        b.x+=((n.x)*overlap/2.0f);
        b.y+=((n.y)*overlap/2.0f);
        float vxRel=a.vx-b.vx;
        float vyRel=a.vy-b.vy;
        float vn{(vxRel*(n.x))+(vyRel*(n.y))};
        if (vn <= 0.0f) return;
        float J{((1.0f+a.e)*vn)/((1.0f/a.m)+(1.0f/b.m))};
        a.vx-=(J/a.m)*n.x;
        a.vy-=(J/a.m)*n.y;
        b.vx+=(J/b.m)*n.x;
        b.vy+=(J/b.m)*n.y;
    }

}