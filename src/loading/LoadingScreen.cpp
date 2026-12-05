
#include "LoadingScreen.h"
#include "raylib.h"

LoadingScreen::LoadingScreen()
{
    totalTasks = 0;
    completedTasks = 0;
    currentTask = "Preparando ALTARIA...";
}

void LoadingScreen::Start(int tasks)
{
    totalTasks = tasks;
    completedTasks = 0;
    currentTask = "Iniciando...";
}

void LoadingScreen::CompleteTask(const char* taskName)
{
    if (completedTasks < totalTasks)
    {
        completedTasks++;
    }

    currentTask = taskName;
}

float LoadingScreen::GetProgress() const
{
    if (totalTasks <= 0)
        return 0.0f;

    return static_cast<float>(completedTasks) / totalTasks;
}

bool LoadingScreen::IsComplete() const
{
    return totalTasks > 0 && completedTasks >= totalTasks;
}

void LoadingScreen::Draw(
    Texture2D background,
    bool backgroundLoaded
) const
{
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    const float progress = GetProgress();

    BeginDrawing();

    ClearBackground({18, 16, 24, 255});

    // =====================================
    // FONDO
    // =====================================

    if (backgroundLoaded)
    {
        DrawTexturePro(
            background,
            {
                0,
                0,
                (float)background.width,
                (float)background.height
            },
            {
                0,
                0,
                (float)screenWidth,
                (float)screenHeight
            },
            {0, 0},
            0,
            WHITE
        );
    }

    // Oscurecer el paisaje para mejorar la lectura
    DrawRectangle(
        0,
        0,
        screenWidth,
        screenHeight,
        Fade(BLACK, 0.55f)
    );

    // =====================================
    // LOGO
    // =====================================

    const char* title = "ALTARIA";

    int titleSize = 65;
    int titleWidth = MeasureText(title, titleSize);

    DrawText(
        title,
        (screenWidth - titleWidth) / 2,
        screenHeight / 2 - 130,
        titleSize,
        GOLD
    );

    // =====================================
    // TEXTO
    // =====================================

    const char* subtitle = "El mundo despierta...";

    int subtitleWidth = MeasureText(subtitle, 24);

    DrawText(
        subtitle,
        (screenWidth - subtitleWidth) / 2,
        screenHeight / 2 - 45,
        24,
        RAYWHITE
    );

    // =====================================
    // BARRA DE PROGRESO
    // =====================================

    const int barWidth = 500;
    const int barHeight = 18;

    const int barX = (screenWidth - barWidth) / 2;
    const int barY = screenHeight / 2 + 25;

    DrawRectangle(
        barX,
        barY,
        barWidth,
        barHeight,
        Fade(DARKGRAY, 0.9f)
    );

    DrawRectangle(
        barX,
        barY,
        (int)(barWidth * progress),
        barHeight,
        GOLD
    );

    DrawRectangleLines(
        barX,
        barY,
        barWidth,
        barHeight,
        RAYWHITE
    );

    // =====================================
    // INFORMACION DE CARGA
    // =====================================

    DrawText(
        currentTask,
        barX,
        barY + 35,
        20,
        RAYWHITE
    );

    DrawText(
        TextFormat("%d%%", (int)(progress * 100)),
        barX + barWidth - 50,
        barY + 65,
        20,
        GOLD
    );

    // =====================================
    // PIE DE PANTALLA
    // =====================================

    const char* footer = "VALLE DE LAS CENIZAS";

    int footerWidth = MeasureText(footer, 18);

    DrawText(
        footer,
        (screenWidth - footerWidth) / 2,
        screenHeight - 55,
        18,
        LIGHTGRAY
    );

    EndDrawing();
}
