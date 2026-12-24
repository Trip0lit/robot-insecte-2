#pragma once
#include "Arduino.h"
struct Preferences {                 // la memoire garde ses valeurs d'un setup() a l'autre
  int ecrits = 0; std::map<std::string, std::string> o; std::map<std::string, uint32_t> u; std::map<std::string, float> f; std::map<std::string, std::string> s;
  void begin(const char*) {}
  void remove(const char* k) { o.erase(k); u.erase(k); f.erase(k); s.erase(k); }
  size_t getBytesLength(const char* k) { return o.count(k) ? o[k].size() : 0; }
  size_t getBytes(const char* k, void* d, size_t n) { size_t m = std::min(n, getBytesLength(k)); if (m) memcpy(d, o[k].data(), m); return m; }
  void putBytes(const char* k, const void* d, size_t n) { o[k] = std::string((const char*)d, n); ecrits++; }
  uint32_t getUInt(const char* k, uint32_t d) { return u.count(k) ? u[k] : d; } void putUInt(const char* k, uint32_t v) { u[k] = v; }
  float getFloat(const char* k, float d) { return f.count(k) ? f[k] : d; } void putFloat(const char* k, float v) { f[k] = v; }
  String getString(const char* k, const char* d) { return s.count(k) ? String(s[k]) : String(d); } void putString(const char* k, const String& v) { if (bloquee && std::string(k) == "fin") throw 1; s[k] = v; if (std::string(k) == "fin" && v.size()) finEcriteCoupee = M.gpio[23] == HIGH && M.mode[23] == OUTPUT; }
  bool bloquee = false;           // essai : l'ecriture du motif ne rend jamais la main (ici, une exception)
  bool finEcriteCoupee = false;   // la coupure etait-elle deja commandee quand le motif a ete ecrit ?
};
