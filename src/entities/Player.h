
#pragma once

#include "raylib.h"
#include "PlayerAnimation.h"

class Player
{
private:
    Vector2 position;
    Vector2 lastDirection;

    float speed;
    float runSpeed;

    Texture2D texture;
    bool textureLoaded;

    PlayerAnimation animation;

    bool isMoving;
    bool isRunning;

public:
    Player();

    bool Load(const char* path);
    void Unload();

    void Update();
    void Draw() const;

    Vector2 GetPosition() const;
};
