#include "PlayerAnimation.h"

#include <cmath>

PlayerAnimation::PlayerAnimation()
{
    currentAnimation = PlayerAnimationType::IDLE;
    timer = 0.0f;
    duration = 1.0f;
    looping = true;
    finished = false;
}

void PlayerAnimation::SetAnimation(PlayerAnimationType animation)
{
    // No reiniciar una animación que sigue reproduciéndose
    if (currentAnimation == animation)
    {
        if (!finished)
            return;
    }

    currentAnimation = animation;
    timer = 0.0f;
    finished = false;
    looping = true;

    switch (animation)
    {
        case PlayerAnimationType::IDLE:
        case PlayerAnimationType::IDLE_UP:
        case PlayerAnimationType::IDLE_SIDE:
            duration = 1.0f;
            break;

        case PlayerAnimationType::WALK_DOWN:
            duration = 0.56f;
            break;

        case PlayerAnimationType::RUN_DOWN:
            duration = 0.32f;
            break;

        case PlayerAnimationType::WALK_UP:
            duration = 0.84f;
            break;

        case PlayerAnimationType::RUN_UP:
            duration = 0.49f;
            break;

        case PlayerAnimationType::WALK_LEFT:
        case PlayerAnimationType::WALK_RIGHT:
            duration = 0.84f;
            break;

        case PlayerAnimationType::RUN_LEFT:
        case PlayerAnimationType::RUN_RIGHT:
            duration = 0.49f;
            break;

        case PlayerAnimationType::ATTACK_LEFT:
        case PlayerAnimationType::ATTACK_RIGHT:
            duration = 0.5f;
            looping = false;
            break;

        case PlayerAnimationType::DASH:
            duration = 0.35f;
            looping = false;
            break;

        case PlayerAnimationType::HURT:
            duration = 0.36f;
            looping = false;
            break;

        case PlayerAnimationType::FALL:
            duration = 0.72f;
            looping = false;
            break;
    }
}

void PlayerAnimation::Update(float deltaTime)
{
    if (finished || deltaTime <= 0.0f)
        return;

    timer += deltaTime;

    if (timer >= duration)
    {
        if (looping)
        {
            timer = std::fmod(timer, duration);
        }
        else
        {
            timer = duration;
            finished = true;
        }
    }
}

bool PlayerAnimation::IsFinished() const
{
    return finished;
}

PlayerAnimationType PlayerAnimation::GetCurrentAnimation() const
{
    return currentAnimation;
}

int PlayerAnimation::GetCurrentFrame(int frameCount) const
{
    if (frameCount <= 1 || duration <= 0.0f)
        return 0;

    const int frame = static_cast<int>((timer / duration) * frameCount);
    return frame < frameCount ? frame : frameCount - 1;
}