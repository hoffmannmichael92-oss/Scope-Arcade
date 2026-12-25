#include <Preferences.h>
#include "Highscores.h"

static Preferences speicher;

int ladeHighscore(const char* spiel)
{
    speicher.begin("scope", true);
    int hs = speicher.getInt(spiel, 0);
    speicher.end();
    return hs;
}

void speichereHighscore(const char* spiel, int punkte)
{
    speicher.begin("scope", false);
    speicher.putInt(spiel, punkte);
    speicher.end();
}