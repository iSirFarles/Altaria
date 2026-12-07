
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
    int loadingStep;
    GameState settingsReturnState;
    int settingsSelectedOption;
    int pauseSelectedOption;
    bool english;
    float masterVolume;
    bool audioDeviceLoaded;
    bool showingControlsPage;
    bool waitingForControlKey;
    bool controlBindingConflict;
    int controlSelectedAction;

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

    Font titleFont = {};
    Font bodyFont = {};

    // =====================================
    // CONTROL DE RECURSOS
    // =====================================

    bool titleFontLoaded = false;
    bool bodyFontLoaded = false;

public:
    // =====================================
    // FUNCIONES PRINCIPALES
    // =====================================

    Game();

    void Initialize();
    void Update();
    void UpdateSettings();
    void UpdateControlBindings();
    void LoadSettings();
    void SaveSettings() const;
    void Draw();
    void DrawSettings();
    void Shutdown();
    void Run();

    // =====================================
    // CONTROL DE ESTADOS
    // =====================================

    void ChangeState(GameState newState);
};
