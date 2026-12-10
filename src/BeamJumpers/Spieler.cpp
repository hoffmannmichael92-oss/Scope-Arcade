#include <math.h>   // für fabs
#include "Spieler.h"
#include "Display.h"
static const int FIGUR_BREITE = 12;
// Linie relativ zur linken unteren Ecke der Figur.
// Schaut die Figur nach links, wird horizontal gespiegelt.
static void figurLinie(const Spieler &s, int kameraX, bool blickRechts,
                       int x0, int y0, int x1, int y1)
{
    if (!blickRechts)
    {
        x0 = FIGUR_BREITE - x0;
        x1 = FIGUR_BREITE - x1;
    }
    int bildX = (int)s.x - kameraX;
    int bildY = (int)s.y;

    strahlSpringen(bildX + x0, bildY + y0);
    zeichneLinie(bildX + x0, bildY + y0, bildX + x1, bildY + y1);
}

// nummer: 1 = Spieler 1, 2 = Spieler 2
void spielerZeichnen(const Spieler &s, int kameraX, int nummer, bool blickRechts)
{
    bool inDerLuft = fabs(s.geschwindigkeitY) > 0.01f;
    bool laeuft    = fabs(s.geschwindigkeitX) > 0.1f;
    bool schritt   = laeuft && ((int)s.x / 6) % 2 == 0;

    // --- Beine + grosse Schuhe ---
    if (inDerLuft)
    {
        figurLinie(s, kameraX, blickRechts, 4, 4, 2, 1);     // hinteres Bein angezogen
        figurLinie(s, kameraX, blickRechts, 0, 1, 3, 1);
        figurLinie(s, kameraX, blickRechts, 8, 4, 10, 2);    // vorderes Bein nach vorne
        figurLinie(s, kameraX, blickRechts, 9, 1, 12, 2);
    }
    else if (schritt)
    {
        figurLinie(s, kameraX, blickRechts, 4, 4, 2, 0);     // Schritt
        figurLinie(s, kameraX, blickRechts, 0, 0, 4, 0);
        figurLinie(s, kameraX, blickRechts, 8, 4, 10, 0);
        figurLinie(s, kameraX, blickRechts, 8, 0, 12, 0);
    }
    else
    {
        figurLinie(s, kameraX, blickRechts, 4, 4, 4, 0);     // stehen
        figurLinie(s, kameraX, blickRechts, 2, 0, 6, 0);
        figurLinie(s, kameraX, blickRechts, 8, 4, 8, 0);
        figurLinie(s, kameraX, blickRechts, 7, 0, 11, 0);
    }

    // --- Oberkoerper (Trapez) ---
    figurLinie(s, kameraX, blickRechts, 3, 4, 9, 4);
    figurLinie(s, kameraX, blickRechts, 9, 4, 9, 10);
    figurLinie(s, kameraX, blickRechts, 9, 10, 3, 10);
    figurLinie(s, kameraX, blickRechts, 3, 10, 3, 4);

    // --- Arm nach vorne ---
    figurLinie(s, kameraX, blickRechts, 9, 9, 12, inDerLuft ? 12 : 7);  // beim Springen nach oben

    // --- Kopf ---
    figurLinie(s, kameraX, blickRechts, 4, 10, 4, 15);
    figurLinie(s, kameraX, blickRechts, 9, 10, 9, 15);
    figurLinie(s, kameraX, blickRechts, 7, 13, 8, 13);   // Auge

      if (nummer == 1)
    {
        // --- Spieler 1: Kappe mit Schirm ---
        figurLinie(s, kameraX, blickRechts, 4, 15, 5, 18);
        figurLinie(s, kameraX, blickRechts, 5, 18, 8, 18);
        figurLinie(s, kameraX, blickRechts, 8, 18, 9, 15);
        figurLinie(s, kameraX, blickRechts, 3, 15, 12, 15);  // Schirm nach vorne

        // --- Spieler 1: Halstuch ---
        if (laeuft || inDerLuft)
        {
            int ende = schritt ? 11 : 9;                      // Ende wackelt
            figurLinie(s, kameraX, blickRechts, 4, 10, 0, 11);
            figurLinie(s, kameraX, blickRechts, 0, 11, -2, ende);
        }
        else
        {
            figurLinie(s, kameraX, blickRechts, 4, 10, 3, 7); // haengt runter
        }
    }
    else
    {
        // --- Spieler 2: Stachelfrisur (Zickzack ueber dem Kopf) ---
        figurLinie(s, kameraX, blickRechts, 4, 15, 4, 19);
        figurLinie(s, kameraX, blickRechts, 4, 19, 6, 16);
        figurLinie(s, kameraX, blickRechts, 6, 16, 7, 20);
        figurLinie(s, kameraX, blickRechts, 7, 20, 8, 16);
        figurLinie(s, kameraX, blickRechts, 8, 16, 10, 18);
        figurLinie(s, kameraX, blickRechts, 10, 18, 9, 15);

        // --- Spieler 2: Rucksack am Ruecken ---
        figurLinie(s, kameraX, blickRechts, 3, 5, 0, 5);
        figurLinie(s, kameraX, blickRechts, 0, 5, 0, 10);
        figurLinie(s, kameraX, blickRechts, 0, 10, 3, 10);
    }
}