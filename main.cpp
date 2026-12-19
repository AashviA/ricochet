#include <raylib.h>
#include <vector>
#include "cursor.h"
#include "particle.h"
int main(){
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "ricochet");
    SetTargetFPS(60);   
    Cursor cursor;
    std::vector<Particle> Particles;
    
    while (!WindowShouldClose()){ // Detect window close button or ESC key
        cursor.update();
        float dt = GetFrameTime();
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            Particle p;
            Particles.push_back(p);
            updateParticle(p, dt);
        }
        for (int i=0;i<Particles.size();i++){
            for (int j=i+1;j<Particles.size();j++){
                resolvePair(Particles[i],Particles[j]);
            }
        }
        BeginDrawing();
            ClearBackground(RAYWHITE);
            cursor.draw();
            Vector2 mousePos=GetMousePosition();
            DrawText(TextFormat("X: %.0f, Y: %.0f",mousePos.x,mousePos.y), 10, screenHeight-30, 20, BLACK);
            for (Particle& p : Particles){
                drawParticle(p);
                updateParticle(p, dt);
            }
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}
