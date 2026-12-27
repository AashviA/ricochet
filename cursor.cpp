#include <raylib.h>
#include <raymath.h>
#include "cursor.h"
float dt = 1.0f / 60.0f;
void Cursor::update(){
    pos = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        color = ::Color{static_cast<unsigned char>(GetRandomValue(0, 255)),
                        static_cast<unsigned char>(GetRandomValue(0, 255)),
                        static_cast<unsigned char>(GetRandomValue(0, 255)),
                        255};
}

void Cursor::draw() const{
    DrawCircleV(pos, rad, color);
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
        DrawCircleV({(float)GetMouseX(), (float)GetMouseY()}, 200, Fade(BLACK, 0.2f));
    }
}
void Cursor::blackHole(Particle& p, float dt){
    Vector2 d{GetMouseX()-p.x,GetMouseY()-p.y};
    Vector2 unitd{0.0f, 0.0f};
    int influenceRad{200};
    float len = Vector2Length(d);
    if (len>0.0001f){
        unitd={d.x/len,d.y/len};
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)){
            if (Vector2Length(d)<influenceRad){
                float k{50000000.0f};
                float epsilon{900.0f};
                float maxAccel{5000.0f};
                p.ax= (k*unitd.x)/((len*len)+epsilon);
                p.ay= (k*unitd.y)/((len*len)+epsilon);
                float accelMag = Vector2Length({p.ax, p.ay});
                if (accelMag > maxAccel) {
                    p.ax = (p.ax / accelMag) * maxAccel;
                    p.ay = (p.ay / accelMag) * maxAccel;
                }
                p.vx+=p.ax*dt;
                p.vy+=p.ay*dt;
            }
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT) && len<influenceRad){
            float flingSpeed{600.0f};
            p.vx-=flingSpeed*(1-len/influenceRad)*unitd.x;
            p.vy-=flingSpeed*(1-len/influenceRad)*unitd.y;
        }
    }
}

