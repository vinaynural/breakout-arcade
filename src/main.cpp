//----------------------------------------------------------------------------------
// main.cpp - Entry Point
//----------------------------------------------------------------------------------

#include "raylib.h"
#include "../include/game.h"

int main() {
    Game game;
    game.Init();
    
    while (!game.ShouldClose()) {
        float dt = GetFrameTime();
        game.Update(dt);
        game.Draw();
    }
    
    CloseWindow();
    return 0;
}
