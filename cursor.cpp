#include <raylib.h>
#include "cursor.h"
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
}