//----------------------------------------------------------------------------------
// paddle.cpp - Paddle Entity Implementation
//----------------------------------------------------------------------------------

#include "../include/paddle.h"

Paddle::Paddle() {
    Reset();
}

void Paddle::Reset() {
    width = 100.0f;
    height = 15.0f;
    position.x = SCREEN_WIDTH / 2.0f - width / 2.0f;
    position.y = 600 - 30.0f - height;
    speed = 400.0f;
    color = SKYBLUE;
}

void Paddle::Update(float dt) {
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        position.x -= speed * dt;
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        position.x += speed * dt;
    }

    // Clamp paddle within screen bounds
    if (position.x < 0) {
        position.x = 0;
    }
    if (position.x + width > SCREEN_WIDTH) {
        position.x = SCREEN_WIDTH - width;
    }
}

void Paddle::Draw() {
    DrawRectangleRounded(GetRect(), 0.3f, 4, color);
}

Rectangle Paddle::GetRect() const {
    return { position.x, position.y, width, height };
}

Vector2 Paddle::GetPosition() const {
    return position;
}

float Paddle::GetWidth() const {
    return width;
}
