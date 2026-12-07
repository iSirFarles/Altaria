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

static int CargarCaminata(
    const char* nombre,
    std::array<Texture2D, 8>& destino
)
{
    int cargados = 0;

    for (int i = 1; i <= static_cast<int>(destino.size()); i++)
    {
        Texture2D cuadro = LoadTexture(TextFormat(
            "%swalk-%s/walk-%s-%02d.png",
            CARPETA_JUGADOR,
            nombre,
            nombre,
            i
        ));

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

static void DibujarBarra(
    const char* etiqueta,
    const char* valor,
    float progreso,
    int x,
    int y,
    Color color
)
{
    constexpr int ancho = 190;
    constexpr int alto = 12;

    DrawText(etiqueta, x, y, 18, RAYWHITE);
    DrawText(valor, x + 104, y, 16, LIGHTGRAY);
    DrawRectangle(x, y + 23, ancho, alto, Fade(BLACK, 0.65f));
    DrawRectangle(x, y + 23, static_cast<int>(ancho * progreso), alto, color);
    DrawRectangleLines(x, y + 23, ancho, alto, Fade(RAYWHITE, 0.55f));
}

Player::Player()
{
    position = {640.0f, 360.0f};
    lastDirection = {0.0f, 1.0f}; // empieza mirando al frente
    speed = 150.0f;
    runSpeed = 230.0f;
    maxHealth = 100.0f;
    health = maxHealth;
    maxStamina = 100.0f;
    stamina = maxStamina;
    defense = 10.0f;
    staminaRecoveryDelay = 0.0f;
    controlKeys = {
        KEY_W,
        KEY_S,
        KEY_A,
        KEY_D,
        KEY_LEFT_SHIFT,
        KEY_SPACE,
        KEY_Q
    };
    idleFront = {};
    idleBack = {};
    idleLeft = {};
    idleRight = {};
    walkFront = {};
    walkBack = {};
    walkLeft = {};
    walkRight = {};
    idleFrontCount = 0;
    idleBackCount = 0;
    idleLeftCount = 0;
    idleRightCount = 0;
    walkFrontCount = 0;
    walkBackCount = 0;
    walkLeftCount = 0;
    walkRightCount = 0;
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
    walkFrontCount = CargarCaminata("front", walkFront);
    walkBackCount = CargarCaminata("back", walkBack);
    walkLeftCount = CargarCaminata("left", walkLeft);
    walkRightCount = CargarCaminata("right", walkRight);
    idleTimer = 0.0f;

    TraceLog(LOG_INFO, "Reposo cargado - frente: %d, espalda: %d, izquierda: %d, derecha: %d",
             idleFrontCount, idleBackCount, idleLeftCount, idleRightCount);
    TraceLog(LOG_INFO, "Caminata cargada - frente: %d, espalda: %d, izquierda: %d, derecha: %d",
             walkFrontCount, walkBackCount, walkLeftCount, walkRightCount);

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
    LiberarReposo(walkFront, walkFrontCount);
    LiberarReposo(walkBack, walkBackCount);
    LiberarReposo(walkLeft, walkLeftCount);
    LiberarReposo(walkRight, walkRightCount);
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

    if (IsKeyDown(GetControlKey(PlayerControl::MOVE_RIGHT)) ||
        IsKeyDown(KEY_RIGHT))
        direction.x += 1.0f;

    if (IsKeyDown(GetControlKey(PlayerControl::MOVE_LEFT)) ||
        IsKeyDown(KEY_LEFT))
        direction.x -= 1.0f;

    if (IsKeyDown(GetControlKey(PlayerControl::MOVE_DOWN)) ||
        IsKeyDown(KEY_DOWN))
        direction.y += 1.0f;

    if (IsKeyDown(GetControlKey(PlayerControl::MOVE_UP)) ||
        IsKeyDown(KEY_UP))
        direction.y -= 1.0f;

    const bool isMoving = direction.x != 0.0f || direction.y != 0.0f;
    const bool wantsToRun =
        IsKeyDown(GetControlKey(PlayerControl::RUN)) ||
        IsKeyDown(KEY_RIGHT_SHIFT);
    const bool isRunning = isMoving && wantsToRun && stamina > 0.0f;

    // ATAQUE
    if (IsKeyPressed(GetControlKey(PlayerControl::ATTACK)))
    {
        if (lastDirection.x < 0.0f)
            animation.SetAnimation(PlayerAnimationType::ATTACK_LEFT);
        else
            animation.SetAnimation(PlayerAnimationType::ATTACK_RIGHT);

        return;
    }

    // DASH
    if (IsKeyPressed(GetControlKey(PlayerControl::DASH)))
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

        if (fabsf(direction.x) >= fabsf(direction.y))
        {
            const PlayerAnimationType type = direction.x < 0.0f
                ? (isRunning ? PlayerAnimationType::RUN_LEFT : PlayerAnimationType::WALK_LEFT)
                : (isRunning ? PlayerAnimationType::RUN_RIGHT : PlayerAnimationType::WALK_RIGHT);
            animation.SetAnimation(type);
        }
        else
        {
            if (direction.y > 0.0f)
            {
                animation.SetAnimation(isRunning
                    ? PlayerAnimationType::RUN_DOWN
                    : PlayerAnimationType::WALK_DOWN);
            }
            else
            {
                animation.SetAnimation(isRunning
                    ? PlayerAnimationType::RUN_UP
                    : PlayerAnimationType::WALK_UP);
            }
        }

        if (isRunning)
        {
            stamina = std::max(0.0f, stamina - 30.0f * dt);
            staminaRecoveryDelay = 0.6f;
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

    if (!isRunning)
    {
        staminaRecoveryDelay = std::max(0.0f, staminaRecoveryDelay - dt);
        if (staminaRecoveryDelay <= 0.0f)
            stamina = std::min(maxStamina, stamina + 22.0f * dt);
    }

    animation.Update(dt);

    // Límites de pantalla
    position.x = std::clamp(position.x, 32.0f, (float)GetScreenWidth() - 32.0f);
    position.y = std::clamp(position.y, 32.0f, (float)GetScreenHeight() - 32.0f);
}

void Player::Draw() const
{
    const PlayerAnimationType current = animation.GetCurrentAnimation();
    const std::array<Texture2D, IDLE_FRAME_COUNT>* cuadros = nullptr;
    int cantidadCuadros = 0;

    if (current == PlayerAnimationType::WALK_DOWN ||
        current == PlayerAnimationType::RUN_DOWN)
    {
        cuadros = &walkFront;
        cantidadCuadros = walkFrontCount;
    }
    else if (current == PlayerAnimationType::WALK_UP ||
             current == PlayerAnimationType::RUN_UP)
    {
        cuadros = &walkBack;
        cantidadCuadros = walkBackCount;
    }
    else if (current == PlayerAnimationType::WALK_LEFT ||
             current == PlayerAnimationType::RUN_LEFT)
    {
        cuadros = &walkLeft;
        cantidadCuadros = walkLeftCount;
    }
    else if (current == PlayerAnimationType::WALK_RIGHT ||
             current == PlayerAnimationType::RUN_RIGHT)
    {
        cuadros = &walkRight;
        cantidadCuadros = walkRightCount;
    }

    const bool isMovingAnimation = cuadros != nullptr && cantidadCuadros > 0;

    if (!isMovingAnimation && fabsf(lastDirection.x) >= fabsf(lastDirection.y))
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
    else if (!isMovingAnimation && lastDirection.y < 0.0f)
    {
        cuadros = &idleBack;
        cantidadCuadros = idleBackCount;
    }
    else if (!isMovingAnimation)
    {
        cuadros = &idleFront;
        cantidadCuadros = idleFrontCount;
    }

    if (cuadros != nullptr && cantidadCuadros > 0)
    {
        const int i = isMovingAnimation
            ? animation.GetCurrentFrame(cantidadCuadros)
            : static_cast<int>(idleTimer / 0.15f) % cantidadCuadros;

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

void Player::DrawHud(bool english) const
{
    const int x = GetScreenWidth() - 230;
    const int y = 20;
    const float healthRatio = maxHealth > 0.0f ? health / maxHealth : 0.0f;
    const float staminaRatio = maxStamina > 0.0f ? stamina / maxStamina : 0.0f;

    DrawRectangle(x - 12, y - 10, 222, 130, Fade(BLACK, 0.45f));

    DibujarBarra(
        english ? "HEALTH" : "VIDA",
        TextFormat("%.0f / %.0f", health, maxHealth),
        healthRatio,
        x,
        y,
        RED
    );
    DibujarBarra(
        english ? "STAMINA" : "ESTAMINA",
        TextFormat("%.0f / %.0f", stamina, maxStamina),
        staminaRatio,
        x,
        y + 39,
        LIME
    );
    DibujarBarra(
        english ? "DEFENSE" : "DEFENSA",
        TextFormat("%.0f%%", defense),
        defense / 80.0f,
        x,
        y + 78,
        SKYBLUE
    );
}

Vector2 Player::GetPosition() const
{
    return position;
}

int Player::GetControlKey(PlayerControl control) const
{
    return controlKeys[static_cast<int>(control)];
}

void Player::SetControlKey(PlayerControl control, int key)
{
    controlKeys[static_cast<int>(control)] = key;
}

void Player::TakeDamage(float amount)
{
    if (amount <= 0.0f)
        return;

    health = std::max(0.0f, health - amount * (1.0f - defense / 100.0f));
}

void Player::RestoreHealth(float amount)
{
    if (amount > 0.0f)
        health = std::min(maxHealth, health + amount);
}

void Player::IncreaseMaxHealth(float amount)
{
    if (amount <= 0.0f)
        return;

    maxHealth += amount;
    health += amount;
}

void Player::IncreaseMaxStamina(float amount)
{
    if (amount <= 0.0f)
        return;

    maxStamina += amount;
    stamina += amount;
}

void Player::IncreaseDefense(float amount)
{
    if (amount > 0.0f)
        defense = std::min(80.0f, defense + amount);
}