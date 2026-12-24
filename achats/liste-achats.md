# Liste d'achats du scarabée

24/12/2026. **Total : 380,60 € au plus probable, soit 381 €** (338 € au plus bas, 558 € au plus haut), ports, outils et consommables compris. **Filament non compté : voir juste en dessous.**

- **R** : prix relevé dans une recherche, pas sur la page du marchand. **E** : prix estimé. **Vérifier chaque prix et chaque stock dans le panier.**
- Hors filament (ci-dessous), rien d'autre à acheter : la clé hexagonale de 2,0 mm est livrée avec l'imprimante Bambu Lab. **Mesurer sa grande branche : 45 mm au moins.** Plus courte, le montage se fait quand même dans l'ordre de la notice ; seul le démontage du pygidium devient plus long.
- Le kit fer à souder sans marque est remplacé par une **station Velleman** : des kits comparables ont fait l'objet d'alertes officielles pour choc électrique (audit de sécurité). Les lunettes, écrous et colliers pris chez Gotronic la financent.
- **Filament à avoir avant de commencer**, non compté dans le total (quantités estimées, supports compris) :
  - **PETG, environ 450 g** : châssis, pattes, outils ;
  - **PLA, environ 70 g** : la coque ;
  - **TPU 95A, 10 g** : les 6 patins et les 2 antennes. **Indispensable** : tous les calculs d'appui reposent sur ces patins souples. Pas de TPU chez vous ? 7 g suffisent : une chute d'un ami, d'un club ou d'un fablab, ou un [échantillon Prusament de 25 g](https://www.prusa3d.com/fr/produit/prusament-tpu-95a-jet-black-25g-sample/), environ 4 € plus le port (prix lu dans une recherche). Une bobine entière coûte environ 18 à 20 €, prix lus aussi dans une recherche. **Ces achats dépasseraient les 382 €** : à décider avant de commander. Le TPU se charge depuis une bobine extérieure, pas dans l'AMS.
- Budget : 382 €. Il ne reste que 1,40 € de marge : le moindre prix qui a bougé fait dépasser. Voir la règle ci-dessous.
- **Version 6** : si vous avez commandé avec la liste d'avant, il manque le lot de porte-fusibles « mini », le RUEF090, les résistances de 330 Ω et le foret de 1,5 mm. Les 1N5822, le RXEF050, le porte-fusible ATO et ses fusibles de 7,5 A ne servent plus.
- **Fer YIHUA, étain Stannol ou multimètre UT33C+ déjà commandés ? Gardez-les**, ils sont meilleurs, et rayez les lignes marquées ◆.

**Si le panier dépasse 382 €**, dans cet ordre, en s'arrêtant dès que ça passe :
1. prendre une bobine d'étain **sans plomb** de 30 g au lieu de 100 g (environ −4,50 €) ;
2. sinon, demander avant de commander.

Ne jamais retirer : les 6 MG92B, le fusible, le chargeur e430, la station de soudage, les lunettes.

## Étape 1 : tout commander, câbler sur la table, essayer les servos (374 €)

Tout ce que demande l'essai sur table est dans cette étape : électronique, vis M2, colliers, ruban. Les vis M3 et les écrous partent avec, pour éviter une seconde livraison. Quantités de vis, d'écrous et de colliers comptées dans le modèle 3D v6. Commander dans cet ordre.

### 1. Servos forts : FlashRC ou Guixmodel (79 €)

**Regarder d'abord chez FlashRC** : [MG92B à 9,92 € R](https://www.flashrc.com/en/rc-servos-precision-reliability-for-modeling/21868-towerpro-mg92b-digital-metal-servo-8800223313435.html). Une page le dit en stock, une autre épuisé. Attention, le modèle « 360° » est à côté. S'il y en a 6, les prendre là : **−19 €** et une commande de moins. Sinon :

- [ ] **6 ×** [servo MG92B Tower Pro 180°](https://www.guixmodel.fr/modelisme/radio-servos/servos/servo-mg92b-tower-pro-detail), 11,90 € R pièce = 71,40 €. Vérifier que **6** sont en stock. Pas de version 360°.
- [ ] Port Guixmodel, 7,50 € E

Si aucun des deux n'en a 6, demander avant de commander la suite. Le [Power HD 1810MG](https://www.flashrc.com/en/rc-servos-precision-reliability-for-modeling/11602-servo-mini-power-hd-1810mg-digital-6939570720114.html) (22,42 € R) convient au calcul mais ajoute 63 €. Ne pas mélanger deux modèles.

### 2. FlashRC (66 €)

- [ ] **1 ×** [batterie LiFe MaxPro 6,6 V 1100 mAh, JR/MPX](https://www.flashrc.com/fr/batteries-de-reception/1007694-batterie-life-maxpro-66v-1100mah-25c-jrmpx.html), 10,75 € R. **« LiFe » et 6,6 V obligatoires, jamais LiPo 7,4 V.**
- [ ] **1 ×** [chargeur SkyRC e430](https://www.flashrc.com/en/chargers/23387-charger-e430-2-4s-3a-lipo-life-30w-220v-sky-rc.html), 31,70 € R. Pas le e3 ni le e3S.
- [ ] **1 ×** [cordon de charge MPX 6 broches](https://www.flashrc.com/fr/pour-batteries-de-propulsion/36411-cordon-de-charge-mpx-6-broches-8596450026926.html), 4,58 € R. Doit s'emboîter dans la prise verte de la batterie : comparer les photos. On coupera ses fiches bananes.
- [ ] **1 ×** [cordon XT60 vers prise JR](https://www.flashrc.com/en/for-propulsion-batteries/36498-charging-cable-xt60-female-servo-jack-jr-uni-30cm-4251577105780.html), 2,42 € R. Doit s'emboîter dans la sortie XT60 du chargeur : comparer les photos.
- [ ] **8 ×** [rallonge de servo JR, 15 cm](https://www.flashrc.com/en/servo-extensions/36200-servo-extension-10cm-jr-033mm-flat-wire.html), 0,79 € R pièce = 6,32 €. L'adresse dit 10 cm, le titre dit 15 : **vérifier la longueur sur la fiche**, et le stock. 2 seront coupées, 1 va au fémur avant droit, 1 au genou milieu droit, 4 aux câbles trop courts du lot reçu.
  - **15 cm épuisée** : une autre marque de 15 cm, ou 20 cm. **Pas de 10 cm** : trop courtes pour les genoux droits.
- [ ] **2 m rouge + 2 m noir** de [fil silicone 0,5 mm² ou AWG20](https://www.flashrc.com/en/3761-cables-for-batteries-motors-etc) (page de rayon), 3,62 € R. Pas plus gros : il n'entrerait pas dans les trous.
- [ ] Port FlashRC, 7,00 € E

### 3. Gotronic, livraison en point relais (110 €)

Le numéro entre parenthèses se tape dans la recherche du site.

- [ ] **1 ×** [interrupteur Pololu 2808](https://www.gotronic.fr/art-module-bouton-poussoir-on-off-6a-2808-24231.htm) (34128), 5,95 € R
- [ ] **1 ×** [wattmètre DFRobot SEN0291](https://www.gotronic.fr/art-module-wattmetre-i2c-gravity-sen0291-29538.htm) (36319), 7,80 € R
- [ ] **2 ×** [diode 1N5819](https://www.gotronic.fr/art-1n5819-104.htm) (44016), 0,30 € R. Une de rechange.
- [ ] **1 ×** [fusible réarmable RUEF090](https://www.gotronic.fr/art-polyswitch-ruef090-11358.htm) (22730), 0,35 € R. 0,9 A. Épuisé : [RXEF075](https://www.gotronic.fr/art-polyswitch-rxef075-5821.htm) (09754), 0,70 € R. Pas de RXEF050 : trop faible à chaud.
- [ ] **1 ×** [bouton vert R1829G](https://www.gotronic.fr/art-bp-vert-r1829g-4253.htm), 1,20 € R
- [ ] **1 ×** [condensateur 470 µF 16 V](https://www.gotronic.fr/art-condensateur-radial-470uf-16v-3386.htm) (04947), 0,20 € R
- [ ] **1 ×** [condensateur 1000 µF 16 V](https://www.gotronic.fr/art-condensateur-radial-1000uf-16v-230.htm) (04952), 0,35 € R
- [ ] **1 ×** [sachet de 10 résistances 22 kΩ](https://www.gotronic.fr/art-10-resistances-1-4w-22k-8486-2585.htm) (04052), 0,20 € R
- [ ] **1 ×** [sachet de 10 résistances 330 Ω](https://www.gotronic.fr/art-10-resistances-1-4w-330-8486-2570.htm) (04030), 0,20 € R. Deux servent : la coupure, et la décharge du condensateur de 1000 µF.
- [ ] **1 ×** [foret HSS de 1,5 mm](https://www.gotronic.fr/art-foret-hss-1-5-mm-7173.htm) (13269 ou 30385), 0,60 € R. Pour agrandir à la main les trous des palonniers.
- [ ] **4 ×** [borne à leviers Wago 221-415](https://www.gotronic.fr/art-borne-a-leviers-wg415-24510.htm) (48709), 4,80 € R
- [ ] **1 ×** [40 fils Dupont femelle-femelle 20 cm](https://www.gotronic.fr/cat-cables-de-connexion-rapide-1733.htm) (12322, page de rayon), 3,95 € R
- [ ] **3 longueurs de** [gaine thermorétractable](https://www.gotronic.fr/cat-gaine-thermoretractable-1029.htm) (page de rayon) : Ø 2,4 ; 4,8 ; 9,5, 4,30 € E
- [ ] ◆ **1 ×** [multimètre UNI-T UT131A](https://www.gotronic.fr/art-multimetre-digital-ut131a-39561.htm), 19,90 € R
- [ ] **1 ×** [pince à dénuder 0,2 à 3 mm](https://www.gotronic.fr/cat-pinces-a-denuder-178.htm) (13808, page de rayon), 7,90 € R
- [ ] **1 ×** [pince coupante HT109](https://www.gotronic.fr/art-pince-coupante-ht109-7546.htm) (13801), 7,40 € R
- [ ] **1 ×** [jeu de 6 tournevis JT02](https://www.gotronic.fr/art-jeu-de-6-tournevis-jt02-7561.htm) (13816), 6,90 € R
- [ ] ◆ **1 ×** [station de soudage Velleman VTSS7](https://www.gotronic.fr/art-station-vtss7-26014.htm), 27,90 € R. 48 W, 160 à 480 °C, panne de 1,2 mm. Support de fer et éponge fournis d'après la notice : le vérifier sur la fiche.
- [ ] **1 ×** [lunettes de protection B302, EN166](https://www.gotronic.fr/art-lunettes-de-securite-48036.htm) (30357), 2,90 € R
- [ ] **3 ×** [sachet de 10 écrous à blocage M3](https://www.gotronic.fr/art-10-ecrous-a-blocage-m3-6512.htm) (11525), 1,05 € R. Besoin : **20**. 10 de rechange.
- [ ] **1 ×** [100 colliers nylon 2,5 × 100](https://www.gotronic.fr/art-100-colliers-tf3-100-6656.htm) (11800), 1,20 € R. Besoin : **11** dans le robot, une dizaine sur la planche d'essai. Un seul ne fait pas le tour des modules : ils se posent par paires, bout à bout.
- [ ] Port en point relais, 4,50 € R

### 4. Amazon.fr, une seule commande (110 €)

- [ ] **2 ×** [lot de 8 servos MG90S 180°](https://www.amazon.fr/dp/B0FF4DV9CF), 35,98 € R. Deux lots **identiques**. Pas de version 360°.
- [ ] ◆ **1 ×** [étain sans plomb 0,8 mm avec flux, 100 g](https://www.amazon.fr/dp/B0C6PYFPWY), 9,55 € R
- [ ] **1 ×** [ESP32 30 broches USB-C, avec câble](https://www.amazon.fr/dp/B0D1JYD3RF), 11,99 € R. Vérifier sur les photos : **30 broches déjà soudées, 4 trous de fixation à 47 × 23,4 mm** (cote souvent donnée sur un dessin de la fiche ; d'autres cartes à 30 broches diffèrent). Pas de modèle à 38 broches.
- [ ] **1 ×** [PCA9685 16 voies](https://www.amazon.fr/dp/B0BKZC1XWR), 6,99 € R. **Connecteurs et bornier bleu ou vert déjà soudés**, sinon 50 soudures de plus.
- [ ] **1 ×** [MPU6050 GY-521](https://www.amazon.fr/dp/B07NP2WF7J), 6,99 € R
- [ ] **1 ×** [lot de 5 porte-fusibles « mini » en ligne, 16 AWG](https://www.amazon.fr/dp/B078X89XNL), avec fusibles et pince, 8,99 € R. **Vérifier qu'un fusible 5 A (brun clair) est dans le lot.** Porte-fusible fermé : 44 × 26 × 13 mm au plus.
- [ ] **1 ×** [interrupteur à bascule KCD1](https://www.amazon.fr/dp/B0FJN9BBGZ), 6,50 € E. **Rouge, 2 cosses, découpe 19,5 × 13, sans voyant.**
- [ ] **1 ×** [coffret de 1200 vis autotaraudeuses M2, tête ronde](https://www.amazon.fr/dp/B09PG7PBYV), 10,49 € R. Besoin : **48 vis M2×5** (pas M2×6) et **40 vis M2×8**. Des **M2×10** dans le coffret sont un plus : il en faut 36 si vos servos demandent des cales de 2,4 ou 2,9 mm. **Nombre par longueur non lu sur la fiche : avant de payer, vérifier sur la photo au moins 50 M2×5 et 50 M2×8.** Sinon : n'importe quel coffret de vis M2 autotaraudeuses à **tête ronde ou cylindrique** (pas fraisée) qui en annonce autant. Les essais sur table en prennent déjà 6 M2×8 et 4 M2×5, qui resservent dans le robot.
- [ ] **1 ×** [coffret de vis M3 à six pans creux](https://www.amazon.fr/dp/B0CJ5JMC1D), 9,98 € R. À tête bombée. Besoin : **36 vis M3×8 et 14 vis M3×12**. La fiche annonce 50 de chaque.
- [ ] Ports, 3,00 € E. Préférer « expédié par Amazon ».

### 5. Magasin (8 €)

- [ ] **1** cutter, 2,50 € E
- [ ] Colle cyanoacrylate, 3,00 € E
- [ ] **1** rouleau de ruban isolant d'électricien, 2,50 € E
- [ ] À récupérer, rien à payer : une planche en bois sèche d'environ 30 × 40 cm, sinon un carton rigide ; 34 pièces de 50 centimes ; une pince à épiler ; une règle graduée ; un stylo et du ruban de papier pour 18 étiquettes (sinon du papier tenu par du ruban isolant) ; un peu de pâte adhésive

### Essai de couple, avant l'étape 2

- [ ] Imprimer le plateau 0 (`../impression/LISEZMOI.md`). Le Moyeu tourne dans la Réglette, 2 vis M2×8 entrent jusqu'à la tête dans son bloc M2 sans le fendre, chaque module entre dans le gabarit.
- [ ] Un MG90S et un MG92B : câble plus bas que la marche « FIL 8 », longueur du câble, trous du palonnier, épaisseur des cales (une valeur par modèle) (`../specs/sans_outils_v4.md`, §6).
- [ ] Souder et câbler sur la table, faire les mesures du montage.
- [ ] Un MG90S doit lever **172 g** à 10 cm, un MG92B **265 g** (22 puis 34 pièces de 50 centimes, voir `../specs/sans_outils_v4.md`, §6).
- [ ] **Échec : renvoyer le lot, ne pas passer à l'étape 2.** Un achat en ligne se retourne en principe sous 14 jours : faire l'essai dès réception.

## Étape 2 : monter le robot (7 €)

### 6. Magasin : bricolage, mercerie, supermarché

- [ ] **2** attache-câbles velcro réutilisables de 20 cm, **16 mm de large au plus**, 3,00 € E. Double face : crochets d'un côté, boucles de l'autre. Pas une bande à coudre en deux parties. L'un des deux sera recoupé à 7 mm de large.
- [ ] Petit tube de graisse **silicone**, rayon plomberie, 4,00 € E. Pas de graisse au pétrole.
- [ ] Mousse de 2 mm : à récupérer dans un emballage

## Payer moins

| Choix | Total | Ce que ça coûte |
|---|---|---|
| FlashRC a les 6 MG92B | **361 €** | rien |
| 2 MG92B au lieu de 6 | 348 € | marge de couple juste suffisante, balance obligatoire, programme et pièces à modifier. **Déconseillé** |

**En option, non compté** : [panne plate de 3 mm DS7](https://www.gotronic.fr/art-panne-de-rechange-ds7-25968.htm), 2,20 € R. Plus facile pour les cosses de la bascule et le fil AWG20, trop large pour les petits trous.

**Si un article manque** : lunettes [Goodway EN166](https://www.amazon.fr/dp/B07YNR39D4), 9,24 € R ; [60 écrous frein M3](https://www.amazon.fr/dp/B0CG8JM84S), 7,49 € R ; [100 colliers](https://www.amazon.fr/dp/B09YCY5HG1), 3,30 € R. [Intermodel](https://www.intermodel.fr/) affiche la [batterie EGOBATT 1100 mAh 2S](https://www.intermodel.fr/accus-batteries/9311-accu-life-1100mah-2s-25c-egobatt-pichler-batterie-2s-25c-life-egobatt-1100mah.html) à 16,90 € R (dimensions à vérifier : 108 × 46 × 18 mm au plus), le e430 à 28,90 € R, le MG92B à 11,90 € R et le [cordon MPX](https://www.intermodel.fr/cordons-et-prises-de-charge/3284-cordon-de-charge-mpx-intermodel-banane-charge-mpx-cordon.html) à 4,30 € R. Stocks contradictoires selon les pages.
