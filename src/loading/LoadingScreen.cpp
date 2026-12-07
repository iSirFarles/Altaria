
#include "LoadingScreen.h"
#include "raylib.h"

LoadingScreen::LoadingScreen()
{
    totalTasks = 0;
    completedTasks = 0;
    currentTask = "Preparando ALTARIA...";
    artwork = {};
    artworkLoaded = false;
    artworkOrder = {};
    artworkIndex = 0;
    lastArtworkNumber = 0;
    completedArtworkLoops = 0;
    artworkTimer = 0.0f;
}

bool LoadingScreen::Load()
{
    Unload();

    completedArtworkLoops = 0;
    artworkIndex = 0;
    lastArtworkNumber = 0;
    artworkTimer = 0.0f;
    ShuffleArtworkOrder();

    return LoadArtwork(artworkOrder[artworkIndex]);
}

void LoadingScreen::Unload()
{
    if (artworkLoaded)
        UnloadTexture(artwork);

    artwork = {};
    artworkLoaded = false;
}

void LoadingScreen::ShuffleArtworkOrder()
{
    for (int i = 0; i < ARTWORK_COUNT; i++)
        artworkOrder[i] = i + 1;

    for (int i = ARTWORK_COUNT - 1; i > 0; i--)
    {
        const int swapIndex = GetRandomValue(0, i);
        const int current = artworkOrder[i];
        artworkOrder[i] = artworkOrder[swapIndex];
        artworkOrder[swapIndex] = current;
    }

    if (lastArtworkNumber != 0 && artworkOrder[0] == lastArtworkNumber)
    {
        const int current = artworkOrder[0];
        artworkOrder[0] = artworkOrder[1];
        artworkOrder[1] = current;
    }
}

bool LoadingScreen::LoadArtwork(int artworkNumber)
{
    artwork = LoadTexture(TextFormat(
        "assets/textures/loading/%04d.png",
        artworkNumber
    ));
    artworkLoaded = artwork.id != 0;

    if (artworkLoaded)
        SetTextureFilter(artwork, TEXTURE_FILTER_BILINEAR);
    else
        TraceLog(LOG_ERROR, "No se pudo cargar la ilustracion %04d", artworkNumber);

    return artworkLoaded;
}

void LoadingScreen::AdvanceArtwork()
{
    if (artworkLoaded)
        UnloadTexture(artwork);

    artwork = {};
    artworkLoaded = false;
    lastArtworkNumber = artworkOrder[artworkIndex];
    artworkIndex++;

    if (artworkIndex >= ARTWORK_COUNT)
    {
        completedArtworkLoops++;
        artworkIndex = 0;
        ShuffleArtworkOrder();
    }

    LoadArtwork(artworkOrder[artworkIndex]);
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

void LoadingScreen::Update(float deltaTime)
{
    if (deltaTime <= 0.0f)
        return;

    if (totalTasks > 0 && completedTasks == totalTasks - 1)
        currentTask = "Mostrando ilustraciones...";

    artworkTimer += deltaTime;
    if (artworkTimer >= ARTWORK_DURATION)
    {
        artworkTimer = 0.0f;
        AdvanceArtwork();
    }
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

int LoadingScreen::GetCompletedArtworkLoops() const
{
    return completedArtworkLoops;
}

void LoadingScreen::Draw(
    Texture2D background,
    bool backgroundLoaded
) const
{
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    const float progress = GetProgress();

    ClearBackground({18, 16, 24, 255});

    // =====================================
    // FONDO
    // =====================================

    const Texture2D backdrop = artworkLoaded ? artwork : background;
    const bool backdropLoaded = artworkLoaded || backgroundLoaded;

    if (backdropLoaded)
    {
        DrawTexturePro(
            backdrop,
            {
                0,
                0,
                (float)backdrop.width,
                (float)backdrop.height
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
        Fade(BLACK, 0.62f)
    );

    const char* title = "ALTARIA";
    const int titleSize = 66;

    DrawText(
        title,
        100,
        75,
        titleSize,
        GOLD
    );

    DrawText(
        "EL MUNDO DESPIERTA",
        105,
        148,
        22,
        RAYWHITE
    );

    DrawLine(105, 185, 345, 185, Fade(GOLD, 0.8f));

    const int panelWidth = screenWidth - 160;
    const int panelHeight = 232;
    const int panelX = (screenWidth - panelWidth) / 2;
    const int panelY = screenHeight - panelHeight - 38;

    DrawRectangleRounded(
        {(float)panelX, (float)panelY, (float)panelWidth, (float)panelHeight},
        0.08f,
        10,
        Fade({12, 16, 29, 255}, 0.92f)
    );
    DrawRectangleRoundedLines(
        {(float)panelX, (float)panelY, (float)panelWidth, (float)panelHeight},
        0.08f,
        10,
        Fade(GOLD, 0.7f)
    );

    const int columnWidth = (panelWidth - 80) / 3;
    const int firstColumnX = panelX + 30;
    const int secondColumnX = firstColumnX + columnWidth;
    const int thirdColumnX = secondColumnX + columnWidth;
    const int tipY = panelY + 27;

    DrawText("VIDA", firstColumnX, tipY, 20, RED);
    DrawText("Mejorala con objetos", firstColumnX, tipY + 30, 17, RAYWHITE);
    DrawText("para aumentar tu salud.", firstColumnX, tipY + 53, 17, LIGHTGRAY);

    DrawText("ESTAMINA", secondColumnX, tipY, 20, LIME);
    DrawText("SHIFT te permite correr.", secondColumnX, tipY + 30, 17, RAYWHITE);
    DrawText("Descansa para recuperarla.", secondColumnX, tipY + 53, 17, LIGHTGRAY);

    DrawText("DEFENSA", thirdColumnX, tipY, 20, SKYBLUE);
    DrawText("Reduce el dano recibido.", thirdColumnX, tipY + 30, 17, RAYWHITE);
    DrawText("Mejorala con tu equipo.", thirdColumnX, tipY + 53, 17, LIGHTGRAY);

    const int barX = panelX + 30;
    const int barWidth = panelWidth - 60;
    const int barY = panelY + 157;
    const int barHeight = 16;

    DrawText("CARGANDO", barX, barY - 29, 16, GOLD);
    DrawText(
        currentTask,
        barX + 110,
        barY - 29,
        16,
        LIGHTGRAY
    );

    const char* progressText = TextFormat("%d%%", (int)(progress * 100));
    const int progressTextWidth = MeasureText(progressText, 18);

    DrawRectangle(barX, barY, barWidth, barHeight, Fade(DARKGRAY, 0.9f));
    DrawRectangle(
        barX,
        barY,
        (int)(barWidth * progress),
        barHeight,
        GOLD
    );
    DrawRectangleLines(barX, barY, barWidth, barHeight, RAYWHITE);
    DrawText(progressText, barX + barWidth - progressTextWidth, barY + 22, 18, GOLD);

    DrawText(
        "VALLE DE LAS CENIZAS",
        100,
        screenHeight - 32,
        18,
        LIGHTGRAY
    );

}
