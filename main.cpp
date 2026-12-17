#include <raylib.h>
#include "cursor.h"
int main(){
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "raylib-cursor");
    SetTargetFPS(60);   
    Cursor cursor;
    while (!WindowShouldClose()){ // Detect window close button or ESC key
        cursor.update();
        BeginDrawing();
            ClearBackground(RAYWHITE);
            cursor.draw();
            Vector2 mousePos=GetMousePosition();
            DrawText(TextFormat("X: %.0f, Y: %.0f",mousePos.x,mousePos.y), 10, screenHeight-30, 20, BLACK);
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}
