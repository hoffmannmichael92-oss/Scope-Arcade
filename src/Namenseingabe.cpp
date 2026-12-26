#include "Arduino.h"
#include "Namenseingabe.h"
#include "ArcadeFont.h"
#include "VectorFont.h"
#include "Display.h"

static const int JoystickPinY = 12;
static const int JoystickPinX = 14;
static char name[4] = "AAA";
static bool JoystickBereit = false;
static bool JoystickPositionBereit = false;
static bool TasterGedrueckt = false;
static int aktuellerBuchstabe = 0;

int JoystickRichtung(int pin)
{
    int JoystickMitte = 1850;
    int Pfeileingabe = analogRead(pin) - JoystickMitte;
    if (Pfeileingabe < -400)
    {
        return 1;
    }
    if (Pfeileingabe > 400)
    {
        return -1;
    }
    return 0;
}
void namenseingabeStarten()
{
    for (int i = 0; i < 3; i++)
    {
        name[i] = 'A';
    }
    JoystickBereit = false;
    JoystickPositionBereit = false;
    TasterGedrueckt = digitalRead(2);
    aktuellerBuchstabe = 0;
}
void zeichneNamenseingabe()
{
    int StartX = (256 - arcadeTextBreite(name, 4)) / 2;
    zeichneRechteck(0, 0, 255, 255);
    arcadeTextMitte(190, "NEW HIGHSCORE", 4);
    TextumrandungMitte(190, "NEW HIGHSCORE", 4);
    arcadeTextMitte(80, "NAME EINGEBEN", 3);
    arcadeText(StartX, 50, name, 4);
    int Anfang = StartX + aktuellerBuchstabe * 16;
    zeichneLinie(Anfang, 45, Anfang + 12, 45);
    zeichneLinie(Anfang + 12, 45, Anfang, 45);
}
bool loopNamenseingabe()
{
    int richtung = JoystickRichtung(JoystickPinY);
    int position = -JoystickRichtung(JoystickPinX);
    if (richtung == 0)
    {
        JoystickBereit = true;
    }
    if (richtung != 0 && JoystickBereit)
    {
        name[aktuellerBuchstabe] += richtung;
        JoystickBereit = false;
        if (name[aktuellerBuchstabe] < 'A')
        {
            name[aktuellerBuchstabe] = 'Z';
        }
        if (name[aktuellerBuchstabe] > 'Z')
        {
            name[aktuellerBuchstabe] = 'A';
        }
    }
    if (position == 0)
    {
        JoystickPositionBereit = true;
    }
    if (position != 0 && JoystickPositionBereit)
    {
        aktuellerBuchstabe += position;
        JoystickPositionBereit = false;
        if (aktuellerBuchstabe < 0)
        {
            aktuellerBuchstabe = 0;
        }
        if (aktuellerBuchstabe > 2)
        {
            aktuellerBuchstabe = 2;
        }
    }
    zeichneNamenseingabe();
    return false;
}
const char *eingegebenerName()
{
    return name;
}
