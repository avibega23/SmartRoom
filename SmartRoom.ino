

#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi network created by the ESP32
const char* apSSID = "Room621";
const char* apPassword = "Taran@78149Submit@494!";

// Relay GPIO pins
const int relayPins[] = {17, 18, 19, 20};
const int relayCount = 4;

// Active-LOW relay module
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Web server
WebServer server(80);

// Start with all relays OFF
bool relayStates[4] = {false, true, false, false};


// ---------------- DASHBOARD ----------------

String makePage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta name="theme-color" content="#0a0a0a">
  <title>Smart Room</title>

  <style>
    * {
      box-sizing: border-box;
    }

    body {
      margin: 0;
      background: #0a0a0a;
      color: #f5f5f5;
      font-family: Inter, -apple-system, BlinkMacSystemFont,
                   "Segoe UI", sans-serif;
      -webkit-font-smoothing: antialiased;
    }

    .container {
      width: 100%;
      max-width: 520px;
      margin: 0 auto;
      padding: 32px 20px 48px;
    }

    .topbar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding-bottom: 24px;
      border-bottom: 1px solid #292929;
    }

    .brand {
      display: flex;
      align-items: center;
      gap: 10px;
      font-size: 14px;
      font-weight: 600;
      letter-spacing: -0.3px;
    }

    .brand-icon {
      width: 30px;
      height: 30px;
      display: grid;
      place-items: center;
      border: 1px solid #444;
      border-radius: 9px;
      font-size: 16px;
    }

    .connection {
      display: flex;
      align-items: center;
      gap: 7px;
      color: #aaa;
      font-size: 11px;
      letter-spacing: 0.4px;
      text-transform: uppercase;
    }

    .dot {
      width: 6px;
      height: 6px;
      background: #eee;
      border-radius: 50%;
    }

    .intro {
      padding: 34px 0 28px;
    }

    .eyebrow {
      color: #888;
      font-size: 11px;
      font-weight: 600;
      letter-spacing: 2px;
      text-transform: uppercase;
    }

    h1 {
      margin: 10px 0;
      font-size: clamp(30px, 8vw, 40px);
      font-weight: 500;
      letter-spacing: -2px;
    }

    .subtitle {
      margin: 0;
      color: #888;
      font-size: 13px;
      line-height: 1.7;
    }

    .section-heading {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin: 8px 0 14px;
    }

    .section-heading h2 {
      margin: 0;
      font-size: 12px;
      font-weight: 600;
      color: #ccc;
    }

    .count {
      color: #777;
      font-size: 11px;
    }

    .relay {
      padding: 19px;
      margin-bottom: 12px;
      border: 1px solid #292929;
      border-radius: 14px;
      background: #111;
      transition: border-color 0.2s ease;
    }

    .relay.active {
      border-color: #777;
      background: #151515;
    }

    .relay-top {
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 12px;
    }

    .relay-info {
      display: flex;
      align-items: center;
      gap: 12px;
      min-width: 0;
    }

    .relay-icon {
      width: 42px;
      height: 42px;
      display: grid;
      place-items: center;
      flex-shrink: 0;
      border: 1px solid #333;
      border-radius: 11px;
      color: #aaa;
      font-size: 19px;
    }

    .relay.active .relay-icon {
      color: #fff;
      border-color: #777;
    }

    .relay-name {
      font-size: 14px;
      font-weight: 550;
    }

    .relay-number {
      margin-top: 5px;
      color: #777;
      font-size: 11px;
    }

    .status {
      color: #888;
      font-size: 10px;
      font-weight: 600;
      letter-spacing: 1px;
    }

    .relay.active .status {
      color: #fff;
    }

    .controls {
      display: flex;
      gap: 9px;
      margin-top: 18px;
    }

    .controls a {
      flex: 1;
      text-decoration: none;
    }

    button {
      width: 100%;
      padding: 11px 8px;
      border: 1px solid #383838;
      border-radius: 8px;
      background: transparent;
      color: #aaa;
      font: inherit;
      font-size: 12px;
      font-weight: 600;
      cursor: pointer;
      transition: background 0.15s, color 0.15s,
                  border-color 0.15s;
    }

    button:active {
      transform: scale(0.98);
    }

    button.on {
      background: #f2f2f2;
      color: #111;
      border-color: #f2f2f2;
    }

    button.off {
      background: #1a1a1a;
      color: #eee;
      border-color: #383838;
    }

    .footer {
      display: flex;
      justify-content: space-between;
      gap: 12px;
      margin-top: 28px;
      padding-top: 18px;
      border-top: 1px solid #292929;
      color: #666;
      font-size: 10px;
      line-height: 1.6;
    }

    @media (max-width: 360px) {
      .container {
        padding: 24px 14px 36px;
      }

      .relay {
        padding: 14px;
      }
    }
  </style>
</head>

<body>
  <main class="container">
    <header class="topbar">
      <div class="brand">
        <div class="brand-icon">⌘</div>
        <span>SMART ROOM</span>
      </div>

      <div class="connection">
        <span class="dot"></span>
        Local control
      </div>
    </header>

    <section class="intro">
      <div class="eyebrow">CONTROL PANEL / 001</div>
      <h1>Your space.<br>Your control.</h1>
      <p class="subtitle">
        Manage your connected devices<br>
        from one simple place.
      </p>
    </section>

    <div class="section-heading">
      <h2>CONNECTED CHANNELS</h2>
      <span class="count">04 CHANNELS</span>
    </div>
)rawliteral";

  const char* icons[] = {"☼", "◉", "⌁", "❄"};
  const char* names[] = {
    "Light 1", "Light 2", "Power Socket", "Fan"
  };

  for (int i = 0; i < relayCount; i++) {
    html += "<section class='relay";
    if (relayStates[i]) {
      html += " active";
    }

    html += "'><div class='relay-top'>";
    html += "<div class='relay-info'>";
    html += "<div class='relay-icon'>";
    html += icons[i];
    html += "</div><div><div class='relay-name'>";
    html += names[i];
    html += "</div><div class='relay-number'>CHANNEL 0";
    html += String(i + 1);
    html += "</div></div></div><span class='status'>";

    html += relayStates[i] ? "ACTIVE" : "STANDBY";

    html += "</span></div><div class='controls'>";

    html += "<a href='/set?id=";
    html += String(i);
    html += "&state=on'><button class='";
    html += relayStates[i] ? "on" : "";
    html += "'>Turn on</button></a>";

    html += "<a href='/set?id=";
    html += String(i);
    html += "&state=off'><button class='";
    html += !relayStates[i] ? "off" : "";
    html += "'>Turn off</button></a>";

    html += "</div></section>";
  }

  html += R"rawliteral(
    <footer class="footer">
      <span>SMART ROOM<br>ESP32-S3 CONTROLLER</span>
      <span>LOCAL NETWORK<br>NO INTERNET REQUIRED</span>
    </footer>
  </main>
</body>
</html>
)rawliteral";

  return html;
}


// ---------------- ROUTES ----------------

void handleRoot() {
  server.send(200, "text/html", makePage());
}

void handleSet() {
  if (!server.hasArg("id") || !server.hasArg("state")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }

  int id = server.arg("id").toInt();

  if (id < 0 || id >= relayCount) {
    server.send(400, "text/plain", "Invalid relay");
    return;
  }

  String state = server.arg("state");

  if (state == "on") {
    relayStates[id] = true;
    digitalWrite(relayPins[id], RELAY_ON);
  } else if (state == "off") {
    relayStates[id] = false;
    digitalWrite(relayPins[id], RELAY_OFF);
  } else {
    server.send(400, "text/plain", "Invalid state");
    return;
  }

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}


// ---------------- SETUP ----------------

void setup() {
  Serial.begin(115200);
  delay(500);

  
  for (int i = 0; i < relayCount; i++) {
    pinMode(relayPins[i], OUTPUT);
    if(relayStates[i]){
      digitalWrite(relayPins[i], RELAY_ON);
      relayStates[i] = true;
    }
    else
    {
      digitalWrite(relayPins[i],RELAY_OFF);
      relayStates[i] = false;
    }
  }
  WiFi.mode(WIFI_AP);

  if (!WiFi.softAP(apSSID, apPassword)) {
    Serial.println("ERROR: Failed to start Wi-Fi AP");
    return;
  }

  IPAddress apIP = WiFi.softAPIP();

  Serial.println();
  Serial.println("Smart Room Wi-Fi started");
  Serial.print("Network: ");
  Serial.println(apSSID);
  Serial.print("Dashboard: http://");
  Serial.println(apIP);

  // Only the dashboard and relay routes. No captive portal.
  server.on("/", HTTP_GET, handleRoot);
  server.on("/set", HTTP_GET, handleSet);

  server.begin();
  Serial.println("Web server started");
}


// ---------------- MAIN LOOP ----------------

void loop() {
  server.handleClient();
}

