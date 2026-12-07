
#include "LoadingScreen.h"
#include "raylib.h"

static void DrawTipColumn(
    int x,
    int y,
    const char* heading,
    const char* firstLine,
    const char* secondLine,
    Color headingColor
)
{
    DrawText(heading, x, y, 22, headingColor);
    DrawText(firstLine, x, y + 32, 18, RAYWHITE);
    DrawText(secondLine, x, y + 56, 18, LIGHTGRAY);
}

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

    // Mantener visible la ilustracion y mejorar el contraste del texto.
    DrawRectangle(
        0,
        0,
        screenWidth,
        screenHeight,
        Fade(BLACK, 0.7f)
    );

    const char* title = "ALTARIA";
    DrawText(title, 100, 75, 70, GOLD);
    DrawText("EL MUNDO DESPIERTA", 105, 152, 24, RAYWHITE);

    DrawLine(105, 185, 345, 185, Fade(GOLD, 0.8f));

    const int panelWidth = screenWidth - 160;
    const int panelHeight = 232;
    const int panelX = (screenWidth - panelWidth) / 2;
    const int panelY = screenHeight - panelHeight - 38;
    const Rectangle panelBounds = {
        (float)panelX,
        (float)panelY,
        (float)panelWidth,
        (float)panelHeight
    };

    DrawRectangleRounded(panelBounds, 0.08f, 10, Fade({12, 16, 29, 255}, 0.96f));
    DrawRectangleRoundedLines(panelBounds, 0.08f, 10, Fade(GOLD, 0.8f));

    const int columnWidth = (panelWidth - 80) / 3;
    const int firstColumnX = panelX + 30;
    const int secondColumnX = firstColumnX + columnWidth;
    const int thirdColumnX = secondColumnX + columnWidth;
    const int tipY = panelY + 27;

    DrawTipColumn(
        firstColumnX,
        tipY,
        "VIDA",
        "Mejorala con objetos",
        "para aumentar tu salud.",
        RED
    );
    DrawTipColumn(
        secondColumnX,
        tipY,
        "ESTAMINA",
        "SHIFT te permite correr.",
        "Descansa para recuperarla.",
        LIME
    );
    DrawTipColumn(
        thirdColumnX,
        tipY,
        "DEFENSA",
        "Reduce el dano recibido.",
        "Mejorala con tu equipo.",
        SKYBLUE
    );

    const int barX = panelX + 30;
    const int barWidth = panelWidth - 60;
    const int barY = panelY + 157;
    const int barHeight = 18;

    DrawText("CARGANDO", barX, barY - 30, 18, GOLD);
    DrawText(currentTask, barX + 125, barY - 30, 18, RAYWHITE);

    const char* progressText = TextFormat("%d%%", (int)(progress * 100));
    const int progressTextWidth = MeasureText(progressText, 20);

    DrawRectangle(barX, barY, barWidth, barHeight, Fade(DARKGRAY, 0.9f));
    DrawRectangle(
        barX,
        barY,
        (int)(barWidth * progress),
        barHeight,
        GOLD
    );
    DrawRectangleLines(barX, barY, barWidth, barHeight, RAYWHITE);
    DrawText(
        progressText,
        barX + barWidth - progressTextWidth,
        barY + 22,
        20,
        GOLD
    );

    DrawText("VALLE DE LAS CENIZAS", 100, screenHeight - 32, 18, RAYWHITE);
}
