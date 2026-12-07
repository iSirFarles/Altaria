
#include "Game.h"

#include <algorithm>
#include <fstream>

static Rectangle GetPauseButtonBounds(int index)
{
    const int panelY = (GetScreenHeight() - 470) / 2;
    return {
        GetScreenWidth() / 2.0f - 220.0f,
        (float)panelY + 174.0f + index * 70.0f,
        440.0f,
        58.0f
    };
}

static Rectangle GetSettingsRowBounds(int index)
{
    const int panelX = (GetScreenWidth() - 980) / 2;
    const int panelY = (GetScreenHeight() - 560) / 2;
    return {
        (float)panelX + 38.0f,
        (float)panelY + 112.0f + index * 66.0f,
        445.0f,
        54.0f
    };
}

static Rectangle GetSettingsVolumeBounds()
{
    const Rectangle volumeRow = GetSettingsRowBounds(1);
    return {volumeRow.x + 242.0f, volumeRow.y + 35.0f, 118.0f, 12.0f};
}

static Rectangle GetControlBindingBounds(int index)
{
    const int panelX = (GetScreenWidth() - 980) / 2;
    const int panelY = (GetScreenHeight() - 560) / 2;
    return {
        (float)panelX + 90.0f,
        (float)panelY + 120.0f + index * 46.0f,
        800.0f,
        40.0f
    };
}

static Rectangle GetControlBackBounds()
{
    const int panelX = (GetScreenWidth() - 980) / 2;
    const int panelY = (GetScreenHeight() - 560) / 2;
    return {(float)panelX + 38.0f, (float)panelY + 488.0f, 210.0f, 42.0f};
}

static bool IsReservedControlKey(int key)
{
    return key < KEY_SPACE ||
        key > KEY_KB_MENU ||
        key == KEY_UP ||
        key == KEY_DOWN ||
        key == KEY_LEFT ||
        key == KEY_RIGHT ||
        key == KEY_ENTER ||
        key == KEY_ESCAPE ||
        key == KEY_BACKSPACE ||
        key == KEY_RIGHT_SHIFT;
}

// =====================================
// CONSTRUCTOR
// =====================================

Game::Game()
{
    running = true;
    currentState = GameState::LOADING;
    loadingStep = 0;
    settingsReturnState = GameState::MENU;
    settingsSelectedOption = 0;
    pauseSelectedOption = 0;
    english = false;
    masterVolume = 0.8f;
    audioDeviceLoaded = false;
    showingControlsPage = false;
    waitingForControlKey = false;
    controlBindingConflict = false;
    controlSelectedAction = 0;
}

void Game::LoadSettings()
{
    const char* settingsPath = "saves/settings.cfg";
    if (!FileExists(settingsPath))
        return;

    std::ifstream settingsFile(settingsPath);
    int savedLanguage = 0;
    int savedVolume = 80;
    int savedFullscreen = 0;

    if (!(settingsFile >> savedLanguage >> savedVolume >> savedFullscreen))
    {
        TraceLog(LOG_WARNING, "El archivo de ajustes no es valido; se usaran valores predeterminados");
        return;
    }

    if (savedLanguage < 0 || savedLanguage > 1 ||
        savedVolume < 0 || savedVolume > 100 ||
        savedFullscreen < 0 || savedFullscreen > 1)
    {
        TraceLog(LOG_WARNING, "El archivo de ajustes contiene valores invalidos; se usaran valores predeterminados");
        return;
    }

    int savedControlKeys[static_cast<int>(PlayerControl::COUNT)] = {};
    bool hasSavedControlKeys = true;
    int savedKeyCount = 0;
    for (int& key : savedControlKeys)
    {
        if (!(settingsFile >> key))
        {
            hasSavedControlKeys = false;
            break;
        }
        savedKeyCount++;
    }

    if (!hasSavedControlKeys && savedKeyCount > 0)
        TraceLog(LOG_WARNING, "El archivo de ajustes tiene controles incompletos");

    if (hasSavedControlKeys)
    {
        bool validControlKeys = true;
        for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
        {
            if (IsReservedControlKey(savedControlKeys[i]))
                validControlKeys = false;

            for (int j = 0; j < i; j++)
            {
                if (savedControlKeys[i] == savedControlKeys[j])
                    validControlKeys = false;
            }
        }

        if (validControlKeys)
        {
            for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
            {
                player.SetControlKey(
                    static_cast<PlayerControl>(i),
                    savedControlKeys[i]
                );
            }
        }
        else
        {
            TraceLog(LOG_WARNING, "Se ignoraron controles guardados invalidos");
        }
    }

    english = savedLanguage == 1;
    masterVolume = savedVolume / 100.0f;
    if (audioDeviceLoaded)
        SetMasterVolume(masterVolume);

    if (savedFullscreen == 1)
        ToggleFullscreen();
}

void Game::SaveSettings() const
{
    std::ofstream settingsFile("saves/settings.cfg", std::ios::trunc);
    if (!settingsFile)
    {
        TraceLog(LOG_ERROR, "No se pudieron guardar los ajustes");
        return;
    }

    settingsFile << (english ? 1 : 0) << ' '
                 << static_cast<int>(masterVolume * 100.0f + 0.5f) << ' '
                 << (IsWindowFullscreen() ? 1 : 0);

    for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
    {
        settingsFile << ' '
                     << player.GetControlKey(static_cast<PlayerControl>(i));
    }
    settingsFile << '\n';
    settingsFile.flush();

    if (!settingsFile)
        TraceLog(LOG_ERROR, "Ocurrio un error al escribir los ajustes");
}

// =====================================
// INICIALIZAR JUEGO
// =====================================

void Game::Initialize()
{
    InitWindow(1280, 720, "ALTARIA");

    // Evitar que ESC cierre Raylib
    SetExitKey(KEY_NULL);

    SetTargetFPS(60);

    InitAudioDevice();
    audioDeviceLoaded = IsAudioDeviceReady();
    if (audioDeviceLoaded)
    {
        SetMasterVolume(masterVolume);
    }
    else
    {
        TraceLog(LOG_WARNING, "El dispositivo de audio no esta disponible");
    }

    LoadSettings();

    // PANTALLA DE CARGA
    loadingScreen.Start(5);
    if (!loadingScreen.Load())
    {
        TraceLog(LOG_ERROR, "No se pudo cargar la ilustracion de carga");
    }
}

// =====================================
// ACTUALIZAR JUEGO
// =====================================

void Game::Update()
{
    if (WindowShouldClose())
    {
        running = false;
        return;
    }

    switch (currentState)
    {
        case GameState::LOADING:
        {
            loadingScreen.Update(GetFrameTime());

            switch (loadingStep)
            {
                case 0:
                {
                    if (!mainMenu.Load())
                        TraceLog(LOG_ERROR, "No se pudo cargar el fondo del menu");

                    loadingScreen.CompleteTask("Mundo preparado");
                    break;
                }

                case 1:
                {
                    titleFont = LoadFontEx(
                        "assets/fonts/Cinzel-Bold.ttf",
                        80,
                        nullptr,
                        0
                    );
                    titleFontLoaded = titleFont.texture.id != 0;

                    if (!titleFontLoaded)
                        TraceLog(LOG_ERROR, "No se pudo cargar la fuente del titulo");

                    loadingScreen.CompleteTask("Fuente del titulo cargada");
                    break;
                }

                case 2:
                {
                    bodyFont = LoadFontEx(
                        "assets/fonts/CormorantGaramond-Regular.ttf",
                        32,
                        nullptr,
                        0
                    );
                    bodyFontLoaded = bodyFont.texture.id != 0;

                    if (!bodyFontLoaded)
                        TraceLog(LOG_ERROR, "No se pudo cargar la fuente del texto");

                    loadingScreen.CompleteTask("Fuente del texto cargada");
                    break;
                }

                case 3:
                {
                    if (!player.Load())
                    {
                        TraceLog(
                            LOG_ERROR,
                            "No se pudieron cargar los fotogramas del protagonista"
                        );
                    }

                    loadingScreen.CompleteTask("Protagonista preparado");
                    break;
                }
            }

            if (loadingStep < 4)
                loadingStep++;

            if (loadingScreen.GetCompletedArtworkLoops() > 0 &&
                loadingStep >= 4 &&
                !loadingScreen.IsComplete())
            {
                loadingScreen.CompleteTask("Ilustraciones preparadas");
            }

            if (loadingScreen.IsComplete())
                ChangeState(GameState::MENU);

            break;
        }

        // MENU PRINCIPAL
        case GameState::MENU:
        {
            int selected = mainMenu.Update();

            if (selected != -1)
            {
                switch (selected)
                {
                    // NUEVA PARTIDA
                    case 0:
                    {
                        ChangeState(GameState::PLAYING);
                        break;
                    }

                    // CONTINUAR
                    case 1:
                    {
                        TraceLog(
                            LOG_INFO,
                            "Sistema de guardado pendiente"
                        );

                        break;
                    }

                    // AJUSTES
                    case 2:
                    {
                        settingsReturnState = GameState::MENU;
                        settingsSelectedOption = 0;
                        ChangeState(GameState::SETTINGS);
                        break;
                    }

                    // SALIR
                    case 3:
                    {
                        running = false;
                        break;
                    }
                }
            }

            break;
        }

        case GameState::SETTINGS:
        {
            UpdateSettings();
            break;
        }

        // PARTIDA
        case GameState::PLAYING:
        {
            // ABRIR PAUSA
            if (IsKeyPressed(KEY_ESCAPE))
            {
                ChangeState(GameState::PAUSED);
                break;
            }

            // ACTUALIZAR JUGADOR
            player.Update();

            break;
        }

        // MENU DE PAUSA
        case GameState::PAUSED:
        {
            const Rectangle continueButton = GetPauseButtonBounds(0);
            const Rectangle settingsButton = GetPauseButtonBounds(1);
            const Rectangle menuButton = GetPauseButtonBounds(2);
            const Vector2 mousePosition = GetMousePosition();
            const bool mousePressed =
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

            if (IsKeyPressed(KEY_ESCAPE) ||
                (mousePressed &&
                 CheckCollisionPointRec(mousePosition, continueButton)))
            {
                ChangeState(GameState::PLAYING);
                break;
            }

            if (IsKeyPressed(KEY_BACKSPACE))
            {
                ChangeState(GameState::MENU);
                break;
            }

            if (IsKeyPressed(KEY_DOWN))
                pauseSelectedOption = (pauseSelectedOption + 1) % 3;
            if (IsKeyPressed(KEY_UP))
                pauseSelectedOption = (pauseSelectedOption + 2) % 3;

            if (CheckCollisionPointRec(mousePosition, continueButton))
                pauseSelectedOption = 0;
            else if (CheckCollisionPointRec(mousePosition, settingsButton))
                pauseSelectedOption = 1;
            else if (CheckCollisionPointRec(mousePosition, menuButton))
                pauseSelectedOption = 2;

            int clickedOption = -1;
            if (mousePressed)
            {
                for (int i = 0; i < 3; i++)
                {
                    if (CheckCollisionPointRec(
                        mousePosition,
                        GetPauseButtonBounds(i)
                    ))
                    {
                        clickedOption = i;
                        pauseSelectedOption = i;
                        break;
                    }
                }
            }

            if (IsKeyPressed(KEY_ENTER))
                clickedOption = pauseSelectedOption;

            if (clickedOption == 0)
            {
                ChangeState(GameState::PLAYING);
            }
            else if (clickedOption == 1)
            {
                settingsReturnState = GameState::PAUSED;
                settingsSelectedOption = 0;
                ChangeState(GameState::SETTINGS);
            }
            else if (clickedOption == 2)
            {
                ChangeState(GameState::MENU);
            }

            break;
        }

        // SALIR
        case GameState::EXIT:
        {
            running = false;
            break;
        }
    }
}

void Game::UpdateSettings()
{
    if (showingControlsPage)
    {
        UpdateControlBindings();
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
    {
        ChangeState(settingsReturnState);
        return;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        settingsSelectedOption = (settingsSelectedOption + 1) % 5;
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        settingsSelectedOption = (settingsSelectedOption + 4) % 5;

    const Vector2 mousePosition = GetMousePosition();
    const bool mousePressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    for (int i = 0; i < 5; i++)
    {
        if (CheckCollisionPointRec(mousePosition, GetSettingsRowBounds(i)))
            settingsSelectedOption = i;
    }

    int activatedOption = -1;
    if (IsKeyPressed(KEY_ENTER))
        activatedOption = settingsSelectedOption;

    if (mousePressed)
    {
        for (int i = 0; i < 5; i++)
        {
            if (CheckCollisionPointRec(mousePosition, GetSettingsRowBounds(i)))
            {
                settingsSelectedOption = i;
                activatedOption = i;
                break;
            }
        }
    }

    const bool leftPressed = IsKeyPressed(KEY_LEFT);
    const bool rightPressed = IsKeyPressed(KEY_RIGHT);

    if (settingsSelectedOption == 0 &&
        (leftPressed || rightPressed || activatedOption == 0))
    {
        english = !english;
        SaveSettings();
    }
    else if (settingsSelectedOption == 1)
    {
        if (audioDeviceLoaded && (leftPressed || rightPressed))
        {
            const float adjustment = rightPressed ? 0.05f : -0.05f;
            masterVolume = std::clamp(masterVolume + adjustment, 0.0f, 1.0f);
            SetMasterVolume(masterVolume);
            SaveSettings();
        }

        const Rectangle slider = GetSettingsVolumeBounds();
        if (audioDeviceLoaded && mousePressed &&
            CheckCollisionPointRec(mousePosition, slider))
        {
            masterVolume = std::clamp(
                (mousePosition.x - slider.x) / slider.width,
                0.0f,
                1.0f
            );
            SetMasterVolume(masterVolume);
            SaveSettings();
        }
    }
    else if (settingsSelectedOption == 2 &&
             (leftPressed || rightPressed || activatedOption == 2))
    {
        ToggleFullscreen();
        SaveSettings();
    }
    else if (activatedOption == 3)
    {
        showingControlsPage = true;
        waitingForControlKey = false;
        controlBindingConflict = false;
        controlSelectedAction = 0;
    }
    else if (activatedOption == 4)
    {
        ChangeState(settingsReturnState);
    }
}

void Game::UpdateControlBindings()
{
    if (waitingForControlKey)
    {
        const int pressedKey = GetKeyPressed();
        if (pressedKey == KEY_NULL)
            return;

        if (pressedKey == KEY_ESCAPE || pressedKey == KEY_BACKSPACE)
        {
            waitingForControlKey = false;
            controlBindingConflict = false;
            return;
        }

        bool duplicateKey = false;
        for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
        {
            if (i != controlSelectedAction &&
                player.GetControlKey(static_cast<PlayerControl>(i)) == pressedKey)
            {
                duplicateKey = true;
                break;
            }
        }

        if (IsReservedControlKey(pressedKey) || duplicateKey)
        {
            controlBindingConflict = true;
            return;
        }

        player.SetControlKey(
            static_cast<PlayerControl>(controlSelectedAction),
            pressedKey
        );
        waitingForControlKey = false;
        controlBindingConflict = false;
        SaveSettings();
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_BACKSPACE))
    {
        showingControlsPage = false;
        return;
    }

    constexpr int controlCount = static_cast<int>(PlayerControl::COUNT);
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        controlSelectedAction = (controlSelectedAction + 1) % controlCount;
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        controlSelectedAction =
            (controlSelectedAction + controlCount - 1) % controlCount;

    const Vector2 mousePosition = GetMousePosition();
    int clickedAction = -1;
    for (int i = 0; i < controlCount; i++)
    {
        if (CheckCollisionPointRec(mousePosition, GetControlBindingBounds(i)))
            controlSelectedAction = i;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mousePosition, GetControlBindingBounds(i)))
        {
            clickedAction = i;
            break;
        }
    }

    if (CheckCollisionPointRec(mousePosition, GetControlBackBounds()) &&
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        showingControlsPage = false;
        return;
    }

    if (IsKeyPressed(KEY_ENTER) || clickedAction >= 0)
    {
        if (clickedAction >= 0)
            controlSelectedAction = clickedAction;

        while (GetKeyPressed() != KEY_NULL)
        {
        }
        waitingForControlKey = true;
        controlBindingConflict = false;
    }
}

// =====================================
// DIBUJAR JUEGO
// =====================================

void Game::DrawSettings()
{
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    if (settingsReturnState == GameState::PAUSED)
    {
        ClearBackground({45, 65, 48, 255});
        player.Draw();
        player.DrawHud(english);
        DrawText(
            english ? "ASHEN VALLEY" : "VALLE DE LAS CENIZAS",
            20,
            20,
            24,
            RAYWHITE
        );
    }
    else
    {
        mainMenu.Draw(
            titleFontLoaded ? titleFont : GetFontDefault(),
            bodyFontLoaded ? bodyFont : GetFontDefault(),
            english
        );
    }

    DrawRectangle(0, 0, screenWidth, screenHeight, Fade({5, 9, 18, 255}, 0.78f));

    const int panelWidth = 980;
    const int panelHeight = 560;
    const int panelX = (screenWidth - panelWidth) / 2;
    const int panelY = (screenHeight - panelHeight) / 2;
    const Rectangle panel = {
        (float)panelX,
        (float)panelY,
        (float)panelWidth,
        (float)panelHeight
    };

    DrawRectangleRounded(panel, 0.06f, 10, Fade({9, 14, 25, 255}, 0.98f));
    DrawRectangleRoundedLines(panel, 0.06f, 10, Fade(GOLD, 0.58f));

    DrawTextEx(
        titleFontLoaded ? titleFont : GetFontDefault(),
        showingControlsPage
            ? (english ? "REMAP CONTROLS" : "REASIGNAR CONTROLES")
            : (english ? "SETTINGS" : "AJUSTES"),
        {(float)panelX + 38.0f, (float)panelY + 25.0f},
        40.0f,
        1.0f,
        GOLD
    );
    DrawText(
        showingControlsPage
            ? (english ? "SELECT AN ACTION, THEN PRESS A KEY" :
                         "ELIGE UNA ACCION Y PRESIONA UNA TECLA")
            : (english ? "PERSONALIZE YOUR JOURNEY" : "PERSONALIZA TU AVENTURA"),
        panelX + 42,
        panelY + 77,
        14,
        LIGHTGRAY
    );
    DrawLine(
        panelX + 38,
        panelY + 98,
        panelX + panelWidth - 38,
        panelY + 98,
        Fade(GOLD, 0.28f)
    );

    if (showingControlsPage)
    {
        const char* actionNames[] = {
            english ? "MOVE UP" : "MOVER ARRIBA",
            english ? "MOVE DOWN" : "MOVER ABAJO",
            english ? "MOVE LEFT" : "MOVER IZQUIERDA",
            english ? "MOVE RIGHT" : "MOVER DERECHA",
            english ? "RUN" : "CORRER",
            english ? "ATTACK" : "ATACAR",
            "DASH"
        };

        for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
        {
            const Rectangle row = GetControlBindingBounds(i);
            const bool selected = i == controlSelectedAction;
            DrawRectangleRounded(
                row,
                0.14f,
                8,
                Fade(selected ? GOLD : Color{20, 27, 41, 255},
                     selected ? 0.16f : 0.72f)
            );
            if (selected)
                DrawRectangleRoundedLines(row, 0.14f, 8, Fade(GOLD, 0.52f));

            DrawText(actionNames[i], (int)row.x + 18, (int)row.y + 12, 16,
                     selected ? GOLD : RAYWHITE);

            const char* keyName = GetKeyName(
                player.GetControlKey(static_cast<PlayerControl>(i))
            );
            if (keyName == nullptr || keyName[0] == '\0')
                keyName = english ? "UNKNOWN" : "DESCONOCIDA";

            DrawText(
                waitingForControlKey && selected
                    ? (english ? "PRESS A KEY..." : "PRESIONA UNA TECLA...")
                    : keyName,
                (int)row.x + 600,
                (int)row.y + 12,
                16,
                waitingForControlKey && selected ? GOLD : LIGHTGRAY
            );
        }

        const Rectangle backButton = GetControlBackBounds();
        DrawRectangleRounded(
            backButton,
            0.14f,
            8,
            Fade({20, 27, 41, 255}, 0.82f)
        );
        DrawRectangleRoundedLines(
            backButton,
            0.14f,
            8,
            Fade(RAYWHITE, 0.2f)
        );
        DrawText(english ? "ESC  BACK" : "ESC  VOLVER",
                 (int)backButton.x + 22, (int)backButton.y + 13, 15, RAYWHITE);

        if (controlBindingConflict)
        {
            DrawText(
                english
                    ? "That key is reserved or already assigned."
                    : "Esa tecla esta reservada o ya esta asignada.",
                panelX + 445,
                panelY + 456,
                14,
                RED
            );
        }
        else
        {
            DrawText(
                waitingForControlKey
                    ? (english ? "ESC cancels key selection." :
                                 "ESC cancela la asignacion.")
                    : (english ? "ENTER or click an action to rebind it." :
                                 "ENTER o clic en una accion para cambiarla."),
                panelX + 445,
                panelY + 456,
                14,
                Fade(LIGHTGRAY, 0.75f)
            );
        }
        return;
    }

    const char* settingLabels[] = {
        english ? "LANGUAGE" : "IDIOMA",
        english ? "MASTER VOLUME" : "VOLUMEN GENERAL",
        english ? "DISPLAY MODE" : "MODO DE PANTALLA",
        english ? "CONTROLS" : "CONTROLES",
        english ? "BACK" : "VOLVER"
    };
    const char* settingValues[] = {
        english ? "ENGLISH" : "ESPANOL",
        "",
        IsWindowFullscreen()
            ? (english ? "FULLSCREEN" : "PANTALLA COMPLETA")
            : (english ? "WINDOWED" : "VENTANA"),
        english ? "REMAP KEYS" : "CAMBIAR TECLAS",
        english ? "ESC" : "ESC"
    };

    for (int i = 0; i < 5; i++)
    {
        const Rectangle row = GetSettingsRowBounds(i);
        const bool selected = i == settingsSelectedOption;
        DrawRectangleRounded(
            row,
            0.14f,
            8,
            Fade(selected ? GOLD : Color{20, 27, 41, 255},
                 selected ? 0.16f : 0.72f)
        );
        if (selected)
            DrawRectangleRoundedLines(row, 0.14f, 8, Fade(GOLD, 0.52f));

        DrawText(settingLabels[i], (int)row.x + 18, (int)row.y + 17, 16,
                 selected ? GOLD : RAYWHITE);

        if (i == 1)
        {
            const Rectangle slider = GetSettingsVolumeBounds();
            DrawRectangle((int)slider.x, (int)slider.y, (int)slider.width,
                          (int)slider.height, Fade(DARKGRAY, 0.8f));
            DrawRectangle(
                (int)slider.x,
                (int)slider.y,
                (int)(slider.width * masterVolume),
                (int)slider.height,
                audioDeviceLoaded ? GOLD : GRAY
            );
            DrawRectangleLines(
                (int)slider.x,
                (int)slider.y,
                (int)slider.width,
                (int)slider.height,
                Fade(RAYWHITE, 0.45f)
            );
            DrawText(
                audioDeviceLoaded
                    ? TextFormat("%d%%", (int)(masterVolume * 100.0f))
                    : (english ? "NO AUDIO" : "SIN AUDIO"),
                (int)row.x + 366,
                (int)row.y + 17,
                14,
                audioDeviceLoaded ? RAYWHITE : GRAY
            );
        }
        else
        {
            DrawText(
                settingValues[i],
                (int)row.x + 255,
                (int)row.y + 17,
                14,
                selected ? GOLD : LIGHTGRAY
            );
        }
    }

    const int guideX = panelX + 520;
    const int guideY = panelY + 112;
    const Rectangle guidePanel = {
        (float)guideX,
        (float)guideY,
        422.0f,
        322.0f
    };
    DrawRectangleRounded(
        guidePanel,
        0.12f,
        8,
        Fade({15, 22, 36, 255}, 0.84f)
    );
    DrawText(
        english ? "CONTROLS" : "CONTROLES",
        guideX + 22,
        guideY + 20,
        18,
        GOLD
    );

    const char* controlNames[] = {
        english ? "UP" : "ARRIBA",
        english ? "DOWN" : "ABAJO",
        english ? "LEFT" : "IZQUIERDA",
        english ? "RIGHT" : "DERECHA",
        english ? "RUN" : "CORRER",
        english ? "ATTACK" : "ATACAR",
        "DASH"
    };

    for (int i = 0; i < static_cast<int>(PlayerControl::COUNT); i++)
    {
        const int rowY = guideY + 56 + i * 31;
        const char* keyName = GetKeyName(
            player.GetControlKey(static_cast<PlayerControl>(i))
        );
        DrawText(controlNames[i], guideX + 22, rowY, 15, RAYWHITE);
        DrawText(
            keyName == nullptr ? "?" : keyName,
            guideX + 204,
            rowY,
            13,
            LIGHTGRAY
        );
        if (i < static_cast<int>(PlayerControl::COUNT) - 1)
            DrawLine(guideX + 22, rowY + 24, guideX + 398, rowY + 24,
                     Fade(RAYWHITE, 0.1f));
    }

    DrawText(
        english
            ? "Select CONTROLS to rebind keys."
            : "Selecciona CONTROLES para reasignar teclas.",
        guideX + 22,
        guideY + 286,
        12,
        Fade(LIGHTGRAY, 0.82f)
    );
    DrawText(
        english
            ? "ENTER select   |   ESC return"
            : "ENTER seleccionar   |   ESC volver",
        panelX + 38,
        panelY + panelHeight - 34,
        14,
        Fade(RAYWHITE, 0.7f)
    );
}

void Game::Draw()
{
    BeginDrawing();

    ClearBackground(BLACK);

    switch (currentState)
    {
        case GameState::LOADING:
        {
            loadingScreen.Draw({}, false);
            break;
        }

        // MENU PRINCIPAL
        case GameState::MENU:
        {
            mainMenu.Draw(
                titleFontLoaded ? titleFont : GetFontDefault(),
                bodyFontLoaded ? bodyFont : GetFontDefault(),
                english
            );

            break;
        }

        case GameState::SETTINGS:
        {
            DrawSettings();
            break;
        }

        // VALLE DE LAS CENIZAS
        case GameState::PLAYING:
        {
            ClearBackground({45, 65, 48, 255});

            // JUGADOR
            player.Draw();

            // NOMBRE DE LA REGION
            DrawText(
                english ? "ASHEN VALLEY" : "VALLE DE LAS CENIZAS",
                20,
                20,
                24,
                RAYWHITE
            );

            // CONTROLES
            DrawText(
                english ? "WASD / ARROWS: MOVE" : "WASD / FLECHAS: MOVERSE",
                20,
                55,
                18,
                LIGHTGRAY
            );

            DrawText(
                english ? "SHIFT: RUN" : "SHIFT: CORRER",
                20,
                80,
                18,
                LIGHTGRAY
            );

            DrawText(
                english ? "ESC: PAUSE" : "ESC: PAUSA",
                20,
                105,
                18,
                LIGHTGRAY
            );

            player.DrawHud(english);

            break;
        }

        // MENU DE PAUSA
        case GameState::PAUSED:
        {
            // DIBUJAR EL MUNDO DETENIDO
            ClearBackground({45, 65, 48, 255});

            player.Draw();

            player.DrawHud(english);

            DrawText(
                english ? "ASHEN VALLEY" : "VALLE DE LAS CENIZAS",
                20,
                20,
                24,
                RAYWHITE
            );

            // OSCURECER PANTALLA
            DrawRectangle(
                0,
                0,
                GetScreenWidth(),
                GetScreenHeight(),
                Fade({5, 9, 18, 255}, 0.78f)
            );

            const int panelWidth = 570;
            const int panelHeight = 470;
            const int panelX = (GetScreenWidth() - panelWidth) / 2;
            const int panelY = (GetScreenHeight() - panelHeight) / 2;
            const Rectangle panel = {
                (float)panelX,
                (float)panelY,
                (float)panelWidth,
                (float)panelHeight
            };

            DrawRectangleRounded(
                panel,
                0.08f,
                10,
                Fade({9, 14, 25, 255}, 0.96f)
            );
            DrawRectangleRoundedLines(panel, 0.08f, 10, Fade(GOLD, 0.62f));

            const char* pauseTitle = english ? "PAUSED" : "PAUSA";
            if (titleFontLoaded)
            {
                const Vector2 titleSize = MeasureTextEx(
                    titleFont,
                    pauseTitle,
                    54,
                    1
                );
                DrawTextEx(
                    titleFont,
                    pauseTitle,
                    {(GetScreenWidth() - titleSize.x) / 2, (float)panelY + 45},
                    54,
                    1,
                    GOLD
                );
            }
            else
            {
                const int titleWidth = MeasureText(pauseTitle, 54);
                DrawText(
                    pauseTitle,
                    (GetScreenWidth() - titleWidth) / 2,
                    panelY + 45,
                    54,
                    GOLD
                );
            }

            const char* pauseSubtitle = english
                ? "The valley awaits your return"
                : "El valle espera tu regreso";
            const int subtitleWidth = MeasureText(pauseSubtitle, 20);
            DrawText(
                pauseSubtitle,
                (GetScreenWidth() - subtitleWidth) / 2,
                panelY + 122,
                20,
                LIGHTGRAY
            );

            DrawLine(
                panelX + 75,
                panelY + 150,
                panelX + panelWidth - 75,
                panelY + 150,
                Fade(GOLD, 0.35f)
            );

            const char* pauseOptions[] = {
                english ? "RESUME EXPLORING" : "CONTINUAR EXPLORANDO",
                english ? "SETTINGS" : "AJUSTES",
                english ? "RETURN TO MAIN MENU" : "VOLVER AL MENU"
            };
            const char* pauseKeys[] = {"ESC", "ENTER", "BACKSPACE"};

            for (int i = 0; i < 3; i++)
            {
                const Rectangle button = GetPauseButtonBounds(i);
                const bool selected = i == pauseSelectedOption;
                DrawRectangleRounded(
                    button,
                    0.16f,
                    8,
                    Fade(selected ? GOLD : Color{20, 27, 41, 255},
                         selected ? 0.14f : 0.82f)
                );
                DrawRectangleRoundedLines(
                    button,
                    0.16f,
                    8,
                    Fade(selected ? GOLD : RAYWHITE,
                         selected ? 0.55f : 0.18f)
                );
                DrawText(
                    pauseKeys[i],
                    (int)button.x + 20,
                    (int)button.y + 19,
                    16,
                    selected ? GOLD : LIGHTGRAY
                );
                DrawText(
                    pauseOptions[i],
                    (int)button.x + 125,
                    (int)button.y + 18,
                    18,
                    RAYWHITE
                );
            }

            break;
        }

        // SALIR
        case GameState::EXIT:
        {
            break;
        }
    }

    EndDrawing();
}

// =====================================
// LIBERAR RECURSOS
// =====================================

void Game::Shutdown()
{
    // LIBERAR FUENTES
    if (titleFontLoaded)
    {
        UnloadFont(titleFont);
    }

    if (bodyFontLoaded)
    {
        UnloadFont(bodyFont);
    }

    // LIBERAR SPRITE DEL PROTAGONISTA
    player.Unload();

    mainMenu.Unload();
    loadingScreen.Unload();

    if (audioDeviceLoaded)
        CloseAudioDevice();

    CloseWindow();
}

// =====================================
// BUCLE PRINCIPAL
// =====================================

void Game::Run()
{
    Initialize();

    while (running)
    {
        Update();
        Draw();
    }

    Shutdown();
}

// =====================================
// CAMBIAR ESTADO
// =====================================

void Game::ChangeState(GameState newState)
{
    currentState = newState;
}
