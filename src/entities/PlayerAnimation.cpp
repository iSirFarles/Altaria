
#include "PlayerAnimation.h"

PlayerAnimation::PlayerAnimation()
{
    currentAnimation = PlayerAnimationType::IDLE;

    row = 0;
    firstFrame = 0;
    frameCount = 1;
    currentFrame = 0;

    timer = 0.0f;
    frameDuration = 0.15f;

    looping = true;
    finished = false;

    source = {0, 0, 32, 32};
}

void PlayerAnimation::SetAnimation(PlayerAnimationType animation)
{
    // No reiniciar una animación que sigue reproduciéndose.
    if (currentAnimation == animation && !finished)
        return;

    currentAnimation = animation;

    currentFrame = 0;
    timer = 0.0f;
    finished = false;

    looping = true;
    frameDuration = 0.14f;

    switch (animation)
    {
        case PlayerAnimationType::IDLE:
            row = 0;
            firstFrame = 0;
            frameCount = 1;
            break;

        // CAMINAR

        case PlayerAnimationType::WALK_DOWN:
            row = 0;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.15f;
            break;

        case PlayerAnimationType::WALK_LEFT:
            row = 1;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.15f;
            break;

        case PlayerAnimationType::WALK_UP:
            row = 2;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.15f;
            break;

        case PlayerAnimationType::WALK_RIGHT:
            row = 3;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.15f;
            break;

        // CORRER
        // Se reutilizan las secuencias de movimiento
        // con una reproducción más rápida.

        case PlayerAnimationType::RUN_DOWN:
            row = 0;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.075f;
            break;

        case PlayerAnimationType::RUN_LEFT:
            row = 1;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.075f;
            break;

        case PlayerAnimationType::RUN_UP:
            row = 2;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.075f;
            break;

        case PlayerAnimationType::RUN_RIGHT:
            row = 3;
            firstFrame = 0;
            frameCount = 7;
            frameDuration = 0.075f;
            break;

        // ATAQUES

        case PlayerAnimationType::ATTACK_LEFT:
            row = 1;
            firstFrame = 7;
            frameCount = 4;
            frameDuration = 0.11f;
            looping = false;
            break;

        case PlayerAnimationType::ATTACK_RIGHT:
            row = 3;
            firstFrame = 7;
            frameCount = 4;
            frameDuration = 0.11f;
            looping = false;
            break;

        // DESPLAZAMIENTO RÁPIDO

        case PlayerAnimationType::DASH:
            row = 2;
            firstFrame = 7;
            frameCount = 4;
            frameDuration = 0.075f;
            looping = false;
            break;

        // POSES ESPECIALES

        case PlayerAnimationType::CROUCH:
            row = 5;
            firstFrame = 2;
            frameCount = 2;
            frameDuration = 0.20f;
            break;

        case PlayerAnimationType::HURT:
            row = 5;
            firstFrame = 3;
            frameCount = 1;
            looping = false;
            break;

        case PlayerAnimationType::FALL:
            row = 5;
            firstFrame = 4;
            frameCount = 2;
            frameDuration = 0.20f;
            looping = false;
            break;
    }

    source = {
        (float)(firstFrame * 32),
        (float)(row * 32),
        32.0f,
        32.0f
    };
}

void PlayerAnimation::Update(float deltaTime)
{
    if (finished || frameCount <= 1)
        return;

    timer += deltaTime;

    while (timer >= frameDuration)
    {
        timer -= frameDuration;
        currentFrame++;

        if (currentFrame >= frameCount)
        {
            if (looping)
            {
                currentFrame = 0;
            }
            else
            {
                currentFrame = frameCount - 1;
                finished = true;
                break;
            }
        }
    }

    source.x = (float)((firstFrame + currentFrame) * 32);
    source.y = (float)(row * 32);
}

Rectangle PlayerAnimation::GetSource() const
{
    return source;
}

bool PlayerAnimation::IsFinished() const
{
    return finished;
}

PlayerAnimationType PlayerAnimation::GetCurrentAnimation() const
{
    return currentAnimation;
}
