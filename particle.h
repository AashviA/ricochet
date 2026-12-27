#pragma once
#include <raylib.h>
const int screenWidth = 800;
const int screenHeight = 450;

struct Particle{
    float x{GetRandomValue(50,screenWidth-50)};
    float y{GetRandomValue(50,screenHeight/2)};
    float vx{GetRandomValue(-300, 300)};
    float vy{GetRandomValue(-200,100)};
    float g{980.0f};
    float e{0.75f}; //Restitution
    int rad{GetRandomValue(10,25)};
    ::Color color{static_cast<unsigned char>(GetRandomValue(0, 255)),
                  static_cast<unsigned char>(GetRandomValue(0, 255)),
                  static_cast<unsigned char>(GetRandomValue(0, 255)),
                  255};
    int m{rad*rad};
    float ax;
    float ay;
};

void drawParticle(const Particle& p);
void updateParticle(Particle& p, float dt);
void resolvePair(Particle& a, Particle& b);