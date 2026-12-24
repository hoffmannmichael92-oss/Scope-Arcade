#include <Arduino.h>
#include "Display.h"
#include "VectorFont.h"
#include "pong.h"
#include "Menu.h"
#include "Radar.h"
#include "EndlessRunner.h"
#include "FlappyBird.h"
#include "Asteroids.h"
#include "Sound.h"
#include "Startbildschirm.h"
#include "BeamJumpers/BeamJumpers.h"
#include "arcadeFont.h"
#include "WebModus.h"
// Spielzustaende:
//  0: Hauptmenue        1: Pong-Moduswahl     2: KI-Schwierigkeit
//  3: Pong PvP          4: KI leicht          5: KI mittel
//  6: KI schwer         7: Flappy Bird        8: Endless Runner
//  9: Zweite Menue-Seite                     10: Asteroids
// 11: Startbildschirm  12: Beam Jumpers      13: Web Modus
int spielZustand = 11;
const int potiPin = 36;
unsigned long letzteEingabe = 0;
const unsigned long TIMEOUT_MS = 30000;   // 5 Sekunden
// -----------------------------------------------------------------------------
// Initialisierung: Display, Eingaben und Sound
// -----------------------------------------------------------------------------
void setup()
{
    initDisplay();
    // Joystick 1
    pinMode(14, INPUT);
    pinMode(12, INPUT);

    // Joystick 2
    pinMode(34, INPUT);
    pinMode(35, INPUT);

    //Taster
    pinMode(2, INPUT);
    pinMode(5, INPUT);

    // Summer
    pinMode(4, OUTPUT);
    digitalWrite(4, LOW);
    SoundInitialisieren();

}

// -----------------------------------------------------------------------------
// Hauptablauf: aktuellen Spielzustand ausfuehren
// -----------------------------------------------------------------------------
void loop()
{
    positioniereStrahl(0, 0);
    SoundAktualisieren();
    // --- Wurde etwas gedrueckt oder gedreht? ---
    static int letzterPotiWert = 0;
    int potiWert = analogRead(36);

    if (digitalRead(2) == HIGH || digitalRead(5) == HIGH || abs(potiWert - letzterPotiWert) > 100)
    {
        letzteEingabe = millis();
        letzterPotiWert = potiWert;
    }

    bool imMenue = (spielZustand == 0 || spielZustand == 1 || spielZustand == 2 || spielZustand == 9);
    if (imMenue && millis() - letzteEingabe > TIMEOUT_MS)
    {
        spielZustand = 11;
    }
    // Hauptmenue
    if (spielZustand == 0)
    {
        loopMenu();
    }
    // Pong-Moduswahl
    else if (spielZustand == 1)
    {
        MenuPvPoderKI();
    }
    // KI-Schwierigkeit
    else if (spielZustand == 2)
    {
        SchwierigkeitsgradAuswahl();
    }
    // Pong PvP
    else if (spielZustand == 3)
    {
        loopPong();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            MenueAuswahlTon();
            resetPong();
            spielZustand = 0;
        }
    }

    // Pong KI: leicht
    else if (spielZustand == 4)
    {
        loopPongKI(1); // leicht
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            MenueAuswahlTon();
            resetPong();
            spielZustand = 0;
        }
    }
    // Pong KI: mittel
    else if (spielZustand == 5)
    {

        loopPongKI(2); // mittel
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            MenueAuswahlTon();
            resetPong();
            spielZustand = 0;
        }
    }

    // Pong KI: schwer
    else if (spielZustand == 6)
    {
        loopPongKI(3); // schwer
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            MenueAuswahlTon();
            resetPong();
            spielZustand = 0;
        }
    }

    // Flappy Bird
    else if (spielZustand == 7)
    {
        loopFlappy();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            ResetFlappy();
            MenueAuswahlTon();
            spielZustand = 0;
        }
    }
    // Endless Runner
    else if (spielZustand == 8)
    {
        loopEndlessRunner();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            ResetEndlessRunner();
            MenueAuswahlTon();
            spielZustand = 0;
        }
    }
    // Zweite Menue-Seite
    else if (spielZustand == 9)
    {
        Menu2();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
    }
    // Asteroids
    else if (spielZustand == 10)
    {
        loopAsteroids();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            ResetAsteroids();
            MenueAuswahlTon();
            spielZustand = 9;
        }
    }
    else if(spielZustand == 11)
    {
        loopStartbildschirm();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            MenueAuswahlTon();
            spielZustand = 0;
        }
    }
    else if(spielZustand == 12)
    {
        loopBeamJumpers();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            ResetBeamJumpers();
            MenueAuswahlTon();
            spielZustand = 9;
        }
    }
    else if(spielZustand == 13)
    {
        loopWebModus();
        if (digitalRead(5) == LOW)
        {
            auswahlBereit = true;
        }
        if (digitalRead(5) == HIGH && auswahlBereit)
        {
            auswahlBereit = false;
            stoppeWebModus();
            MenueAuswahlTon();
            spielZustand = 9;
        }
    }
}