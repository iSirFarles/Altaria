#include "Player.h"

#include <cmath>
#include <algorithm>

Player::Player()
{
    position = {640.0f, 360.0f};
    lastDirection = {1.0f, 0.0f};
    speed = 150.0f;
    runSpeed = 230.0f;
    texture = {};
    textureLoaded = false;
    isMoving = false;
    isRunning = false;
}

bool Player::Load(const char* path)
{
    texture = LoadTexture(path);
    textureLoaded = texture.id != 0;

    if (textureLoaded)
    {
        // Mantiene nítido el pixel art
        SetTextureFilter(texture, TEXTURE_FILTER_POINT);
        TraceLog(LOG_INFO, "Atlas del protagonista cargado");
    }
    else
    {
        TraceLog(LOG_ERROR, "Error al cargar el atlas del protagonista");
    }

    return textureLoaded;
}

void Player::Unload()
{
    if (textureLoaded)
    {
        UnloadTexture(texture);
        textureLoaded = false;
    }
}

void Player::Update()
{
    float dt = GetFrameTime();

    PlayerAnimationType current = animation.GetCurrentAnimation();

    bool actionLocked =
        current == PlayerAnimationType::ATTACK_LEFT ||
        current == PlayerAnimationType::ATTACK_RIGHT ||
        current == PlayerAnimationType::DASH ||
        current == PlayerAnimationType::HURT ||
        current == PlayerAnimationType::FALL;

    // Terminar la acción antes de aceptar otra
    if (actionLocked)
    {
        if (!animation.IsFinished())
        {
            animation.Update(dt);
            return;
        }
    }

    Vector2 direction = {0.0f, 0.0f};

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        direction.x += 1.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        direction.x -= 1.0f;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        direction.y += 1.0f;

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        direction.y -= 1.0f;

    isMoving = direction.x != 0.0f || direction.y != 0.0f;
    isRunning = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

    // ATAQUE
    if (IsKeyPressed(KEY_SPACE))
    {
        if (lastDirection.x < 0.0f)
            animation.SetAnimation(PlayerAnimationType::ATTACK_LEFT);
        else
            animation.SetAnimation(PlayerAnimationType::ATTACK_RIGHT);

        return;
    }

    // DASH
    if (IsKeyPressed(KEY_Q))
    {
        animation.SetAnimation(PlayerAnimationType::DASH);

        position.x += lastDirection.x * 100.0f;
        position.y += lastDirection.y * 100.0f;

        position.x = std::clamp(position.x, 32.0f, (float)GetScreenWidth() - 32.0f);
        position.y = std::clamp(position.y, 32.0f, (float)GetScreenHeight() - 32.0f);
        return;
    }

    // DAÑO DE PRUEBA
    if (IsKeyPressed(KEY_H))
    {
        animation.SetAnimation(PlayerAnimationType::HURT);
        return;
    }

    // CAÍDA DE PRUEBA
    if (IsKeyPressed(KEY_F))
    {
        animation.SetAnimation(PlayerAnimationType::FALL);
        return;
    }

    // AGACHARSE
    if (IsKeyDown(KEY_LEFT_CONTROL))
    {
        animation.SetAnimation(PlayerAnimationType::CROUCH);
        animation.Update(dt);
        return;
    }

    if (isMoving)
    {
        // Normalizar para no ir más rápido en diagonal
        float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
        direction.x /= length;
        direction.y /= length;

        lastDirection = direction;

        float currentSpeed = isRunning ? runSpeed : speed;

        position.x += direction.x * currentSpeed * dt;
        position.y += direction.y * currentSpeed * dt;

        // En diagonal (>=) se usa la animación lateral
        if (fabsf(direction.x) >= fabsf(direction.y))
        {
            if (isRunning)
                animation.SetAnimation(PlayerAnimationType::RUN_RIGHT);
            else
                animation.SetAnimation(PlayerAnimationType::WALK_RIGHT);
        }
        else
        {
            if (direction.y > 0.0f)
            {
                if (isRunning)
                    animation.SetAnimation(PlayerAnimationType::RUN_DOWN);
                else
                    animation.SetAnimation(PlayerAnimationType::WALK_DOWN);
            }
            else
            {
                if (isRunning)
                    animation.SetAnimation(PlayerAnimationType::RUN_UP);
                else
                    animation.SetAnimation(PlayerAnimationType::WALK_UP);
            }
        }
    }
    else
    {
        animation.SetAnimation(PlayerAnimationType::IDLE);
    }

    animation.Update(dt);

    // Límites de pantalla
    position.x = std::clamp(position.x, 32.0f, (float)GetScreenWidth() - 32.0f);
    position.y = std::clamp(position.y, 32.0f, (float)GetScreenHeight() - 32.0f);
}

void Player::Draw() const
{
    if (textureLoaded)
    {
        Rectangle source = animation.GetSource();

        // Los pies quedan en position.y + 32
        Rectangle destination = {
            position.x - source.width / 2.0f,
            position.y + 32.0f - source.height,
            source.width,
            source.height
        };

        // Ancho negativo = imagen volteada (mirar a la izquierda)
        if (lastDirection.x < 0.0f)
        {
            if (animation.GetCurrentAnimation() != PlayerAnimationType::IDLE)
                source.width = -source.width;
        }

        DrawTexturePro(texture, source, destination, {0.0f, 0.0f}, 0.0f, WHITE);
    }
    else
    {
        DrawRectangle((int)position.x - 16, (int)position.y - 16, 32, 32, GOLD);
    }
}

Vector2 Player::GetPosition() const
{
    return position;
}