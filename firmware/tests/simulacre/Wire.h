#pragma once
#include "Arduino.h"
struct WireT {
  uint8_t adr = 0, buf[40]; int n = 0, r = 0; uint8_t rep[8], reg = 0; uint16_t cfg = 0;
  void begin(int, int, int) {} void setTimeOut(int) {}
  void beginTransmission(uint8_t a) { adr = a; n = 0; }
  void write(uint8_t b) { buf[n++] = b; } void write(const uint8_t* d, size_t k) { memcpy(buf + n, d, k); n += (int)k; }
  int endTransmission(bool = true) {
    if (adr == 0x40) { if (!M.pcaOk) { M.us += 1000; return 5; }
      if (buf[0] == 0xFA) for (int i = 0; i < 16; i++) { M.pca[i] = 0; M.pcaEteint[i] = true; }
      if (buf[0] >= 6 && buf[0] < 70 && n == 5) { int c = (buf[0] - 6) / 4; M.pcaEteint[c] = buf[4] & 0x10; int on = buf[1] | (buf[2] & 15) << 8, off = buf[3] | (buf[4] & 15) << 8; M.pca[c] = (off - on) & 4095; M.depart[c] = on; } return 0; }
    if (adr == 0x41) { if (M.inaOk) { reg = buf[0]; if (n == 3 && reg == 0) { cfg = buf[1] << 8 | buf[2]; if (cfg & 0x8000) cfg = 0x399F; } } return M.inaOk ? 0 : 5; }
    return M.mpuOk ? 0 : 5; }
  int requestFrom(int a7, int k) {
    if (a7 == 0x41) { if (!M.inaOk) return 0; int v = reg == 0 ? cfg : reg == 2 ? (int)lroundf(M.vbat / 0.004f) << 3 | 2 : std::min(16000, (int)lroundf(M.amp * 0.010f / 1e-5f));
      rep[0] = (uint8_t)(v >> 8); rep[1] = (uint8_t)v; r = 0; return k; }
    if (!M.mpuOk) return 0; float a = M.incl / 57.29578f; int16_t v[3] = { (int16_t)(16384 * sinf(a)), 0, (int16_t)(16384 * cosf(a)) };
    for (int i = 0; i < 3; i++) { rep[2 * i] = (uint8_t)(v[i] >> 8); rep[2 * i + 1] = (uint8_t)v[i]; } r = 0; return k; }
  int read() { return rep[r++]; }
};
inline WireT Wire;
