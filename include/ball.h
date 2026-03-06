//----------------------------------------------------------------------------------
// ball.h - Ball Entity
// Handles ball movement, physics, bouncing, and speed adjustments.
//----------------------------------------------------------------------------------

#pragma once

#include "raylib.h"

class Ball {
public:
    Ball();
    
    void Reset(Vector2 paddlePos, float paddleWidth);
    void Launch();
    void Update(float dt);
    void Draw();

    void BounceX();
    void BounceY();
    void DefaultPaddleBounce(float hitOffsetRatio); // -1.0 to 1.0 depending on hit pos
    void IncreaseSpeed();

    // Getters
    Vector2 GetPosition() const;
    float GetRadius() const;
    bool IsActive() const;
    bool IsBelowScreen(float screenHeight) const;

private:
    Vector2 position;
    Vector2 velocity;
    float speed;
    float radius;
    bool active;
    Color color;

    static constexpr float BASE_SPEED = 300.0f;
    static constexpr float MAX_SPEED = 600.0f;
    static constexpr float SPEED_INCREMENT = 20.0f;
    static constexpr int SCREEN_WIDTH = 800;
};
