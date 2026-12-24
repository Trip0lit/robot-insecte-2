#pragma once
#include "Arduino.h"
#define WIFI_AP 2
struct WiFiT { void mode(int) {} bool softAP(const char*, const char*, int, int, int) { return true; } }; inline WiFiT WiFi;
struct WiFiClient { bool c = false; operator bool() const { return c; } void print(const char*) {} void stop() {} };
struct WiFiServer { WiFiServer(int) {} void begin() {} void setNoDelay(bool) {} WiFiClient available() { WiFiClient k; k.c = M.connexion81; M.connexion81 = false; return k; } };
