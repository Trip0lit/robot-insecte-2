// Cinematique inverse et allures. C++ pur, sans dependance Arduino : teste sur PC (tests/test_pc.cpp).
#pragma once
#include <math.h>
#include "config.h"

struct Vec3 { float x, y, z; };
struct Angles { float a[NJOINT]; bool ok; };     // degres
constexpr float RAD = 57.29577951f;

inline float borne(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float vers(float v, float cible, float pas) { return v + borne(cible - v, -pas, pas); }

// Plus petit angle de genou permis pour un angle de femur donne
inline float genouMin(float fem) { return fmaxf(KNEE_MIN, KNEE_COUPLE_0 + KNEE_COUPLE_PENTE * fem); }
// Ramene une patte dans ses butees. Le femur est borne d'abord, le genou suit.
inline void bornePatte(int l, float a[NJOINT]) {
  a[HANCHE] = borne(a[HANCHE], YAW_MIN[l], YAW_MAX[l]); a[FEM] = borne(a[FEM], FEM_MIN, FEM_MAX);
  a[GENOU] = borne(a[GENOU], genouMin(a[FEM]), KNEE_MAX);
}

// Pied exprime dans le repere du corps -> angles articulaires
inline Angles cinematiqueInverse(int l, const Vec3& p) {
  Angles q{ { 0, 0, 0 }, false };
  float dx = p.x - LEG_X[l], dy = LEG_SIDE[l] * p.y - HIP_Y;
  float r = hypotf(dx, dy), x = r - COXA, d2 = x * x + p.z * p.z, d = sqrtf(d2);
  if (r < 1 || d > FEMUR + TIBIA - 0.5f || d < TIBIA - FEMUR + 0.5f) return q;
  float yaw = atan2f(dx, dy) * RAD;
  float fem = atan2f(p.z, x) + acosf(borne((FEMUR * FEMUR + d2 - TIBIA * TIBIA) / (2 * FEMUR * d), -1, 1));
  float tib = atan2f(p.z - FEMUR * sinf(fem), x - FEMUR * cosf(fem));
  float knee = (tib - fem) * RAD;
  while (knee > 180) knee -= 360;
  while (knee <= -180) knee += 360;
  q.a[HANCHE] = yaw; q.a[FEM] = fem * RAD; q.a[GENOU] = knee;
  q.ok = yaw >= YAW_MIN[l] && yaw <= YAW_MAX[l] && q.a[FEM] >= FEM_MIN && q.a[FEM] <= FEM_MAX
      && knee >= genouMin(q.a[FEM]) && knee <= KNEE_MAX;
  return q;
}

inline Vec3 cinematiqueDirecte(int l, const Angles& q) {
  float a = q.a[HANCHE] / RAD, f = q.a[FEM] / RAD, t = f + q.a[GENOU] / RAD;
  float r = COXA + FEMUR * cosf(f) + TIBIA * cosf(t), z = FEMUR * sinf(f) + TIBIA * sinf(t);
  return { LEG_X[l] + r * sinf(a), LEG_SIDE[l] * (HIP_Y + r * cosf(a)), z };
}

// Pied au lacet neutre, au rayon r et a la hauteur z
inline Vec3 piedNeutre(int l, float r, float z) {
  float a = LEG_YAW0[l] / RAD;
  return { LEG_X[l] + r * sinf(a), LEG_SIDE[l] * (HIP_Y + r * cosf(a)), z };
}

inline float doux(float u) { u = borne(u, 0, 1); return u * u * (3 - 2 * u); }
// Position des pieds au temps t d'une sequence qui change de rayon une patte a la fois. Avant chaque pas, le corps
// se penche a l'oppose de la patte : les pattes voisines gardent leur marge de couple.
inline void pasUnParUn(Vec3 pied[NLEG], float t, bool inverse, float r0, float r1, float z) {
  const float D = T_PENCHE + T_PAS; int k = (int)floorf(t / D); float px = 0, py = 0;
  auto pen = [&](int i, int c) { return i < 0 || i >= NLEG ? 0.0f : PENCHE[ORDRE_LEVER[inverse ? NLEG - 1 - i : i]][c]; };
  if (t > 0) { float u = doux((t - k * D) / T_PENCHE); px = pen(k - 1, 0) + (pen(k, 0) - pen(k - 1, 0)) * u; py = pen(k - 1, 1) + (pen(k, 1) - pen(k - 1, 1)) * u; }
  for (int i = 0; i < NLEG; i++) {
    int l = ORDRE_LEVER[inverse ? NLEG - 1 - i : i]; float u = borne((t - i * D - T_PENCHE) / T_PAS, 0, 1);
    float s = sinf((float)M_PI * u);                 // le pied s'ecarte en se levant, comme en marche
    Vec3 p = piedNeutre(l, r0 + (r1 - r0) * doux(u) + ECART_LEVER * s, z + LEVER * s);
    pied[l] = { p.x - px, p.y - py, p.z };
  }
}
constexpr float T_SEQUENCE = NLEG * (T_PENCHE + T_PAS) + T_PENCHE;      // les 6 pas, puis retour au centre

enum Allure { TRIPODE, RIPPLE };

class Marche {
 public:
  Allure allure = RIPPLE;
  float vx = 0, vy = 0, wz = 0;          // vitesses appliquees (mm/s, rad/s), apres rampe
  Vec3 pied[NLEG];
  bool enAppui[NLEG];

  Marche() { reinit(); }
  void reinit() {
    vx = vy = wz = phase_ = 0; actif_ = false;
    for (int l = 0; l < NLEG; l++) { leve_[l] = false; fenetre_[l] = true; enAppui[l] = true; pied[l] = piedNeutre(l, R_DEBOUT, -H_DEBOUT); }
  }
  bool immobile() const { return !actif_; }

  // Une iteration. Les vitesses demandees sont reduites pour tenir la foulee maximale.
  void pas(float dt, float cx, float cy, float cw) {
    if (!actif_) allure_ = allure;                       // on ne change d'allure qu'a l'arret
    const float T = allure_ == TRIPODE ? T_CYCLE_TRIPODE : T_CYCLE_RIPPLE;
    const float beta = allure_ == TRIPODE ? APPUI_TRIPODE : APPUI_RIPPLE, Tapp = beta * T;
    float k = 1;
    for (int l = 0; l < NLEG; l++) {
      Vec3 n = piedNeutre(l, R_DEBOUT, 0); float sx = (cx - cw * n.y) * Tapp, sy = (cy + cw * n.x) * Tapp;
      float a = LEG_YAW0[l] / RAD, rad = fabsf(sx * sinf(a) + LEG_SIDE[l] * sy * cosf(a));   // part radiale
      k = fminf(k, FOULEE_MAX / fmaxf(hypotf(sx, sy), 1e-3f)); k = fminf(k, FOULEE_RAD_MAX[allure_][LEG_YAW0[l] == 0] / fmaxf(rad, 1e-3f));
    }
    vx = vers(vx, cx * k, ACC_LIN * dt); vy = vers(vy, cy * k, ACC_LIN * dt); wz = vers(wz, cw * k, ACC_ROT * dt);
    bool bouge = fabsf(vx) > 0.5f || fabsf(vy) > 0.5f || fabsf(wz) > 0.01f;
    if (bouge) actif_ = true;
    if (!actif_) return;
    phase_ += dt / T; phase_ -= floorf(phase_);
    bool enLair = false;
    for (int l = 0; l < NLEG; l++) {
      float ph = phase_ + decalage(l); ph -= floorf(ph);
      Vec3 n = piedNeutre(l, R_DEBOUT, -H_DEBOUT);
      float sx = (vx - wz * n.y) * Tapp, sy = (vy + wz * n.x) * Tapp, s, haut = 0;
      bool fenetre = ph >= beta;
      if (fenetre && !fenetre_[l]) leve_[l] = bouge;     // le lever se decide seulement a l'entree de la fenetre
      fenetre_[l] = fenetre;
      if (!fenetre) { s = 0.5f - ph / beta; leve_[l] = false; enAppui[l] = true; }
      else {
        float u = (ph - beta) / (1 - beta);
        enAppui[l] = !leve_[l];
        s = -0.5f + u * u * (3 - 2 * u);                 // depart et arrivee a vitesse nulle
        if (leve_[l]) { haut = 0.5f - 0.5f * cosf(2 * (float)M_PI * u); enLair = true; }
      }
      float a = LEG_YAW0[l] / RAD, e = ECART_LEVER * haut;
      pied[l] = { n.x + s * sx + e * sinf(a), n.y + s * sy + LEG_SIDE[l] * e * cosf(a), n.z + LEVER * haut };
    }
    if (!bouge && !enLair) actif_ = false;
  }

 private:
  float phase_ = 0; bool actif_ = false, leve_[NLEG], fenetre_[NLEG]; Allure allure_ = RIPPLE;
  float decalage(int l) const {
    static const float tri[NLEG] = { 0, .5f, 0, .5f, 0, .5f };
    static const float rip[NLEG] = { 0, 1 / 3.f, 2 / 3.f, .5f, 5 / 6.f, 1 / 6.f };
    return allure_ == TRIPODE ? tri[l] : rip[l];
  }
};
