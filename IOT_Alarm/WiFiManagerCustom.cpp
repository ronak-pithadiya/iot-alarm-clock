#include "WiFiManagerCustom.h"
#include <EEPROM.h>

void WiFiManagerCustom::begin() {
  WiFi.mode(WIFI_AP_STA);

  loadWiFi();

  setupAP();
  setupServer();

  // Try connect saved WiFi
  if (wifiConfigured) {
    WiFi.begin(savedSSID, savedPASS);

    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry < 10) {
      delay(500);
      yield();  // 🔥 IMPORTANT
      retry++;
    }
  }
}

void WiFiManagerCustom::loop() {
  if (apMode) {
    dnsServer.processNextRequest();
    server.handleClient();
  }
}

bool WiFiManagerCustom::isConnected() {
  return WiFi.status() == WL_CONNECTED;
}

String WiFiManagerCustom::getSSID() {
  return WiFi.SSID();
}

void WiFiManagerCustom::setupAP() {
  WiFi.softAP("AlarmClock_Setup");

  IPAddress IP = WiFi.softAPIP();

  dnsServer.start(DNS_PORT, "*", IP);

  apMode = true;
}

void WiFiManagerCustom::setupServer() {

  server.on("/", [this]() { handleRoot(); });
  server.on("/scan", [this]() { handleScan(); });
  server.on("/connect", [this]() { handleConnect(); });
  server.on("/disconnect", [this]() { handleDisconnect(); });
  server.on("/forget", [this]() { handleForget(); });
  server.on("/status", [this]() { handleStatus(); });

  // Captive portal fixes
  server.on("/generate_204", [this]() { handleRoot(); });
  server.on("/fwlink", [this]() { handleRoot(); });

  server.onNotFound([this]() {
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });

  server.begin();
}

void WiFiManagerCustom::handleRoot() {

String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>WiFi Manager</title>

<style>
body {
  font-family: Arial;
  background: #0f172a;
  color: white;
  margin: 0;
  padding: 20px;
}

.card {
  background: #1e293b;
  padding: 20px;
  border-radius: 12px;
  margin-bottom: 20px;
}

h2 { text-align:center; color:#38bdf8; }

.network {
  padding:10px;
  border-bottom:1px solid #334155;
  cursor:pointer;
}

button {
  width:100%;
  padding:12px;
  margin-top:10px;
  border:none;
  border-radius:10px;
}

.connect { background:#22c55e; }
.disconnect { background:#ef4444; }
.forget { background:#f59e0b; color:black; }

#popup {
  display:none;
  position:fixed;
  top:0; left:0;
  width:100%; height:100%;
  background:rgba(0,0,0,0.7);
}

.popup-content {
  background:#1e293b;
  padding:20px;
  margin:100px auto;
  width:90%;
  max-width:300px;
  border-radius:12px;
}

.network {
  padding: 12px;
  border-bottom: 3px solid white;
  cursor: pointer;
  background: #334151;
}

.network:hover {
  background: #334155;
  border-radius: 8px;
}

#popup input {
  width: 91%;
  padding: 12px;
  margin-top: 10px;
  border-radius: 8px;
  border: none;
  outline: none;
  background: #0f172a;
  color: white;
  border: 1px solid #334155;
}

#popup input:focus {
  border: 1px solid #38bdf8;
}

#popup input::placeholder {
  color: #94a3b8;
}
</style>
</head>

<body>

<h2>IoT Alarm WiFi</h2>

<div id="msg"></div>

<div class="card">
  <h3>Connected WiFi</h3>
  <p id="current"></p>
  <button class="disconnect" onclick="disconnectWiFi()">Disconnect</button>
  <button class="forget" onclick="forgetWiFi()">Forget</button>
</div>

<div class="card">
  <h3>Available Networks</h3>
  <div id="networks">Scanning...</div>
</div>

<div id="popup">
  <div class="popup-content">
    <h3 id="selectedSSID"></h3>
    <input id="pass" type="password" placeholder="Password">
    <button class="connect" onclick="connectWiFi()">Connect</button>
    <button onclick="closePopup()">Cancel</button>
  </div>
</div>

<script>

function showMessage(msg){
  document.getElementById("msg").innerText = msg;
}

function loadNetworks(){
  fetch("/scan")
    .then(r=>r.json())
    .then(data=>{
      let html="";
      data.forEach(ssid=>{
        html+=`<div class="network" onclick="openPopup('${ssid}')">${ssid}</div>`;
      });
      document.getElementById("networks").innerHTML=html;
    });
}

function openPopup(ssid){
  document.getElementById("popup").style.display="block";
  document.getElementById("selectedSSID").innerText=ssid;
}

function closePopup(){
  document.getElementById("popup").style.display="none";
}

function connectWiFi(){
  let ssid=document.getElementById("selectedSSID").innerText;
  let pass=document.getElementById("pass").value;

  showMessage("Connecting...");

  fetch(`/connect?ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}`)
  .then(r=>r.text())
  .then(msg=>{
    showMessage(msg);
    closePopup();
    setTimeout(loadStatus,2000);
  });
}

function disconnectWiFi(){
  fetch("/disconnect").then(()=>loadStatus());
}

function forgetWiFi(){
  fetch("/forget").then(()=>loadStatus());
}

function loadStatus(){
  fetch("/status")
    .then(r=>r.json())
    .then(d=>{
      document.getElementById("current").innerText =
        d.connected ? d.ssid : "Not Connected";
    });
}

loadNetworks();
loadStatus();

</script>

</body>
</html>
)rawliteral";

server.send(200, "text/html", html);
}

void WiFiManagerCustom::handleScan() {
  int n = WiFi.scanNetworks();

  String json = "[";
  for (int i = 0; i < n; i++) {
    if (i) json += ",";
    json += "\"" + WiFi.SSID(i) + "\"";
  }
  json += "]";

  server.send(200, "application/json", json);
}

void WiFiManagerCustom::handleConnect() {
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");

  WiFi.begin(ssid.c_str(), pass.c_str());

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 10) {
    delay(500);
    yield();  // 🔥 IMPORTANT
    retry++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    saveWiFi(ssid, pass);
    server.send(200, "text/plain", "Connected!");
  } else {
    server.send(200, "text/plain", "Failed!");
  }
}

void WiFiManagerCustom::handleDisconnect() {
  WiFi.disconnect(true);
  server.send(200, "text/plain", "Disconnected");
}

void WiFiManagerCustom::handleForget() {
  clearWiFi();
  server.send(200, "text/plain", "Forgot WiFi");
  delay(1000);
  ESP.restart();
}

void WiFiManagerCustom::handleStatus() {
  String json = "{";
  if (WiFi.status() == WL_CONNECTED) {
    json += "\"connected\":true,\"ssid\":\"" + WiFi.SSID() + "\"";
  } else {
    json += "\"connected\":false";
  }
  json += "}";

  server.send(200, "application/json", json);
}

void WiFiManagerCustom::loadWiFi() {
  EEPROM.begin(512);

  for (int i = 0; i < 32; i++)
    savedSSID[i] = EEPROM.read(i);

  for (int i = 0; i < 32; i++)
    savedPASS[i] = EEPROM.read(32 + i);

  EEPROM.end();

  savedSSID[31] = '\0';
  savedPASS[31] = '\0';

  if (strlen(savedSSID) > 0)
    wifiConfigured = true;
}

void WiFiManagerCustom::saveWiFi(String ssid, String pass) {
  EEPROM.begin(512);

  for (int i = 0; i < 32; i++) {
    EEPROM.write(i, i < ssid.length() ? ssid[i] : 0);
    EEPROM.write(32 + i, i < pass.length() ? pass[i] : 0);
  }

  EEPROM.commit();
  EEPROM.end();

  delay(2000);
  ESP.restart();
}

void WiFiManagerCustom::clearWiFi() {
  EEPROM.begin(512);

  for (int i = 0; i < 64; i++)
    EEPROM.write(i, 0);

  EEPROM.commit();
  EEPROM.end();
}