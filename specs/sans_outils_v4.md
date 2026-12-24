# Électronique, coût et montage pour un débutant

Rédigé pour la version 4, **mis à jour pour la version 6.3** après deux audits externes (`../audits/reponse-audit-externe.md`, `../audits/reponse-audit-v6.2.md`).
Rien n'a été monté ni mesuré. Courants, tensions et couples sont **calculés**. Une protection décrite ici est **censée** agir ; elle ne vaut qu'après l'essai du §5. **La bascule rouge est le seul arrêt d'urgence.** Faire relire le câblage de puissance et de la batterie par une personne qualifiée avant la première mise sous tension.

Prix : **R** = relevé dans une recherche le 23/12/2026, jamais sur la page du marchand (sites bloqués d'ici, extraits non datés). **E** = estimé. Détail ligne par ligne : `nomenclature.csv`. Liste à commander : `../achats/liste-achats.md`.

## 1. Coût : de 540 à 381 €

| | Bas | **Probable** | Haut | Avant (probable) | Visé |
|---|---|---|---|---|---|
| Robot, batterie, chargeur, ports | 244 € | **280 €** | 407 € | 326 € | 250 € |
| Outils | 74 € | **76 €** | 102 € | 177 € | 70 € |
| Consommables | 20 € | **25 €** | 50 € | 37 € | 20 € |
| **Total** | **338 €** | **381 €** (380,80) | **559 €** | **540 €** | **350 €** |

Part estimée du total probable : 43 €, le reste est relevé. **350 € n'est pas tenu honnêtement avec 6 MG92B** : ces servos et leur port pèsent 79 €. Le haut suppose 6 Power HD 1810MG faute de MG92B (+63 €) et les solutions de rechange partout.

| Poste | Avant | Après | Ce qu'on perd |
|---|---|---|---|
| Fer à souder | 50,99 | **27,90** R | station YIHUA → station Velleman VTSS7, 48 W, 160 à 480 °C, réglage au bouton. Le kit sans marque à 17,99 € est abandonné : alertes officielles sur des kits comparables |
| Multimètre | 24,79 | **19,90** R | rien : la notice confirme le bip de continuité |
| Pistolet à air chaud | 19,27 | **0** | gaine rétreinte au fût du fer, plus lent |
| Pied à coulisse | 9,78 | **0** | mesure remplacée par un gabarit imprimé (§7) |
| Balance | 10,00 | **0** | essai avec des pièces de 50 centimes ; masse du robot calculée, pas pesée |
| Pince à dénuder | 19,99 | **7,90** R | réglage à la vis, à refaire à chaque diamètre de fil |
| Jeu d'embouts | 19,48 | **6,90** R | rien : la clé hexagonale 2,0 est livrée avec l'imprimante, les écrous sont prisonniers |
| Pince à becs | 4,00 | **0** | une pince à épiler de la maison |
| Pince coupante, lunettes, cutter, foret de 1,5 | 18,24 | 13,40 | rien : lunettes EN166 chez Gotronic |
| MG92B | 83,30 (7) | **71,40** (6) R | la pièce de rechange |
| MG90S | 38,00 (20) | **35,98** (16) R | 4 rechanges sur 8. Panacher deux lots pour en avoir 14 ferait gagner 3 € et deux hauteurs d'oreilles à régler |
| Batterie, chargeur, cordons | 54,10 | **49,45** R | rien : prix relevés |
| Pololu 2808 | 11,90 (2) | **5,95** (1) R | la pièce de rechange : une soudure ratée coûte un nouveau port |
| Wago, Dupont, fil AWG20 | 22,00 | **12,37** R | les longueurs en trop |
| Porte-fusible et fusibles | 13,49 | **8,99** R | rien : lot « mini » avec ses fusibles, dont le 5 A |
| Yeux lumineux | 0,90 | **0** | les yeux ne s'allument pas ; prévus dans le programme, facultatifs |
| ESP32 | 9,59 | 11,99 R | rien : +2,40 € pour un modèle livré avec son câble USB |
| Visserie | 22,00 | 21,52 R | rien. Rondelles et vis fraisées supprimées par la CAO ; écrous chez Gotronic |
| Autres pièces, 8 rallonges, ports | 71,10 | 63,45 | rechanges ; velcro au plus court, mousse récupérée |
| Étain | 16,99 | **9,55** R | marque ; alliage exact non précisé |
| Gaine, colle, graisse, colliers, ruban isolant | 20,00 | 15,00 | graisse PTFE → graisse silicone |

### Décisions encore ouvertes (écart sur 381 €, budget 382 €)

| Option | Total | Écart | Mon avis |
|---|---|---|---|
| FlashRC livre les 6 MG92B à 9,92 € | **361 €** | −19 € | **à vérifier en premier** : deux pages FlashRC se contredisent sur le stock |
| **2 MG92B** au lieu de 6 (+ 2 MG90S de rechange, balance) | **349 €** | −32 € | **écarté** : critère non tenu à 825 g, voir ci-dessous |
| 8 MG92B chez AliExpress | 349 € | −32 € | 2 à 5 semaines (estimé), copies possibles, retour difficile. 24,37 $ les 4 R ; droit de 3 € et frais de 2 € compris. **Ni pour les cartes ni pour les petites pièces** : ces 5 € par catégorie mangent l'économie |
| Sans MPU6050 | 374 € | −7 €, −4 soudures | le robot renversé continuerait à bouger. Firmware à adapter |
| Chargeur SkyRC e3S (20,99 € R) | 367 € | −13 € | **écarté** : sa notice le dit réglé sur LiPo par défaut, et il charge à 2,2 A sans réglage, soit 2 fois la capacité du pack |

### 6 ou 2 servos forts ?

Critère 1,5, cas le plus sévère, corps dans la position qui convient à chaque cas (`calculs.py`, option `--deux`). **Pieds supposés parfaitement à niveau** ; hauteurs réelles : `appuis.py`.

| | **6 MG92B** | 2 MG92B |
|---|---|---|
| Marche / se lever à **825 g** (masse estimée de la version 6.3) | **1,85 / 1,68** | **1,44 / 1,44 : non tenu** |
| à 750 g ; à 720 g | 2,03 / 1,85 ; 2,12 / 1,93 | 1,59 / 1,58 ; 1,66 / 1,65 |
| Masse maximale pour tenir 1,5 | **920 g** | **790 g** |
| Tension 5 % plus basse, à 825 g | 1,76 / 1,60 | **1,37 / 1,37 : non tenu** |
| Balance nécessaire | non | oui |
| Total probable | **381 €** | **349 €** (333 € sans rechange ni balance) |

- Masse estimée de la version 6.3 : **825 g** (805 g en 6.2) : parois plus épaisses, coque rehaussée, un condensateur et 2 écrous de plus. Le plafond reste à 830 g.
- **Pieds de hauteurs inégales** (un pied imprimé l'est toujours un peu) : avec les patins à anneau et la mise à niveau faite, 95 % des cas calculés tiennent plus de 1,59 ; sans elle, 5 % tombent sous 1,24 et le pire à 1,08. D'où ce réglage, et le sol plat et lisse : jamais de tapis, de joint ni de seuil de porte.
- **Il en faut 6.** Avec 2, le critère n'est plus tenu à la masse actuelle. Il faudrait descendre sous 790 g, et environ 720 g pour être à l'aise. Je n'ai pas trouvé ces grammes sans toucher à la batterie ou à la solidité.
- Passer à 2 demande aussi de remettre l'inclinaison du corps au lever dans `config.h` et de reprendre les 4 fémurs de coin dans la CAO.
- Autres servos forts au même format : T2M T224 (13,10 € R), DS3012 MG (19,99 € R), 1810MG (22,42 € R). **Aucun n'est moins cher que le MG92B.**

## 2. Architecture

```
Batterie LiFe 2S ─ prise MPX ─[W1]─ fusible 5 A ─ bascule rouge ─ IN+ [SEN0291] IN− ─ VIN [Pololu 2808] VOUT ─[W2]
[W2] ─ pont de fil rouge ─[W3] ─ PCA9685 V+  (et queue rouge des 2 genoux droits)
[W2] ─ 1N5819 ─ RUEF090 (0,9 A) ─ fiche Dupont ─ ESP32 VIN          ESP32 VIN ─ 470 µF ─ GND
[W2] ─ 22 kΩ ─ broche OFF du 2808 ─ 330 Ω ─ GPIO23          OFF ─ 470 µF ─ masse
[W4] masse : batterie −, PCA9685, 2808, ESP32, queue noire des 2 genoux droits.  Vis GND du SEN0291 : libre
```

W1 à W4 = bornes à leviers Wago 221-415. Câblage complet : `electronique.md`.

| Fonction | Solution | Par rapport à la v3 |
|---|---|---|
| Fusible | mini 5 A, porte-fusible déjà câblé | conservée. Court-circuit seulement : entre 5 et 7 A, il peut tenir longtemps |
| Arrêt d'urgence | bascule rouge, coupe tout | conservée |
| Servo bloqué | capteur SEN0291 | conservée |
| Batterie basse, robot oublié | l'ESP32 met OFF à 3,3 V : tout s'éteint | conservée |
| Programme bloqué | chien de garde → redémarrage → le programme lit la cause et coupe | conservée |
| **ESP32 figé ou jamais redémarré, mais alimenté** | le condensateur de la broche OFF se charge et le 2808 est censé tout couper en 2 s environ | **récupérée, à prouver par l'essai** |
| **Fil VIN de l'ESP32 débranché, GPIO23 relié** | aucune promesse : la coupure peut échouer. Essai au §5 | non couverte : bascule rouge |

## 3. La protection perdue est récupérée : 2 composants, 2 soudures

L'ESP32 doit **tenir la broche OFF à la masse** (GPIO23 bas). S'il ne le fait plus, une résistance de 22 kΩ charge un condensateur de 470 µF ; au-dessus de 1 V environ, le 2808 coupe. Calculé : 1,7 s, de 1,4 à 6 s selon les composants et l'entrée du 2808, dont la résistance n'est pas publiée. Coût : 0,40 €, plus 0,20 € pour la 330 Ω qui protège GPIO23.

- **Ce que le montage est censé couper** : fil GPIO23 débranché, ESP32 retiré de ses fiches, bloqué au démarrage ou en redémarrage sans fin.
- **Panne ajoutée** : un faux contact sur ce fil éteint le robot en marche. Il se pose sur ses pattes sans force.
- **Non couvert** : ESP32 grillé avec GPIO23 collé à la masse ; résistance de 22 kΩ débranchée ; **ESP32 privé de son fil VIN alors que GPIO23 reste relié** (la puce éteinte peut retenir OFF : `electronique.md`, §5). Reste la **bascule rouge**.
- **Essais à refaire robot monté, puis une fois par mois** : robot posé, moteurs coupés, page « Essais de coupure ». « Essai carte muette » relâche vraiment la broche OFF ; « Essai programme bloqué » fige vraiment le programme, et seul le chien de garde peut agir. Tout doit s'éteindre en moins de 10 s, lampe comprise. Encore allumé : bascule rouge, ne plus utiliser le robot. Pour rallumer, attendre 30 s. Le bouton EN ne sert qu'à l'essai sur la planche : dans le robot, il est sous la carte.

Ce que dit Pololu (extraits de recherche, pages bloquées d'ici) : OFF au-dessus de 1 V éteint ; éteint par défaut à la mise sous tension, sauf près de la tension maximale (20 V, loin de nos 6,6 V) ; **3,0 A avec 55 °C d'échauffement, 6,0 A avec 150 °C**. Prévu ici : 2,2 A en moyenne, 5,8 A en pointe. Le schéma n'est pas publié.

## 4. Les 33 soudures

Batterie jamais branchée pendant une soudure. Lunettes, fenêtre ouverte, mains lavées ensuite. Surface qui ne brûle pas, enfants et animaux hors de la pièce, fer débranché en partant. Brûlure : eau fraîche pendant au moins 10 minutes.
**Station VTSS7** : panne fournie de 1,2 mm ; la poser à plat, par le côté, sur les gros fils et les cosses. Molette sur 350 pour commencer. L'étain doit fondre en 1 à 2 s au contact de la panne et rester brillant. Il reste en boule ou la soudure est grumeleuse : +20. La panne noircit aussitôt ou l'étain fume fort : −20. Ne pas laisser le fer chauffer posé plus de 5 min.

| N° | Soudure | Nombre | Type | Départ, durée |
|---|---|---|---|---|
| 1 à 4 | 2 genoux droits, rallonges coupées. 1 et 2 : chaque fil orange sur un demi-fil Dupont. 3 : les 2 rouges ensemble sur une queue AWG20 rouge de 7 cm. 4 : les 2 marrons sur une queue noire | 4 | fil sur fil + gaine | 350, 3 à 4 s |
| 5 à 8 | Faisceau capteurs : 3V3, GND, SDA, SCL. Pour chacun, torsader 4 fils (ESP32, PCA9685, MPU6050, SEN0291) ; **3 seulement pour GND, sans le PCA9685** | 4 | fil sur fil + gaine | 350, 3 s |
| 9 à 12 | Ces 4 fils dans les trous VCC, GND, SCL, SDA du MPU6050 | 4 | fil dans trou | 350, 2 s |
| 13 et 14 | Bouton vert | 2 | fil sur cosse + gaine | 350, 2 s |
| 15 et 16 | Bascule rouge | 2 | fil sur cosse + gaine | 380, 3 s au plus : le plastique fond |
| 17 à 19 | Cordon ESP32. 17 : bande de la 1N5819 sur RUEF090. 18 : RUEF090, bout de 5 cm du fil VIN et patte **+** du second 470 µF. 19 : les deux morceaux du fil GND et la patte **−** (bande) de ce condensateur. L'autre patte de la diode va dans W2, gainée jusqu'à 11 mm du bout | 3 | patte sur patte, pattes sur fil + gaine | 350, 3 s |
| 20 à 26 | Pololu 2808 : VIN, VOUT, GND en AWG20 ; **A** vers le bouton vert ; OFF ; la patte − du 470 µF dans le second trou GND ; l'autre fil du bouton, deux tours sur cette patte à 5 mm de la carte. **Rien dans B ni dans ON** | 7 | fil dans trou, fil sur patte + gaine | 380, 3 s |
| 27 et 28 | Épissure OFF. 27 : la 330 Ω au bout du fil Dupont de GPIO23. 28 : fil venu de OFF + patte de la 22 kΩ + patte **+** du 470 µF + autre patte de la 330 Ω. L'autre patte de la 22 kΩ va dans W2 : repliée en deux, gainée jusqu'à 11 mm du bout | 2 | patte sur fil, puis 4 brins torsadés + gaine | 350, 4 s |
| 29 et 30 | Bout du PCA9685 opposé au bornier : V+ et GND, reliés au bornier par 2 fils | 2 | fil dans trou | 380, 3 s |
| 31 à 33 | Condensateur 1000 µF : deux 330 Ω bout à bout, puis en travers de ses deux pattes, sous le corps. Gaine 2,4 sur chaque patte jusqu'à 8 mm du bout, un tour de ruban isolant autour des résistances | 3 | patte sur patte | 350, 3 s |
| — | *Facultatif, les yeux* : 2 LED, 2 résistances 220 Ω | 6 | patte sur fil + gaine | 350, 2 s |

Du plus facile au plus délicat. **Aucune soudure sur la batterie, sur un câble de servo ni sur l'ESP32.**
**Gaine sans pistolet** : approcher le **fût** du fer (la partie chaude derrière la panne) à 2 mm, sans toucher, en tournant autour. Ni briquet ni flamme.
**Fils trop fins pour les bornes Wago** (données pour 0,14 mm² au moins en fil souple, 0,2 en rigide) : fil Dupont et patte de la 22 kΩ. Les genoux droits arrivent en AWG20 (soudures 3 et 4). Dénuder 22 mm, replier en deux, torsader, engager 11 mm, baisser le levier, **tirer dessus**. Si la 22 kΩ sort de W2, la coupure automatique disparaît sans aucun signe.

## 5. Contrôles au multimètre

Tension continue, continuité, résistance ; **jamais le calibre 10 A**. S'arrêter à la première valeur anormale.
Avant : tout est fixé sur une planche en bois sèche ou un carton rigide. Bornes et 2808 clipsés sur le Support puissance et son étage, imprimés avant (plateau 2 : ne garder que ces deux pièces). W1, porte-fusible, SEN0291 et cartes tenus au ruban ou aux colliers. Ni eau ni objet métallique sur la table. **Aux premières mises sous tension : lunettes, visage écarté, main sur la bascule rouge.**

| Quand | Mesure | Valeur attendue |
|---|---|---|
| Après chaque soudure | continuité d'un bout à l'autre, puis tirer dessus | bip, rien ne bouge |
| Montage fini, **batterie débranchée**, fusible retiré | SDA–SCL, 3V3–GND, W2–W4 (ou W3–W4) | **pas de bip continu** |
| Idem | W2–W4, en résistance, pointe rouge sur W2 | 500 à 700 Ω : les deux résistances du 1000 µF. Bien plus : l'une est coupée |
| Idem | W2–W3 ; masse du 2808 – W4 ; W4 – une broche GND de servo du PCA9685 | bip franc |
| Idem | fiche GPIO23 – broche OFF | environ 330 Ω |
| Idem | SDA–3V3 et SCL–3V3 | 1 à 10 kΩ |
| Idem | V+ et VCC du PCA9685 | pas de bip : jamais reliés |
| Idem | broche OFF – W2 | la valeur monte lentement, les condensateurs se chargent : environ 22 kΩ après 30 s. Bloquée sous 1 kΩ : court-circuit |
| Idem | broche OFF – masse, pointe rouge sur OFF | pas de bip continu. **Ne dit rien du sens du condensateur** |
| Idem, **à l'œil** | bande claire des 3 condensateurs ; bande de la diode | condensateurs : bande vers GND (1000 µF), vers la masse du 2808 (470 µF de OFF) et vers le fil GND de l'ESP32 (470 µF de VIN) ; 1N5819 : vers l'ESP32. Comparer à une photo, faire relire |
| Idem | les deux cosses de la bascule | arrêt : ouvert ; marche : bip |
| Batterie seule, à sa prise | tension, pointe rouge sur le + | +6,4 à +6,8 V. **Signe « − » : polarité inversée, ne rien brancher** |
| **Côté robot, sur la planche** : cordon branché, **fusible retiré**, bascule sur arrêt | pointe rouge sur W1, noire sur W4 (fente d'essai des bornes) | **+6,4 à +6,8 V**. Signe « − » : débrancher, corriger. Le 2808 est annoncé protégé contre l'inversion, pas le SEN0291 |
| **Dans le robot, avant la Plaque basse** : batterie loin, fusible posé, bascule sur marche | contact + de la prise verte à W1, puis à la vis IN+ ; contact − au bout noir | bip ; aucun entre + et −. Robot fermé, W1 et le fusible sont hors d'atteinte |
| **Dans le robot, fermé** : bascule sur arrêt, batterie branchée | W2–W4 | moins de 0,3 V. Avant : batterie seule à sa prise, +6,4 à +6,8 V |
| Fusible posé, ni ESP32 ni servo, bascule sur marche | W2–W4 avant d'appuyer sur Départ | moins de 0,3 V |
| Appui sur Départ | W2–W4 | tension de la batterie pendant 1 à 6 s, puis **chute seule sous 0,3 V en moins de 4 s**. Chute lente : une 330 Ω du 1000 µF. Immédiate : attendre 30 s, recommencer |
| ESP32 rebranché, **batterie et USB débranchés** | 3V3 à VCC du PCA9685 ; **VIN à la bande de la 1N5819** ; GND à W4 ; VIN–3V3, VIN–GND, 3V3–GND | bip ; bip ; bip ; **aucun bip continu** sur les trois derniers. **Obligatoire, à refaire dans le robot, carte retournée** |
| ESP32 programmé, USB retiré, Départ | W2–W4, puis W3–W4 | tension batterie à 0,1 V près, stable ; la même. Jamais plus de 6,8 V |
| Idem | broches VIN et 3V3 de l'ESP32 | 5,9 à 6,6 V ; 3,2 à 3,4 V |
| Idem | page du robot | tension à 0,1 V près du multimètre ; courant 0,1 à 0,2 A |
| Tenir EN/RST de l'ESP32, **sur la planche** | W2–W4 | sous 0,3 V en moins de 10 s |
| Page, « Couper toute l'alimentation » | W2–W4 | sous 0,3 V en moins de 4 s |
| Page, « Essai carte muette », puis « Essai programme bloqué » | W2–W4 | sous 0,3 V en moins de 10 s, chaque fois |
| Montage dans le robot : W2 et W3 câblés dans la main, **avant de les enclencher** | tirer sur chaque fil ; continuité de chaque fil à sa borne | rien ne sort ; bip |
| Ruban ôté bascule sur arrêt, puis robot allumé : **retirer la seule fiche VIN de l'ESP32**, tous modules branchés, servos débranchés | W2–W4 | sous 0,3 V en moins de 12 s. **Sinon : bascule rouge.** Voir ci-dessous |
| Bascule **sur arrêt**, câble USB branché | W2–W4 | moins de 0,5 V dans la première minute |
| 18 servos, debout, puis en marche | bornier V+ du PCA9685 | plus de 6,1 V debout ; plus de 5,7 V en marche |

**Si l'essai du fil VIN échoue** (possible, même avec un câblage juste) : bascule rouge, remettre la fiche. Le robot reste utilisable si vous basculez dès que la page ou la lampe de l'ESP32 s'éteint, et si la batterie sort après chaque usage. Dans tous les cas, un tour de ruban isolant tient les fiches VIN et GND de l'ESP32. Ne pas ajouter de composant soi-même : le demander à une personne qualifiée.

## 6. Essai de couple sans balance

À faire **sur la table, électronique câblée, avant d'imprimer les pattes en série**. Un servo de chaque type. **Pas d'eau sur cette table.** Il remplace l'achat d'un testeur de servo et évite une commande à part.

1. Percer d'abord à la main, au foret de 1,5 mm, les trous à 9 et 14 mm du palonnier simple : sans cela, la vis M2 fend le nylon. Imprimer un levier : trou de fixation au palonnier, trou d'accrochage à **100 mm** de l'axe. Servo dans la bride imprimée, au bord de la table, **2 kg de livres posés dessus** ; rien à serrer.
2. Peser avec des pièces de 50 centimes (7,80 g l'une), dans un petit sachet accroché au crochet.
   **MG90S : 22 pièces = 172 g. MG92B : 34 pièces = 265 g.** Le sachet s'ajoute : quelques grammes, du bon côté. L'essai se fait vers 6,5 V alors que les marges sont calculées à 6,0 V : ces masses comptent les 8 % de différence.
3. Page du robot, Calibration : **Centrer**, ARRÊT, bascule sur arrêt, poser le levier horizontal, rallumer. Choisir « Avant droite », puis « Hanche » (voie 0) ou « Fémur » (voie 1), **Centrer**, accrocher le sac, puis **+1°** ou **−1°** plusieurs fois, celui qui fait monter.
4. Bon si le levier monte et tient **1 à 2 s**. Ensuite, soulager : le MG92B dépasse le seuil de courant du centrage et le robot est censé couper après 2 s.
   Servo retenu à la main : **lâcher après 5 s**. Avec un seul servo branché, le courant peut rester sous le seuil : si rien ne coupe, n'en rien conclure sur la protection.
5. Mauvais : ne pas monter ce lot, le renvoyer.
6. Sac ôté, tant que le levier est là : régler l'**horloge** de la carte, **puis** l'**échelle** de chaque modèle (`../firmware/README.md`, §4).

Compter ensuite la masse du robot : grammages du logiciel de tranche + masses des fiches. Prévue : 825 g. Au-dessus de 830 g, le dire avant la première marche.

### Contrôles sur le premier servo reçu, avant les plateaux 2 et 3

Un MG90S **et** un MG92B, avec une règle graduée. Aucune de ces cotes n'a été trouvée sur une fiche fiable.

| À regarder | Bon | Sinon |
|---|---|---|
| **Hauteur de sortie du câble** : du dessous du boîtier au haut du câble | plus bas que le dessus de la marche « FIL 8 » du gabarit (**8 mm**, haut du trou de la coxa) | **ne pas imprimer les plateaux 2 et 3** : aucun servo ne descendrait au fond |
| **Longueur du câble**, boîtier au bout de la fiche | 235 mm : tout passe. 175 à 235 : les 8 rallonges prévues suffisent (calculé). Moins : compter | tableau de `electronique.md`, §3 |
| **Palonniers** : ceux du MG90S et du MG92B n'ont pas les mêmes cannelures (extraits de fiches) | chaque sachet reste avec son modèle : MG90S aux hanches et aux genoux, MG92B aux fémurs | un palonnier du mauvais modèle peut forcer, puis glisser |
| **Trous du palonnier simple** | un trou à 9 mm et un à 14 mm de l'axe, à 0,8 mm près : les trous du flasque sont allongés. **Les agrandir tous au foret de 1,5 mm**, à la main : sans cela la vis M2 fend le nylon | ne pas imprimer les flasques ni la plaque haute |
| **Épaisseur des cales** : marche la plus haute qui passe sous l'oreille, pour **chaque** modèle | un fichier `cales-<valeur>.3mf` par modèle : 24 cales pour les MG90S, 12 pour les MG92B. À 2,4 ou 2,9 : vis M2×10 | refaire la mesure |
| **Vis M2×8** dans le bloc M2 de la réglette, une dessus, une sur le côté | elle taille son filet, entre jusqu'à la tête (trou de 8,5), ne fend pas le bloc | ne pas imprimer la suite |
| Écrou dans le moyeu, moyeu dans la réglette | écrou à fond, moyeu qui tourne sans ballotter | corriger d'abord l'impression |

## 6 bis. Ordre de montage à respecter

1. **Étiqueter les 18 fiches** (patte, articulation, voie) **avant de visser les cartes** : ruban de papier ou bout de papier tenu par du ruban, et un stylo.
2. **Trier gauche et droite** dès la sortie du plateau : une lettre **G ou D est gravée** dans chaque coxa (dessus), tibia (bout opposé au pied) et flasque (face extérieure).
3. **Calage** : une seule méthode, dans `../firmware/README.md`, §5.1. Centrer à 1500 µs, **couper**, tourner l'axe à la main jusqu'aux cannelures, gabarit en place ; les deux palonniers d'un flasque s'engagent ensemble ; gabarit retiré avant de rallumer et entre deux réglages ; d'abord le gabarit G ou D (fémur, genou), ensuite celui de hanche ; 9° au plus par les décalages, au-delà reprendre d'une dent.
4. **Pattes accrochées, électronique encore sur la planche** : 18 sens et 18 décalages. Ce réglage se fait **avant** de visser les cartes, tant que rien ne gêne les gabarits de hanche.
5. **Les 2 vis des colonnes arrière avant le pygidium** : il cache ensuite leurs têtes.
6. Dans le robot : **câbler W2 et W3 dans la main, les vérifier, les enclencher ensemble, puis seulement poser l'étage**. W4 se câble aussi dans la main.
7. Première marche **sans élytres ni pronotum**, après la **mise à niveau des six pieds** (`../firmware/README.md`, §6). Coque fermée ensuite, pieds et seuils réglés de nouveau.

## 7. Gabarit de contrôle à imprimer (demande à la CAO)

Une plaque PETG de 3 mm, environ 150 × 100, à imprimer **avant tout le reste**. Chaque module reçu doit entrer dans son logement et se poser sur ses picots. S'il n'entre pas : ne pas imprimer la pièce concernée, signaler l'écart.

| Module | Cote nominale | Logement ou fente | Picots |
|---|---|---|---|
| ESP32 | 51,5 × 28,3 | 52,1 × 28,9 | 4 × Ø2,6 à **47,0 × 23,4** |
| PCA9685 | 62,5 × 25,5 | 63,1 × 26,1 | 4 × Ø2,3 à **55,9 × 19,0** |
| MPU6050 | 21 × 16 | 21,6 × 16,6 | 2 × Ø2,6 à **15,2** |
| SEN0291 | 30 × 22, haut. 12 | 30,6 × 22,6 | — |
| Pololu 2808 | 17,8 × 15,2 | 18,3 × 15,8 | — |
| Wago 221-415 | 30 × 18,6 × 8,4 | fente 30,4 × 8,8 | — |
| Porte-fusible « mini » | 44 × 26 × 13, fusible posé et capot refermé (place prévue) | fente 26,5 × 13,5 | — |
| Batterie | 90,5 × 34,3 × 15,8 | fente 35,0 × 16,5 ; trait à 92 | — |
| Bascule rouge | découpe 19,5 × 13 | trou 19,5 × 13,0, paroi d'épaisseur réelle | — |
| Bouton vert | perçage 7,3 | trou Ø7,4 | — |
| Servo, boîtier | 22,8 × 12,2 | 23,2 × 12,5 | 2 × Ø1,7 à **28,0** ; oreilles 32,8 |
| Servo, hauteur des oreilles | 17,5 (16 à 19) | escalier de 16 à 19 par 0,5, marches gravées | donne la cale à imprimer |
| Palonnier | moyeu Ø7,0, bras 18 × 5,6 → 4,2, ép. 1,8 | empreinte réelle du fémur | — |

Autres pièces d'aide : levier de 100 mm (§6), étiquette « LiFe / JAMAIS LiPo » à coller sur le chargeur, bouchons des prises JR et XH de la batterie.

## 8. Batterie et chargeur

- LiFePO4 gardée. Une NiMH de 5 éléments éviterait l'erreur de chimie, mais la marge au lever tombe à 1,47 à 830 g en fin de charge et l'ESP32 risque de redémarrer sur un pic.
- Curseur du e430 sur **LiFe**, tenu par du **ruban isolant solide**, étiquette imprimée collée à côté, position relue avant **chaque** charge. Sur LiPo, il dépasserait la tension maximale des éléments.
- **Après chaque charge, lampe verte, avant de débrancher : 7,1 à 7,3 V à la prise verte. Plus : débrancher aussitôt, ne plus l'utiliser**, l'apporter à un point de collecte, vérifier le curseur. Puis 30 min de repos : 6,8 V au plus ; entre 6,8 et 7,3 V, attendre encore.
- SkyRC indique le e430 comme arrêté : s'il manque, Intermodel l'affiche à 28,90 € R.
- Dans le robot, coiffer les prises JR et d'équilibrage du pack : elles sont sous tension, sans fusible. **Secouer : les bouchons doivent tenir.** Trop lâches ou trop serrés : ruban isolant.
- Cordon MPX : bananes coupées **et bouts isolés** avant tout contact avec la batterie. Dénuder un fil, le mettre dans sa borne, puis seulement l'autre : **jamais deux bouts nus à la fois**.
- Rangement : batterie sortie du robot, prises coiffées, au sec, loin du métal et des enfants.
- Après une chute : bascule sur arrêt, batterie sortie et regardée. Gonflée, percée, déformée ou chaude : ne plus charger, point de collecte.
- Charge hors du robot, sur du carrelage, à 1 A, prise d'équilibrage branchée, sans s'absenter.

## 9. Outils

| Étape | Outil |
|---|---|
| Nettoyer les pièces imprimées | pince coupante, cutter, pince à épiler, lunettes |
| Palonniers, cartes, servos (M2) | PH0 ou PH1 du jeu JT02 |
| Trous des palonniers | foret HSS de 1,5 mm collé dans son manche imprimé, tourné à la main |
| Pivots, colonnes, coque (M3) | clé hexagonale 2,0 livrée avec l'imprimante Bambu Lab (wiki Bambu, extrait), **grande branche d'au moins 45 mm** : la mesurer |
| Étiquettes des 18 fiches (les lettres G et D sont gravées) | ruban de papier (ou papier et ruban isolant), stylo |
| Longueurs, hauteurs | règle graduée d'écolier |
| Faisceaux | station VTSS7 (support et éponge fournis d'après sa notice, extrait), étain acheté à part, pince à dénuder, pince à épiler, multimètre |
| Bornes Wago | aucun |
| Borniers du PCA9685 et du SEN0291 | petit tournevis plat du jeu JT02 |

**Clé de 2,0 plus courte que 45 mm** : le montage se fait quand même, à condition de visser le pygidium **avant** de poser la plaque basse, comme dans la notice. Ses vis ne s'atteignent ensuite que par un passage de 6 mm : pour les reprendre, ôter d'abord la plaque basse, ou acheter une clé longue (environ 3 €, estimé, non compté : le total dépasserait 382 €). Une vis qui tombe : la tenir sur la clé par un peu de pâte adhésive, batterie retirée.

**Pince à dénuder 0,2 à 3 mm** : l'extrait ne dit pas si c'est le cuivre ou l'isolant. Les deux tiennent : AWG26, cuivre 0,45 et gaine 1,3 ; AWG20, cuivre 0,9 et gaine 1,8. Régler la butée sur une chute jusqu'à ne plus couper de brin.
**Déjà commandés la station YIHUA, l'étain Stannol ou l'UT33C+ ? Gardez-les** : ils sont meilleurs, ne rachetez pas ceux d'ici. Total probable avec les trois : 416 €.

## 10. Implantation (repère CAO : −Y avant, +X gauche)

Inchangée, voir le journal du projet, ligne « DECISIONS v4 », plus : condensateur 470 µF Ø10 × 13 couché près du 2808 ; masse du 2808 vers W4 ; yeux facultatifs.

## 11. Non vérifié

- Aucune page de marchand lue : prix, stocks et contenus viennent d'extraits. Points sensibles : **stock et quantité de MG92B**, genre des prises MPX et XT60, broches soudées et entraxe des trous de l'ESP32, connecteurs soudés du PCA9685, support et éponge de la VTSS7.
- Contenu exact et dimensions du lot de porte-fusibles « mini » : lus dans un extrait. Le gabarit des modules les contrôle, fusible posé et capot refermé.
- Tension maximale des MG90S : 6,0 V sur certaines fiches, 6,6 V sur d'autres (`electronique.md`, §1).
- Comportement du 2808 tiré d'extraits. La protection du §3 repose sur un seuil et une résistance d'entrée non publiés : seul l'essai compte.
- Shunt du SEN0291 : 10 mΩ, déduit du code officiel DFRobot. Sa vis GND ne sert plus. Son câble à 4 fils est livré d’après DFRobot.
- Échauffement du 2808 : estimé (0,2 W en marche, 1,3 W en pointe), non mesuré.
- Conformité des copies d'Amazon (servos, bascule, porte-fusible) : inconnue. Celle de la VTSS7 n'a pas été vérifiée non plus.
- Tenue des bouchons imprimés sur les vraies prises : à essayer.
