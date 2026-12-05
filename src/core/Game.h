
#pragma once

#include "raylib.h"
#include "states/GameState.h"
#include "loading/LoadingScreen.h"
#include "ui/MainMenu.h"
#include "entities/Player.h"

class Game
{
private:
    // =====================================
    // ESTADO DEL JUEGO
    // =====================================

    bool running;
    GameState currentState;

    // =====================================
    // SISTEMAS
    // =====================================

    LoadingScreen loadingScreen;
    MainMenu mainMenu;

    // =====================================
    // JUGADOR
    // =====================================

    Player player;

    // =====================================
    // RECURSOS
    // =====================================

    Texture2D titleBackground = {};
    Font titleFont = {};
    Font bodyFont = {};

    // =====================================
    // CONTROL DE RECURSOS
    // =====================================

    bool backgroundLoaded = false;
    bool titleFontLoaded = false;
    bool bodyFontLoaded = false;

public:
    // =====================================
    // FUNCIONES PRINCIPALES
    // =====================================

    Game();

    void Initialize();
    void Update();
    void Draw();
    void Shutdown();
    void Run();

    // =====================================
    // CONTROL DE ESTADOS
    // =====================================

    void ChangeState(GameState newState);
};
