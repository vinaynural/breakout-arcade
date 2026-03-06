//----------------------------------------------------------------------------------
// ball.cpp - Ball Entity Implementation
//----------------------------------------------------------------------------------

#include "../include/ball.h"
#include <cmath>

Ball::Ball() {
    radius = 8.0f;
    color = WHITE;
    active = false;
}

void Ball::Reset(Vector2 paddlePos, float paddleWidth) {
    active = false;
    position.x = paddlePos.x + paddleWidth / 2.0f;
    position.y = paddlePos.y - radius;
    velocity = {0.0f, 0.0f};
    speed = BASE_SPEED;
}

void Ball::Launch() {
    if (active) return;
    active = true;
    
    // Launch angle: 45 degrees upward, random left or right
    float angle = (GetRandomValue(0, 1) == 0 ? -45.0f : -135.0f);
    float radians = angle * PI / 180.0f;
    
    velocity.x = cosf(radians);
    velocity.y = sinf(radians);
}

void Ball::Update(float dt) {
    if (!active) return;
    
    position.x += velocity.x * speed * dt;
    position.y += velocity.y * speed * dt;

    // Wall bouncing (left/right/top)
    if (position.x - radius <= 0) {
        position.x = radius;
        BounceX();
    } else if (position.x + radius >= SCREEN_WIDTH) {
        position.x = SCREEN_WIDTH - radius;
        BounceX();
    }
    
    if (position.y - radius <= 0) {
        position.y = radius;
        BounceY();
    }
}

void Ball::Draw() {
    DrawCircleV(position, radius, color);
}

void Ball::BounceX() {
    velocity.x *= -1.0f;
}

void Ball::BounceY() {
    velocity.y *= -1.0f;
}

void Ball::DefaultPaddleBounce(float hitOffsetRatio) {
    velocity.y *= -1.0f;
    velocity.x += hitOffsetRatio * 0.5f; // Nudge x velocity
    
    // Normalize velocity vector
    float length = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
    if (length > 0) {
        velocity.x /= length;
        velocity.y /= length;
    }
}

void Ball::IncreaseSpeed() {
    speed += SPEED_INCREMENT;
    if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
    }
}

Vector2 Ball::GetPosition() const {
    return position;
}

float Ball::GetRadius() const {
    return radius;
}

bool Ball::IsActive() const {
    return active;
}

bool Ball::IsBelowScreen(float screenHeight) const {
    return (position.y - radius) > screenHeight;
}
