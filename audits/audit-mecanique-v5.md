# Audit mécanique et constructibilité, version 5

24/12/2026. Auditeur indépendant de la conception. Lecture seule : modèle v5 (242 corps), notice (89 étapes), 3MF, achats, specs, firmware v5.
**[M]** mesuré par moi sur le modèle ou les fichiers. **[C]** calculé. **[E]** estimé. Rien n'a été construit : une réussite d'essai est une estimation, pas une preuve.

## Verdict

**Oui après corrections.** Aucun défaut bloquant trouvé : tout se monte dans l'ordre de la notice et les 3MF correspondent au modèle.
Quatre défauts majeurs peuvent arrêter ou égarer un débutant. Ils se corrigent par du texte, sans réimprimer ni redessiner.

## 1. Majeurs

### J1. Porte-fusible : rien ne dit où tourner son capot, alors que le fusible se pose robot fermé
- Étape 18 : « fusible retiré, son Berceau par-dessus : 2 colliers ». Étape 35 : « posez le fusible 7,5 A », Plaque basse vissée (étape 23).
- [M] Le porte-fusible (y 14 à 54) est alors enfermé entre la plaque et le Berceau. Seul passage : par l'arrière, au-dessus de la Porte (couloir de 19 × 11 mm libre). Capot vers l'avant : il faut rouvrir le ventre.
- [M] Le collier arrière passe à y 46 à 48,5, donc peut-être sur le capot. [E] La forme du capot n'est pas connue.
- **Ajouter à l'étape 18** : « Capot du porte-fusible vers l'arrière, fils vers l'avant. Colliers serrés, ouvrez et refermez le capot une fois : vous poserez le fusible plus tard, par l'arrière. Il ne s'ouvre pas : coupez le collier arrière et remettez-le moins serré. »

### J2. Palonniers MG90S et MG92B : la notice ne dit pas lequel va où
- Étape 6 : « 2 palonniers simples » pour un Flasque qui reçoit un MG92B (fémur) et un MG90S (genou). Avant 37 et 38 : le Levier passe d'un modèle à l'autre sans parler de changer le palonnier.
- Cannelures annoncées, extraits non recoupés : MG92B 20 dents ([Adafruit](https://www.adafruit.com/products/2307)) ou 23 pour la version 360° ([HobbyKing](https://hobbyking.com/en_us/towerpro-mg92b-360-mini-digital-robotic-servo-3-5kg-0-048sec-13-8g.html)) ; MG90S 21 dents ([MakerWorld](https://makerworld.com/en/models/777516-customizable-servo-horn)). Un palonnier du mauvais modèle peut forcer, s'user, puis glisser.
- **Étape 2, ajouter** : « Gardez chaque sachet avec son modèle : les palonniers ne sont pas interchangeables. »
- **Étape 6, remplacer « 2 palonniers simples »** : « Près de la lettre (genou) : palonnier d'un sachet MG90S. À l'autre bout (fémur) : palonnier d'un sachet MG92B. »
- **Étape 10, ajouter** : « Palonniers des sachets MG90S. » **Avant 38, ajouter** : « Pour le MG92B, vissez dans le Levier le palonnier de son propre sachet. »

### J3. Réglage des neutres : le gabarit de hanche est demandé avant le gabarit de patte
- Étape 14 : « Présentez le gabarit : de hanche avec son Pion, puis G ou D ».
- [M] Dès que le fémur est à 26° au lieu de 25°, la fourche bute sur la tête de la vis M3×12 du fémur. Avant réglage, l'écart peut atteindre 9°. Le débutant corrigera la hanche pour rien.
- [M] Une fois le gabarit G ou D passé, le fémur est à ±0,7° : la fourche descend.
- **Remplacer par** : « Présentez d'abord le gabarit G ou D contre les pivots : réglez le fémur et le genou. Ensuite seulement le gabarit de hanche avec son Pion : réglez la hanche. »
- **Étape 11, ajouter avant l'accrochage** : « La patte entre encore dans son gabarit G ou D ? Sinon, ramenez-la lentement à la main. »

### J4. Rallonges : la liste et le lien se contredisent
- La liste dit que le lien mène à 10 cm. Dans les extraits de recherche, cette même fiche s'intitule « [Extension servo 15cm JR 0,33mm² fil plat](https://www.flashrc.com/en/servo-extensions/36200-servo-extension-10cm-jr-033mm-flat-wire.html) », 0,79 €. Seule l'adresse contient « 10cm ». Stock contradictoire : « derniers articles » sur la fiche, épuisé dans le rayon. Page non ouverte : site inaccessible d'ici.
- [C] Lot de câbles de 175 mm : avec le tableau de `electronique.md` §3, il faut 2 rallonges coupées et 6 entières, donc 8, pas 6. Câbles MG90S annoncés à 250 mm par la plupart des vendeurs, 175 mm par [AZ-Delivery](https://www.az-delivery.de/en/products/mg90s-micro-servomotor).
- **Solution** : 8 rallonges de 15 cm à 0,79 € = 6,32 €. Total **380,48 €** au lieu de 381,66 €.
- **Si 15 cm est épuisé** : 8 rallonges [JR 10 cm A2pro](https://www.flashrc.com/fr/rallonges-servos/25484-rallonge-servo-10cm-jr-030mm-a2pro.html), annoncées en stock à 0,83 € (1,20 € sur une autre page). Genou droit avant et arrière : une entière plus une coupée, bout à bout. Fémur avant droit et genou milieu droit : une seule suffit [C]. Total 380,80 €. À 1,20 € : 383,76 €, ramené à 379,26 € par l'étain de 30 g, déjà prévu par la liste.
- 15, 20 ou 30 cm conviennent aussi pour les deux à couper : on coupe à 15 cm de la prise femelle.
- **Texte de la liste** : « **8 ×** rallonge de servo JR, 15 cm, 0,79 € R = 6,32 €. L'adresse dit 10 cm, le titre dit 15 : vérifier la longueur sur la fiche. Épuisée : 8 × 10 cm A2pro (25484), à mettre bout à bout pour les genoux droits avant et arrière. »

## 2. Mineurs

| # | Où | Constat | Correction minimale |
|---|---|---|---|
| n1 | Avant 5, Réglette | [M] Trous M2 de 6 mm, vis de 8 sans rien sous la tête : elle bute 2 mm avant la fin. « Se serrent à la main » pousse à forcer, à foirer un bon trou et à tout arrêter | Texte : « Arrêtez quand la tête est encore à 2 mm du bloc : c'est le fond du trou. » Ou `depth: 6` → `depth: 8.5` (2 fois) dans `reglette.part` |
| n2 | Étape 14, Pion | [C] La vis d'axe occupe déjà le trou : le Pion reste 1 à 2 mm plus haut (tête de 1,2 à 2 mm) et tient encore de 0,5 à 1,3 mm | « Le Pion reste 1 à 2 mm plus haut qu'au premier montage : il est posé sur la vis d'axe, c'est normal. » |
| n3 | Étapes 40 et 41, Tréteau | [M] Porte et ses 2 vis descendent à z −29,5 ; le bord du Tréteau est à −28,6. Le robot repose sur la Porte, 0,9 mm trop haut à l'arrière | Entaille arrière de 48 × 8 mm sur 3 mm de haut dans `treteau.part` (essayée : 0 contact) ; sinon « l'arrière reste 1 mm plus haut, c'est normal » |
| n4 | Étapes 15 puis 18 | [M] Le 2e collier du SEN0291 passe sous le MPU6050 : 2,8 mm libres, soudures comprises | Étape 15, en tête : « Enfilez d'abord, sans le serrer, le collier arrière du SEN0291 dans ses fentes. » |
| n5 | Étape 11 | [C] La première patte fait basculer la plaque : 3 400 g·mm contre 700. « Tenez la plaque » n'est dit qu'à l'étape 12 | « Posez un poids de 300 g au milieu de la plaque, ou faites-la tenir. » |
| n6 | Étapes 13 et 14 | [C] Plaque à 70 mm ou plus de la table : un câble de genou de 175 à 200 mm n'atteint pas la planche | « Câble trop court : ajoutez une rallonge entière. » |
| n7 | Étape 16 | [M] Le Pygidium descend 37,5 à 39,3 mm sous la plaque, les livres font 40 | « 2 livres de 5 cm » |
| n8 | `bride_servo.part` | [M] Encore Ø 1,9 pour 2 vis M2 | `circle(d: 1.9` → `circle(d: 1.65` (2 fois) |
| n9 | Étape 3 | [M] Coxa et Tibia ont le même trou de 9,70 que les Flasques, mais sans compensation. Si le Moyeu force à la Réglette, il forcera là aussi | « Il force : grattez le trou au cutter jusqu'à ce que la collerette soit à fond. Ici il doit être serré. » |
| n10 | Essais livrés | [M] Aucun fichier d'essai pour la Plaque basse ni pour les hanches avant | Ajouter les miens : `(fichier local)` |
| n11 | `spec.md` §3, §4, §6 | Plaques de 3 mm, bagues, entretoise à 2 vis M2,5 : décrivent encore l'ancienne version | « Périmé, le modèle fait foi » en tête de ces paragraphes |
| n12 | 3MF 4 et 5 | [M] Les deux mandibules s'appellent « Mandibule gauche », les deux antennes « Antenne gauche » | Renommer la seconde « droite » |
| n13 | Liste, écrous | Le 3e sachet est compté 0,70 €, alors que la nomenclature donne 0,35 € l'unité | Prendre 3 sachets : 380,83 € avec J4 |

## 3. Défauts de l'audit v4

| Défaut | État | Mesure sur la v5 |
|---|---|---|
| B1 gabarit D | **corrigé** | jeu G et D identique : coxa ±0,8°, fémur +0,65/−0,7°, genou ±0,8° ; volumes 13 759 et 13 760 mm³, dans le modèle et dans le 3MF |
| M1 plaques | **corrigé**, sous l'hypothèse du §4 | voir §4 |
| M2 gabarits de hanche | **corrigé** | posés aux 6 hanches, cartes en place, 0 contact ; hanche à ±0,5°. Sous l'ESP32, le glisser de côté |
| M3 calage | **atténué** | procédure écrite et cohérente avec le firmware ; reste J3 |
| M4 avant-trous | **corrigé** dans le robot (1,65), **non corrigé** dans la Bride | n8 |
| M5 48 M2×5 | **corrigé** | 48 dans la notice, la liste et la nomenclature |
| M6 USB et EN | **atténué** | toujours inaccessibles robot fermé ; tout se règle par la page |
| M7 hauteur du câble | **corrigé** | trou 8,8 × 8 mm et marche « FIL 8 » avant les plateaux 2 et 3 |
| M8 trois pattes | **non corrigé**, annoncé | 0,93 en marche ; sol plat imposé |
| m1 encoche du pronotum | **corrigé** | 0,5 mm entre pronotum et tête de vis |
| m2 repères G/D | **corrigé** | lettre juste et du bon côté, 24 pièces de patte et 2 gabarits |
| m3 place MPX | **corrigé** | 18 × 34 × 18 mm derrière la batterie, au lieu de 12,4 |
| m4 câbles courts | **atténué** | J4 |
| m5 Moyeu | **inchangé** | pièce identique à la v4 |
| m6 à m10 textes | **corrigés** | fils repliés, W2/W3 avant l'Étage, étiquettes, dessin des broches |

## 4. Résistance, 2 × 830 g sur une patte, critère 3 et 1 mm

Mes essais : 8 colonnes tenues, 25,9 N dans le plan. Vertical : 16,2 N sur la plaque haute ; 8,1 N sur la basse, partage supposé [E].

| Hanche | Plaque haute | CAO | Plaque basse, 8,1 N | Plaque basse, 16,2 N |
|---|---|---|---|---|
| Arrière | 3,91 ; 0,29 mm | 4,03 | 5,05 ; 0,45 mm | 3,06 ; 0,81 mm |
| Avant | 3,91 ; 0,37 mm | 3,68 | 4,38 ; 0,53 mm | **2,38** ; 0,99 mm |
| Milieu | 3,71 ; 0,49 mm | 3,52 | 3,63 ; 0,77 mm | **2,03** ; 1,40 mm |

- La plaque basse ne passe pas aux hanches avant et milieu si elle prend **seule** tout l'effort vertical. Cas extrême : [M] 0,3 mm de jeu axial avant qu'elle ne travaille, et la plaque haute est plus raide.
- Essais du dossier refaits, mêmes résultats : coxa 3,95 ; tibia 3,27 ; fémur 5,24 ; pied accroché 4,84 (0,90 mm pour 1 permis) ; plaque haute 4,03 et 3,52.

## 5. Ce que la v5 aurait pu casser : rien trouvé

- 713 poses du firmware, 1 047 poses tirées dans les butées, 342 avec 2° d'erreur : 0 contact [M]. Avec 5° d'erreur : 10 poses sur 338, tibia contre coxa ; le firmware est censé refuser ces décalages.
- Colonnes arrière : 2,2 mm de la coxa au plus près, 2,1 mm de la Porte, 4,5 mm du Pygidium ; batterie et sa prise sortent sans contact [M].
- Toutes les vis M3 des étapes 7 et 16 à 44 et les M2 des cartes et du Support : outil libre dans l'ordre de la notice [M].
- 3MF : quantités, volumes, côtés, parois, remplissages et supports conformes au modèle et à `LISEZMOI.md` [M]. La matière n'est pas dans les fichiers ; la notice la donne à chaque plateau.
- Boutons et messages cités par la notice : tous présents dans `page.h` et `hexapode.ino` [M].

## 6. Masse, marges, quantités

- Masse : **794 g** : 718 dessinés (260 imprimés, 458 achetés) et 76 non dessinés [E]. Le dossier dit 771 à 790.

| Marge (critère 1,5) | 794 g | 830 g |
|---|---|---|
| Marche, sol plat (genou milieu) | 1,87 | 1,79 |
| Rotation | 2,33 | 2,23 |
| Lever, coucher (fémur milieu) | 1,74 | 1,66 |
| Marche, 3 pattes portent | **0,93** | 0,89 |
| Lever, 3 pattes portent | **1,10** | 1,05 |

- Visserie de la notice [C] : 38 M3×8, 12 M3×12, 18 écrous, 40 M2×8, 48 M2×5, 6 colliers. Tout s'additionne.
- Total relu ligne par ligne : 381,66 €. Avec J4 : 380,48 €.

## 7. Non vérifié

- Aucune page de marchand ouverte : prix, stocks, longueurs et cannelures viennent d'extraits.
- Vraies pièces : forme du porte-fusible, prise MPX, longueur et raideur des câbles, tête de la vis d'axe, trous des palonniers.
- Passage réel des 18 câbles, échauffement, bruit, usure des filets taillés dans le plastique (la Porte s'ouvre à chaque charge).
- Schéma électrique, logique du firmware et sécurité de la batterie : hors de cet audit.
- Longueurs des fils à couper (avant 14) : trajets estimés seulement. Le noir du cordon MPX est le plus juste, environ 20 cm pour 22.
