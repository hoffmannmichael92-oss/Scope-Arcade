#include "Level.h"
#include "Display.h"
#include "VectorFont.h"
void zeichneBoden(int x, int y, int breite, int hoehe, int segmente, int KameraX)
{
    for(int i = 0; i < segmente; i++)
    {
        int segmentBreite = breite / segmente;
        int segmentX = x + i * segmentBreite;
        zeichneLinie(segmentX, y, segmentX + segmentBreite, y + hoehe);
        zeichneLinie(segmentX + segmentBreite, y, segmentX, y + hoehe);
    }
    zeichneLinie(x, y + hoehe / 2, x + breite, y + hoehe / 2);
    zeichneLinie(x, y + hoehe, x + breite, y + hoehe);
    zeichneRechteck(x, y, breite, hoehe);
}

void levelZeichnen(int kameraX)
{
    for (int zeile = 0; zeile < LEVEL_ZEILEN; zeile++)
    {
        for (int spalte = 0; spalte < LEVEL_SPALTEN; spalte++)
        {
            char zeichen = LEVEL1[zeile][spalte];
            if(zeichen == '#')
            {
                int kachelX = spalte * Kachel - kameraX;
                if(kachelX + Kachel < 0 || kachelX > 255)
                {
                    continue;
                }
                int kachelY = (LEVEL_ZEILEN - 1 - zeile) * Kachel; // Umdrehen der y-Koordinate
                zeichneBoden(kachelX, kachelY, Kachel, Kachel, 1, kameraX);
            }
        }
    }
}

bool istSolide(int pixelX, int pixelY)
{
    int spalte = pixelX / Kachel;
    int zeile  = LEVEL_ZEILEN - 1 - pixelY / Kachel;
    if(spalte < 0 || spalte >= LEVEL_SPALTEN || zeile < 0 || zeile >= LEVEL_ZEILEN || pixelX < 0)
    {
        return false;
    }
    return LEVEL1[zeile][spalte] == '#';
}