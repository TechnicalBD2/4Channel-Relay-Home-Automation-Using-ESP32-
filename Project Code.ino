
#include <WiFi.h>
#include <WebServer.h>

// ========================================
// TECHNICAL BD - SMART HOME AUTOMATION
// ESP32 30-Pin + 4 Channel Relay
// Local WiFi Web Dashboard
// ========================================

// WiFi Access Point
const char* AP_SSID = "TechnicalBD_Home";
const char* AP_PASSWORD = "TechBD123";

// Relay pins
#define RELAY1 26
#define RELAY2 27
#define RELAY3 25
#define RELAY4 33

// Active LOW relay module
#define RELAY_ON LOW
#define RELAY_OFF HIGH

WebServer server(80);

const int relayPins[4] = {
  RELAY1, RELAY2, RELAY3, RELAY4
};

// false = OFF, true = ON
bool relayState[4] = {
  false, false, false, false
};

// ========================================
// WEB DASHBOARD
// ========================================

const char dashboard[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#07111d">

<title>Technical BD | Smart Home</title>

<style>
:root {
  --bg: #07111d;
  --panel: #0d1c2a;
  --border: #20394c;
  --green: #00f5b0;
  --blue: #00aaff;
  --text: #e7f5ff;
  --muted: #8ba5b8;
  --red: #ff496c;
}

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  min-height: 100vh;
  color: var(--text);
  font-family: Arial, Helvetica, sans-serif;
  background:
    radial-gradient(ellipse at top, #10273a, var(--bg) 65%);
}

.wrap {
  width: min(950px, 94%);
  margin: auto;
}

header {
  padding: 22px 0;
  border-bottom: 1px solid var(--border);
  background: #081522dd;
}

.brand {
  display: flex;
  align-items: center;
  gap: 12px;
}

.logo {
  width: 45px;
  height: 45px;
  display: grid;
  place-items: center;
  color: var(--green);
  border: 1px solid var(--green);
  border-radius: 12px;
  font-size: 25px;
  box-shadow: 0 0 16px #00f5b022;
}

h1 {
  margin: 0;
  font-size: 20px;
  letter-spacing: 2px;
}

.subtitle {
  margin-top: 6px;
  color: var(--muted);
  font-size: 11px;
  letter-spacing: 1px;
}

main {
  padding: 22px 0 35px;
}

.status {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
  flex-wrap: wrap;
  padding: 15px;
  background: var(--panel);
  border: 1px solid var(--border);
  border-radius: 14px;
}

.small {
  color: var(--muted);
  font-size: 11px;
  letter-spacing: 1px;
}

.online {
  color: var(--green);
  font-size: 12px;
  font-weight: bold;
}

h2 {
  margin: 25px 0 14px;
  font-size: 16px;
  letter-spacing: 1px;
}

.grid {
  display: grid;
  grid-template-columns: repeat(2, minmax(0, 1fr));
  gap: 13px;
}

.card {
  padding: 17px;
  background: linear-gradient(145deg, #102437, #0a1724);
  border: 1px solid var(--border);
  border-radius: 16px;
}

.cardtop {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.symbol {
  color: var(--blue);
  font-size: 28px;
}

.channel {
  color: var(--green);
  font-size: 10px;
  letter-spacing: 1px;
}

.device {
  margin-top: 15px;
  font-size: 16px;
  font-weight: bold;
}

.desc {
  margin-top: 5px;
  color: var(--muted);
  font-size: 12px;
}

.state {
  margin-top: 16px;
  color: var(--red);
  font-size: 12px;
  font-weight: bold;
}

.state.on {
  color: var(--green);
}

button {
  padding: 12px 14px;
  border: 1px solid var(--border);
  border-radius: 10px;
  color: var(--text);
  background: #152b3d;
  font-size: 12px;
  font-weight: bold;
  letter-spacing: .5px;
  cursor: pointer;
}

button:active {
  transform: scale(.98);
}

button:disabled {
  opacity: .5;
  cursor: wait;
}

.switch {
  width: 100%;
  margin-top: 12px;
  border-color: var(--blue);
}

.switch.active {
  color: var(--green);
  background: #003c32;
  border-color: var(--green);
}

.controls {
  display: flex;
  gap: 10px;
  margin-top: 18px;
}

.controls button {
  flex: 1;
}

.allon {
  color: var(--green);
  border-color: var(--green);
}

.alloff {
  color: var(--red);
  border-color: var(--red);
}

.notice {
  margin-top: 18px;
  padding: 13px;
  border: 1px solid var(--border);
  border-radius: 12px;
  color: var(--muted);
  font-size: 12px;
  line-height: 1.7;
}

footer {
  padding: 20px;
  color: #648197;
  text-align: center;
  font-size: 11px;
}

@media (max-width: 400px) {
  .grid {
    gap: 9px;
  }

  .card {
    padding: 12px;
  }

  .device {
    font-size: 14px;
  }

  .controls button {
    padding: 11px 7px;
    font-size: 10px;
  }
}
</style>
</head>

<body>

<header>
  <div class="wrap brand">
    <div class="logo">&#9889;</div>
    <div>
      <h1>TECHNICAL BD</h1>
      <div class="subtitle">
        SMART HOME CONTROL SYSTEM
      </div>
    </div>
  </div>
</header>

<main class="wrap">

  <section class="status">
    <div>
      <div class="small">SYSTEM STATUS</div>
      <div style="margin-top:7px">
        ESP32 LOCAL SERVER
      </div>
    </div>
    <div class="online" id="connection">
      CONNECTING...
    </div>
  </section>

  <h2>// LIGHT CONTROL PANEL</h2>

  <section class="grid" id="relayGrid"></section>

  <div class="controls">
    <button class="allon" onclick="setAll(1)">
      ALL LIGHTS ON
    </button>

    <button class="alloff" onclick="setAll(0)">
      ALL LIGHTS OFF
    </button>
  </div>

  <div class="notice">
    <strong style="color:var(--green)">
      LOCAL NETWORK
    </strong>
    <br>
    Control four lights using your ESP32 WiFi dashboard.
    No internet connection is required.
  </div>

</main>

<footer>
  TECHNICAL BD // ESP32 LOCAL SERVER // 4 LIGHTS
</footer>

<script>
const names = [
  "LIGHT 01",
  "LIGHT 02",
  "LIGHT 03",
  "LIGHT 04"
];

let states = [false, false, false, false];
let busy = false;

function buildCards() {
  const grid = document.getElementById("relayGrid");

  grid.innerHTML = "";

  for (let i = 0; i < 4; i++) {
    grid.innerHTML += `
      <article class="card">

        <div class="cardtop">
          <span class="symbol">&#9728;</span>
          <span class="channel">CH 0${i + 1}</span>
        </div>

        <div class="device">${names[i]}</div>

        <div class="desc">
          Relay Channel ${i + 1}
        </div>

        <div class="state" id="state${i}">
          RELAY OFF
        </div>

        <button
          class="switch"
          id="btn${i}"
          onclick="toggleRelay(${i})">
          TURN ON
        </button>

      </article>
    `;
  }

  renderStates();
}

function renderStates() {
  for (let i = 0; i < 4; i++) {
    const state = document.getElementById("state" + i);
    const btn = document.getElementById("btn" + i);

    if (!state || !btn) continue;

    state.textContent = states[i]
      ? "● LIGHT ON"
      : "● LIGHT OFF";

    state.className = states[i]
      ? "state on"
      : "state";

    btn.textContent = states[i]
      ? "TURN OFF"
      : "TURN ON";

    btn.className = states[i]
      ? "switch active"
      : "switch";
  }
}

async function refreshStates() {
  try {
    const response = await fetch("/api/state");

    if (!response.ok) {
      throw new Error("Server error");
    }

    const data = await response.json();

    states = data.relays.map(v => v === 1);

    renderStates();

    document.getElementById("connection").textContent =
      "● SERVER ONLINE";

  } catch (error) {
    document.getElementById("connection").textContent =
      "● RECONNECTING";
  }
}

async function sendCommand(url) {
  if (busy) return;

  busy = true;

  document.querySelectorAll("button").forEach(button => {
    button.disabled = true;
  });

  try {
    const response = await fetch(url);

    if (!response.ok) {
      throw new Error("Command failed");
    }

    await refreshStates();

  } catch (error) {
    document.getElementById("connection").textContent =
      "● CONNECTION ERROR";

  } finally {
    busy = false;

    document.querySelectorAll("button").forEach(button => {
      button.disabled = false;
    });
  }
}

function toggleRelay(index) {
  const nextState = states[index] ? 0 : 1;

  sendCommand(
    "/api/relay?ch=" + (index + 1) +
    "&state=" + nextState
  );
}

function setAll(state) {
  sendCommand("/api/all?state=" + state);
}

buildCards();
refreshStates();

setInterval(refreshStates, 2500);
</script>

</body>
</html>
)rawliteral";

// ========================================
// RETURN CURRENT RELAY STATES
// ========================================

void handleState() {
  String json = "{\"relays\":[";

  for (int i = 0; i < 4; i++) {
    json += relayState[i] ? "1" : "0";

    if (i < 3) {
      json += ",";
    }
  }

  json += "]}";

  server.send(200, "application/json", json);
}

// ========================================
// CONTROL ONE LIGHT
// ========================================

void handleRelay() {
  if (!server.hasArg("ch") ||
      !server.hasArg("state")) {
    server.send(400, "text/plain", "Missing parameters");
    return;
  }

  int ch = server.arg("ch").toInt();
  int state = server.arg("state").toInt();

  if (ch < 1 || ch > 4 ||
      (state != 0 && state != 1)) {
    server.send(400, "text/plain", "Invalid parameters");
    return;
  }

  relayState[ch - 1] = (state == 1);

  digitalWrite(
    relayPins[ch - 1],
    relayState[ch - 1] ? RELAY_ON : RELAY_OFF
  );

  Serial.print("LIGHT ");
  Serial.print(ch);
  Serial.println(state ? " ON" : " OFF");

  server.send(200, "text/plain", "OK");
}

// ========================================
// CONTROL ALL FOUR LIGHTS
// ========================================

void handleAll() {
  if (!server.hasArg("state")) {
    server.send(400, "text/plain", "Missing state");
    return;
  }

  int state = server.arg("state").toInt();

  if (state != 0 && state != 1) {
    server.send(400, "text/plain", "Invalid state");
    return;
  }

  for (int i = 0; i < 4; i++) {
    relayState[i] = (state == 1);

    digitalWrite(
      relayPins[i],
      relayState[i] ? RELAY_ON : RELAY_OFF
    );
  }

  Serial.println(
    state ? "ALL LIGHTS ON" : "ALL LIGHTS OFF"
  );

  server.send(200, "text/plain", "OK");
}

// ========================================
// SETUP
// ========================================

void setup() {
  Serial.begin(115200);

  // Configure relay outputs
  for (int i = 0; i < 4; i++) {
    pinMode(relayPins[i], OUTPUT);

    // Keep all relays OFF at startup
    digitalWrite(relayPins[i], RELAY_OFF);

    relayState[i] = false;
  }

  // Start ESP32 WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  // Dashboard route
  server.on("/", HTTP_GET, []() {
    server.send_P(
      200,
      "text/html",
      dashboard
    );
  });

  // API routes
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/relay", HTTP_GET, handleRelay);
  server.on("/api/all", HTTP_GET, handleAll);

  server.onNotFound([]() {
    server.send(404, "text/plain", "404 - Not Found");
  });

  server.begin();

  Serial.println();
  Serial.println("TECHNICAL BD HOME AUTOMATION");
  Serial.print("WiFi Name: ");
  Serial.println(AP_SSID);
  Serial.print("WiFi Password: ");
  Serial.println(AP_PASSWORD);
  Serial.print("Dashboard URL: http://");
  Serial.println(WiFi.softAPIP());
}

// ========================================
// MAIN LOOP
// ========================================

void loop() {
  server.handleClient();
}
