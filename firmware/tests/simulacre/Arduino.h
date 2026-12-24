// Simulacre PC des API ESP32 utilisees par hexapode.ino (pour tests/test_etats.cpp seulement).
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include <algorithm>
#include <functional>
#include <map>
using std::min; using std::isfinite;
#define PROGMEM
#define HIGH 1
#define LOW 0
#define OUTPUT 1
#define INPUT 0
#define F_CPU 240000000
typedef uint32_t TickType_t; typedef int portMUX_TYPE;
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(m) ((void)(m))
#define portEXIT_CRITICAL(m) ((void)(m))
#define pdMS_TO_TICKS(x) (x)
#define portMAX_DELAY 0xffffffffu
struct Monde {                      // le materiel simule
  double us = 0; float vbat = 6.8f, incl = 0; float horloge = 25; bool r22 = true, pcaOk = true, mpuOk = true, inaOk = true; float amp = 0.25f;
  // Pololu 2808 : broche OFF reliee a GPIO23 par 330 ohms, 22 k vers VOUT, 470 uF vers la masse ; s'eteint au-dessus de 1 V et le reste
  bool allume = true; double vOff = 0; int raison = 1, faible = -1;
  double vers330(double dt) { const double cible = gpio[23] ? 3.3 : 0.1, n = 200; double v = vOff; for (int i = 0; i < n; i++) v += std::max(-0.005, std::min(0.005, (cible - v) / 330)) * dt / n / 470e-6; return v; }   // 5 mA au plus, puis 330 ohms
  void coupure(double dt) { if (!allume) return; vOff = mode[23] != 1 ? vOff + (r22 ? 6.6 - vOff : 0) * dt / (22e3 * 470e-6) : vers330(dt); if (vOff > 1) allume = false; }
  int mode[40] = {}; int gpio[40] = {}; uint16_t pca[16] = {}; bool pcaEteint[16]; uint32_t ledc[4] = {}; double vuChien = 0; int chien = 5; bool chienRepos0 = true, faibleAvantSortie = false; uint16_t depart[16] = {}; std::function<void()> tour; bool connexion81 = false;
};
extern Monde M;
inline uint32_t millis() { M.us += 400; return (uint32_t)(M.us / 1000); }   // le temps avance a chaque lecture : revele les courses
inline void delay(uint32_t ms) { M.us += ms * 1000.0; }
inline void vTaskDelay(uint32_t ms) { delay(ms); }
inline uint32_t xTaskGetTickCount() { return (uint32_t)(M.us / 1000); }
inline void vTaskDelayUntil(TickType_t* p, uint32_t d) { *p += d; if (M.us < *p * 1000.0) M.us = *p * 1000.0; M.tour(); }
inline void digitalWrite(int p, int v) { M.gpio[p] = v; }
inline void pinMode(int p, int m) { if (p == 23 && m == OUTPUT) M.faibleAvantSortie = M.faible == 23; M.mode[p] = m; }
typedef int gpio_num_t; enum { GPIO_DRIVE_CAP_0 }; inline void gpio_set_drive_capability(gpio_num_t p, int) { M.faible = p; }
inline void ledcSetup(int, int, int) {}
inline void ledcAttachPin(int, int) {}
inline void ledcWrite(int c, uint32_t v) { M.ledc[c] = v; }
struct String : std::string { using std::string::string; String(const std::string& s = "") : std::string(s) {} float toFloat() const { return (float)atof(c_str()); } };
struct SerialT { void begin(int) {} template <class... A> void printf(const char*, A...) {} };
inline SerialT Serial;
inline void xTaskCreatePinnedToCore(void (*)(void*), const char*, int, void*, int, void*, int) {}
