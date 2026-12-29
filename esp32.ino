#include <WiFi.h>
#include <WebServer.h>
#include "secrets.h"

WebServer server(80);

const int espLed = 2;
const int ledPin1 = 4;
const int ledPin2 = 5;
const int ledPin3 = 19;

bool dapurLedState = false;
bool tamuLedState = false;
bool makanLedState = false;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 Smart Home</title>
  <style>
    * {
      box-sizing: border-box;
      margin: 0;
      padding: 0;
      -webkit-tap-highlight-color: transparent;
    }

    body {
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
      background-color: #0f172a;
      color: #f8fafc;
      min-height: 100vh;
      display: flex;
      justify-content: center;
      padding: 28px 18px;
    }

    .container {
      width: 100%;
      max-width: 420px;
    }

    header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 24px;
    }

    .title h1 {
      font-size: 1.5rem;
      font-weight: 700;
      letter-spacing: -0.02em;
    }

    .title p {
      font-size: 0.85rem;
      color: #94a3b8;
      margin-top: 2px;
    }

    .badge {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      background: rgba(34, 197, 94, 0.12);
      color: #4ade80;
      font-size: 0.75rem;
      font-weight: 600;
      padding: 6px 12px;
      border-radius: 999px;
      border: 1px solid rgba(34, 197, 94, 0.25);
    }

    .badge::before {
      content: "";
      width: 7px;
      height: 7px;
      border-radius: 50%;
      background: #4ade80;
    }

    .badge.offline {
      background: rgba(248, 113, 113, 0.12);
      color: #f87171;
      border-color: rgba(248, 113, 113, 0.25);
    }

    .badge.offline::before {
      background: #f87171;
    }

    .card {
      background: #1e293b;
      border: 1px solid #334155;
      border-radius: 20px;
      padding: 20px;
      margin-bottom: 14px;
      transition: border-color 0.25s ease, box-shadow 0.25s ease;
    }

    .card.on {
      border-color: rgba(250, 204, 21, 0.45);
      box-shadow: 0 8px 28px rgba(250, 204, 21, 0.08);
    }

    .card-top {
      display: flex;
      align-items: center;
      gap: 14px;
      margin-bottom: 16px;
    }

    .icon-box {
      width: 50px;
      height: 50px;
      border-radius: 14px;
      background: #0f172a;
      display: flex;
      align-items: center;
      justify-content: center;
      flex-shrink: 0;
      transition: background 0.25s ease, box-shadow 0.25s ease;
    }

    .icon-box svg {
      width: 26px;
      height: 26px;
      stroke: #64748b;
      transition: stroke 0.25s ease;
    }

    .card.on .icon-box {
      background: rgba(250, 204, 21, 0.16);
      box-shadow: 0 0 18px rgba(250, 204, 21, 0.22);
    }

    .card.on .icon-box svg {
      stroke: #facc15;
    }

    .info {
      flex: 1;
    }

    .info h2 {
      font-size: 1.05rem;
      font-weight: 600;
    }

    .info span {
      font-size: 0.8rem;
      color: #94a3b8;
    }

    .status {
      font-size: 0.72rem;
      font-weight: 700;
      letter-spacing: 0.05em;
      padding: 5px 10px;
      border-radius: 8px;
      background: #0f172a;
      color: #94a3b8;
    }

    .status::after {
      content: "MATI";
    }

    .card.on .status {
      background: rgba(250, 204, 21, 0.15);
      color: #facc15;
    }

    .card.on .status::after {
      content: "NYALA";
    }

    .toggle-btn {
      width: 100%;
      border: none;
      cursor: pointer;
      padding: 13px 0;
      border-radius: 12px;
      font-size: 0.9rem;
      font-weight: 700;
      background: #facc15;
      color: #0f172a;
      transition: transform 0.1s ease, background 0.2s ease, color 0.2s ease, opacity 0.2s ease;
    }

    .toggle-btn:active {
      transform: scale(0.97);
    }

    .toggle-btn:disabled {
      opacity: 0.55;
      cursor: wait;
    }

    .card.on .toggle-btn {
      background: #334155;
      color: #f8fafc;
    }

    .refresh-btn {
      width: 100%;
      margin-top: 6px;
      padding: 12px;
      border-radius: 14px;
      font-size: 0.85rem;
      font-weight: 600;
      background: #1e293b;
      border: 1px solid #334155;
      color: #e2e8f0;
      cursor: pointer;
      transition: transform 0.1s ease;
    }

    .refresh-btn:active {
      transform: scale(0.98);
    }

    footer {
      text-align: center;
      font-size: 0.75rem;
      color: #475569;
      margin-top: 24px;
    }
  </style>
</head>
<body>
  <div class="container">
    <header>
      <div class="title">
        <h1>Smart Home</h1>
        <p>ESP32 3-LED Controller</p>
      </div>
      <div id="status-badge" class="badge offline">Cek...</div>
    </header>

    <div id="card-dapur" class="card">
      <div class="card-top">
        <div class="icon-box">
          <svg viewBox="0 0 24 24" fill="none" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M9 18h6"/><path d="M10 22h4"/>
            <path d="M12 2a7 7 0 0 0-4 12.7c.6.5 1 1.2 1 2v.3h6v-.3c0-.8.4-1.5 1-2A7 7 0 0 0 12 2z"/>
          </svg>
        </div>
        <div class="info">
          <h2>Lampu Dapur</h2>
          <span>GPIO 4</span>
        </div>
        <div class="status"></div>
      </div>
      <button id="btn-dapur" class="toggle-btn" onclick="toggleLed('dapur')">NYALAKAN</button>
    </div>

    <div id="card-tamu" class="card">
      <div class="card-top">
        <div class="icon-box">
          <svg viewBox="0 0 24 24" fill="none" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M9 18h6"/><path d="M10 22h4"/>
            <path d="M12 2a7 7 0 0 0-4 12.7c.6.5 1 1.2 1 2v.3h6v-.3c0-.8.4-1.5 1-2A7 7 0 0 0 12 2z"/>
          </svg>
        </div>
        <div class="info">
          <h2>Lampu Ruang Tamu</h2>
          <span>GPIO 5</span>
        </div>
        <div class="status"></div>
      </div>
      <button id="btn-tamu" class="toggle-btn" onclick="toggleLed('tamu')">NYALAKAN</button>
    </div>

    <div id="card-makan" class="card">
      <div class="card-top">
        <div class="icon-box">
          <svg viewBox="0 0 24 24" fill="none" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M9 18h6"/><path d="M10 22h4"/>
            <path d="M12 2a7 7 0 0 0-4 12.7c.6.5 1 1.2 1 2v.3h6v-.3c0-.8.4-1.5 1-2A7 7 0 0 0 12 2z"/>
          </svg>
        </div>
        <div class="info">
          <h2>Lampu Ruang Makan</h2>
          <span>GPIO 19</span>
        </div>
        <div class="status"></div>
      </div>
      <button id="btn-makan" class="toggle-btn" onclick="toggleLed('makan')">NYALAKAN</button>
    </div>

    <button class="refresh-btn" onclick="syncAll()">Sinkron Status</button>

    <footer>ESP32 Local Web Server</footer>
  </div>

  <script>
    const endpoint = "";
    const rooms = ["dapur", "tamu", "makan"];

    function setBadge(online) {
      const badge = document.getElementById("status-badge");
      if (!badge) return;
      badge.textContent = online ? "Online" : "Offline";
      badge.classList.toggle("offline", !online);
    }

    function updateCard(room, statusText) {
      const isOn = statusText.trim().toUpperCase() === "ON";
      const card = document.getElementById(`card-${room}`);
      const btn = document.getElementById(`btn-${room}`);

      if (card) card.classList.toggle("on", isOn);
      if (btn) btn.textContent = isOn ? "MATIKAN" : "NYALAKAN";
    }

    function toggleLed(room) {
      const btn = document.getElementById(`btn-${room}`);
      if (btn) btn.disabled = true;

      fetch(`${endpoint}/${room}`, { method: "POST" })
        .then((res) => {
          if (!res.ok) throw new Error(`HTTP ${res.status}`);
          return res.text();
        })
        .then((result) => {
          updateCard(room, result);
          setBadge(true);
        })
        .catch(() => {
          setBadge(false);
        })
        .finally(() => {
          if (btn) btn.disabled = false;
        });
    }

    function syncAll() {
      const refreshBtn = document.querySelector(".refresh-btn");
      if (refreshBtn) refreshBtn.disabled = true;

      let allOk = true;
      let chain = Promise.resolve();

      rooms.forEach((room) => {
        chain = chain.then(() =>
          fetch(`${endpoint}/${room}`)
            .then((res) => {
              if (!res.ok) throw new Error(`HTTP ${res.status}`);
              return res.text();
            })
            .then((result) => {
              updateCard(room, result);
            })
            .catch(() => {
              allOk = false;
            })
        );
      });

      chain.finally(() => {
        setBadge(allOk);
        if (refreshBtn) refreshBtn.disabled = false;
      });
    }

    window.addEventListener("DOMContentLoaded", syncAll);
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", index_html);
}

void setDapurLed() {
  dapurLedState = !dapurLedState;
  digitalWrite(ledPin1, dapurLedState ? HIGH : LOW);
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", dapurLedState ? "ON" : "OFF");
}

void setTamuLed() {
  tamuLedState = !tamuLedState;
  digitalWrite(ledPin2, tamuLedState ? HIGH : LOW);
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", tamuLedState ? "ON" : "OFF");
}

void setMakanLed() {
  makanLedState = !makanLedState;
  digitalWrite(ledPin3, makanLedState ? HIGH : LOW);
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", makanLedState ? "ON" : "OFF");
}

void getDapurLed() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", dapurLedState ? "ON" : "OFF");
}

void getTamuLed() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", tamuLedState ? "ON" : "OFF");
}

void getMakanLed() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "text/plain", makanLedState ? "ON" : "OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(espLed, OUTPUT);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin3, OUTPUT);

  digitalWrite(ledPin1, LOW);
  digitalWrite(ledPin2, LOW);
  digitalWrite(ledPin3, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  WiFi.setSleep(false);
  Serial.print("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(espLed, !digitalRead(espLed));
    delay(500);
    Serial.print(".");
  }

  digitalWrite(espLed, HIGH);
  Serial.println("");
  Serial.println("Connected to WiFi!");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, handleRoot);

  server.on("/dapur", HTTP_GET, getDapurLed);
  server.on("/tamu", HTTP_GET, getTamuLed);
  server.on("/makan", HTTP_GET, getMakanLed);

  server.on("/dapur", HTTP_POST, setDapurLed);
  server.on("/tamu", HTTP_POST, setTamuLed);
  server.on("/makan", HTTP_POST, setMakanLed);

  server.begin();
  Serial.println("Server started...");
}

void loop() {
  server.handleClient();
}