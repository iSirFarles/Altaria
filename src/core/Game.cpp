
#include "Game.h"

// =====================================
// CONSTRUCTOR
// =====================================

Game::Game()
{
    running = true;
    currentState = GameState::TITLE;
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

    // PANTALLA DE CARGA
    loadingScreen.Start(4);
    loadingScreen.Draw(titleBackground, backgroundLoaded);

    // CARGAR FONDO
    titleBackground = LoadTexture(
        "assets/textures/title_background.png"
    );

    backgroundLoaded = titleBackground.id != 0;

    if (!backgroundLoaded)
    {
        TraceLog(LOG_ERROR, "No se pudo cargar el fondo");
    }

    loadingScreen.CompleteTask("Fondo cargado");
    loadingScreen.Draw(titleBackground, backgroundLoaded);

    // CARGAR FUENTE DEL TITULO
    titleFont = LoadFontEx(
        "assets/fonts/Cinzel-Bold.ttf",
        80,
        nullptr,
        0
    );

    titleFontLoaded = titleFont.texture.id != 0;

    if (!titleFontLoaded)
    {
        TraceLog(LOG_ERROR, "No se pudo cargar la fuente del titulo");
    }

    loadingScreen.CompleteTask("Fuente del titulo cargada");
    loadingScreen.Draw(titleBackground, backgroundLoaded);

    // CARGAR FUENTE DEL TEXTO
    bodyFont = LoadFontEx(
        "assets/fonts/CormorantGaramond-Regular.ttf",
        32,
        nullptr,
        0
    );

    bodyFontLoaded = bodyFont.texture.id != 0;

    if (!bodyFontLoaded)
    {
        TraceLog(LOG_ERROR, "No se pudo cargar la fuente del texto");
    }

    loadingScreen.CompleteTask("Fuente del texto cargada");
    loadingScreen.Draw(titleBackground, backgroundLoaded);

    // CARGAR SPRITE DEL PROTAGONISTA
    if (!player.Load())
    {
        TraceLog(LOG_ERROR, "No se pudieron cargar los fotogramas del protagonista");
    }

    loadingScreen.CompleteTask("Protagonista preparado");
    loadingScreen.Draw(titleBackground, backgroundLoaded);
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
        // PANTALLA DE TITULO
        case GameState::TITLE:
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                ChangeState(GameState::MENU);
            }

            break;
        }

        // MENU PRINCIPAL
        case GameState::MENU:
        {
            int selected = mainMenu.Update(
                bodyFontLoaded ? bodyFont : GetFontDefault()
            );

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
                        TraceLog(
                            LOG_INFO,
                            "Menu de ajustes pendiente"
                        );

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
            // CONTINUAR PARTIDA
            if (IsKeyPressed(KEY_ESCAPE))
            {
                ChangeState(GameState::PLAYING);
                break;
            }

            // VOLVER AL MENU PRINCIPAL
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                ChangeState(GameState::MENU);
                break;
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

// =====================================
// DIBUJAR JUEGO
// =====================================

void Game::Draw()
{
    BeginDrawing();

    ClearBackground(BLACK);

    switch (currentState)
    {
        // PANTALLA DE TITULO
        case GameState::TITLE:
        {
            if (backgroundLoaded)
            {
                DrawTexturePro(
                    titleBackground,
                    {
                        0,
                        0,
                        (float)titleBackground.width,
                        (float)titleBackground.height
                    },
                    {
                        0,
                        0,
                        (float)GetScreenWidth(),
                        (float)GetScreenHeight()
                    },
                    {0, 0},
                    0,
                    WHITE
                );

                DrawRectangle(
                    0,
                    0,
                    GetScreenWidth(),
                    GetScreenHeight(),
                    Fade(BLACK, 0.25f)
                );
            }

            // TITULO ALTARIA
            if (titleFontLoaded)
            {
                const char* title = "ALTARIA";

                Vector2 titleSize = MeasureTextEx(
                    titleFont,
                    title,
                    80,
                    2
                );

                DrawTextEx(
                    titleFont,
                    title,
                    {
                        (GetScreenWidth() - titleSize.x) / 2,
                        90
                    },
                    80,
                    2,
                    GOLD
                );
            }

            // LINEA DECORATIVA
            DrawLine(
                GetScreenWidth() / 2 - 150,
                185,
                GetScreenWidth() / 2 + 150,
                185,
                Fade(GOLD, 0.8f)
            );

            // INSTRUCCION
            if (bodyFontLoaded)
            {
                const char* instruction =
                    "Presiona ENTER para comenzar";

                Vector2 instructionSize = MeasureTextEx(
                    bodyFont,
                    instruction,
                    28,
                    1
                );

                DrawTextEx(
                    bodyFont,
                    instruction,
                    {
                        (GetScreenWidth() - instructionSize.x) / 2,
                        620
                    },
                    28,
                    1,
                    WHITE
                );
            }

            break;
        }

        // MENU PRINCIPAL
        case GameState::MENU:
        {
            if (backgroundLoaded)
            {
                DrawTexturePro(
                    titleBackground,
                    {
                        0,
                        0,
                        (float)titleBackground.width,
                        (float)titleBackground.height
                    },
                    {
                        0,
                        0,
                        (float)GetScreenWidth(),
                        (float)GetScreenHeight()
                    },
                    {0, 0},
                    0,
                    WHITE
                );
            }

            mainMenu.Draw(
                titleFontLoaded ? titleFont : GetFontDefault(),
                bodyFontLoaded ? bodyFont : GetFontDefault()
            );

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
                "VALLE DE LAS CENIZAS",
                20,
                20,
                24,
                RAYWHITE
            );

            // CONTROLES
            DrawText(
                "WASD / FLECHAS: MOVERSE",
                20,
                55,
                18,
                LIGHTGRAY
            );

            DrawText(
                "ESC: PAUSA",
                20,
                80,
                18,
                LIGHTGRAY
            );

            break;
        }

        // MENU DE PAUSA
        case GameState::PAUSED:
        {
            // DIBUJAR EL MUNDO DETENIDO
            ClearBackground({45, 65, 48, 255});

            player.Draw();

            DrawText(
                "VALLE DE LAS CENIZAS",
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
                Fade(BLACK, 0.75f)
            );

            // TITULO
            const char* title = "PAUSA";

            int titleWidth = MeasureText(title, 55);

            DrawText(
                title,
                (GetScreenWidth() - titleWidth) / 2,
                175,
                55,
                GOLD
            );

            // LINEA DECORATIVA
            DrawLine(
                GetScreenWidth() / 2 - 100,
                245,
                GetScreenWidth() / 2 + 100,
                245,
                Fade(GOLD, 0.7f)
            );

            // OPCIONES
            const char* continueText = "ESC - CONTINUAR";
            const char* menuText = "BACKSPACE - MENU PRINCIPAL";

            int continueWidth = MeasureText(continueText, 25);
            int menuWidth = MeasureText(menuText, 22);

            DrawText(
                continueText,
                (GetScreenWidth() - continueWidth) / 2,
                310,
                25,
                RAYWHITE
            );

            DrawText(
                menuText,
                (GetScreenWidth() - menuWidth) / 2,
                365,
                22,
                LIGHTGRAY
            );

            // PIE DE PANTALLA
            const char* footer = "ALTARIA";

            int footerWidth = MeasureText(footer, 20);

            DrawText(
                footer,
                (GetScreenWidth() - footerWidth) / 2,
                620,
                20,
                GRAY
            );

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
    // LIBERAR FONDO
    if (backgroundLoaded)
    {
        UnloadTexture(titleBackground);
    }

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
