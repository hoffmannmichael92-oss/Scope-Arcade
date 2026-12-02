#include "Startbildschirm.h"
#include "Display.h"
#include "VectorFont.h"
#include "ArcadeFont.h"
#include "Sound.h"
#include "Menu.h"

extern int spielZustand;
// Lissajous-Figur: zwei Sinusschwingungen, eine fuer x, eine fuer y.
// Durch die langsam wandernde Phase dreht sich die Figur scheinbar.
static void zeichneLissajous()
{
    const int   PUNKTE  = 120;    // Anzahl Stuetzpunkte (mehr = runder, aber langsamer)
    const int   MITTE_X = 128;
    const int   MITTE_Y = 108;    // Mitte der freien Flaeche zwischen Titel und Taster-Text
    const int   BREITE  = 100;    // Ausschlag in x
    const int   HOEHE   = 32;     // Ausschlag in y
    const float FREQ_X  = 3.0f;   // Frequenzverhaeltnis 3:2 bestimmt die Form
    const float FREQ_Y  = 2.0f;

    float phase = millis() * 0.0008f;   // waechst mit der Zeit -> Figur dreht sich

    // Startpunkt (t = 0)
    int altX = MITTE_X + BREITE * sinf(phase);
    int altY = MITTE_Y;
    strahlSpringen(altX, altY);

    for (int i = 1; i <= PUNKTE; i++)
    {
        float t = i * 2.0f * PI / PUNKTE;    // einmal rundherum: 0 bis 2*PI
        int x = MITTE_X + BREITE * sinf(FREQ_X * t + phase);
        int y = MITTE_Y + HOEHE  * sinf(FREQ_Y * t);

        zeichneLinie(altX, altY, x, y);      // Punkte mit Linien verbinden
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
        spielZustand = 0; // Menü
        auswahlBereit = false;
    }
    if(digitalRead(2) == LOW && digitalRead(5) == LOW)
    {
        auswahlBereit = true;
    }

}