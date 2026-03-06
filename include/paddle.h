//----------------------------------------------------------------------------------
// paddle.h - Paddle Entity
// Handles player paddle movement and boundary clamping.
//----------------------------------------------------------------------------------

#pragma once

#include "raylib.h"

class Paddle {
public:
    Paddle();
    
    void Reset();
    void Update(float dt);
    void Draw();

    // Getters for collision detection
    Rectangle GetRect() const;
    Vector2 GetPosition() const;
    float GetWidth() const;

private:
    Vector2 position;
    float speed;
    float width;
    float height;
    Color color;

    // Window constraints
    static constexpr int SCREEN_WIDTH = 800;
};
