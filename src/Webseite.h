#pragma once

const char WEBSEITE[] PROGMEM = R"rawliteral(
   <!DOCTYPE html>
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
            background: repeating-linear-gradient(
            to bottom,
            transparent 0px,
            transparent 2px,
            rgba(31, 30, 30, 0.932) 3px
);
        }

        body {
            background-color: black;
            font-family: monospace;
            color: #33ff66;
        }

        h1 {
            font-size: 40px;
            text-align: center;
            border: 1px solid #33ff66;
            padding: 10px;
            text-shadow: 0 0 5px #33ff66, 0 0 20px #33ff66, 0 0 40px #33ff66;
            box-shadow: 0 0 10px #33ff66;
        }

        li {
            border: 1px solid #33ff66;
            margin-bottom: 10px;
            padding: 15px;
            text-shadow: 0 0 10px #33ff66;
            box-shadow: 0 0 10px #33ff66;
        }

        ul {
            list-style: none;
            padding: 0;
        }
    </style>
</head>

<body>
    <h1>Scope Arcade</h1>

    <ul>
        <li>Pong</li>
        <li>Asteroids</li>
        <li>Beam Jumpers</li>
    </ul>
</body>

</html>
)rawliteral";