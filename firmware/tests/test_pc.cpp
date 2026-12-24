// Tests sur PC : g++ -std=c++17 -O2 -I../hexapode test_pc.cpp -o test_pc && ./test_pc
#include <cstdio>
#include <algorithm>
#include <vector>
#include "marche.h"
using namespace std;
static int echecs = 0;
#define VERIF(c, ...) do { if (!(c)) { if (echecs++ < 15) { printf("ECHEC : " __VA_ARGS__); puts(""); } } } while (0)
struct P2 { float x, y; };
static float separation(const vector<P2>& A, const vector<P2>& B) {     // axes separateurs
  float best = -1;
  for (auto* P : { &A, &B }) for (int i = 0; i < 4; i++) {
    P2 a = (*P)[i], b = (*P)[(i + 1) % 4]; float nx = a.y - b.y, ny = b.x - a.x, L = hypotf(nx, ny); nx /= L; ny /= L;
    float a0 = 1e9, a1 = -1e9, b0 = 1e9, b1 = -1e9;
    for (auto q : A) { float d = q.x * nx + q.y * ny; a0 = min(a0, d); a1 = max(a1, d); }
    for (auto q : B) { float d = q.x * nx + q.y * ny; b0 = min(b0, d); b1 = max(b1, d); }
    best = max(best, max(b0 - a1, a0 - b1));
  }
  return best;
}
static vector<P2> boite(P2 o, float ang, float a0, float a1, float w) {   // rectangle le long d'une direction
  float c = cosf(ang), s = sinf(ang); vector<P2> r;
  for (auto q : { P2{ a0, -w }, P2{ a1, -w }, P2{ a1, w }, P2{ a0, w } }) r.push_back({ o.x + q.x * c - q.y * s, o.y + q.x * s + q.y * c });
  return r;
}
static float jeuGenou(const Angles& q) {      // cage genou et tibia contre la cage du servo de femur
  float f = q.a[FEM] / RAD, t = f + q.a[GENOU] / RAD; P2 k{ COXA + FEMUR * cosf(f), FEMUR * sinf(f) };
  vector<P2> B{ { 22.8f, -23.3f }, { 39.2f, -23.3f }, { 39.2f, 12.2f }, { 22.8f, 12.2f } };
  return min(separation(B, boite(k, t, -12.2f, 23.3f, 8.2f)), separation(B, boite(k, t, 0, TIBIA, 5)));
}
static float jeuPattes(int l, float al, int m, float am) {
  auto R = [](int l, float a) { return boite({ LEG_X[l], LEG_SIDE[l] * HIP_Y }, atan2f(LEG_SIDE[l] * cosf(a / RAD), sinf(a / RAD)), 22.8f, 76, 20); };
  return separation(R(l, al), R(m, am));
}
static float margeStabilite(const vector<P2>& pts) {     // distance du centre au bord de l'enveloppe convexe
  float best = 1e9;
  for (size_t i = 0; i < pts.size(); i++) for (size_t j = 0; j < pts.size(); j++) if (i != j) {
    P2 a = pts[i], b = pts[j]; float nx = a.y - b.y, ny = b.x - a.x, L = hypotf(nx, ny); bool bord = true;
    for (auto q : pts) if (((q.x - a.x) * nx + (q.y - a.y) * ny) / L < -1e-3f) bord = false;
    if (bord) best = min(best, (-a.x * nx - a.y * ny) / L);
  }
  return best;
}
int main() {
  float emax = 0; int n = 0, nb = 0;
  for (int l = 0; l < NLEG; l++) for (float y = YAW_MIN[l] + 1; y < YAW_MAX[l]; y += 3) for (float f = -18; f < 69; f += 3) for (float k = -140; k < -81; k += 3) {
    Angles q{ { y, f, k }, true }; Vec3 p = cinematiqueDirecte(l, q);
    if (k < genouMin(f) - .01f) { if (hypotf(p.x - LEG_X[l], fabsf(p.y) - HIP_Y) > 5 && LEG_SIDE[l] * p.y > HIP_Y) { nb++; VERIF(!cinematiqueInverse(l, p).ok, "butee couplee ignoree %.0f %.0f", f, k); } continue; }
    if (hypotf(p.x - LEG_X[l], fabsf(p.y) - HIP_Y) < 5 || LEG_SIDE[l] * p.y < HIP_Y) continue;
    Angles r = cinematiqueInverse(l, p); n++; VERIF(r.ok, "IK refuse %d %.0f %.0f %.0f", l, y, f, k);
    for (int j = 0; j < 3; j++) emax = max(emax, fabsf(r.a[j] - q.a[j]));
  }
  VERIF(emax < 0.05f, "erreur IK %.3f", emax); printf("Cinematique aller-retour : %d poses, erreur max %.4f deg ; %d poses refusees par la butee couplee\n", n, emax, nb); VERIF(nb > 100, "butee couplee non testee");
  int nc = 0;                                          // n'importe quelle demande ressort dans les butees
  for (int l = 0; l < NLEG; l++) for (float f = -90; f <= 120; f += 1) for (float k = -200; k <= 0; k += 1) {
    float a[3] = { LEG_YAW0[l] + f, f, k }; bornePatte(l, a); nc++;
    VERIF(a[GENOU] >= -142 && a[GENOU] >= -135 - .3f * a[FEM] - 1e-3f && a[GENOU] <= KNEE_MAX && a[FEM] >= FEM_MIN && a[FEM] <= FEM_MAX && a[0] >= YAW_MIN[l] && a[0] <= YAW_MAX[l], "bornePatte %.0f %.0f", f, k); }
  { float a[3] = { 45, 40, -125 }; bornePatte(0, a); VERIF(a[1] == 40 && a[2] == -125, "bornePatte modifie une pose permise"); }
  printf("Butee couplee genou >= max(-142, -135 - 0,3 x femur) : %d demandes bornees\n", nc);

  struct Pose { const char* nom; float r, h; } poses[] = { { "debout", R_DEBOUT, H_DEBOUT }, { "ventre", R_VENTRE, H_VENTRE }, { "debout pieds larges", R_VENTRE, H_DEBOUT }, { "amorce au sol", R_VENTRE, H_VENTRE - DECOLLE } };
  for (auto& p : poses) for (int l = 0; l < NLEG; l++) { Angles q = cinematiqueInverse(l, piedNeutre(l, p.r, -p.h)); VERIF(q.ok, "pose %s patte %d", p.nom, l);
    if (l == 0) printf("  %-20s femur %6.1f  genou %7.1f  jeu genou/hanche %.1f mm\n", p.nom, q.a[FEM], q.a[GENOU], jeuGenou(q)); }

  float js = 1e9;                                      // pattes ramenees une a une en se levant ou se couchant
  float ss = 1e9;
  for (int inv = 0; inv < 2; inv++) for (float t = -.1f; t < T_SEQUENCE + .1f; t += .01f) {
    Vec3 p[NLEG]; pasUnParUn(p, t, inv, inv ? R_DEBOUT : R_VENTRE, inv ? R_VENTRE : R_DEBOUT, -H_DEBOUT); vector<P2> pts;
    for (int l = 0; l < NLEG; l++) { Angles q = cinematiqueInverse(l, p[l]); VERIF(q.ok, "sequence %d t=%.2f patte %d : %.1f %.1f %.1f", inv, t, l, q.a[0], q.a[1], q.a[2]); js = min(js, jeuGenou(q)); if (p[l].z < -H_DEBOUT + .1f) pts.push_back({ p[l].x, p[l].y }); }
    VERIF(pts.size() >= 5, "sequence : %d appuis", (int)pts.size()); ss = min(ss, margeStabilite(pts)); }
  VERIF(ss > 8, "sequence : stabilite %.1f", ss);
  VERIF(js > 1.5f, "collision sequence"); printf("  sequence se lever / se coucher : jeu genou/hanche min %.1f mm, stabilite min %.1f mm\n", js, ss);
  const float dt = PERIODE_MS / 1000.f;
  for (int al = 0; al < 2; al++) {
    float jg = 1e9, jp = 1e9, st = 1e9, vmax = 0, glisse = 0, qmin[3] = { 1e9, 1e9, 1e9 }, qmax[3] = { -1e9, -1e9, -1e9 }, vit = 0, rot = 0; int appuiMin = 6;
    for (float cx : { -200.f, -40.f, 0.f, 40.f, 200.f }) for (float cy : { -100.f, -15.f, 0.f, 15.f, 100.f }) for (float cw : { -3.f, -.3f, 0.f, .3f, 3.f }) {
      Marche m; m.allure = (Allure)al; Angles av[NLEG]; Vec3 pa[NLEG]; bool aa[NLEG];
      for (int l = 0; l < NLEG; l++) { av[l] = cinematiqueInverse(l, m.pied[l]); pa[l] = m.pied[l]; aa[l] = true; }
      for (int i = 0; i < 700; i++) {
        bool stop = i > 400; float ax = m.vx, ay = m.vy, aw = m.wz;
        m.pas(dt, stop ? 0 : cx, stop ? 0 : cy, stop ? 0 : cw);
        bool stable = fabsf(ax - m.vx) + fabsf(ay - m.vy) < .01f && fabsf(aw - m.wz) < 1e-4f; int app = 0; vector<P2> pts; Angles q[NLEG];
        for (int l = 0; l < NLEG; l++) {
          q[l] = cinematiqueInverse(l, m.pied[l]); VERIF(q[l].ok, "allure %d v(%.0f %.0f %.1f) patte %d hors butee %.1f %.1f %.1f", al, cx, cy, cw, l, q[l].a[0], q[l].a[1], q[l].a[2]);
          jg = min(jg, jeuGenou(q[l]));
          for (int j = 0; j < 3; j++) { vmax = max(vmax, fabsf(q[l].a[j] - av[l].a[j]) / dt); if (l == 0) { qmin[j] = min(qmin[j], q[l].a[j]); qmax[j] = max(qmax[j], q[l].a[j]); } }
          if (m.enAppui[l]) { app++; pts.push_back({ m.pied[l].x, m.pied[l].y }); VERIF(fabsf(m.pied[l].z + H_DEBOUT) < .01f, "pied en appui decolle"); }
          if (stable && aa[l] && m.enAppui[l] && !m.immobile() && i > 150 && i < 400) {       // pied fixe au sol ?
            float gx = (m.pied[l].x - pa[l].x) / dt + m.vx - m.wz * m.pied[l].y, gy = (m.pied[l].y - pa[l].y) / dt + m.vy + m.wz * m.pied[l].x;
            glisse = max(glisse, hypotf(gx, gy)); }
          av[l] = q[l]; pa[l] = m.pied[l]; aa[l] = m.enAppui[l];
        }
        for (auto pr : { pair<int, int>{ AVG, MIG }, { MIG, ARG }, { AVD, MID }, { MID, ARD } }) jp = min(jp, jeuPattes(pr.first, q[pr.first].a[0], pr.second, q[pr.second].a[0]));
        appuiMin = min(appuiMin, app); st = min(st, margeStabilite(pts)); vit = max(vit, m.vx); rot = max(rot, m.wz);
      }
      VERIF(m.immobile(), "ne s'arrete pas"); for (int l = 0; l < NLEG; l++) VERIF(fabsf(m.pied[l].z + H_DEBOUT) < .01f && m.enAppui[l], "arret patte en l'air");
    }
    printf("%s : vitesse max %.0f mm/s, rotation max %.0f deg/s, appuis min %d, stabilite min %.1f mm, glissement max %.1f mm/s\n", al ? "Ripple " : "Tripode", vit, rot * RAD, appuiMin, st, glisse);
    printf("   jeu genou/hanche min %.1f mm, jeu entre pattes min %.1f mm, vitesse articulaire max %.0f deg/s, avant gauche : lacet %.0f..%.0f femur %.0f..%.0f genou %.0f..%.0f\n", jg, jp, vmax, qmin[0], qmax[0], qmin[1], qmax[1], qmin[2], qmax[2]);
    VERIF(appuiMin >= (al ? 5 : 3), "appuis %d", appuiMin); VERIF(st > 8, "stabilite %.1f", st); VERIF(jg > 1.5f, "collision genou %.1f", jg); VERIF(jp > 3, "collision pattes %.1f", jp); VERIF(vmax < VIT_ART_MAX, "vitesse articulaire %.0f", vmax);
  }
  printf(echecs ? "%d ECHEC(S)\n" : "TOUS LES TESTS PASSENT\n", echecs); return echecs != 0;
}
