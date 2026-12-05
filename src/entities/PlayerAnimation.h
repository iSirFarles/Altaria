#pragma once

#include "raylib.h"

enum class PlayerAnimationType
{
    IDLE,
    IDLE_UP,
    IDLE_SIDE,
    WALK_DOWN,
    WALK_UP,
    WALK_LEFT,
    WALK_RIGHT,
    RUN_DOWN,
    RUN_UP,
    RUN_LEFT,
    RUN_RIGHT,
    ATTACK_LEFT,
    ATTACK_RIGHT,
    DASH,
    CROUCH,
    HURT,
    FALL
};

class PlayerAnimation
{
private:
    Rectangle source;

    PlayerAnimationType currentAnimation;

    int row;
    int firstFrame;
    int frameCount;
    int currentFrame;

    float timer;
    float frameDuration;

    bool looping;
    bool finished;

public:
    PlayerAnimation();

    void SetAnimation(PlayerAnimationType animation);
    void Update(float deltaTime);

    Rectangle GetSource() const;

    bool IsFinished() const;
    PlayerAnimationType GetCurrentAnimation() const;
};