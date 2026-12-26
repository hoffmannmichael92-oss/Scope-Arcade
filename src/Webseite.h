#pragma once

const char WEBSEITE[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html>

<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>Scope Arcade</title>
    <style>
        body::before {
            content: "";
            position: fixed;
            inset: 0;
            pointer-events: none;
            background: repeating-linear-gradient(to bottom,
                    transparent 0px,
                    transparent 2px,
                    rgba(31, 30, 30, 0.932) 3px);
        }

        body {
            background-color: black;
            font-family: monospace;
            color: #33ff66;
        }

        .kacheln {
            display: grid;
            grid-template-columns: 1fr;
            gap: 10px;
        }

        .kachel {
            background: black;
            color: inherit;
            font: inherit;
            border: 2px solid #33ff66;
            border-radius: 20px;
            padding: 20px;
            font-size: 18px;
            box-shadow: 0 0 7px #33ff66;
            text-shadow: 0 0 6px #33ff66;
        }

        .kachel:active {
            color: black;
            background: #33ff66;
            text-shadow: none;
        }

        h1 {
            font-size: 40px;
            text-align: center;
            border: 4px solid #33ff66;
            padding: 30px;
            box-shadow: 0 0 50px #33ff66;
            text-shadow: 0 0 6px #33ff66, 0 0 20px #33ff66, 0 0 40px #33ff66;
        }

        h2 {
            font-size: 34px;
            text-align: center;
            padding: 10px;
            text-shadow: 0 0 6px #33ff66, 0 0 15px #33ff66;
        }

        table {
            width: 100%;
            border-collapse: collapse;
        }

        th {
            padding: 10px;
            font-size: 20px;
            border: 4px solid #33ff66;
        }

        td {
            padding: 10px;
            border: 1px solid #33ff66;
            text-align: center;
        }
    </style>
</head>

<body>
    <h1>SCOPE ARCADE</h1>
    <section id="start">
        <div class="kacheln">
            <button class="kachel" onclick="zeigeSeite('pong')">PING PONG</button>
            <button class="kachel" onclick="zeigeSeite('flappy')">FLAPPY BIRD</button>
            <button class="kachel" onclick="zeigeSeite('runner')">ENDLESS RUNNER</button>
            <button class="kachel" onclick="zeigeSeite('asteroids')">ASTEROIDS</button>
            <button class="kachel" onclick="zeigeSeite('beamjumpers')">BEAM JUMPERS</button>
        </div>
    </section>
    <section id="pong" hidden>
        <h2>PING PONG</h2>
        <div class="kacheln">
            <button class="kachel">HIGH SCORES</button>
            <button class="kachel">SO GEHT'S</button>
            <button class="kachel" onclick="zeigeSeite('start')">ZURÜCK</button>
        </div>
    </section>
    <section id="flappy" hidden>
        <h2>FLAPPY BIRD</h2>
        <div class="kacheln">
            <button class="kachel" onclick="zeigeSeite('flappy-scores')">HIGH SCORES</button>
            <button class="kachel">SO GEHT'S</button>
            <button class="kachel" onclick="zeigeSeite('start')">ZURÜCK</button>
        </div>
    </section>
    <section id="flappy-scores" hidden>
        <h2>FLAPPY BIRD</h2>
        <div class="kacheln">
            <table>
                <tr>
                    <th>RANG</th>
                    <th>NAME</th>
                    <th>PUNKTE</th>
                </tr>
                <tr>
                    <td>1</td>
                    <td id="flappy-name">-</td>
                    <td id="flappy-punkte">-</td>
                </tr>
                <tr>
                    <td>2</td>
                    <td>---</td>
                    <td>---</td>
                </tr>
                <tr>
                    <td>3</td>
                    <td>---</td>
                    <td>---</td>
                </tr>
                <tr>
                    <td>4</td>
                    <td>---</td>
                    <td>---</td>
                </tr>
            </table>
            <button class="kachel" onclick="zeigeSeite('flappy')">ZURÜCK</button>
        </div>
    </section>
    <section id="runner" hidden>
        <h2>ENDLESS RUNNER</h2>
        <div class="kacheln">
            <button class="kachel" onclick="zeigeSeite('runner-scores')">HIGH SCORES</button>
            <button class="kachel">SO GEHT'S</button>
            <button class="kachel" onclick="zeigeSeite('start')">ZURÜCK</button>
        </div>
    </section>
    <section id="runner-scores" hidden>
        <h2>ENDLESS RUNNER</h2>
        <div class="kacheln">
            <table>
                <tr>
                    <th>RANG</th>
                    <th>NAME</th>
                    <th>PUNKTE</th>
                </tr>
                <tr>
                    <td>1</td>
                    <td>MICHE</td>
                    <td id="runner-punkte">-</td>
                </tr>
                <tr>
                    <td>2</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
                <tr>
                    <td>3</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
                <tr>
                    <td>4</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
            </table>
            <button class="kachel" onclick="zeigeSeite('runner')">ZURÜCK</button>
        </div>
    </section>
    <section id="asteroids" hidden>
        <h2>ASTEROIDS</h2>
        <div class="kacheln">
            <button class="kachel" onclick="zeigeSeite('asteroids-scores')">HIGH SCORES</button>
            <button class="kachel">SO GEHT'S</button>
            <button class="kachel" onclick="zeigeSeite('start')">ZURÜCK</button>
        </div>
    </section>
    <section id="asteroids-scores" hidden>
        <h2>ASTEROIDS</h2>
        <div class="kacheln">
            <table>
                <tr>
                    <th>RANG</th>
                    <th>NAME</th>
                    <th>PUNKTE</th>
                </tr>
                <tr>
                    <td>1</td>
                    <td>MICHE</td>
                    <td id="asteroids-punkte">-</td>
                </tr>
                <tr>
                    <td>2</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
                <tr>
                    <td>3</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
                <tr>
                    <td>4</td>
                    <td>---</td>
                    <td>1250</td>
                </tr>
            </table>
            <button class="kachel" onclick="zeigeSeite('asteroids')">ZURÜCK</button>
        </div>
    </section>
    <section id="beamjumpers" hidden>
        <h2>BEAM JUMPERS</h2>
        <div class="kacheln">
            <button class="kachel">HIGH SCORES</button>
            <button class="kachel">SO GEHT'S</button>
            <button class="kachel" onclick="zeigeSeite('start')">ZURÜCK</button>
        </div>
    </section>

    <script>
        function zeigeSeite(name) {
            const seiten = document.querySelectorAll("section");

            for (const seite of seiten) {
                seite.hidden = true;
            }

            document.getElementById(name).hidden = false;
        }
        function umschalten(name) {
            const bereich = document.getElementById(name);
            bereich.hidden = !bereich.hidden;
        }
        function ladeScores() {
            fetch("/scores")
                .then(antwort => antwort.json())
                .then(daten => {
                    document.getElementById("flappy-punkte").textContent = daten.flappy;
                    document.getElementById("runner-punkte").textContent = daten.runner;
                    document.getElementById("asteroids-punkte").textContent = daten.asteroids;
                    document.getElementById("flappy-name").textContent = daten.flappyN;
                });
        }

        ladeScores();
    </script>
</body>

</html>
)rawliteral";