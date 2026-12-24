# Réponse à l'audit de la version 6.2

24/12/2026. L'audit compte 2 points bloquants, 9 majeurs et 3 mineurs. Chacun a été vérifié dans les fichiers, puis corrigé : c'est la **version 6.3**.

> **Tout reste calculé ou simulé.** Rien n'a été imprimé, monté ni mesuré. Faire vérifier la conception, le câblage de puissance et la batterie par une personne qualifiée avant la première mise sous tension.

L'audit renvoie souvent à un « audit v6 » précédent (« hérité de B2 v6, non corrigé »). **Ce document n'a jamais été reçu ici** : les points qu'il aurait signalés n'avaient donc pas pu être traités. Ils le sont maintenant.

## L'erreur principale

La version 6.2 affirmait que les six patins en C glissaient « dans le même sens, donc sans forcer sur les hanches ». **C'était faux, l'audit a raison.** Les lames des quatre pattes d'angle étaient à ±45°, et toutes poussaient dans le sens de rotation de leur hanche. L'essai de résistance, lui, ne comptait qu'un appui vertical.

## Point par point

| N° | Vérifié | Ce qui a changé | Contrôle |
|---|---|---|---|
| **B1** VIN et 3V3 permutés | Confirmé. Les deux dessins obligeaient à inverser gauche et droite | **Un seul dessin**, la carte telle qu'on la voit : retournée, broches vers soi. On la visse d'abord, on enfiche ensuite. Trois bips obligatoires, sur la planche **et** dans le robot : 3V3–VCC, VIN–bande de la 1N5819, et aucun entre 3V3 et VIN | [`CABLAGE.md`](../CABLAGE.md), §4 ; notice, étapes 34, 75 et 80 |
| **B2** patins | Confirmé | Option 2 de l'audit : **anneau symétrique**, la semelle monte tout droit. Butées dans tous les sens. **Une vis, plus de colle.** Détail plus bas | 3 essais de résistance, objectif 3 : 3,3, 8,5 et 12,6 |
| **M1** VIN de l'ESP32 | Confirmé | 470 µF 16 V entre VIN et GND, après la diode, couché au dos de la carte. **Son effet est limité**, voir plus bas | `calculs.py`, à 6,0 et 5,8 V |
| **M2** pack à plus de 7,3 V | Confirmé | Coupure en **0,2 s** au lieu de 3 s, sur la tension brute, et dès l'allumage | 0,28 s simulé |
| **M3** batterie, sangle, colliers | Confirmé | Épaisseur maximale corrigée partout : **16 mm**, pas 18. Le collier du porte-fusible n'est plus au-dessus de la sangle | jeu batterie–collier 1,8 mm, sangle à côté |
| **M4** pièces trop légères | Confirmé | Flasques roulement : 3 parois, 30 %. Plaques haute et basse : 3 parois ; les plots des cartes deviennent pleins. **Écrous frein prisonniers** dans le pygidium. Objectif de la plaque basse remonté de 2 à **3**, comme les autres | plaque basse 3,33 et 3,51 |
| **M5** masse, bornier, 1000 µF | Confirmé | Plus de fil de masse entre le faisceau et le PCA9685 : sa masse vient de W4 seulement. Pas d'étain dans les bornes à vis. Condensateur **à côté** du bornier, jamais au-dessus | notice, étapes 16, 29 et 74 |
| **M6** triple ARRÊT | Confirmé | Un appui n'envoie plus qu'un ordre par chemin, et un second ordre n'efface plus le message | essais d'états et de page |
| **M7** antennes, semelles | Confirmé | Embase ronde de 3,25 mm, épaulement de 4,8 mm, 2 antennes de rechange. Plus de gant ni de ballon collé | 0 contact ; les trous de la tête ont bougé pour éviter les yeux |
| **M8** bouton vert, mise à niveau | Confirmé, **sauf la broche** | Bouton entre **A et la masse**. La page affiche le réglage de chaque pied et refuse au-delà de 3° (six appuis, 1,1 mm) | voir plus bas |
| **M9** place des câbles | Confirmé | Coque +4 mm, ESP32 +2 mm, élytres ouverts devant la borne W4 | au-dessus de l'ESP32 : 3,0 mm (1,3 avant) ; dessous : 4,7 à 7,9 mm (2,7 à 5,9) ; autour de W4 : 1,2 mm (0,4) |
| **m1** programme | Confirmé | Filtre actif dès la première mesure ; « Se coucher » retenu jusqu'à la fin du pas ; « Essai pattes en l'air » refusé en panne le dit | essais d'états |
| **m2** logement, résistance | Confirmé | Toit en pointe dans le logement du patin. **Deux 330 Ω bout à bout** : 0,04 W chacune au lieu de 0,16 W | vidage en 2,1 à 2,5 s : seuils de la notice relevés |
| **m3** documents | Confirmé | Masses, cotes, nombre de vis et versions mis à jour | relecture et recherche dans tous les textes |

## Trois choix à expliquer

**Le patin (B2).** L'audit recommandait un pied rigide avec un joint torique. Écarté : un joint de 3 mm est très raide, environ 80 N/mm par calcul. Or c'est la souplesse des pieds (2 à 4 N/mm) qui rattrape les 0,4 mm d'écart entre eux ; sans elle, deux ou trois pattes portent tout. L'anneau calculé fait 3,7 N/mm. Sans semelle collée, le PETG peut glisser sur un sol très lisse : un élastique fin autour de l'anneau est proposé, facultatif.

**Le condensateur (M1).** Il adoucit les pointes, il ne remplace pas une batterie chargée : à 0,35 A, 470 µF perdent 0,5 V en 0,7 ms. Batterie à 6,0 V et pointe de 5,8 A, il reste 4,7 V sur VIN pour 4,5 V demandés. À 5,8 V, un redémarrage reste possible. Le robot ralentit sous 6,1 V et se couche sous 5,8 V.

**Le bouton (M8).** L'audit proposait « ON et GND ». D'après la documentation du [Pololu 2808](https://www.pololu.com/product/2808), lue par extraits de recherche, ON attend une **tension** : le relier à la masse n'allumerait rien. Pour allumer sans jamais éteindre, le bouton relie **A** à la masse.

## Trouvé en corrigeant

- Un col de tibia aminci pour laisser passer la vis du patin **échouait** à l'essai (2,76 pour 3). Le col est revenu à 4,4 mm et le bourrelet est passé à 5,6 mm : 3,42.
- Rehausser la coque ne donnait rien autour de W4 : la paroi avant des élytres était à 0,4 mm sur le côté. Elle est maintenant ouverte.
- L'option à 2 servos forts ne tient plus le critère à la masse actuelle (1,44 pour 1,5) : elle est écartée des documents.

## Ce que ça coûte

| | 6.2 | 6.3 |
|---|---|---|
| Achats | 380,60 € | **380,80 €** (un condensateur) |
| Masse estimée | 805 g | **825 g**, plafond 830 g |
| Soudures | 31 | 33 |
| Marge de couple, pieds réglés, 95 % des tirages | 1,62 | **1,59** (critère 1,5) |
| La même, réglage des pieds oublié | 1,29 | **1,24** |

La version 6.2 affichait un peu mieux, mais avec un modèle de patin faux. Il ne reste que 5 g sous le plafond de masse.

## Ce qui a été vérifié

- 11 essais de résistance sur 11, tous à l'objectif de 3.
- Mouvements : 115 poses de marche tirées du vrai programme, dont 43 intermédiaires sur la géométrie définitive, et 49 poses aux butées : 0 contact.
- Programme : 650 contrôles d'états, 65 contrôles de la page, compilation pour ESP32 ; 16 erreurs introduites exprès, 16 détectées.

## Ce qui reste ouvert

1. **Rien n'a été construit.** Raideur du patin, couple des servos et jeux réels restent à mesurer.
2. **Un pied qui accroche** : marge 0,93, le servo peut caler. Sol plat et lisse seulement.
3. **MG90S au-dessus de 6,0 V** : ils voient jusqu'à 6,8 V batterie pleine, et certaines fiches s'arrêtent à 6,0 V. Ils peuvent s'user plus vite. Pas de correction dans le budget.
4. **Fil VIN de l'ESP32 débranché seul** : la coupure automatique n'est pas promise. Reste la bascule rouge.
5. **Seuil de la broche OFF du 2808** : non publié. Seuls les essais au multimètre diront si la coupure agit.
6. **Pack LiPo branché par erreur** : les servos le voient au moins 0,3 s, le temps du démarrage en plus. Entre 6,3 et 6,8 V, un LiPo presque vide ne se distingue pas d'un LiFe.
