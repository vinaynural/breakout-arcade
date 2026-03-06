//----------------------------------------------------------------------------------
// game.h - Core Game State and Management
// Defines the main game wrapper, loop states, and high-level progression.
//----------------------------------------------------------------------------------

#pragma once

#include "raylib.h"
#include "paddle.h"
#include "ball.h"
#include "brick.h"
#include <vector>

enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAMEOVER,
    WIN
};

class Game {
public:
    Game();
    
    void Init();       // Full game initialization
    void Reset();      // Reset for a new playthrough
    void Update(float dt); // Main update loop
    void Draw();       // Main rendering loop

    bool ShouldClose() const; // Check if Raylib window should close

private:
    void HandleInput();
    void CheckCollisions();
    void SetupBricks();
    void DrawHUD();
    void DrawMenu();
    void DrawGameOver();
    void DrawWin();
    void DrawPaused();

    GameState state;
    
    int score;
    int lives;
    int bricksDestroyed;
    
    // Game Entities
    Paddle paddle;
    Ball ball;
    std::vector<Brick> bricks;

    // Consts 
    static constexpr int SCREEN_WIDTH = 800;
    static constexpr int SCREEN_HEIGHT = 600;
    static constexpr int BRICK_ROWS = 6;
    static constexpr int BRICK_COLS = 10;
};
