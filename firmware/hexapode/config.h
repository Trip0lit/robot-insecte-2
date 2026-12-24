// Configuration du scarabee hexapode. Geometrie identique a specs/spec.md.
//
// Cablage : specs/electronique.md (interrupteur Pololu 2808 + capteur DFRobot SEN0291).
// GPIO23 tient la broche OFF du 2808 : BAS = reste allume, HAUT = tout couper, EN L'AIR = tout est cense se couper seul.
//
// Robot ferme, la prise USB est hors d'atteinte. Tout ce qui se regle apres le montage se fait donc depuis la page et reste
// en memoire : decalages, sens, echelle, horloge du PCA9685, seuils de courant. Ici : les valeurs d'usine et leurs bornes.
#pragma once
#include <stdint.h>
#define VERSION_FIRMWARE "v6.3"

// ---------- Geometrie (mm). X avant, Y gauche, Z haut, Z = 0 sur l'axe des femurs
constexpr float COXA = 31.0f, FEMUR = 35.0f, TIBIA = 60.0f;
constexpr float HIP_X = 48.0f, HIP_Y = 38.0f;
constexpr float H_DEBOUT = 40.0f;   // axe femur au-dessus du centre du pied (sphere R5 : sol 5 mm plus bas), debout
constexpr float H_VENTRE = 26.0f;   // ventre pose
constexpr float R_DEBOUT = 52.0f;   // rayon pied / axe de hanche, debout (couples calcules a 830 g, cas le plus severe)
constexpr float R_VENTRE = 63.0f;   // rayon pied, ventre pose
constexpr float DECOLLE = 2.0f;     // ventre pose, a l'armement : pieds a cette hauteur du sol, donc sans charge

enum Leg { AVG, MIG, ARG, AVD, MID, ARD, NLEG };          // avant/milieu/arriere, gauche/droite
enum Joint { HANCHE, FEM, GENOU, NJOINT };
constexpr float LEG_X[NLEG]    = { HIP_X, 0, -HIP_X, HIP_X, 0, -HIP_X };
constexpr float LEG_SIDE[NLEG] = { 1, 1, 1, -1, -1, -1 };
constexpr float LEG_YAW0[NLEG] = { 45, 0, -45, 45, 0, -45 };   // lacet neutre, + vers l'avant

// ---------- Butees articulaires logicielles (degres)
constexpr float YAW_MIN[NLEG] = { 22, -17, -65, 22, -17, -65 };
constexpr float YAW_MAX[NLEG] = { 65,  17, -22, 65,  17, -22 };
constexpr float FEM_MIN = -20, FEM_MAX = 70;
constexpr float KNEE_MIN = -142, KNEE_MAX = -80;               // tibia relatif au femur
// Butee couplee mesuree sur le modele : femur bas et genou tres plie, le tibia touche la coxa.
constexpr float KNEE_COUPLE_0 = -135.0f, KNEE_COUPLE_PENTE = -0.3f;

// ---------- Marche
constexpr float FOULEE_MAX = 31.0f;      // deplacement du pied pendant l'appui
// Part de la foulee dirigee vers l'axe de hanche : c'est elle qui charge genou et femur.
// [allure][patte de coin, patte du milieu]. Allure lente : marge de couple >= 1,5 a 830 g dans le cas le plus severe.
// Allure rapide (tripode) : 1,28 seulement dans ce cas. Elle reste verrouillee. Ne passer a 1 qu'apres avoir MESURE,
// a 6 V avec un bras de 10 cm, au moins 1,85 kg.cm tenus par un MG90S et 2,5 kg.cm par un MG92B.
#define ALLURE_RAPIDE 0
constexpr float FOULEE_RAD_MAX[2][2] = { { 16.0f, 7.0f }, { 18.0f, 18.0f } };
constexpr float LEVER = 13.0f, ECART_LEVER = 12.0f;
constexpr float T_CYCLE_TRIPODE = 1.1f, T_CYCLE_RIPPLE = 2.6f;
constexpr float APPUI_TRIPODE = 0.56f, APPUI_RIPPLE = 0.84f;   // part du cycle au sol ; > 5/6 : une seule patte en l'air a la fois
// Lever et coucher : une patte a la fois, corps droit (se pencher chargeait davantage les femurs du milieu).
constexpr uint8_t ORDRE_LEVER[6] = { 0, 5, 2, 3, 1, 4 };
constexpr float T_POSE = 0.2f, T_PAS = 0.5f;                   // s : pied repose avant que le suivant se leve ; duree d'un pas
constexpr float ACC_LIN = 80.0f, ACC_ROT = 1.0f;               // mm/s2, rad/s2
constexpr float VIT_ART_MAX = 300.0f;    // deg/s, limiteur final sur chaque articulation

// ---------- Servos
constexpr float US_CENTRE = 1500;
constexpr float US_PAR_DEG = 10.0f, US_PAR_DEG_MIN = 8.0f, US_PAR_DEG_MAX = 12.0f;   // usine, bornes du reglage fait depuis la page (un par modele de servo)
constexpr float LEVIER_MM = 100.0f, COURSE_ECHELLE = 30.0f;    // reglage de l'echelle : crochet du levier, course commandee en degres (-15 a +15)
constexpr float PCA_MHZ = 25.0f, PCA_MHZ_MIN = 23.0f, PCA_MHZ_MAX = 27.0f, PCA_MHZ_PAS = 0.25f;   // horloge reelle du PCA9685, selon l'exemplaire : n'agit pas sur les 2 voies directes
constexpr uint16_t US_MIN = 700, US_MAX = 2300;
constexpr float TRIM_MAX = 15.0f, TRIM_ZERO = 99.0f;           // degres ; 99 : ordre « remettre ce decalage a 0 »
constexpr float TRIM_DEBOUT = 0.5f;                            // robot debout : mise a niveau des pieds, par demi-degre au plus (0,2 mm au pied)
constexpr float NIVEAU_MAX = 3.0f;                             // cumul par patte : 6 appuis, 1,1 mm. Au-dela, c'est le neutre qui est faux
constexpr float DEMI_CRAN = 8.6f;                              // demi-cran d'un palonnier a 21 dents, degres
constexpr float MONTAGE_FEM = 25.0f, MONTAGE_GENOU = -111.0f;  // angle articulaire a 1500 us
// Les 6 femurs sont des MG92B, les 12 autres des MG90S : meme commande.
// Voie de chaque servo : 0..15 = PCA9685, 100 + GPIO = sortie directe ESP32. Les deux genoux les plus loin de la carte
// (avant droite, arriere droite) sont sur l'ESP32, par des rallonges coupees.
constexpr uint8_t VOIE_DIRECTE[2] = { 125, 126 };
constexpr uint8_t VOIE[NLEG][NJOINT] = {
  { 2, 3, 4 }, { 8, 9, 10 }, { 11, 12, 13 }, { 0, 1, 125 }, { 5, 6, 7 }, { 14, 15, 126 } };
// Sens : +1 si une impulsion plus longue augmente l'angle. Deduit du modele (cote de l'axe de chaque servo) en supposant
// qu'une impulsion plus longue tourne en sens antihoraire vu cote axe : A CONFIRMER au test de sens, servo par servo.
// Valeurs d'usine : un sens faux s'inverse depuis la page.
constexpr int8_t SENS_USINE[NLEG][NJOINT] = {
  { 1, 1, -1 }, { 1, 1, -1 }, { 1, 1, -1 }, { -1, -1, 1 }, { -1, -1, 1 }, { -1, -1, 1 } };

// ---------- Brochage ESP32
constexpr int PIN_SDA = 21, PIN_SCL = 22;
constexpr int PIN_OE = 27;        // PCA9685 /OE : haut = 16 servos sans impulsion
constexpr int PIN_LED_G = 32, PIN_LED_D = 33;
// Broche OFF du Pololu 2808, par 330 ohms, avec 22 k vers VOUT et 470 uF vers la masse. Les 330 ohms limitent le courant que le condensateur renvoie dans la broche. BAS : allume. HAUT : tout coupe, ESP32 compris.
// Broche en l'air (ESP32 alimente mais fige, bloque au demarrage ou en cours de redemarrage) : le condensateur se charge et
// tout est cense se couper seul en 2 s environ (calcule : 1,4 a 6 s). NON GARANTI si seul le fil VIN de l'ESP32 est debranche :
// la broche d'une puce eteinte peut retenir OFF. Essai dans la notice ; la bascule rouge est le seul arret d'urgence. Commande faible (5 mA) : le condensateur se charge en 0,1 s sans forcer la broche.
constexpr int PIN_COUPE = 23;
constexpr uint8_t ADR_PCA = 0x40, ADR_MPU = 0x68, ADR_INA = 0x41;   // SEN0291 : interrupteurs A0 = 1, A1 = 0, sinon conflit avec 0x40

// ---------- Batterie LiFePO4 2S (V, mesures sous charge)
constexpr float VBAT_ARMER_MIN = 6.30f, VBAT_ARMER_MAX = 6.80f;   // au-dela : charge de surface (les servos sont relies directement a la batterie), ou pack LiPo monte par erreur
constexpr float VBAT_INTERDITE = 7.30f;          // plus de 0,2 s : aucun pack LiFePO4 2S au repos, tout est coupe
constexpr uint32_t INTERDITE_MS = 200;           // filtre contre les parasites : dix mesures de suite, sur la tension brute et non lissee
constexpr float VBAT_PRESENTE = 3.0f;            // en dessous : bascule rouge sur arret, l'ESP32 vit sur l'USB
constexpr float VBAT_EXTINCTION = 6.00f;         // moteurs coupes : en dessous, on eteint tout pour epargner la batterie
constexpr float VBAT_ALERTE = 6.10f, VBAT_COUPURE = 5.80f, VBAT_CRITIQUE = 5.50f;

// ---------- Surveillance
constexpr uint32_t LIAISON_ARRET_MS = 600;       // sans ordre : arret de la marche
constexpr uint32_t LIAISON_COUCHER_MS = 10000;   // sans ordre : pose le ventre et coupe
constexpr uint32_t VEILLE_MS = 120000;           // debout ou alimente sans bouger : se couche, puis coupe
constexpr uint32_t CENTRAGE_MS = 60000, CENTRAGE_MAX_MS = 300000;   // sans appui ; duree totale
constexpr uint32_t CONTROLE_POSE_MS = 3500;   // duree d'une pose de controle du courant
constexpr float CONTROLE_S = 20;                 // s de marche cumulee sans pose : arret de controle force, puis reprise
constexpr float CHAUFFE_MAX = 180, CHAUFFE_REPRISE = 60;            // s de marche cumulee : repos force ; reprise permise
constexpr uint32_t EXTINCTION_MS = 600000;       // moteurs coupes et aucun ordre : tout s'eteint
constexpr float INCLINAISON_MAX = 35.0f;         // degres
constexpr uint32_t INCLINAISON_MS = 300;

// ---------- Courant (SEN0291 = INA219). Seuils ESTIMES. Trois se reglent depuis la page, a partir du courant lu, et restent bornes :
//   ventre pose (et centrage) : lu + 0,35 A, de 0,65 a 0,90 A, refuse au-dessus de 0,55 A lu : jamais plus haut que l'usine
//   debout immobile           : lu + 0,35 A, de 0,65 a 1,70 A
//   marche                    : plus forte moyenne vue en 20 s de marche + 0,50 A, de 1,50 a 3,00 A
constexpr float SHUNT_OHM = 0.010f;              // SEN0291 : 10 milliohms (R010 ecrit sur la grosse resistance)
constexpr float I_REPOS_MAX = 0.60f;             // A, impulsions coupees depuis 1,5 s (attendu ~0,2) : au-dela, extinction
constexpr float I_VENTRE_MAX = 0.90f;            // usine. Centrage, ventre pose : pieds sans charge (attendu 0,3 a 0,4). Un servo bloque ajoute 0,7 a 1,2
constexpr float I_VENTRE_LU_MAX = 0.55f;         // au-dela, ce n'est plus un robot au repos : reglage refuse, un servo force. + I_MARGE = I_VENTRE_MAX
constexpr float I_STATIQUE_MAX = 1.70f;          // debout immobile (attendu ~1,1) : usine, et plafond du reglage
constexpr float I_MARGE = 0.35f;                 // moitie de ce qu'ajoute un MG90S bloque
constexpr float I_DEBOUT_MIN = 0.30f;            // debout au sol, lire moins n'est pas plausible : capteur contourne ou faux, le robot se couche
constexpr float I_VIF_MIN = 0.05f;               // essai pattes en l'air : l'ESP32 seul tire deja plus (attendu 0,1 a 0,2)
constexpr float I_MARCHE_MAX = 3.00f;            // moyenne sur ~2 s en marche (attendu ~2 a 2,5) : usine, et plafond du reglage. Lever et coucher : toujours cette valeur
constexpr float I_MARCHE_MIN = 1.50f, I_MARGE_MARCHE = 0.50f, MARCHE_VUE_S = 20;
constexpr float I_DOUTE = 0.25f, DOUTE_S = 2;     // en marche, a moins de 0,25 A du seuil pendant 2 s : arret de controle tout de suite, sans attendre CONTROLE_S
constexpr float I_CRETE_MAX = 7.80f;             // plus de 0,2 s : court-circuit ou plusieurs servos bloques. Pleine echelle 16 A ; module donne pour 8 A
constexpr uint32_t I_STATIQUE_MS = 2000, I_CRETE_MS = 200, I_REPOS_MS = 1500, I_POSE_MS = 2500, I_VU_MS = 1500;   // I_POSE : immobile depuis ce temps, la mesure est stable. I_VU : premiere lecture une fois debout

constexpr uint32_t ESSAI_MUET_MS = 10000;         // essai « carte muette » : encore allume apres ce temps, la coupure automatique n'a pas agi
constexpr uint32_t PERIODE_MS = 20;              // boucle de commande a 50 Hz
