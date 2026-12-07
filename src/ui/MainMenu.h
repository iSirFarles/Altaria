
#pragma once

#include "raylib.h"

class MainMenu
{
private:
    static constexpr int OPTION_COUNT = 4;

    const char* options[OPTION_COUNT] = {
        "NUEVA PARTIDA",
        "CONTINUAR",
        "AJUSTES",
        "SALIR"
    };

    const char* descriptions[OPTION_COUNT] = {
        "Comienza una nueva aventura",
        "Partidas guardadas: pronto",
        "Personaliza tu experiencia",
        "Cierra el juego"
    };

    int selectedOption;
    float optionAnimation[OPTION_COUNT];
    bool touchWasDown;
    Texture2D background;
    bool backgroundLoaded;

    Rectangle GetOptionBounds(int index) const;

public:
    MainMenu();

    bool Load();
    void Unload();

    int Update();

    void Draw(
        Font titleFont,
        Font bodyFont,
        bool english
    ) const;

    int GetSelectedOption() const;
};
