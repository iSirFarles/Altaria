
#pragma once

#include "raylib.h"
#include "PlayerAnimation.h"

#include <array>

class Player
{
private:
    static constexpr int IDLE_FRAME_COUNT = 8;

    Vector2 position;
    Vector2 lastDirection;

    float speed;
    float runSpeed;

    std::array<Texture2D, IDLE_FRAME_COUNT> idleFront;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleBack;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleLeft;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleRight;

    int idleFrontCount;
    int idleBackCount;
    int idleLeftCount;
    int idleRightCount;
    float idleTimer;

    PlayerAnimation animation;

public:
    Player();

    bool Load();
    void Unload();

    void Update();
    void Draw() const;

    Vector2 GetPosition() const;
};
