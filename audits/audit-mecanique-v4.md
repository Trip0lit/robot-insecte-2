# Audit mécanique et constructibilité : robot scarabée, dossier v4

Auditeur indépendant, 24/12/2026 (UTC). Rien n'a été construit ni imprimé. Dossier et modèle non modifiés ; essais faits sur une copie de travail.
**[M]** mesuré sur le modèle, les 3MF ou le code exécuté ; **[C]** calculé ; **[E]** estimé. Un essai de résistance réussi reste une réussite estimée, pas une preuve.
Repères : pièces `*.part.txt` du modèle ; `config.h`, `README.md` du firmware ; `LISEZMOI.md` de l'impression.

## Verdict

**Oui, sous conditions.** Les pièces s'emboîtent, les outils existent et le budget est exact, mais **le gabarit de montage de droite est faux et doit être corrigé avant d'imprimer**, et sept points majeurs sont à régler, dont le porte-à-faux arrière des deux plaques.

Bilan : 1 bloquant, 8 majeurs (dont un ne se corrige pas par le dessin), 10 mineurs.

## 1. Bloquant

### B1. Le gabarit de patte D ne tient pas le genou : 3 genoux sur 18 articulations sans angle de montage

- Rotation libre du genou dans le gabarit [M] : **G ± 0,8° ; D plus de 40° dans les deux sens.** Fémur (± 0,7°) et coxa (± 0,8°) sont tenus des deux côtés.
- Cause : `gabarit_patte.part.txt` l.35. Les deux rives du genou sont dessinées à `+14` au lieu de `side * 14` ; à droite, elles tombent au-dessus du genou, à 14 mm du mauvais côté.
- **Le défaut est dans le fichier livré** `1-outils-montage.3mf` [M] : volumes 13 759 et 13 799 mm³ (ils devraient être égaux), une rive dépasse de la plaque sur 14,3 mm² et s'imprimerait dans le vide.
- Conséquence : le code suppose −111° à 1500 µs (`config.h`, `MONTAGE_GENOU`). Le genou droit serait calé à l'œil, et le réglage logiciel ne rattrape que 15°.
- Correction : écrire `center: [side * 14, …]` pour les deux rectangles de la l.35, puis refaire le 3MF. **Essayé sur une copie : D passe à ± 0,8°, volume 13 758 mm³** [M].

## 2. Majeurs

### M1. Plaques trop souples et trop faibles aux deux hanches arrière

Il n'y a aucune colonne derrière y = 24, alors que les hanches arrière sont à y = 48 (à l'avant, deux colonnes de plus à y = −56). Essais de l'auditeur, deux fois 830 g sur une patte, critère du projet 3 :

| Cas | Coefficient | Flèche |
|---|---|---|
| Plaque haute, patte du milieu, tout l'effort vertical | 3,23 | 1,2 mm |
| Plaque haute, patte avant, tout l'effort vertical | **1,83** | 1,1 mm |
| Plaque haute, patte arrière, tout l'effort vertical | **0,97** | 5,3 mm |
| Plaque haute, patte arrière, effort partagé avec la plaque basse | **1,60** | 2,8 mm |
| Plaque basse, patte arrière, effort partagé | **2,16** | 2,8 mm |

- Le partage à parts égales est une hypothèse [E] : le moyeu a 0,3 mm de jeu axial [M] avant que la plaque basse ne travaille.
- En marche normale, une patte porte 3,7 N avec le facteur 1,3 [C], contre 16,2 N à l'essai : pas de casse attendue sur sol plat. Le risque est une chute, un choc ou un appui de la main.
- **Tout remplir à 100 % ne corrige pas** : 1,59 au plus (résultat grossier).
- Piste essayée : un appui de colonne arrière vers (± 20 ; 53) fait passer le pire cas de 0,97 à 1,54 et la flèche de 5,3 à 0,6 mm. Il faut donc **deux colonnes arrière et une plaque épaissie autour**, puis refaire l'essai. Attention : la vis du pygidium passe déjà là, et la batterie sort entre x = ± 17,2.

### M2. Les gabarits de hanche ne se posent pas partout

- Milieu droite : le gabarit entre dans le plot de l'ESP32 en (−26 ; −5,5), sur 2,0 × 1,0 × 2,4 mm [M]. Il ne se pose pas.
- Milieu gauche et arrière gauche : il bute sous la carte PCA9685 (dessus du gabarit 19,1, dessous de la carte 18,9, sans compter les queues de soudure) [M]. Il ne sert donc que carte dévissée, alors que régler les décalages demande l'électronique branchée.
- Ailleurs, il donne le bon angle : 45, 0 et −45°, à ± 0,5° (patte) et ± 0,75° (gabarit) [M].
- Correction : couper le coin du gabarit 180° et l'amincir vers 1,8 mm, ou écrire « visser le PCA9685 et l'ESP32 après le réglage des hanches ».

### M3. La procédure de calage n'existe pas, et les documents se contredisent

- `README.md` §5 fait poser les palonniers sur le robot assemblé ; la CAO les visse d'abord sur les flasques et la plaque.
- Une cannelure de 21 dents tombe à 8,6° près au pire [C]. Le flasque palonnier porte **deux** palonniers qui doivent s'engager ensemble, pendant que le gabarit bloque la patte à 0,8° près. Sans tourner les axes des servos, il n'entre pas.
- Laisser les servos alimentés dans le gabarit les ferait forcer.
- Correction : écrire la séquence de la section 6, points 3 à 5. Le gabarit de patte se remet bien sur une patte montée, avec ou sans coque, sans toucher le châssis ni la patte voisine [M] : le réglage fin est possible.

### M4. Avant-trous de Ø 1,9 pour 88 vis M2 : prise non garantie

- Filet extérieur d'une M2 : 2,0 mm environ. À Ø 1,9 réel, il reste 0,05 mm de prise par côté [C]. La tenue compte sur un trou qui sort plus petit que dessiné.
- **Aggravant** : `LISEZMOI.md` fait augmenter de 0,1 la compensation des trous si le moyeu force. Elle agrandit aussi ces avant-trous, vers 2,0.
- La spec demandait Ø 1,7. Longueur en prise : 4,1 mm sous les oreilles de servo [C].
- Correction : Ø 1,6 à 1,7 dans coxa, tibia, plaque haute et support de puissance ; ajouter un avant-trou d'essai à la réglette. À défaut, essayer une vis dans la première coxa avant de lancer le reste.

### M5. 48 vis M2×5 nécessaires, 36 annoncées

`liste-achats.md` et `nomenclature.csv` disent 36. Le modèle en demande 48 [M] : 36 palonniers, 4 ESP32, 4 PCA9685, 2 MPU6050, 2 étage de puissance. Contenu du coffret jamais vérifié. Avec un coffret qui en contient moins, le montage s'arrête. Correction : écrire 48 M2×5 et 40 M2×8, et compter avant de commander.

### M6. Le port USB et le bouton EN sont inaccessibles robot fermé

- Fiche USB-C en place : elle traverse le pygidium, sa vis droite et la bascule rouge [M]. Boutons EN et BOOT sous la carte retournée, à 6,5 mm de la plaque.
- Or `SENS`, `US_PAR_DEG`, `PCA_MHZ` et les seuils de courant se corrigent dans `config.h`, donc par USB, **après** les premiers essais. `electronique.md` §7 demande aussi de refaire l'essai EN de temps en temps.
- Correction : tous les essais et la première marche **sans élytres ni pygidium**, bascule tenue à part ; pour l'essai EN, un fil Dupont de EN à la masse. Mieux : une ouverture dans le pygidium.

### M7. Hauteur de sortie du câble des servos jamais contrôlée

Le trou de 8,8 × 4,2 commence au ras du dessous du servo et finit à 4,2 mm [M]. Je n'ai trouvé aucune cote fiable de la sortie de câble des MG90S et MG92B, et le gabarit de contrôle ne la vérifie pas. Si le câble sort plus haut, **aucun des 18 servos ne descend au fond**. Correction : mesurer sur le premier servo reçu avant les plateaux 2 et 3, ou monter le trou à 8 mm par précaution, puis refaire les essais coxa et tibia.

### M8. Aucune réserve de couple si le sol n'est pas plat

Sur sol plat, le critère de 1,5 est tenu (section 4). Si le corps ne repose que sur 3 pattes (sol inégal, jeu des servos), la marge tombe à **0,94 en marche et 1,11 au lever** [C]. Un pied accroché donne 0,93 selon le dossier. Pas de correction simple : sol plat et lisse à imposer dans la notice, et mesurer le couple réel avant l'étape 2 (déjà prévu, bonne mesure).

## 3. Mineurs

| N° | Défaut | Preuve | Correction |
|---|---|---|---|
| m1 | Le pronotum touche la tête d'une vis M2×5 à chaque hanche avant | [M] 2,5 mm³ de recouvrement, sur 1,3 mm de haut | Encoche de 2 × 3 × 1,5 dans le bord |
| m2 | Pièces gauche et droite sans repère | [M] 3 + 3 coxas, tibias, flasques des deux types, en miroir, sans gravure | Graver G/D, ou trier sur le plateau et marquer |
| m3 | Place de la prise MPX serrée | [M] Derrière la batterie : 12,4 × 34 × 18 mm libres, pour MPX accouplée, prise JR et équilibrage coiffées. Cotes MPX non trouvées | Essayer avec la vraie batterie avant de coller la porte dans l'ordre de montage |
| m4 | Un genou à la limite avec un lot de câbles de 175 mm | [C] Milieu droite 173 mm, mou compris. Les autres passent avec les 4 rallonges ; tout passe à 250 mm | Une rallonge de plus si le lot est court |
| m5 | Moyeu juste au critère | [M] 2,93 sans l'appui de l'alésage, 3,72 avec ; vis d'acier non comptée | Aucune ; ne pas réduire ses parois |
| m6 | Fil Dupont dans une Wago | Borne donnée pour 0,14 mm² au moins en fil souple ; un fil Dupont est souvent plus fin [E] | Replier le brin en deux, tirer dessus |
| m7 | Leviers de W2 et W3 bloqués sous l'étage de puissance | [M] 0,3 mm au-dessus des bornes | Câbler et vérifier W2 et W3 avant de poser l'étage |
| m8 | Pièces fantômes dans les textes | Cavalier du e430, clé de 5,5 : cités dans `electronique.md` §6 et `sans_outils_v4.md` §7-8, n'existent pas | Remplacer par l'étiquette imprimée |
| m9 | Fournitures non listées | 18 étiquettes de fiches ; mousse « à récupérer » | Ruban de papier et stylo |
| m10 | Noms des broches de l'ESP32 cachés | Carte montée composants vers le bas | Donner un schéma vu de dessous |

## 4. Masse, couple, stabilité

**Masse : 785 g** [C] = 454 de pièces achetées dessinées + 258 imprimés (204 PETG, 48 PLA, 6 TPU, valeur de l'outil) + 73 non dessinés [E]. Le dossier annonce 771. Plafond de 830 g respecté.
Centre de gravité : 1,4 mm en avant du centre, 50 mm au-dessus du sol [C].

Méthode : poses du firmware rejouées (2 138), couple vendeur −30 %, facteur 1,3, frottement latéral 15 %, centre de gravité décalé de ± 10 et ± 6 mm.

| Marge minimale (critère 1,5) | 785 g | 830 g | Dossier, 830 g |
|---|---|---|---|
| Marche lente, sol plat (genou milieu) | **1,90** | **1,80** | 1,84 |
| Rotation sur place | 2,36 | 2,23 | — |
| Lever et coucher (fémur milieu) | **1,76** | **1,67** | 1,67 |
| Marche, 3 pattes portent | **0,94** | 0,89 | non calculé |
| Lever, 3 pattes portent | **1,11** | 1,05 | non calculé |

- Mes marges confirment celles du dossier sur sol plat. À la tension de crête annoncée (5,35 V), elles perdent environ 11 % [C] : 1,49 au lever à 830 g, au ras du critère.
- Stabilité avec cinq pattes au sol : 24 mm au moins en marche, 31 au lever, centre de gravité décalé compris [C].

## 5. Contrôlé sans défaut

- **Montage** [M] : moyeux, servos, flasques et pattes entrent dans l'ordre de la CAO sans contact parasite ; plaque basse montée par dessous avec les 6 pattes ; batterie qui entre et sort, 19 mm de haut disponibles pour 15,8 ; prise 8 × 2,6 dans tous les trous de 8,8 × 4,2 et 9 × 4.
- **Outils** [M] : tournevis libre sur toutes les vis de servo ; clé de 2,0 libre jusqu'aux vis du pygidium, avec un passage de Ø 6. Il faut une branche d'au moins 45 mm [C]. Bambu livre une clé de 2,0 avec ses imprimantes (extraits du wiki) ; sa longueur n'a pas été trouvée.
- **Écrous frein** : 4 mm de filet en prise, écrou bloqué en rotation (logement 5,7 sur plats, coins de l'écrou à 6 mm au moins) [C].
- **Collisions** [M] : 0 contact dans 713 poses du code (jeu minimal 0,59 mm, servo MG92B contre flasque), 0 dans 1 023 poses tirées sur toute la plage des butées, extrêmes compris. Avec 5° d'erreur de calage : 10 poses sur 370 touchent, surtout tibia contre coxa. Sans butées logicielles (700 à 2300 µs), toutes touchent : ne jamais commander un servo hors du firmware une fois monté.
- **Firmware** [M] : tests PC relancés, 43 056 poses et 247 contrôles passent. Canaux identiques au tableau de câblage. `SENS` cohérent avec le modèle, sous réserve de la convention des servos. Angles 25 / −111 / 45, 0, −45 identiques entre code, gabarit G et gabarits de hanche.
- **Impression** [M] : tous les plateaux tiennent dans 256 × 256 avec 10 mm de marge ; pièces étanches ; aucune île sans support hors le défaut B1. Quantités des 3MF conformes au modèle.
- **Résistance, essais du dossier relancés à deux fois 830 g, critère 3** : coxa 4,50 ; tibia 3,46 ; flasque palonnier 5,15 ; flasque roulement, pied accroché 4,86 (flèche 0,90 mm pour 1 admis).
- **Place des câbles** : environ 217 cm³ libres sous la coque [M].

## 6. Quantités et budget

| Article | Modèle [M] | Liste d'achats |
|---|---|---|
| M3×8 bombée | 36 | 36 |
| M3×12 bombée | 10 | 10 |
| Écrou frein M3 | 18 | 18 (lot de 60) |
| M2×8 | 40 | 40 |
| **M2×5** | **48** | **36 : faux** |
| Colliers | 5 dessinés + 1 | 6 à 15 |

Total recalculé : 340,72 + 41,26 = **381,98 €** [C]. L'addition du dossier est juste. Les prix, eux, n'ont pas pu être vérifiés.

## 7. Anciens défauts (audit v1)

| N° | État | Preuve |
|---|---|---|
| B1 trou de câble | **corrigé** | trous 8,8 × 4,2 [M] ; reste la hauteur de sortie (M7) |
| M1 pivots | **corrigé** | écrous prisonniers, vis par l'extérieur, montage balayé sans contact [M] ; l'ordre reste à écrire |
| M2 couple | **atténué** | 1,90 / 1,76 sur sol plat ; sous 1,2 sur trois pattes |
| M3 sens | **corrigé** | {1, 1, −1} à gauche, opposé à droite |
| M4 diode et fusible | **corrigé** | fusible bridé sous la plaque, diodes sur un support au-dessus |
| M5 ESP32 | **corrigé** | carte 30 broches retournée, plots de 6,5 mm |
| M6 réducteur MG92B | **corrigé** | 0,59 mm de jeu au pire [M] |
| M7 voie 15 | **corrigé** | alimentation soudée au bout opposé du PCA9685 |
| M8 visserie | **atténué** | M2×5 encore fausse (M5) |
| M9 budget | **corrigé** | 381,98 € pour 382 fixés |
| m1 plateaux | **corrigé** | lit de 256 connu |
| m2 câbles | **atténué** | 4 rallonges ; un genou à la limite à 175 mm |
| m3 butées | **corrigé** | butée couplée, 0 contact sur 1 023 poses |
| m4 entretoise souple | **corrigé** | 4,86 et 0,90 mm |
| m5 fond du tenon | **corrigé** | épaulement au contact |
| m6 bagues | **sans objet** | moyeux Ø 9,4 dans 9,7, avec réglette |
| m7 poches justes | **atténué** | mêmes jeux, gabarit de contrôle ajouté |
| m8 fenêtres masquées | **atténué** | toujours sous les cartes : passer les fiches avant de visser les cartes |
| m9 condensateur | **corrigé** | au bornier |
| m10 horloge | **corrigé** | `PCA_MHZ` |
| m11 servo de hanche | **non corrigé** | plaque haute à déposer ; écrit au README §7 |
| m12 prise MPX | **atténué** | 12,4 × 34 × 18 mm réservés, cotes de la prise inconnues |
| m13 spec divergente | **non corrigé** | spec : 4 parois, 40 %, avant-trous 1,7 ; modèle : 2 à 3 parois, 15 %, 1,9 |
| m14 sangle | **corrigé** | 16 mm pour une fente de 21 |

## 8. Ce que la notice doit préciser

1. Trier gauche et droite dès la sortie du plateau.
2. Essayer sur le premier servo : sortie du câble, cale, vis M2 dans l'avant-trou, trous du palonnier à 9 et 14 mm, écrou dans le moyeu.
3. Centrer les 18 servos à 1500 µs, **puis couper l'alimentation** avant de poser un palonnier.
4. Tourner chaque axe à la main, avec un palonnier de rechange, jusqu'à ce que les cannelures tombent en face, gabarit en place.
5. Régler ensuite les décalages degré par degré, **gabarit retiré entre deux réglages**, jusqu'à ce qu'il glisse sans forcer. Au-delà de 9°, reprendre d'une dent.
6. Passer et étiqueter les fiches avant de visser les cartes ; câbler W2 et W3 avant l'étage de puissance.
7. Test de sens, échelle, seuils et première marche sans élytres ni pygidium.
8. Vis du pygidium : batterie retirée, vis tenue sur la clé par un peu de pâte adhésive.
9. Sol plat et lisse, ne jamais appuyer sur le robot debout.

## 9. Non vérifié

- Cotes réelles des servos, palonniers, prise MPX, bouton vert et cartes : pages de vendeurs et fiches bloquées d'ici, seuls des extraits de recherche ont été lus. Contenu des coffrets de vis non confirmé.
- Couple réel, sens de rotation et échauffement des servos ; tenue réelle des vis M2 dans le PETG.
- Page web du firmware : son test n'a pas été relancé. Compilation pour ESP32 non refaite.
- Fils non dessinés : pincement aux articulations non contrôlé. Longueurs calculées sur un trajet simplifié, à 15 mm près [E].
- Partage de l'effort entre les deux plaques (M1) ; chocs, fatigue, chaleur, retrait des supports.
- Clips du support de puissance : flèche de 0,2 mm, contrainte faible au calcul à la main [C], non essayés.
