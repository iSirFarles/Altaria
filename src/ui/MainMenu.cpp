#include "MainMenu.h"

#include <algorithm>
#include <cmath>

MainMenu::MainMenu()
{
    selectedOption = 0;
    touchWasDown = false;
    background = {};
    backgroundLoaded = false;

    for (int i = 0; i < OPTION_COUNT; i++)
        optionAnimation[i] = 0.0f;
}

bool MainMenu::Load()
{
    Unload();

    background = LoadTexture("assets/textures/loading/0027.png");
    backgroundLoaded = background.id != 0;

    if (backgroundLoaded)
        SetTextureFilter(background, TEXTURE_FILTER_BILINEAR);

    return backgroundLoaded;
}

void MainMenu::Unload()
{
    if (backgroundLoaded)
        UnloadTexture(background);

    background = {};
    backgroundLoaded = false;
}

Rectangle MainMenu::GetOptionBounds(int index) const
{
    const float screenWidth = static_cast<float>(GetScreenWidth());
    const float screenHeight = static_cast<float>(GetScreenHeight());
    const float x = screenWidth * 0.07f;
    const float width = std::min(440.0f, screenWidth - x * 2.0f);

    return {
        x,
        screenHeight * 0.42f + index * 64.0f,
        width,
        56.0f
    };
}

int MainMenu::Update()
{
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        selectedOption = (selectedOption + 1) % OPTION_COUNT;

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        selectedOption = (selectedOption + OPTION_COUNT - 1) % OPTION_COUNT;

    if (IsKeyPressed(KEY_ESCAPE))
        return 3;

    if (IsKeyPressed(KEY_ENTER))
        return selectedOption;

    const Vector2 mousePosition = GetMousePosition();

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        if (CheckCollisionPointRec(mousePosition, GetOptionBounds(i)))
            selectedOption = i;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < OPTION_COUNT; i++)
        {
            if (CheckCollisionPointRec(mousePosition, GetOptionBounds(i)))
                return selectedOption = i;
        }
    }

    const bool touchDown = GetTouchPointCount() > 0;
    if (touchDown)
    {
        const Vector2 touchPosition = GetTouchPosition(0);

        for (int i = 0; i < OPTION_COUNT; i++)
        {
            if (!CheckCollisionPointRec(touchPosition, GetOptionBounds(i)))
                continue;

            selectedOption = i;
            if (!touchWasDown)
            {
                touchWasDown = true;
                return i;
            }
        }
    }
    else
    {
        touchWasDown = false;
    }

    const float animationSpeed = std::min(GetFrameTime() * 9.0f, 1.0f);
    for (int i = 0; i < OPTION_COUNT; i++)
    {
        const float target = i == selectedOption ? 1.0f : 0.0f;
        optionAnimation[i] +=
            (target - optionAnimation[i]) * animationSpeed;
    }

    return -1;
}

void MainMenu::Draw(Font titleFont, Font bodyFont, bool english) const
{
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    const char* displayOptions[OPTION_COUNT] = {
        english ? "NEW GAME" : "NUEVA PARTIDA",
        english ? "CONTINUE" : "CONTINUAR",
        english ? "SETTINGS" : "AJUSTES",
        english ? "QUIT" : "SALIR"
    };
    const char* displayDescriptions[OPTION_COUNT] = {
        english ? "Begin a new adventure" : "Comienza una nueva aventura",
        english ? "Saved games: coming soon" : "Partidas guardadas: pronto",
        english ? "Customize your experience" : "Personaliza tu experiencia",
        english ? "Close the game" : "Cierra el juego"
    };

    if (backgroundLoaded)
    {
        DrawTexturePro(
            background,
            {0.0f, 0.0f, (float)background.width, (float)background.height},
            {0.0f, 0.0f, (float)screenWidth, (float)screenHeight},
            {0.0f, 0.0f},
            0.0f,
            WHITE
        );
    }
    else
    {
        ClearBackground({12, 17, 29, 255});
    }

    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.32f));
    DrawRectangleGradientH(
        0,
        0,
        screenWidth * 0.68f,
        screenHeight,
        Fade({5, 9, 18, 255}, 0.96f),
        Fade({5, 9, 18, 255}, 0.18f)
    );
    DrawRectangleGradientV(
        0,
        screenHeight - 150,
        screenWidth,
        150,
        Fade({8, 12, 22, 255}, 0.0f),
        Fade({8, 12, 22, 255}, 0.78f)
    );

    const float time = static_cast<float>(GetTime());
    for (int i = 0; i < 24; i++)
    {
        const float offset = i * 83.0f;
        const float x = screenWidth * 0.53f +
            std::fmod(offset + time * (8.0f + i % 4 * 2.0f), screenWidth * 0.46f);
        const float y = 120.0f +
            std::fmod(offset * 1.7f + std::sin(time * 0.6f + i) * 28.0f,
                      screenHeight - 190.0f);
        const float alpha = 0.18f + 0.22f * (0.5f + 0.5f * std::sin(time + i));
        DrawCircleV({x, y}, 1.2f + (i % 3) * 0.45f, Fade(GOLD, alpha));
    }

    DrawTextEx(titleFont, "ALTARIA", {82.0f, 68.0f}, 82.0f, 2.0f, GOLD);
    DrawTextEx(
        bodyFont,
        english ? "CHRONICLES OF A WAKING WORLD" : "CRONICAS DE UN MUNDO DESPIERTO",
        {91.0f, 158.0f},
        19.0f,
        2.0f,
        Fade(RAYWHITE, 0.85f)
    );
    DrawLine(92, 197, 465, 197, Fade(GOLD, 0.58f));
    DrawText(english ? "MAIN MENU" : "MENU PRINCIPAL", 92, 245, 16,
             Fade(LIGHTGRAY, 0.75f));

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        const Rectangle bounds = GetOptionBounds(i);
        const float animation = optionAnimation[i];
        const bool selected = i == selectedOption;
        const Color labelColor = selected ? GOLD : RAYWHITE;

        DrawRectangleRounded(
            bounds,
            0.16f,
            8,
            Fade({9, 14, 25, 255}, 0.52f + animation * 0.25f)
        );

        if (selected)
        {
            DrawRectangle(
                (int)bounds.x,
                (int)bounds.y + 8,
                3,
                (int)bounds.height - 16,
                GOLD
            );
            DrawRectangleRoundedLines(
                bounds,
                0.16f,
                8,
                Fade(GOLD, 0.45f + animation * 0.4f)
            );
        }

        DrawText(
            TextFormat("%02d", i + 1),
            (int)bounds.x + 18,
            (int)bounds.y + 16,
            14,
            selected ? GOLD : Fade(LIGHTGRAY, 0.6f)
        );
        DrawTextEx(
            bodyFont,
            displayOptions[i],
            {bounds.x + 58.0f, bounds.y + 5.0f},
            22.0f + animation,
            1.0f,
            labelColor
        );
        DrawTextEx(
            bodyFont,
            displayDescriptions[i],
            {bounds.x + 58.0f, bounds.y + 31.0f},
            14.0f,
            1.0f,
            Fade(LIGHTGRAY, selected ? 0.9f : 0.62f)
        );

        if (selected)
            DrawText(">", (int)(bounds.x + bounds.width - 30.0f),
                     (int)bounds.y + 16, 18, GOLD);
    }

    const int detailsX = (int)(screenWidth * 0.58f);
    DrawCircleLines(screenWidth - 118, 112, 31.0f, Fade(GOLD, 0.7f));
    DrawLine(screenWidth - 131, 127, screenWidth - 118, 96, Fade(GOLD, 0.8f));
    DrawLine(screenWidth - 118, 96, screenWidth - 105, 127, Fade(GOLD, 0.8f));
    DrawLine(screenWidth - 125, 116, screenWidth - 111, 116, Fade(GOLD, 0.8f));

    DrawText(english ? "CHAPTER I" : "CAPITULO I", detailsX, 205, 16, GOLD);
    DrawTextEx(
        titleFont,
        english ? "ASHEN VALLEY" : "VALLE DE LAS CENIZAS",
        {(float)detailsX, 231.0f},
        31.0f,
        1.0f,
        RAYWHITE
    );
    DrawLine(detailsX, 276, detailsX + 430, 276, Fade(GOLD, 0.38f));
    DrawTextEx(
        bodyFont,
        english ? "Ashes conceal the remains of a kingdom" :
                  "Las cenizas esconden los restos de un reino",
        {(float)detailsX, 296.0f},
        20.0f,
        1.0f,
        Fade(RAYWHITE, 0.92f)
    );
    DrawTextEx(
        bodyFont,
        english ? "that refuses to fade. Your story begins here." :
                  "que se niega a desaparecer. Tu historia empieza aqui.",
        {(float)detailsX, 324.0f},
        20.0f,
        1.0f,
        Fade(RAYWHITE, 0.78f)
    );

    const int cardY = 390;
    const int cardWidth = 142;
    const int cardHeight = 105;
    const int cardGap = 14;
    const char* statTitles[] = {
        english ? "HEALTH" : "VIDA",
        english ? "STAMINA" : "ESTAMINA",
        english ? "DEFENSE" : "DEFENSA"
    };
    const char* statDescriptions[][2] = {
        {english ? "Your life" : "Tu fuerza", english ? "force" : "vital"},
        {english ? "Run and" : "Corre y", english ? "recover" : "recuperate"},
        {english ? "Reduce" : "Reduce el", english ? "damage" : "dano recibido"}
    };
    const Color statColors[] = {RED, LIME, SKYBLUE};

    for (int i = 0; i < 3; i++)
    {
        const int x = detailsX + i * (cardWidth + cardGap);
        DrawRectangleRounded(
            {(float)x, (float)cardY, (float)cardWidth, (float)cardHeight},
            0.12f,
            8,
            Fade({10, 15, 26, 255}, 0.76f)
        );
        DrawRectangle(x + 14, cardY + 17, 3, 18, statColors[i]);
        DrawText(statTitles[i], x + 24, cardY + 17, 16, statColors[i]);
        DrawText(statDescriptions[i][0], x + 14, cardY + 54, 14, RAYWHITE);
        DrawText(statDescriptions[i][1], x + 14, cardY + 74, 14, LIGHTGRAY);
    }

    DrawTextEx(
        bodyFont,
        english ? "Find relics. Improve your chances." :
                  "Encuentra reliquias. Mejora tus posibilidades.",
        {(float)detailsX, 520.0f},
        17.0f,
        1.0f,
        Fade(GOLD, 0.88f)
    );

    DrawLine(92, screenHeight - 70, screenWidth - 92, screenHeight - 70,
             Fade(RAYWHITE, 0.16f));
    DrawText(english ? "ARROWS / W S  NAVIGATE" : "FLECHAS / W S  NAVEGAR",
             92, screenHeight - 48, 14,
             Fade(RAYWHITE, 0.7f));
    DrawText(english ? "ENTER / CLICK  SELECT" : "ENTER / CLIC  SELECCIONAR",
             330, screenHeight - 48, 14,
             Fade(RAYWHITE, 0.7f));
    DrawText("ALTARIA  |  01", screenWidth - 190, screenHeight - 48, 14,
             Fade(RAYWHITE, 0.55f));
}

int MainMenu::GetSelectedOption() const
{
    return selectedOption;
}
