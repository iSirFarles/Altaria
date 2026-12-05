
#include "MainMenu.h"

MainMenu::MainMenu()
{
    selectedOption = 0;
    touchWasDown = false;

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        optionAnimation[i] = 0.0f;
        optionBounds[i] = {0, 0, 0, 0};
    }
}

int MainMenu::Update(Font bodyFont)
{
    const int screenWidth = GetScreenWidth();

    const int optionStartY = 330;
    const int optionSpacing = 65;

    // =====================================
    // CALCULAR AREAS DE LAS OPCIONES
    // =====================================

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        Vector2 textSize = MeasureTextEx(
            bodyFont,
            options[i],
            32,
            1
        );

        float optionWidth = textSize.x + 100;
        float optionHeight = 55;

        float optionX = (screenWidth - optionWidth) / 2;
        float optionY = (float)(optionStartY + i * optionSpacing);

        optionBounds[i] = {
            optionX,
            optionY,
            optionWidth,
            optionHeight
        };
    }

    // =====================================
    // TECLADO
    // =====================================

    if (IsKeyPressed(KEY_DOWN))
    {
        selectedOption++;

        if (selectedOption >= OPTION_COUNT)
            selectedOption = 0;
    }

    if (IsKeyPressed(KEY_UP))
    {
        selectedOption--;

        if (selectedOption < 0)
            selectedOption = OPTION_COUNT - 1;
    }

    // ENTER SELECCIONA
    if (IsKeyPressed(KEY_ENTER))
    {
        return selectedOption;
    }

    // =====================================
    // MOUSE
    // =====================================

    Vector2 mousePosition = GetMousePosition();

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        if (CheckCollisionPointRec(
            mousePosition,
            optionBounds[i]
        ))
        {
            selectedOption = i;
        }
    }

    // Detectar clic solamente dentro de una opcion
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < OPTION_COUNT; i++)
        {
            if (CheckCollisionPointRec(
                mousePosition,
                optionBounds[i]
            ))
            {
                selectedOption = i;
                return i;
            }
        }
    }

    // =====================================
    // PANTALLA TACTIL
    // =====================================

    bool touchDown = GetTouchPointCount() > 0;

    if (touchDown)
    {
        Vector2 touchPosition = GetTouchPosition(0);

        for (int i = 0; i < OPTION_COUNT; i++)
        {
            if (CheckCollisionPointRec(
                touchPosition,
                optionBounds[i]
            ))
            {
                selectedOption = i;

                // Activar solo al comenzar el toque
                if (!touchWasDown)
                {
                    touchWasDown = true;
                    return i;
                }
            }
        }
    }

    if (!touchDown)
    {
        touchWasDown = false;
    }

    // =====================================
    // ANIMACIONES SUAVES
    // =====================================

    float animationSpeed = GetFrameTime() * 10.0f;

    if (animationSpeed > 1.0f)
        animationSpeed = 1.0f;

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        float target = (i == selectedOption) ? 1.0f : 0.0f;

        optionAnimation[i] +=
            (target - optionAnimation[i]) * animationSpeed;
    }

    return -1;
}

void MainMenu::Draw(
    Font titleFont,
    Font bodyFont
) const
{
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    // =====================================
    // FONDO OSCURECIDO
    // =====================================

    DrawRectangle(
        0,
        0,
        screenWidth,
        screenHeight,
        Fade(BLACK, 0.45f)
    );

    // =====================================
    // TITULO
    // =====================================

    const char* title = "ALTARIA";

    Vector2 titleSize = MeasureTextEx(
        titleFont,
        title,
        75,
        2
    );

    DrawTextEx(
        titleFont,
        title,
        {
            (screenWidth - titleSize.x) / 2,
            100
        },
        75,
        2,
        GOLD
    );

    // =====================================
    // SUBTITULO
    // =====================================

    const char* subtitle = "EL MUNDO DESPIERTA";

    Vector2 subtitleSize = MeasureTextEx(
        bodyFont,
        subtitle,
        23,
        1
    );

    DrawTextEx(
        bodyFont,
        subtitle,
        {
            (screenWidth - subtitleSize.x) / 2,
            185
        },
        23,
        1,
        LIGHTGRAY
    );

    DrawLine(
        screenWidth / 2 - 100,
        220,
        screenWidth / 2 + 100,
        220,
        Fade(GOLD, 0.5f)
    );

    // =====================================
    // OPCIONES
    // =====================================

    for (int i = 0; i < OPTION_COUNT; i++)
    {
        float animation = optionAnimation[i];

        Rectangle bounds = optionBounds[i];

        bool selected = (i == selectedOption);

        // Fondo animado
        DrawRectangleRounded(
            bounds,
            0.25f,
            8,
            Fade(GOLD, 0.12f * animation)
        );

        // Borde animado
        if (animation > 0.01f)
        {
            DrawRectangleRoundedLines(
                bounds,
                0.25f,
                8,
                Fade(GOLD, 0.75f * animation)
            );
        }

        // Color del texto
        Color textColor = selected ? GOLD : LIGHTGRAY;

        // Tamaño animado
        float fontSize = 32.0f + (2.0f * animation);

        Vector2 textSize = MeasureTextEx(
            bodyFont,
            options[i],
            fontSize,
            1
        );

        float textX = (screenWidth - textSize.x) / 2;
        float textY = bounds.y + 10;

        // Indicador de seleccion
        if (selected)
        {
            DrawText(
                ">",
                (int)bounds.x + 15,
                (int)bounds.y + 12,
                25,
                GOLD
            );
        }

        DrawTextEx(
            bodyFont,
            options[i],
            {textX, textY},
            fontSize,
            1,
            textColor
        );
    }

    // =====================================
    // INSTRUCCIONES
    // =====================================

    const char* instructions =
        "Flechas / Mouse / Tocar para seleccionar";

    Vector2 instructionSize = MeasureTextEx(
        bodyFont,
        instructions,
        19,
        1
    );

    DrawTextEx(
        bodyFont,
        instructions,
        {
            (screenWidth - instructionSize.x) / 2,
            (float)screenHeight - 55
        },
        19,
        1,
        GRAY
    );
}

int MainMenu::GetSelectedOption() const
{
    return selectedOption;
}
