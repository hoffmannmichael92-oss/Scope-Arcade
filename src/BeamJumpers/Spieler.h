#include <Arduino.h>
#pragma once
struct Spieler
{
    float x;
    float y;
    float breite;
    float hoehe;
    float geschwindigkeitX;
    float geschwindigkeitY;
    int leben;
    bool blickRechts;
    bool amBoden;
    bool sprungbereit;
};
struct JoystickWerte
{
    int x;
    int y;
};
void spielerZeichnen(const Spieler &s, int kameraX, int nummer, bool blickRechts);