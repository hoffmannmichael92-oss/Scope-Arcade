#include "BeamJumpers.h"
#include "Display.h"
#include "VectorFont.h"
#include "Spieler.h"
#include "Level.h"

static Spieler spieler1 = { 50, 30, 12, 18, 0, 0, 3, true, true, true};
static Spieler spieler2 = { 100, 30, 12, 18, 0, 0, 3, false, true, true};
static const int JOY_MITTE = 1850;
static const float SCHWERKRAFT = 0.2f;
static const float SPRUNGKRAFT = 5.0f;
static const int SCHWELLEJOYSTICK = 200;
static const float LAUFTEMPO = 1.5f;
static int KameraX = 0;

static const int LEVELBREITE = LEVEL_SPALTEN * Kachel;
static const int LEVELHOEHE = LEVEL_ZEILEN * Kachel;
static JoystickWerte JoysticksEinlesen(int pinX, int pinY)
{
    JoystickWerte Werte;
    Werte.x = analogRead(pinX);
    Werte.y = analogRead(pinY);
    return Werte;
}

static int joystickLinksRechts(JoystickWerte Werte)
{
    return Werte.y - JOY_MITTE;
}

static int joystickOben(JoystickWerte Werte)
{
    return JOY_MITTE - Werte.x;
}


static void laufen(Spieler &s, int joyLR)
{
    if (joyLR > SCHWELLEJOYSTICK)
    {
        s.geschwindigkeitX = LAUFTEMPO;
        s.blickRechts = true;
    }
    else if (joyLR < -SCHWELLEJOYSTICK)
    {
        s.geschwindigkeitX = -LAUFTEMPO;
        s.blickRechts = false;
    }
    else
    {
        s.geschwindigkeitX = 0.0f;
    }
    s.x += s.geschwindigkeitX; 
    if(s.geschwindigkeitX > 0)
    {
        if(istSolide(s.x + s.breite, s.y) || istSolide(s.x + s.breite, s.y + s. hoehe / 2) || istSolide(s.x + s.breite, s.y + s.hoehe - 1))
        {
            s.geschwindigkeitX = 0;
            int spalte = (s.x + s.breite) / Kachel;
            s.x= spalte * Kachel - s.breite;
        }
    }
    else if(s.geschwindigkeitX < 0)
    {
        if(istSolide(s.x, s.y) || istSolide(s.x, s.y + s. hoehe / 2) || istSolide(s.x, s.y + s.hoehe - 1))
        {
            s.geschwindigkeitX = 0;
            int spalte = s.x / Kachel;
            s.x= (spalte + 1) * Kachel;
        }
    }
    if(s.x + s.breite > LEVELBREITE) s.x = LEVELBREITE - s.breite;
    if(s.x < 0) s.x = 0;
}

static void springen(Spieler &s, int joyOben)
{
    if(joyOben > SCHWELLEJOYSTICK && s.amBoden && s.sprungbereit)
    {
        s.geschwindigkeitY = SPRUNGKRAFT; 
        s.amBoden = false;
        s.sprungbereit = false;       
    }
    s.y += s.geschwindigkeitY; 
    if(s.y + s.hoehe > LEVELHOEHE)
    {
        s.y = LEVELHOEHE - s.hoehe;
        s.geschwindigkeitY = 0;
    } 
    s.geschwindigkeitY -= SCHWERKRAFT;
    if(s.geschwindigkeitY <= 0)
    {
        if(istSolide(s.x, s.y - 1) || istSolide(s.x + s.breite -1, s.y - 1))
        {
            s.geschwindigkeitY = 0;
            s.amBoden = true;
            int zeile  = (s.y - 1)/ Kachel;
            s.y = (zeile + 1) * Kachel;
        }
        else
        {
            s.amBoden = false;
        }
    }
    if(joyOben < SCHWELLEJOYSTICK && s.amBoden)
    {
        s.sprungbereit = true;
    }
    
    if(s.geschwindigkeitY > 0)
    {
        if(istSolide(s.x, s.y + s.hoehe) || istSolide(s.x + s.breite -1, s.y + s.hoehe))
        {
            s.geschwindigkeitY = 0;
            int zeile = (s.y + s.hoehe) / Kachel;
            s.y = zeile * Kachel - s.hoehe;
        }
    }
}

static void SpielerAktualisieren(Spieler &s, int joyLR, int joyOben)
{
    laufen(s, joyLR);
    springen(s, joyOben);
}


static void zeichneBeamJumpers()
{
    KameraX = spieler1.x - 128;
    if(KameraX < 0) KameraX = 0;
    if(KameraX > LEVELBREITE - 256) KameraX = LEVELBREITE - 256;
    levelZeichnen(KameraX);
    spielerZeichnen(spieler1, KameraX, 1, spieler1.blickRechts);
    spielerZeichnen(spieler2, KameraX, 2, spieler2.blickRechts);
}

void ResetBeamJumpers()
{
    spieler1.x = 50;
    spieler1.y = 30;
    spieler1.geschwindigkeitX = 0.0f;
    spieler1.geschwindigkeitY = 0.0f;
    spieler1.amBoden = true;
    spieler1.blickRechts = true;
    spieler1.sprungbereit = true;
    spieler1.leben = 3;
    spieler2.x = 100;
    spieler2.y = 30;
    spieler2.geschwindigkeitX = 0.0f;
    spieler2.geschwindigkeitY = 0.0f;
    spieler2.amBoden = true;
    spieler2.blickRechts = false;
    spieler2.sprungbereit = true;
    spieler2.leben = 3;


}


void loopBeamJumpers()
{
    JoystickWerte Joystick1 = JoysticksEinlesen(14, 12);
    JoystickWerte Joystick2 = JoysticksEinlesen(34, 35);


    static unsigned long letzterTakt = 0;
    if (millis() - letzterTakt > 100)
    {
        
        letzterTakt = millis();
    }
    while (millis() - letzterTakt >= 20)
    {
        letzterTakt += 20;
        SpielerAktualisieren(spieler1, joystickLinksRechts(Joystick1), joystickOben(Joystick1));
        SpielerAktualisieren(spieler2, joystickLinksRechts(Joystick2), joystickOben(Joystick2));
    }

    zeichneBeamJumpers();
}