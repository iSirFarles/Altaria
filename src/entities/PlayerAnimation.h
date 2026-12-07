#pragma once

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
    HURT,
    FALL
};

class PlayerAnimation
{
private:
    PlayerAnimationType currentAnimation;

    float timer;
    float duration;

    bool looping;
    bool finished;

public:
    PlayerAnimation();

    void SetAnimation(PlayerAnimationType animation);
    void Update(float deltaTime);

    bool IsFinished() const;
    PlayerAnimationType GetCurrentAnimation() const;
    int GetCurrentFrame(int frameCount) const;
};