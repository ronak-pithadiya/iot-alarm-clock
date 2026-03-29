#pragma once

#include <ESP8266WiFi.h>
#include <DNSServer.h>
#include <ESP8266WebServer.h>

class WiFiManagerCustom {
public:
  void begin();
  void loop();

  bool isConnected();
  String getSSID();

private:
  void setupAP();
  void setupServer();

  void handleRoot();
  void handleScan();
  void handleConnect();
  void handleDisconnect();
  void handleForget();
  void handleStatus();

  void loadWiFi();
  void saveWiFi(String ssid, String pass);
  void clearWiFi();

private:
  DNSServer dnsServer;
  ESP8266WebServer server = ESP8266WebServer(80);

  bool apMode = false;

  char savedSSID[32];
  char savedPASS[32];
  bool wifiConfigured = false;

  const byte DNS_PORT = 53;
};