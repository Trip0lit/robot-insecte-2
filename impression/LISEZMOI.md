# Plateaux d'impression, version 6.3

Lit 256 × 256 (Bambu A1, P1 ou X1). Toutes les pièces restent à plus de 10 mm du bord. Rien n'a encore été imprimé.

**Ouvrir chaque fichier comme un projet** : Bambu Studio, Fichier > Ouvrir un projet, un plateau à la fois. S'il propose d'importer « la géométrie seulement », refuser : les supports, les bordures et les réglages par pièce seraient perdus. Un message disant que le fichier ne vient pas de Bambu Lab est normal. Avant de lancer, vérifier que les supports sont cochés pour les pièces du tableau. (Lu dans le code de Bambu Studio, pas essayé.)

| Ordre | Fichier | Matière | Contenu | Supports |
|---|---|---|---|---|
| 0 | `0-a-imprimer-en-premier.3mf` | PETG, 72 g | gabarit des modules, réglette d'essai avec un moyeu et un capuchon, bride de servo | non |
| 1 | `1-outils-montage.3mf` | PETG, 71 g | 2 gabarits de patte (G, D), 2 gabarits de hanche et leur pion, levier de couple, manche de foret, tréteau, étiquette, 2 bouchons | non |
| — | `cales/cales-<valeur>.3mf` | PETG, 1 à 7 g | 38 cales de servo. **Une valeur par modèle de servo**, mesurée sur le vôtre (voir plus bas) | non |
| 2 | `2-robot-petg-chassis-hanches.3mf` | PETG | 2 plaques, 6 coxas, support et étage puissance | coxas |
| 3 | `3-robot-petg-pattes.3mf` | PETG | 6 tibias, 6 flasques palonnier, 6 flasques roulement | tibias |
| 4 | `4-robot-petg-petites-pieces.3mf` | PETG | 20 moyeux, 20 capuchons, 9 colonnes (18, 18 et 8 servent), 4 cales de batterie, visière, 2 orbites, scutellum, berceau du porte-fusible | scutellum |
| 5 | `5-robot-pla-coque.3mf` | PLA, 52 g | pronotum, élytres, pygidium, tête, 2 mandibules, porte | pronotum, pygidium |
| 6 | `6-robot-petg-patins-antennes.3mf` | PETG, 17 g | 6 patins et 2 de rechange, 2 antennes et 2 de rechange | non |

**Déjà imprimé avec la version 6.2 ?** Les plateaux 0 et 1, le plateau 4 et les cales n'ont pas changé. Les plateaux 2, 3, 5 et 6 sont à refaire, sauf ces pièces, identiques, que vous pouvez garder et retirer du plateau : coxas, support puissance, flasques palonnier, mandibules, porte.

**Filament à avoir**, supports et outils compris (estimé) : PETG 450 g, PLA 75 g. Pas de TPU.

Les plateaux 2, 3 et 4 font 225 g de PETG à eux trois, cales comprises, hors supports. Durées : à lire dans le logiciel de tranche.

**Pourquoi un plateau 4 ?** Les petites pièces hautes (moyeux, capuchons, colonnes) étaient mêlées aux pattes : une seule qui se décolle gâchait tout le plateau. Elles sont maintenant à part, avec une bordure de 4 mm autour des colonnes et des pièces qui tiennent sur peu de surface. **Une pièce ratée ne coûte plus que ce petit plateau.** Il y a des moyeux, des capuchons et une colonne d'avance.

Les coxas, tibias et flasques sont gravés **G** (gauche du robot) ou **D** (droite). Ne pas les mélanger : ils sont en miroir.

## Avant les plateaux 2 à 4

1. **Moyeu dans la réglette.** L'enfiler dans les trois trous. Il doit tourner sans forcer et sans ballotter dans celui à **2 points** (Ø 9,70, la cote du robot). Sinon, voir « Compensation des trous ».
2. **Vis M2 dans la réglette.** Le bloc marqué **M2** a deux trous de Ø 1,65, profonds de 8,5, comme ceux du robot : un debout (dessus, comme les plots des cartes) et un couché (sur le côté, comme les coxas et les tibias). Y visser une M2×8. Elle doit mordre et **entrer jusqu'à la tête**, à la main, sans fendre le bloc. S'arrêter dès que la tête touche. Si elle tourne dans le vide ou si le bloc se fend : ne pas imprimer les plateaux 2 à 4, le diamètre est à corriger dans le modèle.
3. **Gabarit des modules.** Chaque pièce reçue doit entrer dans son logement, porte-fusible compris (fusible posé, capot refermé). La bascule doit s'y enclencher et tenir : le logement a la paroi de 2 mm et le trou du pygidium. Les 4 trous de l'ESP32 tombent sur les picots, à 47 × 23,4 mm : d'autres cartes à 30 broches ont d'autres cotes. Sinon, ne pas imprimer la pièce concernée.
4. **Câble du servo.** Poser un servo de chaque modèle debout sur le gabarit, contre la marche **FIL 8**. Son câble doit sortir plus bas que le dessus de la marche. Sinon, il ne passera pas dans la coxa ni dans le tibia.
5. **Épaisseur de cale.** Le même servo contre l'escalier, son oreille au-dessus des marches. La plus haute marche qui passe donne l'épaisseur gravée devant. **Mesurer un MG90S, puis un MG92B : leurs valeurs peuvent différer.** Imprimer ensuite `cales/cales-<valeur>.3mf` pour chacun : il en faut 24 pour les MG90S, 12 pour les MG92B, le fichier en contient 38. **0** : pas de cale. **2,4 ou 2,9** : vis M2×10 aux servos à la place des M2×8.

6. **Bride de servo et tréteau.** Les 2 trous de la bride sont à Ø 1,65 : les M2×8 y taillent leur filet, comme dans le robot. Le tréteau s'imprime à l'envers, sans supports. Ses 2 trous ronds vont vers l'avant du robot ; l'arrière est court, pour laisser passer la porte de la batterie. Le robot doit s'y poser à plat sur ses 4 patins.

## Compensation des trous

Le réglage « XY hole compensation » agrandit **tous** les trous debout de la pièce, y compris les avant-trous des vis M2. À +0,1, un trou de 1,65 devient 1,75 à 1,85 selon le logiciel, et la vis peut ne plus tenir.

- Le moyeu force dans la réglette : ajouter 0,1, mais **seulement sur la plaque basse et les 6 flasques roulement** (réglage par objet). Ce sont les seules pièces qui tournent sur un moyeu, et elles n'ont aucune vis M2. Coxas et tibias : là, le moyeu doit être serré. S'il refuse d'entrer à fond, gratter le trou au cutter.
- Le moyeu ballotte : retirer 0,1 sur ces mêmes pièces.
- Laisser ce réglage à 0 pour toutes les autres : plaque haute, coxas, tibias, support puissance.
- Réimprimer la réglette seule avec le nouveau réglage avant de lancer les plateaux.

## Parois et remplissage : garder ceux des fichiers

Chaque pièce porte ses propres réglages. Les essais de résistance ont été calculés avec exactement ces valeurs.

| Pièces | Parois | Remplissage |
|---|---|---|
| Flasques palonnier | 2 | 15 % |
| **Flasques roulement** | **3** | **30 %** |
| **Plaques**, coxas, tibias, support et étage puissance, berceau, cales de batterie, élytres, pronotum | 3 | 15 % |
| Colonnes, moyeux, capuchons | 4 | 100 % |
| Patins | 4 | 100 % : la souplesse vient de leur anneau, pas du remplissage |
| Scutellum, orbites, antennes | 2 à 3 | 100 % |
| Visière ; porte ; tête et pygidium ; mandibules | 3 ; 3 ; 3 ; 2 | 40 % ; 30 % ; 20 % ; 10 % |

**Les plots des cartes, sur la plaque haute, sont pleins** : à 3 parois, les parois se touchent autour du trou de la vis M2. Aucun modificateur à ajouter dans Bambu Studio.

**Les patins sont des ressorts.** Leur anneau, épais de 0,84 mm, plie d'environ 0,8 mm sous le robot, ce qui aide les six pieds à porter ensemble. Les laisser **couchés** comme dans le fichier : debout, l'anneau casserait entre deux couches. **Jamais en PLA** : trop cassant pour plier à chaque pas. Ne changer ni le nombre de parois, ni l'échelle, ni la largeur de ligne. À la sortie du plateau, pousser une fois la semelle vers le manchon pour la libérer (notice, étape 46). Le logement du tibia a un toit en pointe, qui ne s'affaisse pas : le côté pointu est en haut sur le plateau.

Masse prévue du robot : environ 825 g, dont 76 g estimés (modèle 3D, rien de pesé). Tout imprimer à 100 % dépasserait le plafond de 830 g.


## Si le logiciel affiche une hauteur de couche inattendue

Tout doit être à **0,20 mm**, sauf les cales à **0,10 mm**. Les réglages par pièce se vérifient dans Bambu Studio, onglet « Objets ». Un audit externe craignait un décalage d'une pièce dans les anciens fichiers. Le code de Bambu Studio lit bien ces numéros comme prévu, mais les fichiers de la version 6 sont numérotés de façon que les deux lectures donnent le même résultat.
