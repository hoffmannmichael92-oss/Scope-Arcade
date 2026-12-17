#pragma once

void zeichneBoden(int x, int y, int breite, int hoehe, int segmente, int KameraX);
void levelZeichnen(int kameraX);
bool istSolide(int PixelX, int PixelY);
const int Kachel = 16;

static const int LEVEL_ZEILEN = 16;
static const int LEVEL_SPALTEN = 16;

static const char* LEVEL1[LEVEL_ZEILEN] = {
    "................",
    "................",
    "................",
    "....#####.......",
    "................",
    "................",
    "................",
    "...........###..",
    "................",
    "................",
    "....###.........",
    "................",
    "........###.....",
    "................",
    "................",
    "################",
};