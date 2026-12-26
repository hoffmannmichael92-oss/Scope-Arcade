#include "Arduino.h"
#include "Namenseingabe.h"
#include "ArcadeFont.h"
#include "VectorFont.h"
#include "Display.h"

static const int JoystickPinY = 12;
static const int JoystickPinX = 14;
static const int TasterPin = 2; // NEU
static char name[4] = "AAA";
static bool JoystickBereit = false;
static bool JoystickPositionBereit = false;
static bool TasterGedrueckt = false;
static int aktuellerBuchstabe = 0;
static bool bestaetigt = false;          // NEU: wurde der Name schon bestätigt?
static unsigned long bestaetigtZeit = 0; // NEU: wann wurde bestätigt?
static int erreichtePunkte = 0;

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

void namenseingabeStarten(int punkte)
{
    erreichtePunkte = punkte;
    for (int i = 0; i < 3; i++)
    {
        name[i] = 'A';
    }
    JoystickBereit = false;
    JoystickPositionBereit = false;
    TasterGedrueckt = (digitalRead(TasterPin) == HIGH);
    aktuellerBuchstabe = 0;
    bestaetigt = false; // NEU
}

void zeichneNamenseingabe()
{
    arcadeZahl(115, 125, erreichtePunkte, 6);
    Zahlenumrandung(115, 125, 6, erreichtePunkte);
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

void zeichneGespeichert() // NEU: Bildschirm nach dem Bestätigen
{
    zeichneRechteck(0, 0, 255, 255);
    arcadeTextMitte(150, "HIGHSCORE", 4);
    arcadeTextMitte(110, "GESPEICHERT", 4);
    arcadeTextMitte(60, name, 5);
}

bool loopNamenseingabe()
{
    // NEU: Wenn schon bestätigt → 2 Sekunden Meldung zeigen, dann fertig
    if (bestaetigt)
    {
        zeichneGespeichert();
        if (millis() - bestaetigtZeit >= 2000)
        {
            return true;
        }
        return false;
    }

    // NEU: Taster neu gedrückt? (jetzt gedrückt UND vorher nicht)
    bool jetztGedrueckt = (digitalRead(TasterPin) == HIGH);
    if (jetztGedrueckt && !TasterGedrueckt)
    {
        bestaetigt = true;
        bestaetigtZeit = millis();
    }
    TasterGedrueckt = jetztGedrueckt;

    // ab hier dein Code wie vorher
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