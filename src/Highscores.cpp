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

void speichereName(const char* schluessel, const char* name)
{
    speicher.begin("scope", false);
    speicher.putString(schluessel, name);
    speicher.end();
}
String ladeName(const char* schluessel)
{
    speicher.begin("scope", true);
    String name = speicher.getString(schluessel, "---");
    speicher.end();
    return name;
}