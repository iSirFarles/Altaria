
#pragma once

#include "raylib.h"

class MainMenu
{
private:
    static constexpr int OPTION_COUNT = 4;

    const char* options[OPTION_COUNT] = {
        "Nueva partida",
        "Continuar",
        "Ajustes",
        "Salir"
    };

    int selectedOption;

    Rectangle optionBounds[OPTION_COUNT];

    // Animaciones de cada opcion
    float optionAnimation[OPTION_COUNT];

    // Detectar el inicio de un toque
    bool touchWasDown;

public:
    MainMenu();

    // Devuelve -1 si no se selecciono nada
    // Devuelve 0, 1, 2 o 3 al seleccionar una opcion
    int Update(Font bodyFont);

    void Draw(
        Font titleFont,
        Font bodyFont
    ) const;

    int GetSelectedOption() const;
};
