# Réponse à l'audit externe de la version 5

24/12/2026. L'audit portait sur le commit `7b0c104`. Il annonçait 6 défauts bloquants, 15 majeurs et 6 mineurs. Chaque point a été revérifié sur les fichiers, le modèle et le code avant d'être corrigé. Le résultat est la **version 6**.

**Rien n'a encore été imprimé, monté ni essayé en vrai.** Les valeurs ci-dessous sont calculées, simulées ou mesurées sur le modèle 3D.

## Verdict

L'audit avait raison de dire « ne pas imprimer ni câbler en l'état ». Sur les 6 bloquants, **5 sont confirmés et 1 ne l'est pas** (B1). Les points majeurs et mineurs sont confirmés en tout ou partie.

| Point | Notre vérification | Ce qui change dans la v6 |
|---|---|---|
| **B1** Numéros décalés dans les 3MF | **Non confirmé.** Bambu Studio lit ce fichier par rang d'objet, à partir de 1 : les réglages tombaient sur les bonnes pièces | Numéros refaits quand même, pour que les deux lectures donnent le même résultat. Une seule hauteur de couche par plateau |
| **B2** Porte-fusible trop gros | Confirmé | Porte-fusible « mini » de moins de 1,5 cm d'épaisseur, logement de 44 × 26 × 13 mm, nouveau Berceau, contrôle au gabarit avant d'imprimer |
| **B3** Quelques pattes portent tout | Confirmé, le plus important | Patins ajourés souples, mise à niveau des six pieds depuis la page, calcul des appuis au hasard des hauteurs |
| **B4** Masse du 2808 par le faisceau I2C | Confirmé | Fil AWG20 direct du 2808 à W4. La vis GND du SEN0291 reste libre |
| **B5** ESP32 : tension et fusible réarmable | Confirmé pour le fusible, tension moins basse que prévu | RUEF090 à la place du RXEF050 ; plus de diode en série avec les servos |
| **B6** Chien de garde à 1 s | Confirmé | 3 s, et la tâche système du cœur 0 n'est plus surveillée |
| **M1** Couloir de 15 mm | Confirmé | W2, W3 et W4 se câblent dans la main, puis s'enclenchent |
| **M2** Plateau 3 trop chargé | Confirmé | Petites pièces sur un plateau à part, bordures et rechanges ; cales à part |
| **M3** Palonniers qui éclatent | Confirmé | Foret HSS de 1,5 mm dans un manche imprimé ; trous oblongs dans les flasques |
| **M4** Fond de 0,8 mm sous les vis | Confirmé | Fond de 3,2 mm, 1,4 mm sous les têtes, qui sont noyées |
| **M5** Vis de pivot trop justes | Confirmé | 0,9 mm entre la vis et le servo au lieu de 0,4 ; la vis traverse toute la bague en nylon |
| **M6** M3 vissées dans le plastique | Confirmé pour la porte, en partie ailleurs | Écrous frein prisonniers pour la porte ; colonnes de Ø 8 pleines |
| **M7** Tension des servos en charge | Confirmé | Les deux diodes 1N5822 disparaissent ; les marges se calculent avec la chute de tension |
| **M8** Lever depuis le ventre | Confirmé | Calcul refait avec facteur dynamique, frottement et 830 g |
| **M9** Chaleur | En partie | Plus de diodes ; servo bloqué vu bien plus tôt |
| **M10** Fusible de 7,5 A | Confirmé | 5 A. Il ne couvre toujours pas 5 à 7 A, c'est écrit |
| **M11** Circuit de coupure | Confirmé | 330 Ω sur GPIO23, 30 s d'attente entre deux essais, plus de pattes de diodes nues |
| **M12** Fils trop courts | Confirmé | Rallonges de 15 ou 20 cm seulement, queues AWG20 de 7 cm vers les bornes |
| **M13** Écriture pendant la coupure | Confirmé | Le motif s'écrit avant de couper, sauf surintensité où l'on coupe d'abord |
| **M14** Courant de GPIO23 | Confirmé | Force réduite avant de passer en sortie ; 10 mA au plus avec 330 Ω |
| **M15** 16 servos en phase | Confirmé | Départs décalés : 2 impulsions au plus en même temps |
| **m1** Pièces à vérifier | Confirmé, **ne peut se faire qu'à l'achat** | Trois points écrits dans la liste d'achats et contrôlés au gabarit |
| **m2** Vis M2×8 avec cales | Confirmé | Avant-trous de 7,5 mm ; M2×10 si les cales font 2,4 ou 2,9 mm |
| **m3** Plaque basse seule | Confirmé | 2,4 mm au lieu de 2 ; deux essais de résistance ajoutés |
| **m4** Vue 3D incomplète | Confirmé | Toutes les liaisons du tableau y sont, sauf les LED facultatives ; fil noir de 25 cm |
| **m5, m6** Programme | Confirmé | Lectures sous verrou, essai refusé sur USB, temps morts retirés |

## Les points qui méritent une explication

### B1. Pas de réglages décalés
Le fichier `layer_config_ranges.xml` ne porte pas l'identifiant de l'objet, mais son rang. Le code de Bambu Studio (`bbs_3mf.cpp`) va chercher la plage d'un objet à « rang + 1 ». Nos fichiers suivaient cette règle. L'audit a comparé deux numérotations différentes, ce qui donne l'impression d'un décalage.
La remarque sur les hauteurs de couche mélangées est juste : chaque plateau est maintenant à 0,20 mm, les cales à 0,10 mm dans leurs propres fichiers.

### B3. Six pieds qui portent vraiment
Marge de couple du servo le plus chargé, à 830 g et 6,0 V. Il faut 1,5 ; au-dessous de 1, le servo cale. Premier nombre : 95 % des tirages font mieux. Second : le pire de 1500 tirages.

| Situation | v5, pieds non réglés | v6, pieds non réglés | **v6, pieds réglés** |
|---|---|---|---|
| Se lever | 1,14 / 1,05 | 1,34 / 1,09 | **2,09 / 1,77** |
| Ramener les pattes | 1,13 / 1,07 | 1,25 / 1,08 | **1,59 / 1,36** |
| Marcher | 1,37 / 1,11 | 1,61 / 1,24 | **2,03 / 1,65** |

En marche, trois pattes ou moins portaient tout dans 39 % des tirages. Avec les patins ajourés et le réglage : 0 %.
Le réglage est donc **obligatoire**. La notice le place avant le premier pas, avec une bande de papier sous chaque pied. La souplesse du patin est calculée (2,4 N/mm), pas mesurée. Avec un TPU plus ferme que prévu, ramener les pattes tombe à 1,49. Calcul : `specs/appuis.py`.

### B5, M7, M9. Pourquoi il n'y a plus de diode
Les deux 1N5822 perdaient 0,4 V en marche et 0,6 V en pointe, juste à côté du 2808. Un simple fil les remplace. Le rail des servos est calculé à 6,31 V en marche et 5,83 V en pointe. L'ESP32 garde 5,3 V à son entrée au plus creux ; il lui en faut environ 4,5.

Le prix à payer : batterie pleine, les servos voient 6,6 à 6,8 V. Le MG92B est donné pour 6,6 V, **le MG90S pour 6,0 ou 6,6 V selon les fiches**. Il peut s'user plus vite. Si des MG90S chauffent, une seule diode Schottky de 8 A au moins prend la place du fil.

Le 2808 est donné pour 55 °C d'échauffement à 3 A. La marche demande 2,2 A en moyenne, et le programme coupe à 3,0 A de moyenne au lieu de 3,5. Le Pronotum au-dessus a déjà des fentes d'aération, il reste en PLA. **Sa température réelle est inconnue** : la notice demande de contrôler après 2 minutes.

Un servo bloqué en marche se voit en 8 s dans la simulation, 26 s au pire dans le calcul, au lieu d'environ 50 s.

### B6. Chien de garde
L'essai « programme bloqué » coupe tout en 3,6 s dans la simulation. Les tests sur PC remplaçaient cette fonction par du vide ; ils la simulent maintenant.

### M6. Où il reste des vis dans le plastique
- **Porte de batterie** : deux écrous frein prisonniers, car on la démonte à chaque charge.
- **Colonnes** : montées une seule fois. Diamètre 8 au lieu de 6, pleines. Contrainte calculée d'environ 1,1 MPa sous 26 N, pour 10 MPa admis.
- **Poteau du flasque roulement** : inchangé. Un écrou prisonnier y enlèverait la moitié de la matière.

### M10. Ce que le fusible ne fait pas
Un fusible de 5 A ne fond pas vite entre 5 et 7 A. Il protège d'un court-circuit franc. Au-delà de 7,8 A pendant 0,2 s, c'est le programme qui coupe. Entre les deux, la bascule rouge reste le seul arrêt d'urgence.

### m3. Résistance des pièces
Une patte porte deux fois 830 g. PETG limité à 10 MPa.

| Pièce | Coefficient | Critère |
|---|---|---|
| Coxa | 3,66 | 3 |
| Tibia | 3,44 | 3 |
| Fémur ; pied accroché | 5,69 ; 4,81 | 3 |
| Plaque haute, milieu ; arrière | 3,56 ; 3,88 | 3 |
| **Plaque basse seule**, milieu ; arrière | **2,56 ; 3,15** (flèche 1,09 et 0,76 mm) | 2 |

La plaque basse a un critère plus bas, car la plaque haute porte avec elle en réalité. Au milieu, elle resterait sous 3 si elle portait seule. Les vis M2 et le Support puissance n'ont pas d'essai de ce type.

## Conseils non suivis

| Conseil | Raison |
|---|---|
| Régulateur 6 V de 8 à 10 A | Pas la place sous la coque, de la chaleur en plus, et du budget. Supprimer les diodes rend l'essentiel de la tension |
| Deuxième borne pour la masse | Inutile : une fois la masse du SEN0291 libérée, W4 a ses 5 places, toutes prises |
| Transistor sur la broche OFF | 330 Ω et 22 kΩ limitent le courant à environ 0,1 mA quand GPIO23 est relâchée. La broche peut quand même dépasser 3,6 V pendant l'essai « carte muette » |
| Protection TVS de 6,8 V | Trop proche de la tension de la batterie pleine. Sans diode, le courant de retour des servos repart vers la batterie |
| Condensateur sur l'entrée de l'ESP32 | L'entrée ne descend plus assez bas pour en avoir besoin, d'après le calcul |
| Entretoises métalliques | Colonnes imprimées suffisantes d'après le calcul |
| Masse sous 750 g | 804 g calculés, dont 76 g estimés. Le plafond de 830 g est tenu dans les calculs |

## Ce qui reste ouvert

1. **Rien n'est mesuré.** L'essai de couple d'un servo de chaque modèle, sur la table, décide de la suite.
2. **Un pied qui accroche** fait caler le servo : marge 0,93 pour 1,5. Sol plat, lisse et dur seulement.
3. **Fil VIN de l'ESP32 débranché** alors que GPIO23 est relié : aucune coupure automatique n'est assurée. Reste la bascule rouge.
4. **Seuil de la broche OFF du 2808** non publié : seuls les essais de coupure de la notice disent si elle agit.
5. **MG90S au-dessus de 6,0 V** : usure possible.
6. **À vérifier avant de payer** : trous de l'ESP32 à 47 × 23,4 mm, forme de la prise MPX, longueur des rallonges, taille du porte-fusible, prix et stocks.
7. **Une personne qualifiée** doit relire le dessin, le câblage de puissance et la batterie avant la première mise sous tension.

## Contrôles refaits sur la v6

- Modèle : 243 corps, aucun contact trouvé dans 178 positions : 129 tirées du vrai programme (se lever, marcher dans cinq directions, se coucher) et 49 aux limites des articulations. Les câbles ne sont pas compris.
- Programme : 576 contrôles d'états et 58 de la page passent sur PC ; il se compile pour le vrai ESP32 (cœur 2.0.17).
- Plateaux : chaque pièce est dans le lit de 256 mm, à 5 mm au moins de sa voisine.
- Notice : 92 étapes, les vis et les écrous comptés étape par étape.
- Achats : 380,60 € au plus probable, pour un budget de 382 €.
