# Robot scarabée hexapode : spécification d'interface

Repère robot : X avant, Y gauche, Z haut. Origine au centre du châssis, **Z = 0 sur l'axe des fémurs**.
Pour la CAO (avant vers -Y) : `X_cao = Y_robot`, `Y_cao = -X_robot`, `Z_cao = Z_robot`. Cotes en mm.
Les calculs sont dans `calculs.py` (résultats : `calculs_sortie.txt`).
**Textes revus le 24/12/2026 pour la version 6.3 du modèle 3D**, après deux audits externes : montable par un débutant, sans carte à fabriquer. Les raisons et l'implantation électrique sont dans `sans_outils_v4.md`.
Quand la CAO a changé un détail de pièce depuis (pivots, visserie), **le modèle fait foi**.

## 1. Architecture retenue

- 6 pattes × 3 DDL = **18 servos micro** : 12 × MG90S (hanches, genoux) + **6 × MG92B (tous les fémurs)**. Le MG92B est 2 à 3 mm plus haut, le reste de l'enveloppe est commun.
- Variante moins chère, non retenue ici : 2 MG92B seulement (fémurs du milieu). Elle ne tient le critère que sous 790 g, corps penché pour se lever.
- Rejetés par le calcul : 18 × MG90S (fémur milieu sans marge) ; servos standard MG996R (2 kg de robot).
- Chaque articulation est tenue **des deux côtés** : palonnier d'un côté, palier sur axe M3 de l'autre (bague imprimée, ou roulement F683ZZ en option, même logement).
- Châssis sandwich : plaque haute + plaque basse. Le servo de hanche est **dans la coxa** et tourne avec la patte ; son palonnier est pris dans la plaque haute, son pivot arrière tourne dans la plaque basse. Le centre reste libre pour la batterie.
- Mandibules fixes, décoratives, bouts arrondis R ≥ 3, sans actionneur.

Critère : marge **≥ 1,5** dans le cas le plus sévère : **plafond de 830 g**, centre de gravité décalé de ±10/±6 mm, toutes directions et rotations, effort latéral 15 %, facteur dynamique 1,3, poids de la patte non déduit. Couple retenu = chiffre vendeur −30 %.

**Ce tableau suppose six pieds parfaitement à niveau.** Hauteurs inégales : tableau suivant.

| Articulation (servo, couple retenu) | Marche à 830 g, sévère | Marche à 825 g, nominal |
|---|---|---|
| Fémur avant/arrière (MG92B, 2,38 kg·cm) | 0,82 kg·cm → 2,22 | 2,48 |
| Fémur milieu (MG92B) | 0,92 → 1,98 | 2,19 |
| Genou avant/arrière (MG90S, 1,54) | 0,58 → 2,05 | 2,07 |
| **Genou milieu** (MG90S) | 0,65 → **1,84** | 1,85 |
| Hanche (MG90S) | 0,40 → 2,93 | 2,95 |
| Se lever, se coucher (**corps droit**) | **1,67** | 1,82 |
| Allure rapide (tripode) | **1,28 : non tenu** | 1,28 : non tenu |
| Pied qui accroche, frottement 0,5 | **0,93 : non tenu** (1,21 sans le facteur 1,3) | — |

**Hauteurs de pied réelles** (`appuis.py`, 830 g, 6 V aux servos, 1500 tirages au hasard ; médiane / 5 % des tirages sont pires / le pire) :

| État | Se lever | Ramener les pattes | Marcher |
|---|---|---|---|
| Version 5 : patin plein, pieds non réglés (±1,1 mm) | 1,37 / 1,14 / 1,05 | 1,57 / 1,13 / 1,07 | 1,71 / 1,37 / 1,11 |
| Version 6.3, **réglage des pieds oublié** | 1,83 / 1,32 / 1,09 | 1,89 / 1,24 / 1,08 | 2,15 / 1,58 / 1,24 |
| **Version 6.3 : patin à anneau, pieds réglés (±0,4 mm)** | 2,51 / 2,09 / 1,77 | 2,06 / **1,59** / 1,35 | 2,51 / 2,03 / 1,65 |

Le critère retenu est 95 % des tirages au-dessus de 1,5 : tenu une fois les pieds réglés. L'appui sur 3 pattes seulement passe de 39 % des tirages de marche à 0 %. La raideur du patin (3,7 N/mm ; 2,4 pour la patte entière) est calculée, pas mesurée. Avec un PETG plus souple ou plus ferme (2,6 à 4,8 N/mm), la valeur la plus basse à 5 % va de 1,54 à 1,59.

- **Tolérance de masse** : le critère 1,5 est encore tenu à 920 g (1,66 en marche, 1,51 au lever). Le plafond reste à 830 g.
- **Une seule allure livrée** : une patte à la fois, **12 mm/s**, foulée avant 25 mm. L'allure rapide est verrouillée dans le firmware ; il faudrait mesurer 1,85 kg·cm sur un MG90S et 2,5 sur un MG92B.
- **Peu ou pas de réserve si un pied accroche, ou si les pieds ne sont pas à niveau** : le servo peut caler. Sol plat et lisse : jamais de tapis, de joint ni de seuil de porte.
- Aucun couple n'a été mesuré : essai d'un servo de chaque type **avant** d'imprimer les pattes en série.

## 2. Servo micro (enveloppe commune MG90S / MG92B)

Origine : dessous du boîtier = 0, axe du servo vers le haut.

- Boîtier **22,8 × 12,2 × 22,7** (poche 23,2 × 12,5 ; le MG92B est 2 à 3 mm plus haut). Oreilles : longueur totale 32,4, épaisseur 2,5, **dessous vers 17,5**, 2 trous Ø2 à l'entraxe 28.
- **La hauteur des oreilles varie d'un lot à l'autre (16 à 19).** Mettre un paramètre `tab_z` (17,5), des plots 1,5 mm trop bas et des cales imprimées de 0,5 et 1 mm. Le servo se cale toujours sur le fond de sa cage.
- Axe de sortie sur la ligne médiane, à **5,5 du centre du boîtier** : 5,9 du bout proche, 16,9 du bout éloigné. Bout des oreilles à 10,7 et 21,7 de l'axe.
- Bossage Ø11,8 jusqu'à 27 ; cannelures jusqu'à 29.
- **Palonnier : le simple bras plastique fourni**, noyé dans la pièce menée. Empreinte : moyeu Ø7,4 traversant, bras de 18 de long depuis l'axe, largeur 5,8 au moyeu et 4,4 au bout, profondeur 1,8, 2 vis autoformeuses **M2×5** dans les trous du bras (une M2×6 dépasse de 2,5 et touche le haut du bossage du servo). Trou d'accès à la vis d'axe Ø5. Paramètre CAO pour ces cotes : elles se mesurent sur le lot reçu.
- **Face interne de la pièce menée : +29,5** (param. `horn_z` ; **+2,5 pour les 6 fémurs MG92B**).
- Le câble (fiche 8 × 2,6 × 14) sort en bas du petit côté proche de l'axe : dégagement 5 × 4. **Hauteur de sortie jamais confirmée** : à mesurer sur le premier servo ; trou jusqu'à 8 mm.

## 3. Pivot arrière (18 fois)

> **Périmé : le modèle 3D fait foi.** Gardé pour l'historique des cotes.

**Remplacé dans la CAO par un moyeu imprimé** Ø9,4 à écrou frein M3 prisonnier, serré par une vis M3×8 bombée : ni rondelle, ni clé, ni vis fraisée. Les cotes ci-dessous sont celles de la v3, gardées pour l'écart de 33,0 entre pièces menées.

- La cage du servo a un fond de **2,5** (de −2,5 à 0). Une vis M3×12 à tête fraisée y est montée **de l'intérieur**, dans l'axe exact de sortie, avant le servo.
- La pièce en face porte une **bague à collerette imprimée** (PETG ou nylon, Ø int. 3,15, Ø ext. 7, longueur 3, collerette Ø8,1 × 0,7, graissée au PTFE). Le roulement **F683ZZ** a la même forme et la remplace si le budget le permet : logement Ø7,1 profondeur 2,3 plus lamage de collerette ; face interne à **−3,5** (1 mm de rondelles pour le jeu axial), écrou frein M3 à l'extérieur.
- Écart intérieur entre les deux pièces menées : **33,0** (de −3,5 à +29,5).

## 4. Patte (identique ×6, versions gauche/droite en miroir)

> **Construction périmée** (entretoise, vis M2,5, cages) **: le modèle 3D fait foi.** Longueurs, implantation et angles restent justes.

`r` = distance à l'axe de hanche (vertical) dans le plan de la patte.

| Cote | Valeur |
|---|---|
| Coxa : axe hanche → axe fémur | **31** |
| Fémur : axe fémur → axe genou | **35** |
| Tibia : axe genou → centre du pied | **60** |
| Largeur hors tout au fémur | 40 (2 flasques de 3,5), centrée sur le plan de la patte à ±1 |

- **Servo A (hanche)** : axe vertical, arbre en haut, boîtier vers l'extérieur (r de −5,9 à +16,9 ; oreilles −10,7 à +21,7). Dessous du boîtier à **Z = −17**, face interne de la plaque haute à **Z = +12,5**.
- **Servo B (fémur)** : axe horizontal à r = 31, Z = 0. Grand côté vertical, bout de l'axe **en haut**, boîtier vers le bas (oreilles de Z = +10,7 à −21,7). Cage : r de 22,8 à 39,2, Z de −23,3 à +12,2. Palonnier du même côté que celui du genou.
- **Coxa** = une pièce qui tient A et B.
- **Fémur** = **2 pièces** : flasque palonnier + flasque roulement, assemblées par une entretoise située entre 14 et 19 de l'axe fémur (épaisseur ≤ 5), 2 vis M2,5 ou M3 et écrous. Une pièce fermée ne pourrait pas être montée sur les servos.
- **Servo D (genou)** dans le tibia : axe au genou, boîtier le long du tibia vers le pied (jusqu'à 21,7). Cage ≤ ±8,2 dans le plan de la patte, puis tibia ≤ ±5.
- Pied : patin en PETG à **anneau symétrique** (épaisseur 0,84, demi-largeur 16, largeur 9), même rayon de 5 au sol. La semelle monte **tout droit** de 0,8 mm sous 3 N, puis bute à 0,9 mm. Un T pris dans la semelle l'arrête aussi à l'ouverture et sur les côtés, à 0,5 mm. Tenu par **une vis M2×8, sans colle**. **Pas de pied rigide** : les calculs d'appui reposent sur cette souplesse. Résistance calculée, pour 3 visé : 3,3 en appui, 8,5 en butée sous 16,4 N et 3 N de côté, 12,6 en traction de 6 N et 3 N de côté.
  - **Erreur de la version 6.2, corrigée** : ce document affirmait que les six lames en C glissaient « dans le même sens, donc sans forcer sur les hanches ». C'était faux : celles des quatre pattes d'angle étaient à ±45°, et toutes poussaient dans le sens de rotation de leur hanche. L'anneau symétrique supprime cette poussée.
- Fixation des servos : 2 vis M2×8 autoformeuses dans **Ø1,6 à 1,7** (1,65 dans le modèle).

### Implantation et angles

Hanches (robot) : **avant X = +48, milieu X = 0, arrière X = −48 ; Y = ±38.**
Lacet : 0° = latéral, positif vers l'avant. Fémur : 0° = horizontal, positif vers le haut. Genou relatif : tibia − fémur.

| | Neutre debout | Butée logicielle | À garantir sans contact |
|---|---|---|---|
| Lacet avant | +45 | +22 … +65 | +20 … +68 |
| Lacet milieu | 0 | −17 … +17 | −19 … +19 |
| Lacet arrière | −45 | −65 … −22 | −68 … −20 |
| Fémur | +33,8 | −20 … +70 | −25 … +73 |
| Genou relatif | −131,5 | **max(−142 ; −135 − 0,3 × fémur)** … −80 | −144 … −75, sauf fémur bas (contact tibia/coxa mesuré : −131 à fémur −20) |

- Debout : axe fémur à **+40 au-dessus du centre du pied**, pied à **r = 52,0**, tibia presque vertical (−98°).
- Ventre au sol : pied à r = 63, fémur +64,4°, tibia −74° absolu. Les pieds touchent à peine à l'armement (2 mm au-dessus), puis portent un par un.
- Marche : foulée avant 25, lever 13 avec le pied écarté de 12 vers l'extérieur (sinon la cage du genou touche celle du fémur). Angles atteints : lacet 28…62, fémur 29…62, genou −141…−123.
- Jeu calculé entre pattes voisines au neutre : 30 ; pire cas dans les butées (milieu +17, avant +22) : environ 7.
- Encombrement debout : largeur 214, pieds avant/arrière à X = ±90.

## 5. Châssis et coque

- **Plaque haute** : 3 mm, Z +12,5 à +15,5. **Plaque basse** : 2,4 mm, Z −22,9 à −20,5, épaissie à 3 mm sous les hanches avant. Écart 33. Parois : 3 depuis la version 6.3. Contour ≤ **118 (X) × 96 (Y)**, une seule pièce, 8 colonnes imprimées Ø 8 (vis M3 autoformeuses, sans écrou, posées une seule fois) hors du balayage des hanches (rayon 15 autour de chaque axe côté intérieur).
- Volume libre entre plaques : **|Y| ≤ 23**, |X| ≤ 58, Z de −20,5 à +12,5.
- Coque libre, à l'échelle de l'image : corps + tête ≤ 160 (X de −76 à +84), largeur ≤ 90, bout des mandibules ≤ X = +148. **Longueur hors tout visée 215 à 235, minimum 200.**
- La coque au-dessus des pattes reste au-dessus de Z = +16. Patte avant à +65° : garder |Y| < 24 pour X > 70.
- Coque rehaussée de 4 mm (v6.3) : arête à Z = +60 pour les élytres, +64 pour le pronotum. Jeux calculés : 3,0 mm entre les fiches de l'ESP32 et les élytres (1,3 avant), 1,2 mm autour de la borne W4 (0,4 avant), 6 mm au-dessus d'elle, 4,7 mm sous le module de l'ESP32 et 7,9 mm sous le reste de la carte (2,7 et 5,9 avant).
- Élytres amovibles (**2 vis M3×8** latérales, l'avant glissé sous le pronotum) : accès aux cartes. Le pygidium tient par 2 vis M3×12 dans des **écrous frein prisonniers** (v6.3). Fentes d'aération au-dessus des cartes.
- Pas d'interstice qui se referme entre 4 et 25 à portée de doigt sur la coque ; bords arrondis R ≥ 1 entre fémur et coxa.

## 6. Composants internes

> **Positions périmées par endroits : le modèle 3D fait foi.** Les enveloppes des composants restent justes.

| Élément | Enveloppe L×l×h | Masse | Position (robot) |
|---|---|---|---|
| Batterie LiFePO4 2S 6,6 V **1100 mAh MaxPro, 90,5 × 34,3 × 15,8** | baie 108 × 46, **16 mm d'épaisseur au plus**, 4 cales imprimées | 88 | entre plaques, X −54…+54, Z −20,5…−4,5 (collier du porte-fusible à −2,9) ; glisse **par l'arrière**, porte à 2 vis M3×12 dans des écrous frein, sangle velcro |
| ESP32 WROOM-32, **30 broches, 4 trous Ø3 à 47 × 23,4** | 51,5 × 28,3 | 10 | plaque haute, X −54…+1, Y −29…−1, USB vers l'arrière, **retournée** sur plots de 8,5, condensateur 470 µF couché au dos |
| PCA9685 (un seul) | 62,5 × 25,5 × 26 (fiches comprises) | 9 | plaque haute, X −56…+7, Y +2…+28, trous Ø2,7 entraxes 55,9 × 19 |
| MPU6050 (GY-521), **sans barrette, fils soudés** | 21 × 16 × 4 | 2 | plaque haute, X +30, Y 0 |
| **Support puissance** imprimé : 3 bornes Wago 221-415, pont W2–W3, Pololu 2808, condensateur 470 µF Ø10 × 13 | 33 × 52 × 21 garni | ~30 | au-dessus de la plaque haute, centre X +37,2, Y 0, dessous Z +27, dessus ≤ +48, sur les 4 plots existants |
| **SEN0291** (capteur de courant) | 30 × 22 × 12 | 6 | sous la plaque haute, centre X +38, Y 0, Z +0,5…+12,5, 2 colliers |
| 4e borne Wago (W1, batterie +) | 30 × 18,6 × 8,5 | 4 | entre plaques, près du porte-fusible, 1 collier |
| Porte-fusible lame « mini » en ligne | 44 × 26 × 13 | 12 | sous la plaque haute, à l'arrière, dans son berceau, 2 colliers |
| **Bouton Départ** vert R1829G | trou 7,3, longueur 27 | 4 | milieu de la visière, axe Z = +17 |
| Interrupteur rouge, arrêt d'urgence, KCD1 | découpe **19,5 × 13**, profondeur 24 | 6 | dessus arrière de l'abdomen, atteignable sans passer la main entre les pattes |
| Condensateur 1000 µF 16 V | Ø10 × 20, 23 avec ses résistances | 2 | debout **à côté** du bornier du PCA9685, pattes vissées dedans, X −27, Y +8 |
| 2 LED ambre (yeux) | Ø5 | 1 | **facultatives, hors liste d'achats** |

- Passages de câbles dans la plaque haute : fenêtres **16 × 8** à (X +18, Y ±20), (X +40, Y ±14), (X −58, Y ±14 en encoche). Dans chaque coxa et fémur : guide ou trou 9 × 4 près de l'axe, boucle de mou à chaque articulation. Câbles de servo : longueurs minimales et 8 rallonges dans `electronique.md`, §3.
- La batterie se charge **hors du robot**.

## 7. Matières et masse

- Châssis, coxas, fémurs, tibias : PETG. Coque : PLA. **Parois et remplissage : ceux des fichiers 3mf** (3 parois et 15 % pour la plupart). Pièces ≤ 175 dans chaque direction.
- **Masse estimée : 825 g** (modèle 3D v6.3 et filament réel, dont 76 g estimés de fils et de petites pièces). **Plafond : 830 g.** Sans balance : additionner les grammages du logiciel de tranche et les masses des fiches ; la tolérance de 920 g couvre l'erreur.
- Centre de gravité à moins de 10 mm du centre du châssis en X (mandibules légères, creuses).

Les hauteurs « sol » sont celles du centre du pied (sphère R5) : le vrai sol est 5 mm plus bas (Z = −45 debout).

## 8. Budget

**381 € au prix probable (380,80) pour un budget de 382 €, 338 € au plus bas, 559 € au plus haut**, TTC, ports, outils et consommables compris, sans rien posséder (`nomenclature.csv`). Filament non compté. La cible de 350 € n'est pas tenue avec 6 MG92B aux prix relevés.

