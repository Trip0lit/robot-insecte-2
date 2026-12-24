#pragma once
#include "Arduino.h"
#define HTTP_GET 1
#define HTTP_POST 2
struct WebServer { std::map<std::string, std::string> a; std::string dernier; WebServer(int) {}
  String arg(const char* n) { return a.count(n) ? String(a[n]) : String(""); } bool hasArg(const char* n) { return a.count(n) > 0; } void send(int, const char*, const char* t) { dernier = t; } void send_P(int, const char*, const char*) {}
  template <class F> void on(const char*, int, F) {} void begin() {} void handleClient() {} };
