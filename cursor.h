#pragma once
#include <raylib.h>
#include "particle.h"
class Cursor{
    private:
        Vector2 pos;
        float rad;
        Color color=DARKBLUE;
    public:
        Cursor() {
            pos = Vector2{-100.0f, -100.0f};
            rad = 30.0f;
        };
        void update();
        void draw() const;
        void blackHole(Particle& p, float dt);
};
