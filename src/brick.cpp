//----------------------------------------------------------------------------------
// brick.cpp - Brick Entity Implementation
//----------------------------------------------------------------------------------

#include "../include/brick.h"

Brick::Brick(Vector2 pos, Color rowColor, int pointsValue) 
    : position(pos), color(rowColor), points(pointsValue), active(true) {
    
    // Determine health and dark color based on original color
    if (rowColor.r == RED.r && rowColor.g == RED.g && rowColor.b == RED.b) {
        health = 2;
        darkColor = MAROON;
    } else if (rowColor.r == ORANGE.r && rowColor.g == ORANGE.g && rowColor.b == ORANGE.b) {
        health = 2;
        darkColor = {200, 100, 0, 255}; // Dark orange
    } else {
        health = 1;
        darkColor = rowColor; // Unused for 1-hit bricks
    }
}

void Brick::Reset() {
    // Bricks are just recreated rather than reset individually
}

void Brick::Update(float dt) {
    // Bricks don't update unless hit
}

void Brick::Draw() {
    if (!active) return;
    
    Color drawColor = (health == 2) ? color : ((health == 1 && color.r == RED.r) ? darkColor : color);
    if (health == 1 && (color.r == RED.r || color.r == ORANGE.r)) { 
        drawColor = darkColor; // Show darker color when 1 hit remaining on 2-hit bricks
    }
    
    DrawRectangleRounded(GetRect(), 0.1f, 2, drawColor);
    DrawRectangleLinesEx(GetRect(), 1, {255, 255, 255, 50}); // subtle border
}

bool Brick::Hit() {
    if (!active) return false;
    
    health--;
    if (health <= 0) {
        active = false;
        return true; // Destroyed
    }
    return false; // Not destroyed yet
}

bool Brick::IsActive() const {
    return active;
}

Rectangle Brick::GetRect() const {
    return {position.x, position.y, WIDTH, HEIGHT};
}

int Brick::GetPoints() const {
    return points;
}
