#include "Player.h"

#include <cmath>
#include <algorithm>

static const char* CARPETA_JUGADOR = "assets/textures/entities/player/";

static int CargarReposo(
    const char* nombre,
    std::array<Texture2D, 8>& destino
)
{
    int cargados = 0;

    for (int i = 1; i <= static_cast<int>(destino.size()); i++)
    {
        Texture2D cuadro = LoadTexture(TextFormat("%s%s/idle-%s-%02d.png", CARPETA_JUGADOR, nombre, nombre, i));

        if (cuadro.id != 0)
        {
            SetTextureFilter(cuadro, TEXTURE_FILTER_POINT);
            destino[cargados++] = cuadro;
        }
    }

    return cargados;
}

static void LiberarReposo(
    std::array<Texture2D, 8>& cuadros,
    int& cantidad
)
{
    for (int i = 0; i < cantidad; i++)
    {
        UnloadTexture(cuadros[i]);
        cuadros[i] = {};
    }

    cantidad = 0;
}

Player::Player()
{
    position = {640.0f, 360.0f};
    lastDirection = {0.0f, 1.0f}; // empieza mirando al frente
    speed = 150.0f;
    runSpeed = 230.0f;
    idleFront = {};
    idleBack = {};
    idleLeft = {};
    idleRight = {};
    idleFrontCount = 0;
    idleBackCount = 0;
    idleLeftCount = 0;
    idleRightCount = 0;
    idleTimer = 0.0f;
}

bool Player::Load()
{
    Unload();

    // Cargar los cuadros del reposo de las 4 direcciones
    idleFrontCount = CargarReposo("front", idleFront);
    idleBackCount = CargarReposo("back", idleBack);
    idleLeftCount = CargarReposo("left", idleLeft);
    idleRightCount = CargarReposo("right", idleRight);
    idleTimer = 0.0f;

    TraceLog(LOG_INFO, "Reposo cargado - frente: %d, espalda: %d, izquierda: %d, derecha: %d",
             idleFrontCount, idleBackCount, idleLeftCount, idleRightCount);

    return
        idleFrontCount > 0 ||
        idleBackCount > 0 ||
        idleLeftCount > 0 ||
        idleRightCount > 0;
}

void Player::Unload()
{
    LiberarReposo(idleFront, idleFrontCount);
    LiberarReposo(idleBack, idleBackCount);
    LiberarReposo(idleLeft, idleLeftCount);
    LiberarReposo(idleRight, idleRightCount);
}

void Player::Update()
{
    float dt = GetFrameTime();
    idleTimer += dt;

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

    const bool isMoving = direction.x != 0.0f || direction.y != 0.0f;
    const bool isRunning = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);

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
        // REPOSO según la última dirección
        if (fabsf(lastDirection.x) >= fabsf(lastDirection.y))
        {
            animation.SetAnimation(PlayerAnimationType::IDLE_SIDE);
        }
        else
        {
            if (lastDirection.y > 0.0f)
                animation.SetAnimation(PlayerAnimationType::IDLE);
            else
                animation.SetAnimation(PlayerAnimationType::IDLE_UP);
        }
    }

    animation.Update(dt);

    // Límites de pantalla
    position.x = std::clamp(position.x, 32.0f, (float)GetScreenWidth() - 32.0f);
    position.y = std::clamp(position.y, 32.0f, (float)GetScreenHeight() - 32.0f);
}

void Player::Draw() const
{
    const std::array<Texture2D, IDLE_FRAME_COUNT>* cuadros = nullptr;
    int cantidadCuadros = 0;

    if (fabsf(lastDirection.x) >= fabsf(lastDirection.y))
    {
        if (lastDirection.x < 0.0f)
        {
            cuadros = &idleLeft;
            cantidadCuadros = idleLeftCount;
        }
        else
        {
            cuadros = &idleRight;
            cantidadCuadros = idleRightCount;
        }
    }
    else if (lastDirection.y < 0.0f)
    {
        cuadros = &idleBack;
        cantidadCuadros = idleBackCount;
    }
    else
    {
        cuadros = &idleFront;
        cantidadCuadros = idleFrontCount;
    }

    if (cuadros != nullptr && cantidadCuadros > 0)
    {
        // Cambia de cuadro cada 0.15 segundos
        int i = (int)(idleTimer / 0.15f) % cantidadCuadros;

        // Agranda para igualar el tamaño de la hoja
        const float ESCALA = 1.5f;

        Rectangle origen = {0.0f, 0.0f, 64.0f, 64.0f};
        Rectangle destino = {
            position.x - 32.0f * ESCALA,
            position.y + 32.0f - 62.0f * ESCALA, // 62 = base de la sombra
            64.0f * ESCALA,
            64.0f * ESCALA
        };

        DrawTexturePro((*cuadros)[i], origen, destino, {0.0f, 0.0f}, 0.0f, WHITE);
        return;
    }

    DrawRectangle((int)position.x - 16, (int)position.y - 16, 32, 32, GOLD);
}

Vector2 Player::GetPosition() const
{
    return position;
}