//----------------------------------------------------------------------------------
// brick.h - Brick Entity
// Represents an destroyable block in the game grid.
//----------------------------------------------------------------------------------

#pragma once

#include "raylib.h"

class Brick {
public:
    Brick(Vector2 pos, Color rowColor, int pointsValue);
    
    void Reset(); // Not really used for bricks, but conforming to pattern
    void Update(float dt);
    void Draw();

    // Collision and Game Logic
    bool Hit(); // Returns true if destroyed
    bool IsActive() const;
    Rectangle GetRect() const;
    int GetPoints() const;

    static constexpr float WIDTH = 70.0f;
    static constexpr float HEIGHT = 20.0f;

private:
    Vector2 position;
    Color color;
    Color darkColor; // For 2-hit bricks
    int health;
    int points;
    bool active;
};
