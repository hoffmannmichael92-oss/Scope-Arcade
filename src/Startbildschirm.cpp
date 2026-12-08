#include "Startbildschirm.h"
#include "Display.h"
#include "VectorFont.h"
#include "ArcadeFont.h"
#include "Sound.h"
#include "Menu.h"

extern int spielZustand;

static void zeichneLissajous()
{
    const int   PUNKTE  = 120;    
    const int   MITTE_X = 128;
    const int   MITTE_Y = 108;    
    const int   BREITE  = 100;    
    const int   HOEHE   = 32;     
    const float FREQ_X  = 3.0f;   
    const float FREQ_Y  = 2.0f;

    float phase = millis() * 0.0008f;   

    int altX = MITTE_X + BREITE * sinf(phase);
    int altY = MITTE_Y;
    strahlSpringen(altX, altY);

    for (int i = 1; i <= PUNKTE; i++)
    {
        float t = i * 2.0f * PI / PUNKTE;    
        int x = MITTE_X + BREITE * sinf(FREQ_X * t + phase);
        int y = MITTE_Y + HOEHE  * sinf(FREQ_Y * t);

        zeichneLinie(altX, altY, x, y);     
        altX = x;
        altY = y;
    }
}

void loopStartbildschirm()
{
    zeichneLissajous();
    arcadeTextMitte(200, "SCOPE", 8);
    arcadeTextMitte(150, "ARCADE", 8);
    static unsigned long letzterWechsel = 0;
    static bool sichtbar = true;
    unsigned long jetzt = millis();
    if (jetzt - letzterWechsel >= 500)
    {
        letzterWechsel = jetzt;
        sichtbar = !sichtbar;
    }
    if(sichtbar)
    {
        arcadeTextMitte(50, "TASTER DRUECKEN", 4);
    }

    if((digitalRead(2) == HIGH || digitalRead(5) == HIGH) && auswahlBereit)
    {
        MenueAuswahlTon();
        spielZustand = 0; 
        auswahlBereit = false;
    }
    if(digitalRead(2) == LOW && digitalRead(5) == LOW)
    {
        auswahlBereit = true;
    }

}