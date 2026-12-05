#include "PlayerAnimation.h"

// Tamaño de cada celda de la hoja
const float ANCHO_CELDA = 192.0f;
const float ALTO_CELDA = 96.0f;

PlayerAnimation::PlayerAnimation()
{
    // Empieza quieto: fila 0, 4 cuadros
    currentAnimation = PlayerAnimationType::IDLE;
    row = 0;
    firstFrame = 0;
    frameCount = 4;
    currentFrame = 0;
    timer = 0.0f;
    frameDuration = 0.25f;
    looping = true;
    finished = false;
    source = {0.0f, 0.0f, ANCHO_CELDA, ALTO_CELDA};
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
    firstFrame = 0;
    currentFrame = 0;
    timer = 0.0f;
    finished = false;
    looping = true;

    // Las filas se cuentan desde 0
    switch (animation)
    {
        // REPOSO
        case PlayerAnimationType::IDLE:
            row = 0;
            frameCount = 4;
            frameDuration = 0.25f;
            break;

        case PlayerAnimationType::IDLE_UP:
            row = 3;
            frameCount = 4;
            frameDuration = 0.25f;
            break;

        case PlayerAnimationType::IDLE_SIDE:
            row = 5;
            frameCount = 4;
            frameDuration = 0.25f;
            break;

        // ABAJO (de frente)
        case PlayerAnimationType::WALK_DOWN:
            row = 1;
            frameCount = 4;
            frameDuration = 0.14f;
            break;

        case PlayerAnimationType::RUN_DOWN:
            row = 1;
            frameCount = 4;
            frameDuration = 0.08f;
            break;

        // ARRIBA (de espaldas)
        case PlayerAnimationType::WALK_UP:
            row = 9;
            frameCount = 7;
            frameDuration = 0.12f;
            break;

        case PlayerAnimationType::RUN_UP:
            row = 9;
            frameCount = 7;
            frameDuration = 0.07f;
            break;

        // LADOS (la izquierda se voltea al dibujar)
        case PlayerAnimationType::WALK_LEFT:
        case PlayerAnimationType::WALK_RIGHT:
            row = 7;
            frameCount = 7;
            frameDuration = 0.12f;
            break;

        case PlayerAnimationType::RUN_LEFT:
        case PlayerAnimationType::RUN_RIGHT:
            row = 7;
            frameCount = 7;
            frameDuration = 0.07f;
            break;

        // ACCIONES
        case PlayerAnimationType::ATTACK_LEFT:
        case PlayerAnimationType::ATTACK_RIGHT:
            row = 13;
            frameCount = 5;
            frameDuration = 0.10f;
            looping = false;
            break;

        case PlayerAnimationType::DASH:
            row = 14;
            frameCount = 5;
            frameDuration = 0.07f;
            looping = false;
            break;

        case PlayerAnimationType::CROUCH:
            row = 15;
            frameCount = 2;
            frameDuration = 0.25f;
            break;

        case PlayerAnimationType::HURT:
            row = 16;
            frameCount = 2;
            frameDuration = 0.18f;
            looping = false;
            break;

        case PlayerAnimationType::FALL:
            row = 17;
            frameCount = 4;
            frameDuration = 0.18f;
            looping = false;
            break;
    }

    source = {0.0f, row * ALTO_CELDA, ANCHO_CELDA, ALTO_CELDA};
}

void PlayerAnimation::Update(float deltaTime)
{
    if (finished)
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

    source.x = (firstFrame + currentFrame) * ANCHO_CELDA;
    source.y = row * ALTO_CELDA;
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