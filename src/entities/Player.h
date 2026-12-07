
#pragma once

#include "raylib.h"
#include "PlayerAnimation.h"

#include <array>

enum class PlayerControl
{
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    RUN,
    ATTACK,
    DASH,
    COUNT
};

class Player
{
private:
    static constexpr int IDLE_FRAME_COUNT = 8;
    static constexpr int WALK_FRAME_COUNT = 8;

    Vector2 position;
    Vector2 lastDirection;

    float speed;
    float runSpeed;
    float health;
    float maxHealth;
    float stamina;
    float maxStamina;
    float defense;
    float staminaRecoveryDelay;
    std::array<int, static_cast<int>(PlayerControl::COUNT)> controlKeys;

    std::array<Texture2D, IDLE_FRAME_COUNT> idleFront;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleBack;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleLeft;
    std::array<Texture2D, IDLE_FRAME_COUNT> idleRight;

    std::array<Texture2D, WALK_FRAME_COUNT> walkFront;
    std::array<Texture2D, WALK_FRAME_COUNT> walkBack;
    std::array<Texture2D, WALK_FRAME_COUNT> walkLeft;
    std::array<Texture2D, WALK_FRAME_COUNT> walkRight;

    int idleFrontCount;
    int idleBackCount;
    int idleLeftCount;
    int idleRightCount;
    int walkFrontCount;
    int walkBackCount;
    int walkLeftCount;
    int walkRightCount;
    float idleTimer;

    PlayerAnimation animation;

public:
    Player();

    bool Load();
    void Unload();

    void Update();
    void Draw() const;
    void DrawHud(bool english = false) const;

    Vector2 GetPosition() const;
    int GetControlKey(PlayerControl control) const;
    void SetControlKey(PlayerControl control, int key);

    void TakeDamage(float amount);
    void RestoreHealth(float amount);
    void IncreaseMaxHealth(float amount);
    void IncreaseMaxStamina(float amount);
    void IncreaseDefense(float amount);
};
