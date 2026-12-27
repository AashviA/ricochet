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
        const float dt = 1.0f / 60.0f;
        Vector2 mousePos = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            Particle p;
            p.x = mousePos.x; 
            p.y = mousePos.y;
            Particles.push_back(p); 
        }
        if (IsKeyPressed(KEY_B)){
            for (int i=0;i<500;i++){
                Particle p;
                Particles.push_back(p); 
            }
        }
        for (Particle& p : Particles){
                cursor.blackHole(p, dt);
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
            for (Particle& p : Particles){
                drawParticle(p);
            }
            DrawText(TextFormat("X: %.0f, Y: %.0f",mousePos.x,mousePos.y), 10, screenHeight-30, 20, BLACK);
            DrawText(TextFormat("FPS: %d, Count: %zu",GetFPS(), Particles.size()),10,10,20,BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}
