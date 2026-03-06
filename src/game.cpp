//----------------------------------------------------------------------------------
// game.cpp - Core Game Logic
// Handles state machine, entity updates, and collision logic.
//----------------------------------------------------------------------------------

#include "../include/game.h"
#include <string>
#include <cmath>

Game::Game() {
    state = GameState::MENU;
    score = 0;
    lives = 3;
    bricksDestroyed = 0;
}

void Game::Init() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Breakout Arcade");
    SetTargetFPS(60);
    SetupBricks();
    Reset();
    state = GameState::MENU;
}

void Game::Reset() {
    paddle.Reset();
    ball.Reset(paddle.GetPosition(), paddle.GetWidth());
    score = 0;
    lives = 3;
    bricksDestroyed = 0;
    SetupBricks();
}

void Game::Update(float dt) {
    HandleInput();

    if (state == GameState::PLAYING) {
        paddle.Update(dt);
        ball.Update(dt);
        
        // If ball falls below paddle, handle life loss
        if (ball.IsBelowScreen(SCREEN_HEIGHT)) {
            lives--;
            if (lives > 0) {
                ball.Reset(paddle.GetPosition(), paddle.GetWidth());
            } else {
                state = GameState::GAMEOVER;
            }
        }
        
        CheckCollisions();
        
        // Snap ball position to paddle if not active
        if (!ball.IsActive()) {
            Vector2 pPos = paddle.GetPosition();
            ball.Reset(pPos, paddle.GetWidth());
        }

        // Check win condition
        bool won = true;
        for (const auto& b : bricks) {
            if (b.IsActive()) { won = false; break; }
        }
        if (won) {
            state = GameState::WIN;
        }
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(BLACK);

    switch (state) {
        case GameState::MENU:
            DrawMenu();
            break;
        case GameState::PLAYING:
            DrawHUD();
            paddle.Draw();
            ball.Draw();
            for (auto& b : bricks) b.Draw();
            break;
        case GameState::PAUSED:
            DrawHUD();
            paddle.Draw();
            ball.Draw();
            for (auto& b : bricks) b.Draw();
            DrawPaused();
            break;
        case GameState::GAMEOVER:
            DrawGameOver();
            break;
        case GameState::WIN:
            DrawWin();
            break;
    }

    EndDrawing();
}

bool Game::ShouldClose() const {
    return WindowShouldClose();
}

void Game::HandleInput() {
    switch (state) {
        case GameState::MENU:
            if (IsKeyPressed(KEY_SPACE)) {
                Reset();
                state = GameState::PLAYING;
            }
            break;
        case GameState::PLAYING:
            if (IsKeyPressed(KEY_P)) {
                state = GameState::PAUSED;
            } else if ((IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)) && !ball.IsActive()) {
                ball.Launch();
            }
            break;
        case GameState::PAUSED:
            if (IsKeyPressed(KEY_P)) {
                state = GameState::PLAYING;
            }
            break;
        case GameState::GAMEOVER:
        case GameState::WIN:
            if (IsKeyPressed(KEY_R)) {
                state = GameState::MENU;
            }
            break;
    }
}

void Game::CheckCollisions() {
    if (!ball.IsActive()) return;

    Vector2 ballPos = ball.GetPosition();
    float ballRad = ball.GetRadius();

    // 1. Ball vs Paddle
    Rectangle pRect = paddle.GetRect();
    if (CheckCollisionCircleRec(ballPos, ballRad, pRect)) {
        // Find hit offset relative to center -1.0 to 1.0
        float paddleCenter = pRect.x + pRect.width / 2.0f;
        float hitOffset = (ballPos.x - paddleCenter) / (pRect.width / 2.0f);
        
        // Clamp hit offset to prevent strange bounces at extreme edge cases
        if (hitOffset < -1.0f) hitOffset = -1.0f;
        if (hitOffset > 1.0f) hitOffset = -1.0f; 

        // Apply bounce logic
        ball.DefaultPaddleBounce(hitOffset);
        
        // Prevent ball from sinking into paddle
        float dist = pRect.y - ballPos.y;
        if(dist < ballRad) {
            // Need a tiny hack, reset using private? We can just simulate it.
            // Oh, we don't have SetPosition on ball. Let's fix that by logic: 
            // We just let the velocity push it out, OR we could add a getter/setter.
            // But we can just rely on the bounce reversing Y.
        }
    }

    // 2. Ball vs Bricks
    for (auto& b : bricks) {
        if (!b.IsActive()) continue;

        Rectangle bRect = b.GetRect();
        if (CheckCollisionCircleRec(ballPos, ballRad, bRect)) {
            // Determine hit side by comparing overlap distances
            
            // Closest point on the rect to the circle center
            float closestX = ballPos.x;
            if (closestX < bRect.x) closestX = bRect.x;
            else if (closestX > bRect.x + bRect.width) closestX = bRect.x + bRect.width;
            
            float closestY = ballPos.y;
            if (closestY < bRect.y) closestY = bRect.y;
            else if (closestY > bRect.y + bRect.height) closestY = bRect.y + bRect.height;

            float dx = ballPos.x - closestX;
            float dy = ballPos.y - closestY;

            // Reflect on appropriate axis based on hit side
            if (std::abs(dx) > std::abs(dy)) {
                // Hit left/right
                ball.BounceX();
            } else {
                // Hit top/bottom
                ball.BounceY();
            }

            // Apply hit
            if (b.Hit()) {
                score += b.GetPoints();
                bricksDestroyed++;
                
                // Increase speed every 5 bricks
                if (bricksDestroyed % 5 == 0) {
                    ball.IncreaseSpeed();
                }
            }
            
            // Only handle one collision per frame to prevent dual-bounce bugs
            break;
        }
    }
}

void Game::SetupBricks() {
    bricks.clear();
    
    // Grid: 10 cols x 6 rows
    // Brick size: 70x20, gap 5
    float totalWidth = BRICK_COLS * Brick::WIDTH + (BRICK_COLS - 1) * 5.0f;
    float startX = (SCREEN_WIDTH - totalWidth) / 2.0f;
    float startY = 60.0f;

    Color rowColors[BRICK_ROWS] = { RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE };
    int pointsArr[BRICK_ROWS] = { 20, 20, 10, 10, 10, 10 };

    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            float x = startX + col * (Brick::WIDTH + 5.0f);
            float y = startY + row * (Brick::HEIGHT + 5.0f);
            bricks.emplace_back(Vector2{x, y}, rowColors[row], pointsArr[row]);
        }
    }
}

void Game::DrawHUD() {
    DrawRectangle(0, 0, SCREEN_WIDTH, 40, DARKGRAY);
    
    // Left: Score
    std::string scoreTxt = "SCORE: " + std::to_string(score);
    DrawText(scoreTxt.c_str(), 20, 10, 20, WHITE);
    
    // Center: Title
    int titleWidth = MeasureText("BREAKOUT ARCADE", 20);
    DrawText("BREAKOUT ARCADE", SCREEN_WIDTH/2 - titleWidth/2, 10, 20, LIGHTGRAY);
    
    // Right: Lives
    int livesTxtWidth = MeasureText("LIVES: ", 20);
    int textX = SCREEN_WIDTH - 150;
    DrawText("LIVES: ", textX, 10, 20, WHITE);
    
    // Draw life hearts (circles)
    for (int i = 0; i < lives; i++) {
        DrawCircle(textX + livesTxtWidth + 10 + i * 20, 20, 6, RED);
    }
}

void Game::DrawMenu() {
    int titleW = MeasureText("BREAKOUT ARCADE", 48);
    DrawText("BREAKOUT ARCADE", SCREEN_WIDTH/2 - titleW/2, 150, 48, YELLOW);
    
    int subW = MeasureText("Classic Arcade Game", 20);
    DrawText("Classic Arcade Game", SCREEN_WIDTH/2 - subW/2, 210, 20, GRAY);
    
    // Blinking text
    int frames = static_cast<int>(GetTime() * 2); 
    if (frames % 2 == 0) {
        int startW = MeasureText("Press SPACE to Start", 20);
        DrawText("Press SPACE to Start", SCREEN_WIDTH/2 - startW/2, 350, 20, WHITE);
    }
    
    DrawText("A / LEFT  -> Move Paddle Left", 250, 450, 20, LIGHTGRAY);
    DrawText("D / RIGHT -> Move Paddle Right", 250, 480, 20, LIGHTGRAY);
    DrawText("SPACE     -> Launch Ball", 250, 510, 20, LIGHTGRAY);
    DrawText("P         -> Pause", 250, 540, 20, LIGHTGRAY);
}

void Game::DrawGameOver() {
    int gw = MeasureText("GAME OVER", 48);
    DrawText("GAME OVER", SCREEN_WIDTH/2 - gw/2, 200, 48, RED);
    
    std::string sText = "Final Score: " + std::to_string(score);
    int sw = MeasureText(sText.c_str(), 30);
    DrawText(sText.c_str(), SCREEN_WIDTH/2 - sw/2, 260, 30, WHITE);
    
    int rw = MeasureText("Press R to Restart", 20);
    DrawText("Press R to Restart", SCREEN_WIDTH/2 - rw/2, 350, 20, LIGHTGRAY);
}

void Game::DrawWin() {
    int yw = MeasureText("YOU WIN!", 48);
    DrawText("YOU WIN!", SCREEN_WIDTH/2 - yw/2, 200, 48, GREEN);
    
    std::string sText = "Final Score: " + std::to_string(score);
    int sw = MeasureText(sText.c_str(), 30);
    DrawText(sText.c_str(), SCREEN_WIDTH/2 - sw/2, 260, 30, WHITE);
    
    int rw = MeasureText("Press R to Play Again", 20);
    DrawText("Press R to Play Again", SCREEN_WIDTH/2 - rw/2, 350, 20, LIGHTGRAY);
}

void Game::DrawPaused() {
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, {0, 0, 0, 150});
    int pw = MeasureText("PAUSED - Press P to Resume", 30);
    DrawText("PAUSED - Press P to Resume", SCREEN_WIDTH/2 - pw/2, SCREEN_HEIGHT/2 - 15, 30, RAYWHITE);
}
