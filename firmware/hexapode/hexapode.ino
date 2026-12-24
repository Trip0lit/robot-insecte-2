// Scarabee hexapode 18 DDL, version 6.3 : ESP32 + PCA9685 + MPU6050 + SEN0291 (INA219) + Pololu 2808.
// Cablage : specs/electronique.md. Aucune bibliotheque a installer. Carte : "ESP32 Dev Module", coeur esp32 2.0.17.
// Regles de surete : au demarrage, aucune impulsion n'est envoyee aux servos (/OE haut). Un redemarrage anormal coupe tout.
// Toute panne (batterie, courant, inclinaison, bus I2C, blocage logiciel) coupe les impulsions et reste verrouillee.
// Deuxieme niveau : PIN_COUPE commande le Pololu 2808, qui est cense couper servos et ESP32.
#include <Arduino.h>
#include <stdarg.h>
#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_task_wdt.h>
#include <esp_system.h>
#include "config.h"
#include "marche.h"
#include "page.h"
#ifndef BOUCLE_MORTE                              // essai « programme bloque » : vraie boucle sans fin. Les tests PC la remplacent
#define BOUCLE_MORTE() do { volatile bool fige = true; while (fige) {} } while (0)
#endif

enum Etat { COUPE, AMORCE, VENTRE, MONTE, DEBOUT, DESCEND, CENTRAGE, PANNE };
static const char* NOM_ETAT[] = { "moteurs coupés", "mise sous tension des pattes", "ventre au sol", "se lève", "debout", "se couche", "centrage des servos", "PANNE" };
enum Ordre { RIEN, O_STOP, O_ARMER, O_LEVER, O_COUCHER, O_CENTRER, O_SAUVER, O_SENS, O_ESSAI, O_COURANT, O_MARCHE, O_ENLAIR, O_INVERSER, O_ECHELLE, O_HORLOGE, O_USINE, O_FIGER, O_MUET };

// ---------- donnees partagees entre la tache web (coeur 0) et la tache de commande (coeur 1)
static portMUX_TYPE verrou = portMUX_INITIALIZER_UNLOCKED;
static struct { float x = 0, y = 0, w = 0; uint32_t t = 0; Ordre ordre = RIEN; int ordreL = 0, ordreJ = 0; float ordreV = 0; int allure = RIPPLE; int trimL = -1, trimJ = 0; float trimD = 0; } cde;
// info et vue : copies faites par la tache de commande sous le verrou. La tache web ne lit que ces copies, jamais les originaux.
static struct { Etat etat = COUPE; float vbat = 0, incl = 0, amp = 0, seuil = 0; bool enLair = false, regle = false; char motif[190] = ""; } info;
static struct Vue { int8_t sens[NLEG][NJOINT]; float trim[NLEG][NJOINT], ech[2], mhz, ventre, debout, marche; float niveau[NLEG]; bool garde, sensOk, ventreRegle, deboutRegle, marcheRegle; } vue;
static volatile bool stopImmediat = false;

static Etat etat = COUPE;
static const char* motifPanne = "";
static float trimServo[NLEG][NJOINT], trimGarde[NLEG][NJOINT], angleActuel[NLEG][NJOINT], vbat = 0;   // trimGarde : decalages enregistres, repris a l'ARRET
static float niveau[NLEG], niveauGarde[NLEG];   // part des decalages de femur venue de la mise a niveau des pieds, en degres : affichee et bornee
static bool patteActive[NLEG];
static Marche marche;
static Preferences prefs;
static WebServer web(80);
static WiFiServer serveurArret(81);
static bool mpuOk = false, inaOk = false, sensOk = false, eteint = false, averti = false, muet = false, muetRate = false;   // muet : essai, GPIO23 relachee
static String finPrecedente;                     // pourquoi le robot s'est eteint la fois d'avant
static float ampVif = 0, ampLisse = 0, ampMoyen = 0, chauffe = 0, sansPose = 0, doute = 0;   // chauffe, sansPose et doute : secondes de marche cumulee
static bool controle = false;
// reglages faits depuis la page, gardes en memoire
static int8_t sens[NLEG][NJOINT];
static float usParDeg[2] = { US_PAR_DEG, US_PAR_DEG }, pcaMhz = PCA_MHZ;               // [0] MG90S (hanches, genoux), [1] MG92B (femurs)
static float seuilVentre = I_VENTRE_MAX, seuilDebout = I_STATIQUE_MAX, seuilMarche = I_MARCHE_MAX;
static bool ventreRegle = false, seuilRegle = false, marcheRegle = false;
static float picMarche = 0, dureeMarche = 0;     // plus forte moyenne et secondes de marche depuis que le robot est debout
static bool courantVu = false;                   // un courant plausible a ete lu depuis que le robot est debout
static bool enLair = false;                      // essai pattes en l'air, demande depuis la page : annule par toute coupure, l'ARRET et un redemarrage
static char texte[190];
static const char* const NOM_PATTE[NLEG] = { "avant gauche", "milieu gauche", "arrière gauche", "avant droite", "milieu droite", "arrière droite" };
static const char* const NOM_ART[NJOINT] = { "hanche", "fémur", "genou" };
static int erreursI2C = 0, erreursMpu = 0, erreursIna = 0;
static float inclinaison = 0;                    // degres
static uint32_t tEtat = 0, tEteint = 0, tMuet = 0, maintenant = 0;       // une seule heure par tour de boucle : aucune soustraction negative

// ---------- PCA9685 (registres, sans bibliotheque)
static bool ecrit(uint8_t adr, uint8_t reg, const uint8_t* d, size_t n) {
  Wire.beginTransmission(adr); Wire.write(reg); Wire.write(d, n);
  bool ok = Wire.endTransmission() == 0; erreursI2C = ok ? 0 : erreursI2C + 1; return ok;
}
static bool ecrit1(uint8_t adr, uint8_t reg, uint8_t v) { return ecrit(adr, reg, &v, 1); }
static bool pcaInit() {
  bool ok = ecrit1(ADR_PCA, 0x00, 0x10);              // veille
  ok &= ecrit1(ADR_PCA, 0xFE, 121);                   // 25 MHz / (4096 x 50 Hz) - 1
  ok &= ecrit1(ADR_PCA, 0x01, 0x04);                  // sorties totem-pole ; /OE haut = sorties a 0
  ok &= ecrit1(ADR_PCA, 0x00, 0x20); delay(1);        // reveil, auto-increment, sans appel general
  const uint8_t zero[4] = { 0, 0, 0, 0x10 };          // tout eteint
  return ok & ecrit(ADR_PCA, 0xFA, zero, 4);
}
static int canalLedc(uint8_t voie) { return voie == VOIE_DIRECTE[0] ? 0 : 2; }
static void impulsion(uint8_t voie, float us) {       // us <= 0 : aucune impulsion
  if (voie >= 100) { ledcWrite(canalLedc(voie), us <= 0 ? 0 : (uint32_t)(us * 65536.0f / 20000.0f)); return; }
  uint8_t d[4] = { 0, 0, 0, 0x10 };
  if (us > 0) {                                       // departs etales sur les 20 ms (1,25 ms par voie) : les 16 servos n'appellent pas leur courant ensemble
    const uint16_t on = voie * 256, off = (on + (uint16_t)(us * 4096.0f / 20000.0f * (pcaMhz / 25.0f) + 0.5f)) & 4095;
    d[0] = on & 0xFF; d[1] = on >> 8; d[2] = off & 0xFF; d[3] = off >> 8;
  }
  ecrit(ADR_PCA, 0x06 + 4 * voie, d, 4);
}
static void couper() {                                // coupe d'abord le materiel, puis les registres
  digitalWrite(PIN_OE, HIGH);
  ledcWrite(0, 0); ledcWrite(2, 0); enLair = false;
  for (int l = 0; l < NLEG; l++) { patteActive[l] = false; for (int j = 0; j < NJOINT; j++) impulsion(VOIE[l][j], 0); }
}
static float montage(int l, int j) { return j == HANCHE ? LEG_YAW0[l] : (j == FEM ? MONTAGE_FEM : MONTAGE_GENOU); }
// Un reglage de decalage deplace la patte : refuse s'il pouvait amener le tibia sur la coxa, palonnier pose au pire a un demi-cran.
static bool decalageAdmis(int l) {
  float f = MONTAGE_FEM + trimServo[l][FEM] - DEMI_CRAN, g = MONTAGE_GENOU + trimServo[l][GENOU] - DEMI_CRAN;
  return g >= genouMin(f) && f >= FEM_MIN;
}
static void envoie(int l, int j, float deg) {
  float us = US_CENTRE + sens[l][j] * (deg - montage(l, j) + trimServo[l][j]) * usParDeg[j == FEM];
  impulsion(VOIE[l][j], borne(us, US_MIN, US_MAX));
}
static void suivre(const Vec3* pied, float vmax) {    // IK, butees et limiteur de vitesse sur chaque articulation
  for (int l = 0; l < NLEG; l++) {
    Angles q = cinematiqueInverse(l, pied[l]);
    if (!q.ok) continue;                              // cible hors butee : l'articulation garde sa position
    for (int j = 0; j < NJOINT; j++) angleActuel[l][j] = vers(angleActuel[l][j], q.a[j], vmax * PERIODE_MS / 1000.0f);
    bornePatte(l, angleActuel[l]);                    // en chemin aussi : les articulations n'arrivent pas ensemble
    if (patteActive[l]) for (int j = 0; j < NJOINT; j++) envoie(l, j, angleActuel[l][j]);
  }
}

// ---------- capteurs
static bool lireIna(uint8_t reg, int16_t& v) {
  Wire.beginTransmission(ADR_INA); Wire.write(reg);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom((int)ADR_INA, 2) != 2) return false;
  int16_t h = Wire.read() << 8; v = (int16_t)(h | Wire.read()); return true;
}
static bool lireCourant(float& volts) {               // courant et tension vus par l'INA219, cote batterie
  int16_t s, b; if (!lireIna(0x01, s) || !lireIna(0x02, b)) return false;
  volts = ((uint16_t)b >> 3) * 0.004f; ampVif = fabsf(s * 1.0e-5f / SHUNT_OHM); return true;
}
static bool inaInit() {                               // l'INA219 n'a pas d'identifiant : on le reconnait a sa valeur de remise a zero
  const uint8_t raz[2] = { 0x80, 0x00 }, reglage[2] = { 0x11, 0xDF };   // 16 V, +-160 mV, moyenne de 8, en continu
  int16_t v = 0; if (!ecrit(ADR_INA, 0x00, raz, 2)) return false;
  delay(1); if (!lireIna(0x00, v)) return false;
  if (v != 0x399F || !ecrit(ADR_INA, 0x00, reglage, 2) || !lireIna(0x00, v) || v != 0x11DF) return false;
  delay(12); return true;                                               // premiere mesure faite
}
static uint32_t empreinteSens() { uint32_t h = 2166136261u; for (auto& p : sens) for (int8_t v : p) h = (h ^ (uint8_t)v) * 16777619u; return h; }
static bool lireInclinaison(float& deg) {
  Wire.beginTransmission(ADR_MPU); Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom((int)ADR_MPU, 6) != 6) return false;
  float a[3]; for (float& v : a) { int16_t h = Wire.read() << 8; v = (int16_t)(h | Wire.read()); }
  float n = sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]); if (n < 1000) return false;
  static float cz = 1; cz += 0.15f * (a[2] / n - cz);  // module pose a plat, composants vers le haut
  deg = acosf(borne(cz, -1, 1)) * RAD; return true;
}

static void change(Etat e) { etat = e; tEtat = maintenant; }
static void panne(const char* m) { couper(); motifPanne = m; change(PANNE); Serial.printf("PANNE : %s\n", m); }
static void tenirCoupe(int niveau) {                  // commande affaiblie avant que la broche ne devienne une sortie, et encore apres
  gpio_set_drive_capability((gpio_num_t)PIN_COUPE, GPIO_DRIVE_CAP_0);
  digitalWrite(PIN_COUPE, niveau); pinMode(PIN_COUPE, OUTPUT); gpio_set_drive_capability((gpio_num_t)PIN_COUPE, GPIO_DRIVE_CAP_0);
}
// Coupe les servos ET la carte ; pour repartir : bouton vert, 30 s plus tard. Le motif est ecrit avant de couper, impulsions deja arretees.
// Seule la surintensite coupe d'abord : le motif est alors ecrit pendant que la carte vit encore, sans garantie.
static void eteindre(const char* m, bool dabord = false) {
  couper(); eteint = true; muet = false; tEteint = maintenant; motifPanne = m; change(PANNE);
  if (dabord) tenirCoupe(HIGH); else pinMode(PIN_COUPE, INPUT);   // broche relachee pendant l'ecriture : si elle bloque, le 2808 est cense couper seul en 2 a 6 s
  prefs.putString("fin", m); tenirCoupe(HIGH); Serial.printf("EXTINCTION : %s\n", m);
}
static const char TENSION_INTERDITE[] = "tension interdite : ce n'est pas un pack LiFePO4 2S";
static const char* redemarrageAnormal() {             // le programme s'est bloque ou l'alimentation s'est effondree
  switch (esp_reset_reason()) {
    case ESP_RST_PANIC: return "redémarrage anormal : erreur du programme";
    case ESP_RST_INT_WDT: case ESP_RST_TASK_WDT: case ESP_RST_WDT: return "redémarrage anormal : programme bloqué";
    case ESP_RST_BROWNOUT: return "redémarrage anormal : tension effondrée";
    default: return nullptr;
  }
}

// ---------- sequences lentes
static const char LIAISON_PERDUE[] = "liaison perdue 10 s (écran du téléphone en veille ?) : moteurs coupés";
static const char EFFACES[] = "décalages non enregistrés : effacés par l'ARRÊT";
static const char ATTENTE_COURANT[] = "contrôle du courant, le joystick répond dans 2 s";
static void seLever(float t) {                        // 1) presse au sol, 2) monte, 3) ramene les pattes une par une
  float z = -(H_VENTRE - DECOLLE) - DECOLLE * borne(t, 0, 1) - (H_DEBOUT - H_VENTRE) * borne((t - 1) / 2.0f, 0, 1);
  pasUnParUn(marche.pied, t - 3.2f, false, R_VENTRE, R_DEBOUT, z);
  if (t > 3.2f + T_SEQUENCE + 0.1f) { marche.reinit(); courantVu = false; picMarche = dureeMarche = 0; motifPanne = ATTENTE_COURANT; change(DEBOUT); }
}
static void seCoucher(float t) {                      // meme chemin a l'envers
  float z = -H_DEBOUT + (H_DEBOUT - H_VENTRE + DECOLLE) * borne((t - T_SEQUENCE - 0.2f) / 2.0f, 0, 1);
  pasUnParUn(marche.pied, t, true, R_DEBOUT, R_VENTRE, z);
  if (t > T_SEQUENCE + 2.6f) { couper(); change(COUPE); }
}

// ---------- reglages gardes en memoire
static bool dans(float v, float lo, float hi) { return isfinite(v) && v >= lo - .001f && v <= hi + .001f; }   // NaN : faux
static void usine() {
  memcpy(sens, SENS_USINE, sizeof sens); memset(trimServo, 0, sizeof trimServo); memset(trimGarde, 0, sizeof trimGarde); memset(niveau, 0, sizeof niveau); memset(niveauGarde, 0, sizeof niveauGarde); usParDeg[0] = usParDeg[1] = US_PAR_DEG; pcaMhz = PCA_MHZ;
  seuilVentre = I_VENTRE_MAX; seuilDebout = I_STATIQUE_MAX; seuilMarche = I_MARCHE_MAX; ventreRegle = seuilRegle = marcheRegle = sensOk = false;
}
static bool lisReglage(const char* cle, float lo, float hi, float& v) { float f = prefs.getFloat(cle, NAN); if (!dans(f, lo, hi)) return false; v = f; return true; }
static void chargeReglages() {                        // toute valeur absente ou aberrante est ignoree : usine
  usine();
  int8_t s[NLEG][NJOINT]; if (prefs.getBytesLength("tsens") == sizeof s) { prefs.getBytes("tsens", s, sizeof s); bool bon = true; for (auto& p : s) for (int8_t v : p) bon &= v == 1 || v == -1; if (bon) memcpy(sens, s, sizeof s); }
  sensOk = prefs.getUInt("sens", 0) == empreinteSens();             // a refaire si un sens change
  if (prefs.getBytesLength("trim") == sizeof trimServo) prefs.getBytes("trim", trimServo, sizeof trimServo);
  for (int l = 0; l < NLEG; l++) { bool bon = true; for (float& d : trimServo[l]) bon &= dans(d, -TRIM_MAX, TRIM_MAX); if (!bon || !decalageAdmis(l)) for (float& d : trimServo[l]) d = 0; }
  memcpy(trimGarde, trimServo, sizeof trimGarde);
  if (prefs.getBytesLength("niveau") == sizeof niveau) prefs.getBytes("niveau", niveau, sizeof niveau);
  for (float& n : niveau) if (!dans(n, -NIVEAU_MAX, NIVEAU_MAX)) n = 0;
  memcpy(niveauGarde, niveau, sizeof niveauGarde);
  lisReglage("ech90", US_PAR_DEG_MIN, US_PAR_DEG_MAX, usParDeg[0]); lisReglage("ech92", US_PAR_DEG_MIN, US_PAR_DEG_MAX, usParDeg[1]); lisReglage("mhz", PCA_MHZ_MIN, PCA_MHZ_MAX, pcaMhz);
  ventreRegle = lisReglage("iventre", I_DEBOUT_MIN + I_MARGE, I_VENTRE_LU_MAX + I_MARGE, seuilVentre);
  seuilRegle = lisReglage("idebout", I_DEBOUT_MIN + I_MARGE, I_STATIQUE_MAX, seuilDebout); marcheRegle = lisReglage("imarche", I_MARCHE_MIN, I_MARCHE_MAX, seuilMarche);
}
static void inverser(int l, int j) {                  // servos relaches seulement. D'abord annuler la validation : une coupure au milieu reste sans danger
  sensOk = false; prefs.putUInt("sens", 0);
  sens[l][j] = -sens[l][j]; trimServo[l][j] = trimGarde[l][j] = 0; prefs.putBytes("tsens", sens, sizeof sens);
  float g[NLEG][NJOINT]; if (prefs.getBytesLength("trim") == sizeof g) { prefs.getBytes("trim", g, sizeof g); g[l][j] = 0; prefs.putBytes("trim", g, sizeof g); }
  if (j == FEM) { niveau[l] = niveauGarde[l] = 0; prefs.putBytes("niveau", niveauGarde, sizeof niveauGarde); }
  snprintf(texte, sizeof texte, "%s, %s : sens inversé, décalage remis à 0. Refaites l'essai, puis validez les 18 sens", NOM_PATTE[l], NOM_ART[j]); motifPanne = texte;
}
// Echelle ou horloge changee : tous les neutres bougent. La validation des 18 sens tombe, le robot refuse d'armer jusqu'a un nouveau controle.
static const char* aRevalider() { if (!sensOk) return ""; sensOk = false; prefs.putUInt("sens", 0); return ". Refaites les neutres au gabarit, puis validez les 18 sens"; }
static void regleEchelle(int j, float mm) {           // levier de 100 mm, de -15 a +15 degres : le crochet monte de 52 mm si l'echelle est juste
  const float reel = 2 * asinf(borne(mm / (2 * LEVIER_MM), 0, 1)) * RAD, n = reel > 1 ? usParDeg[j == FEM] * COURSE_ECHELLE / reel : 0; const char* nom = j == FEM ? "MG92B" : "MG90S";
  if (!dans(n, US_PAR_DEG_MIN, US_PAR_DEG_MAX)) { motifPanne = "refus : mesure impossible. Reprenez-la ; si elle se confirme, ce servo n'est pas un 180°"; return; }
  if (fabsf(n / usParDeg[j == FEM] - 1) < .01f) { snprintf(texte, sizeof texte, "échelle des %s déjà juste : %.1f µs par degré, rien ne change", nom, usParDeg[j == FEM]); motifPanne = texte; return; }   // moins que le demi-millimetre de lecture
  const char* suite = aRevalider(); usParDeg[j == FEM] = n; prefs.putFloat(j == FEM ? "ech92" : "ech90", n);
  snprintf(texte, sizeof texte, "échelle des %s : %.1f µs par degré (le servo tournait de %.0f° pour 30°)%s", nom, n, reel, suite); motifPanne = texte;
}

static void publie() {                                // ce que la tache web a le droit de lire
  portENTER_CRITICAL(&verrou);
  info.etat = etat; info.vbat = vbat; info.incl = inclinaison; info.amp = ampLisse; info.seuil = seuilDebout; info.enLair = enLair; info.regle = seuilRegle;
  strncpy(info.motif, motifPanne, sizeof info.motif - 1);
  memcpy(vue.sens, sens, sizeof sens); memcpy(vue.trim, trimServo, sizeof trimServo); memcpy(vue.niveau, niveau, sizeof niveau); vue.ech[0] = usParDeg[0]; vue.ech[1] = usParDeg[1]; vue.mhz = pcaMhz; vue.ventre = seuilVentre; vue.debout = seuilDebout; vue.marche = seuilMarche;
  vue.garde = !memcmp(trimServo, trimGarde, sizeof trimGarde); vue.sensOk = sensOk; vue.ventreRegle = ventreRegle; vue.deboutRegle = seuilRegle; vue.marcheRegle = marcheRegle;
  portEXIT_CRITICAL(&verrou);
}
// ---------- boucle de commande, 50 Hz, surveillee par le chien de garde
static void tacheCommande(void*) {
  esp_task_wdt_add(NULL);
  const uint32_t t0 = millis();                       // toutes les surveillances partent d'ici : a 0, la premiere mesure couperait sans aucun filtre
  static uint32_t tActif = t0, tBas = t0, tCrit = t0, tIncl = t0, tCourant = t0, tCrete = t0, tRepos = t0, tFaible = t0, tCentre = t0, tMouv = t0, tPose = t0, tInterdit = t0, tOrdre = 0, tStop = 0, n = 0;
  static bool aCoucher = false; float& incl = inclinaison; TickType_t reveil = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&reveil, pdMS_TO_TICKS(PERIODE_MS)); esp_task_wdt_reset(); n++;
    portENTER_CRITICAL(&verrou); auto c = cde; cde.ordre = RIEN; cde.trimL = -1; portEXIT_CRITICAL(&verrou);
    const uint32_t t = maintenant = millis();         // lue apres la copie : t >= c.t
    bool actif = etat != COUPE && etat != PANNE;
    if (stopImmediat || c.ordre == O_STOP) { stopImmediat = false; couper();
      if (!averti && !muetRate) { if (memcmp(trimServo, trimGarde, sizeof trimGarde)) motifPanne = EFFACES; else if (motifPanne != EFFACES || t - tStop > 1000) motifPanne = ""; }   // un appui envoie plusieurs ordres d'ARRET : les suivants n'effacent pas le message
      tStop = t; change(COUPE); actif = false; c.trimL = -1; memcpy(trimServo, trimGarde, sizeof trimServo); memcpy(niveau, niveauGarde, sizeof niveau); }   // un decalage d'essai ne survit pas a l'ARRET ; l'alerte « la coupure n'a pas agi » reste affichee

    // surveillances
    float volts = vbat; if (inaOk) erreursIna = lireCourant(volts) ? 0 : erreursIna + 1;
    if (erreursIna > 5) ampVif = 0;                   // plus de mesure : ne pas juger sur la derniere valeur
    vbat += 0.05f * (volts - vbat); ampLisse += 0.06f * (ampVif - ampLisse); ampMoyen += 0.01f * (ampVif - ampMoyen);
    if (vbat > VBAT_COUPURE) tBas = t;
    if (vbat > VBAT_CRITIQUE) tCrit = t;
    if (n % 5 == 0 && mpuOk) erreursMpu = lireInclinaison(incl) ? 0 : erreursMpu + 1;
    if (incl < INCLINAISON_MAX) tIncl = t;
    if (actif) {
      if (t - tCrit > 200) panne("batterie vide");
      else if (erreursI2C > 10) panne("bus I2C muet");
      else if (erreursMpu > 5) panne("capteur d'inclinaison muet");
      else if (erreursIna > 5) panne("capteur de courant muet");
      else if (t - tIncl > INCLINAISON_MS) panne("robot renversé");
      else if (t - tBas > 2000 && etat == CENTRAGE) panne("batterie faible");
      else if (t - tBas > 2000 && etat == DEBOUT) { motifPanne = "batterie faible"; if (marche.immobile()) change(DESCEND); }
      actif = etat != PANNE;
    }
    // courant : un servo bloque se voit a l'arret (centrage, ventre pose, debout) ; en marche seulement par l'arret de controle
    bool statique = etat == CENTRAGE || etat == VENTRE || (etat == DEBOUT && marche.immobile());
    float limite = etat == CENTRAGE || etat == VENTRE ? seuilVentre : statique ? (enLair ? seuilVentre : seuilDebout) : etat == DEBOUT ? seuilMarche : I_MARCHE_MAX, mesure = statique ? ampLisse : ampMoyen;
    if (!actif || mesure < limite || (statique && t - tPose < 800)) tCourant = t;
    if (ampVif < I_CRETE_MAX) tCrete = t;
    if (!statique) tPose = t;
    if (actif && t - tCourant > I_STATIQUE_MS) panne("courant trop fort : servo bloqué ou patte coincée ?");
    // capteur qui lit trop bas : la surveillance ci-dessus serait aveugle. Pas de marche avant une premiere lecture plausible.
    if (etat == DEBOUT && statique && t - tPose > (courantVu ? I_POSE_MS : I_VU_MS)) {
      courantVu = ampLisse >= (enLair ? I_VIF_MIN : I_DEBOUT_MIN); if (courantVu && motifPanne == ATTENTE_COURANT) motifPanne = "";
      if (!courantVu) { motifPanne = enLair ? "courant lu trop bas : vérifiez les vis IN+ et IN− du SEN0291" : "courant lu trop bas pour un robot debout au sol : vérifiez les vis IN+ et IN− du SEN0291 (sur un support : Essai pattes en l'air)"; change(DESCEND); }
    }
    if (!eteint && t - tCrete > I_CRETE_MS) eteindre("surintensité", true);
    actif = etat != COUPE && etat != PANNE;
    const bool mesuree = inaOk && erreursIna <= 5, surUsb = mesuree && vbat < VBAT_PRESENTE;
    if (actif || ampLisse < I_REPOS_MAX) tRepos = t;
    if (!eteint && t - tRepos > I_REPOS_MS) eteindre("courant malgré l'arrêt des impulsions");
    if (!mesuree || volts < VBAT_INTERDITE) tInterdit = t;   // tension brute : la valeur lissee aurait 0,5 s de retard
    if (!eteint && t - tInterdit >= INTERDITE_MS) eteindre(TENSION_INTERDITE);
    if (actif || vbat > VBAT_EXTINCTION || surUsb || !mesuree) tFaible = t;
    if (actif || c.ordre != RIEN || surUsb || !tOrdre) tOrdre = t;
    if (!eteint && t - tFaible > 30000) eteindre("batterie basse");
    if (!eteint && t - tOrdre > EXTINCTION_MS) eteindre("inutilisé depuis 10 min");
    if (c.ordre == O_ESSAI && !eteint) { if (actif) motifPanne = "refus : couchez d'abord le robot"; else if (surUsb) motifPanne = "refus : pas de batterie, il n'y a rien à couper"; else eteindre("essai de coupure demandé"); }
    if (eteint && !averti && !surUsb && t - tEteint > 3000) { averti = true; motifPanne = mesuree ? "LA COUPURE N'A PAS AGI : basculez l'interrupteur rouge" : "ENCORE ALLUMÉ : basculez l'interrupteur rouge, puis débranchez l'USB. Sans capteur de courant, impossible de savoir si la coupure a agi"; }
    if (muet && surUsb) tMuet = t;
    if (muet && t - tMuet > ESSAI_MUET_MS) { muet = false; muetRate = true; tenirCoupe(LOW); motifPanne = "LA COUPURE AUTOMATIQUE N'A PAS AGI : basculez l'interrupteur rouge, puis vérifiez la résistance de 22 kΩ et le fil OFF"; prefs.putString("fin", "essai carte muette RATÉ, tout est resté allumé"); }
    uint32_t silence = t - c.t;
    bool lie = c.t && silence < LIAISON_ARRET_MS;

    // ordres : refuses dans tous les etats ou ils n'ont pas de sens
    bool demande = (c.ordre == O_ARMER && (etat == COUPE || etat == PANNE)) || (c.ordre == O_CENTRER && etat == COUPE);
    if (demande) {
      if (eteint) motifPanne = averti ? "LA COUPURE N'A PAS AGI : basculez l'interrupteur rouge" : "refus : extinction en cours";
      else if (muet) motifPanne = "refus : essai de coupure en cours";
      else if (muetRate) motifPanne = "refus : la coupure automatique n'a pas agi. Basculez l'interrupteur rouge";
      else if (!inaOk || erreursIna > 5) motifPanne = "refus : capteur de courant absent";
      else if (surUsb) motifPanne = "refus : pas de batterie, le robot est sur l'USB";
      else if (vbat < VBAT_ARMER_MIN) motifPanne = "refus : batterie trop basse";
      else if (vbat > VBAT_ARMER_MAX) motifPanne = "refus : tension trop haute (attendre 30 min après la charge, ou mauvais pack)";
      else if (!mpuOk) motifPanne = "refus : capteur d'inclinaison absent";
      else if (incl > 20) motifPanne = "refus : posez le robot à plat";
      else if (c.ordre == O_ARMER && !sensOk) motifPanne = "refus : vérifiez d'abord les 18 sens de rotation (Calibration)";
      else if (c.ordre == O_ARMER && chauffe > CHAUFFE_REPRISE) motifPanne = "refus : repos des servos, réessayez dans 1 min";
      else if (!pcaInit()) motifPanne = "refus : carte servos absente";
      else if (c.ordre == O_CENTRER) { motifPanne = ""; erreursI2C = erreursMpu = 0; tIncl = tCentre = t; digitalWrite(PIN_OE, LOW); change(CENTRAGE); }
      else {
        motifPanne = ""; erreursI2C = erreursMpu = 0;
        for (int l = 0; l < NLEG; l++) { marche.pied[l] = piedNeutre(l, R_VENTRE, -(H_VENTRE - DECOLLE)); Angles q = cinematiqueInverse(l, marche.pied[l]); for (int j = 0; j < NJOINT; j++) angleActuel[l][j] = q.a[j]; }
        digitalWrite(PIN_OE, LOW); change(AMORCE);
      }
    }
    if (c.ordre == O_LEVER && etat == VENTRE) change(MONTE);
    if (etat != DEBOUT) aCoucher = false;
    else if (c.ordre == O_COUCHER) { aCoucher = true; motifPanne = marche.immobile() ? "" : "se couche dès la fin du pas"; }   // retenu : un pas entame se termine d'abord
    if (aCoucher && marche.immobile()) { aCoucher = false; motifPanne = ""; change(DESCEND); }
    const bool aNiveau = etat == VENTRE || (etat == DEBOUT && marche.immobile());   // mise a niveau des pieds : demi-degres, robot alimente et immobile
    if (c.ordre == O_SAUVER && (etat == COUPE || etat == CENTRAGE || aNiveau)) { prefs.putBytes("trim", trimServo, sizeof trimServo); memcpy(trimGarde, trimServo, sizeof trimGarde); prefs.putBytes("niveau", niveau, sizeof niveau); memcpy(niveauGarde, niveau, sizeof niveau); }
    if (c.ordre == O_SENS && (etat == COUPE || etat == CENTRAGE)) { sensOk = true; prefs.putUInt("sens", empreinteSens()); }
    if ((c.ordre == O_CENTRER || c.ordre == O_SAUVER || c.ordre == O_SENS || c.ordre == O_ENLAIR) && etat == PANNE && !eteint && !muet && !muetRate) {   // ne plus les ignorer en silence
      static char refusPanne[230]; if (motifPanne != refusPanne) { snprintf(refusPanne, sizeof refusPanne, "refus : ARRÊT d'abord. Panne : %s", motifPanne); motifPanne = refusPanne; }
    }
    const bool vit = etat != COUPE && etat != PANNE;
    if (c.ordre == O_ENLAIR) { if (vit) motifPanne = "refus : moteurs coupés d'abord"; else if (etat == COUPE) { enLair = true; motifPanne = "essai pattes en l'air : robot sur son support, puis Alimenter"; } }
    if (c.ordre == O_COURANT) {                       // reglage guide : ventre au sol ou debout, selon la position du robot. Borne des deux cotes
      const float lu = ampLisse; const bool stable = statique && !enLair && t - tPose > I_POSE_MS;
      if (stable && etat == VENTRE && lu >= I_VIF_MIN) {
        if (lu > I_VENTRE_LU_MAX) motifPanne = "refus : trop de courant pour un robot posé, cherchez le servo qui force";
        else { seuilVentre = borne(lu + I_MARGE, I_DEBOUT_MIN + I_MARGE, I_VENTRE_LU_MAX + I_MARGE); ventreRegle = true; prefs.putFloat("iventre", seuilVentre); snprintf(texte, sizeof texte, "seuil ventre au sol réglé à %.2f A pour %.2f A lus", seuilVentre, lu); motifPanne = texte; }
      } else if (stable && etat == DEBOUT && courantVu) {
        seuilDebout = borne(lu + I_MARGE, I_DEBOUT_MIN + I_MARGE, I_STATIQUE_MAX); seuilRegle = true; prefs.putFloat("idebout", seuilDebout);
        snprintf(texte, sizeof texte, "seuil debout réglé à %.2f A pour %.2f A lus%s", seuilDebout, lu, lu + I_MARGE > I_STATIQUE_MAX ? " : c'est beaucoup, cherchez un frottement" : ""); motifPanne = texte;
      } else motifPanne = "refus : le robot doit être au sol, alimenté et immobile depuis 3 s";
    }
    if (c.ordre == O_MARCHE) {                        // reglage guide du seuil de marche, d'apres ce qui vient d'etre vu
      if (etat != DEBOUT || enLair || dureeMarche < MARCHE_VUE_S) motifPanne = "refus : marchez d'abord 20 s au sol, dans toutes les directions";
      else {
        seuilMarche = borne(picMarche + I_MARGE_MARCHE, I_MARCHE_MIN, I_MARCHE_MAX); marcheRegle = true; prefs.putFloat("imarche", seuilMarche);
        snprintf(texte, sizeof texte, "seuil de marche réglé à %.2f A pour %.2f A vus%s", seuilMarche, picMarche, picMarche + I_MARGE_MARCHE > I_MARCHE_MAX ? " : c'est beaucoup, cherchez un frottement" : ""); motifPanne = texte;
      }
    }
    if (c.ordre >= O_INVERSER) {                      // ordres acceptes servos relaches seulement
      if (vit) motifPanne = "refus : ARRÊT d'abord, ce réglage se fait servos relâchés";
      else if (eteint || muet) motifPanne = "refus : extinction en cours";
      else if (c.ordre == O_INVERSER) inverser(c.ordreL, c.ordreJ);
      else if (c.ordre == O_ECHELLE) regleEchelle(c.ordreJ, c.ordreV);
      else if (c.ordre == O_HORLOGE) { const float avant = pcaMhz; pcaMhz = borne(pcaMhz + (c.ordreV > 0 ? PCA_MHZ_PAS : -PCA_MHZ_PAS), PCA_MHZ_MIN, PCA_MHZ_MAX); const char* suite = pcaMhz != avant ? aRevalider() : ""; prefs.putFloat("mhz", pcaMhz); snprintf(texte, sizeof texte, "horloge du PCA9685 : %.2f MHz%s", pcaMhz, suite); motifPanne = texte; }
      else if (c.ordre == O_USINE) { usine(); for (const char* k : { "sens", "tsens", "trim", "niveau", "ech90", "ech92", "mhz", "iventre", "idebout", "imarche" }) { prefs.remove(k); esp_task_wdt_reset(); } motifPanne = "réglages d'usine : refaites toute la calibration"; }
      else if (surUsb) motifPanne = "refus : pas de batterie, il n'y a rien à couper";
      else if (c.ordre == O_FIGER) {                  // le programme cesse vraiment de tourner, GPIO23 reste tenue : seul le chien de garde peut agir
        couper(); motifPanne = "essai : programme bloqué exprès. Encore allumé après 8 s : basculez l'interrupteur rouge"; change(PANNE);
        publie();
        BOUCLE_MORTE();
      } else {                                        // O_MUET : plus personne ne tient la broche OFF, comme une carte figee ou maintenue en remise a zero
        couper(); prefs.putString("fin", "essai carte muette"); muet = true; tMuet = t; pinMode(PIN_COUPE, INPUT); motifPanne = "essai : broche OFF relâchée. Tout doit s'éteindre en moins de 8 s"; change(PANNE);
      }
    }
    if (c.trimL >= 0 && etat != COUPE && etat != CENTRAGE && !(aNiveau && fabsf(c.trimD) <= TRIM_DEBOUT + .01f)) { c.trimL = -1; if (etat != PANNE) motifPanne = aNiveau ? "refus : robot alimenté, un demi-degré à la fois" : "refus : attendez que le robot soit immobile"; }
    if (c.trimL >= 0) tCentre = tActif = t;
    if (c.trimL >= 0) {
      float& d = trimServo[c.trimL][c.trimJ]; float& nv = niveau[c.trimL]; const float av = d;
      if (aNiveau && c.trimJ != FEM) motifPanne = "refus : la mise à niveau se fait au fémur";
      else if (aNiveau && fabsf(nv + c.trimD) > NIVEAU_MAX + .01f) { snprintf(texte, sizeof texte, "refus : %s déjà déplacée de 3°. C'est son neutre qui est faux : ARRÊT, puis reprenez-le au gabarit", NOM_PATTE[c.trimL]); motifPanne = texte; }
      else {
        d = c.trimD == TRIM_ZERO ? 0 : borne(av + c.trimD, -TRIM_MAX, TRIM_MAX); if (!decalageAdmis(c.trimL)) d = av;
        if (aNiveau) nv += d - av; else if (c.trimJ == FEM) nv = 0;   // neutre repris au gabarit : la mise a niveau de cette patte repart de zero
      }
    }

    if (etat != DEBOUT && etat != VENTRE) tActif = t;
    if (!marche.immobile()) tActif = t;
    if (t - tActif > VEILLE_MS) { if (etat == DEBOUT) change(DESCEND); else { couper(); change(COUPE); } motifPanne = "veille"; }
    // echauffement : la marche se compte, le repos se decompte (3 fois plus vite servos coupes) ; une pose de controle ne repose pas
    bool marcheActive = etat == DEBOUT && !marche.immobile();
    chauffe = borne(chauffe + (marcheActive ? 1.0f : controle ? 0.0f : actif ? -1.0f : -3.0f) * PERIODE_MS / 1000.0f, 0, CHAUFFE_MAX + 60);
    if (etat == DEBOUT && chauffe >= CHAUFFE_MAX) { motifPanne = "repos forcé après 3 min de marche"; if (marche.immobile()) change(DESCEND); }
    // arret de controle : le temps de marche se cumule tant que le robot n'est pas reste immobile assez longtemps pour mesurer
    if (marcheActive) { tMouv = t; sansPose += PERIODE_MS / 1000.0f; dureeMarche += PERIODE_MS / 1000.0f; if (dureeMarche > 4) picMarche = std::max(picMarche, ampMoyen); }
    else if (etat != DEBOUT || t - tMouv > CONTROLE_POSE_MS) { sansPose = 0; controle = false; }
    doute = marcheActive && dureeMarche > 4 && ampMoyen > seuilMarche - I_DOUTE ? doute + PERIODE_MS / 1000.0f : 0;
    if (sansPose > CONTROLE_S || doute > DOUTE_S) controle = true;
    float te = (t - tEtat) / 1000.0f;
    switch (etat) {
      case AMORCE:                                    // une patte toutes les 250 ms : limite l'appel de courant
        for (int l = 0; l < NLEG; l++) if (te > 0.25f * l) patteActive[l] = true;
        suivre(marche.pied, 60); if (te > 0.25f * NLEG + 0.5f) change(VENTRE); break;
      case VENTRE: suivre(marche.pied, 60); if (!lie && silence > LIAISON_COUCHER_MS) { couper(); change(COUPE); motifPanne = LIAISON_PERDUE; } break;
      case MONTE: seLever(te); suivre(marche.pied, 120); break;
      case DESCEND: seCoucher(te); if (etat == DESCEND) suivre(marche.pied, 120); break;
      case DEBOUT: {
        marche.allure = ALLURE_RAPIDE && c.allure == TRIPODE ? TRIPODE : RIPPLE;
        bool ok = lie && courantVu && !aCoucher && t - tBas <= 2000 && !controle && chauffe < CHAUFFE_MAX; float k = vbat < VBAT_ALERTE ? 0.5f : 1.0f;
        float vx = ok ? c.x * 60 * k : 0, vy = ok ? c.y * 40 * k : 0, wz = ok ? c.w * 0.6f * k : 0;
        marche.pas(PERIODE_MS / 1000.0f, vx, vy, wz); suivre(marche.pied, VIT_ART_MAX);
        if (!lie && silence > LIAISON_COUCHER_MS && marche.immobile()) { motifPanne = LIAISON_PERDUE; change(DESCEND); }
        break; }
      case CENTRAGE: {                                // servo par servo, a 1500 us + decalage
        if (!lie && silence > LIAISON_COUCHER_MS) { couper(); change(COUPE); motifPanne = LIAISON_PERDUE; break; }
        if (t - tCentre > CENTRAGE_MS || t - tEtat > CENTRAGE_MAX_MS) { couper(); motifPanne = "centrage coupé : temps écoulé"; change(COUPE); break; }
        int k = min((int)(te / 0.15f), NLEG * NJOINT); for (int i = 0; i < k; i++) envoie(i / NJOINT, i % NJOINT, montage(i / NJOINT, i % NJOINT)); break; }
      default: break;
    }
    if (erreursI2C > 10 && etat != COUPE && etat != PANNE) panne("bus I2C muet");
    bool clignote = etat == PANNE ? (t / 120) % 2 : (vbat < VBAT_ALERTE ? (t / 500) % 2 : etat != COUPE || (t / 1000) % 4 == 0);
    digitalWrite(PIN_LED_G, clignote); digitalWrite(PIN_LED_D, clignote);
    publie();
  }
}

// ---------- serveur web
static void repond() {
  portENTER_CRITICAL(&verrou); auto i = info; portEXIT_CRITICAL(&verrou);
  const char* motif = i.motif; const char* sep = " : "; if (!*motif && i.etat == COUPE && finPrecedente.length()) { sep = ". Dernière extinction : "; motif = finPrecedente.c_str(); }
  char b[640]; snprintf(b, sizeof b, "État : %s%s%s%s\nBatterie : %.2f V%s   Courant : %.2f A (seuil debout %s%.2f A)\nInclinaison : %.0f°", NOM_ETAT[i.etat], i.enLair ? " (pattes en l'air)" : "", *motif ? sep : "", motif, i.vbat, i.vbat < VBAT_ALERTE ? " (faible)" : "", i.amp, i.regle ? "" : "non réglé : ", i.seuil, i.incl);
  web.send(200, "text/plain; charset=utf-8", b);
}
static struct { char b[1100]; size_t n; } reg;
__attribute__((format(printf, 1, 2))) static void ajoute(const char* f, ...) {
  va_list a; va_start(a, f); int k = vsnprintf(reg.b + reg.n, sizeof reg.b - reg.n, f, a); va_end(a); if (k > 0) reg.n = min(reg.n + (size_t)k, sizeof reg.b - 1);
}
static void routeReglages() {                         // ce qui est garde en memoire, a noter ou a photographier
  portENTER_CRITICAL(&verrou); const Vue v = vue; portEXIT_CRITICAL(&verrou);
  reg.n = 0; ajoute("%s", "Sens inversés : "); int nb = 0; for (int l = 0; l < NLEG; l++) for (int j = 0; j < NJOINT; j++) if (v.sens[l][j] != SENS_USINE[l][j]) ajoute("%s%s %s", nb++ ? ", " : "", NOM_PATTE[l], NOM_ART[j]);
  ajoute("%s\n18 sens validés : %s\nÉchelle : MG90S %.1f, MG92B %.1f µs par degré\nHorloge du PCA9685 : %.2f MHz\n", nb ? "" : "aucun", v.sensOk ? "oui" : "NON", v.ech[0], v.ech[1], v.mhz);
  ajoute("Seuils : ventre %.2f A%s, debout %.2f A%s, marche %.2f A%s\nDécalages (hanche, fémur, genou)%s :", v.ventre, v.ventreRegle ? "" : " (usine)", v.debout, v.deboutRegle ? "" : " (usine)", v.marche, v.marcheRegle ? "" : " (usine)", v.garde ? "" : ", PAS ENCORE ENREGISTRÉS");
  for (int l = 0; l < NLEG; l++) ajoute("\n%s : %+.1f, %+.1f, %+.1f", NOM_PATTE[l], v.trim[l][0], v.trim[l][1], v.trim[l][2]);
  web.send(200, "text/plain; charset=utf-8", reg.b);
}
static void routeNiveau() {                           // mise a niveau : six cumuls en degres, puis la limite et 1 si tout est enregistre
  portENTER_CRITICAL(&verrou); const Vue v = vue; portEXIT_CRITICAL(&verrou);
  reg.n = 0; for (float d : v.niveau) ajoute("%.1f,", d); ajoute("%.1f,%d", NIVEAU_MAX, v.garde); web.send(200, "text/plain; charset=utf-8", reg.b);
}
static float param(const char* n, float lo, float hi) { float v = web.arg(n).toFloat(); return isfinite(v) ? borne(v, lo, hi) : 0; }
static void routeVitesse() {
  float x = param("x", -1, 1), y = param("y", -1, 1), w = param("w", -1, 1);
  portENTER_CRITICAL(&verrou); cde.x = x; cde.y = y; cde.w = w; cde.t = millis(); portEXIT_CRITICAL(&verrou); repond();
}
static void routeOrdre() {
  String c = web.arg("c"); if (c == "stop") { digitalWrite(PIN_OE, HIGH); stopImmediat = true; }
  Ordre o = c == "stop" ? O_STOP : c == "armer" ? O_ARMER : c == "lever" ? O_LEVER : c == "coucher" ? O_COUCHER : c == "centrer" ? O_CENTRER : c == "sauver" ? O_SAUVER : c == "sens" ? O_SENS : c == "essai" ? O_ESSAI : c == "courant" ? O_COURANT : c == "marche" ? O_MARCHE : c == "enlair" ? O_ENLAIR
    : c == "inverser" ? O_INVERSER : c == "echelle" ? O_ECHELLE : c == "horloge" ? O_HORLOGE : c == "usine" ? O_USINE : c == "fige" ? O_FIGER : c == "muet" ? O_MUET : RIEN;
  int l = (int)param("l", 0, NLEG - 1), j = (int)param("j", 0, NJOINT - 1), al = (int)param("v", 0, 1); float d = param("d", -5, 5), v = param("v", -500, 500);
  if ((o == O_INVERSER || o == O_ECHELLE) && (!web.hasArg("j") || !web.hasArg(o == O_INVERSER ? "l" : "v"))) o = RIEN;   // jamais un servo par defaut
  portENTER_CRITICAL(&verrou);
  if (o != RIEN) { cde.ordre = o; cde.ordreL = l; cde.ordreJ = j; cde.ordreV = v; }
  if (c == "trim") { cde.trimL = l; cde.trimJ = j; cde.trimD = d; }
  if (c == "zero") { cde.trimL = l; cde.trimJ = j; cde.trimD = TRIM_ZERO; }
  if (c == "allure") cde.allure = al;
  portEXIT_CRITICAL(&verrou); delay(40); repond();
}
static void tacheWeb(void*) { for (;;) { web.handleClient(); vTaskDelay(2); } }
// Arret a part, sur le port 81 : la seule arrivee d'une connexion coupe les moteurs, sans attendre la requete.
// Le serveur web ci-dessus peut rester 5 s sur un client muet ; cette tache ne l'attend pas.
static void guetteArret() {
  WiFiClient cl = serveurArret.available(); if (!cl) return;
  digitalWrite(PIN_OE, HIGH); stopImmediat = true;
  cl.print("HTTP/1.1 204 No Content\r\nAccess-Control-Allow-Origin: *\r\nConnection: close\r\n\r\n"); cl.stop();
}
static void tacheArret(void*) { for (;;) { guetteArret(); vTaskDelay(5); } }

void setup() {
  tenirCoupe(LOW);                                                  // avant tout le reste : retient la coupure automatique (1 s au plus tot)
  digitalWrite(PIN_OE, HIGH); pinMode(PIN_OE, OUTPUT);
  for (int p : { PIN_LED_G, PIN_LED_D }) pinMode(p, OUTPUT);
  for (uint8_t v : VOIE_DIRECTE) { ledcSetup(canalLedc(v), 50, 16); ledcAttachPin(v - 100, canalLedc(v)); ledcWrite(canalLedc(v), 0); }
  Serial.begin(115200); Wire.begin(PIN_SDA, PIN_SCL, 400000); Wire.setTimeOut(8);
  couper(); pcaInit(); prefs.begin("scarabee");
  if (const char* anormal = redemarrageAnormal()) eteindre(anormal);  // la suite ne sert que si la coupure n'agit pas
  else { finPrecedente = prefs.getString("fin", ""); if (finPrecedente.length()) prefs.putString("fin", ""); }
  mpuOk = ecrit1(ADR_MPU, 0x6B, 0x01) && ecrit1(ADR_MPU, 0x1A, 0x04);
  inaOk = inaInit(); erreursI2C = 0; vbat = 0; if (inaOk) lireCourant(vbat);
  if (inaOk && vbat > VBAT_INTERDITE) {                             // LiPo monte par erreur : confirme en 0,1 s, coupe avant de lancer le Wi-Fi
    bool haute = true; float v = 0; for (int i = 0; i < 5 && haute; i++) { delay(20); haute = lireCourant(v) && v > VBAT_INTERDITE; }
    if (haute) { maintenant = millis(); eteindre(TENSION_INTERDITE); }
  }
  chargeReglages(); publie();
  String mdp = prefs.getString("mdp", "");
  WiFi.mode(WIFI_AP);                                               // la radio active fournit un vrai alea
  if (mdp.length() < 12) { mdp = ""; const char* a = "abcdefghjkmnpqrstuvwxyz23456789"; for (int i = 0; i < 12; i++) mdp += a[esp_random() % 31]; prefs.putString("mdp", mdp); }
  WiFi.softAP("Scarabee", mdp.c_str(), 6, 0, 2);
  Serial.printf("\nScarabee, firmware " VERSION_FIRMWARE "\nWi-Fi : Scarabee   mot de passe : %s   page : http://192.168.4.1\nMPU6050 %s, capteur de courant %s\n", mdp.c_str(), mpuOk ? "ok" : "ABSENT", inaOk ? "ok" : "ABSENT");
  web.on("/", HTTP_GET, [] { web.send_P(200, "text/html; charset=utf-8", PAGE); });
  web.on("/v", HTTP_GET, routeVitesse); web.on("/r", HTTP_GET, routeReglages); web.on("/n", HTTP_GET, routeNiveau); web.on("/o", HTTP_POST, routeOrdre); web.begin(); serveurArret.begin(); serveurArret.setNoDelay(true);
  // Le coeur Arduino surveille aussi la tache de repos du coeur 0 : un Wi-Fi charge la prive de temps et aurait redemarre le robot en pleine marche.
  // Seule la tache de commande est surveillee. 3 s : plus long que les pires ecritures en memoire flash.
  disableCore0WDT(); esp_task_wdt_init(3, true);
  xTaskCreatePinnedToCore(tacheCommande, "commande", 6144, NULL, 10, NULL, 1);
  xTaskCreatePinnedToCore(tacheWeb, "web", 8192, NULL, 2, NULL, 0);
  xTaskCreatePinnedToCore(tacheArret, "arret", 4096, NULL, 4, NULL, 0);
}
void loop() { vTaskDelay(portMAX_DELAY); }
