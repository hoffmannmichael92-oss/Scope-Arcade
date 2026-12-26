#include <WiFi.h>
#include <WebServer.h>
#include "WebModus.h"
#include "ArcadeFont.h"
#include "Webseite.h"
#include "Highscores.h"

static const char *ssid = "Scope-Arcade";
static const char *password = "scope123";

static WebServer server(80);

static bool webAktiv = false;

static void starteseiteSenden()
{
    server.send(200, "text/html", WEBSEITE);
}
static void scoresSenden()
{
    int hsflappy = ladeHighscore("flappy");
    int hsrunner = ladeHighscore("runner");
    int hsasteroids = ladeHighscore("asteroids");
    String nameFlappy = ladeName("flappyN");
    String text = "{\"flappy\":" + String(hsflappy) + ",\"runner\":" + String(hsrunner) + ",\"asteroids\":" + String(hsasteroids) + ",\"flappyN\":\"" + nameFlappy + "\"""}";
    server.send(200, "application/json", text);
}

static void starteWebModus()
{
    WiFi.mode(WIFI_AP);
    WiFi.setTxPower(WIFI_POWER_8_5dBm);
    bool ok = WiFi.softAP(ssid, password);
    server.on("/", starteseiteSenden);
    server.on("/scores", scoresSenden);
    server.begin();
    webAktiv = true;
}

void stoppeWebModus()
{
    if (!webAktiv)
        return;
    server.stop();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    webAktiv = false;
}

void loopWebModus()
{
    if (!webAktiv)
    {
        starteWebModus();
    }

    server.handleClient();

    arcadeTextMitte(180, "WEB MODUS", 4);
    arcadeTextMitte(120, "WLAN SCOPEARCADE", 2);
    arcadeTextMitte(80, "192 168 4 1", 3);
}