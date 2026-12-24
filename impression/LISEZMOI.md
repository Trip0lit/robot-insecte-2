# Plateaux d'impression, version 5

Lit 256 × 256 (Bambu A1, P1 ou X1). Toutes les pièces restent à plus de 10 mm du bord. Rien n'a encore été imprimé.

| Ordre | Fichier | Matière | Contenu | Supports |
|---|---|---|---|---|
| 0 | `0-a-imprimer-en-premier.3mf` | PETG, 73 g | gabarit des modules, réglette d'essai avec un moyeu et un capuchon, bride de servo | non |
| 1 | `1-outils-montage.3mf` | PETG, 67 g | 2 gabarits de patte (G, D), 2 gabarits de hanche et leur pion, levier de couple, tréteau, étiquette, 2 bouchons | non |
| 2 | `2-robot-petg-chassis-hanches.3mf` | PETG | 2 plaques, 6 coxas, support et étage puissance, 1 flasque palonnier, 1 cale de batterie, 12 cales de servo | coxas |
| 3 | `3-robot-petg-pattes.3mf` | PETG | 6 tibias, 5 flasques palonnier, 6 flasques roulement, 18 moyeux, 18 capuchons, 8 colonnes, visière, 2 orbites, scutellum, berceau du porte-fusible, 3 cales de batterie, 24 cales de servo | tibias, scutellum |
| 4 | `4-robot-pla-coque.3mf` | PLA, 48 g | pronotum, élytres, pygidium, tête, 2 mandibules, porte | pronotum, pygidium |
| 5 | `5-robot-tpu.3mf` | TPU, 6 g | 6 patins, 2 antennes | non |

Les plateaux 2 et 3 font 206 g de PETG à eux deux, hors supports. Durées : à lire dans le logiciel de tranche.

Les coxas, tibias et flasques sont gravés **G** (gauche du robot) ou **D** (droite). Ne pas les mélanger : ils sont en miroir.

## Avant les plateaux 2 et 3

1. **Moyeu dans la réglette.** L'enfiler dans les trois trous. Il doit tourner sans forcer et sans ballotter dans celui à **2 points** (Ø 9,70, la cote du robot). Sinon, voir « Compensation des trous ».
2. **Vis M2 dans la réglette.** Le bloc marqué **M2** a deux trous de Ø 1,65, profonds de 8,5, comme ceux du robot : un debout (dessus, comme les plots des cartes) et un couché (sur le côté, comme les coxas et les tibias). Y visser une M2×8. Elle doit mordre et **entrer jusqu'à la tête**, à la main, sans fendre le bloc. S'arrêter dès que la tête touche. Si elle tourne dans le vide ou si le bloc se fend : ne pas imprimer les plateaux 2 et 3, le diamètre est à corriger dans le modèle.
3. **Gabarit des modules.** Chaque pièce reçue doit entrer dans son logement. Sinon, ne pas imprimer la pièce concernée.
4. **Câble du servo.** Poser un servo de chaque modèle debout sur le gabarit, contre la marche **FIL 8**. Son câble doit sortir plus bas que le dessus de la marche. Sinon, il ne passera pas dans la coxa ni dans le tibia.
5. **Épaisseur de cale.** Le même servo contre l'escalier, son oreille au-dessus des marches. La plus haute marche qui passe donne l'épaisseur gravée devant. **1.4** : les cales des plateaux 2 et 3 vont bien. Autre valeur : imprimer `cales/cales-<valeur>.3mf` (38 pièces). **0** : pas de cale.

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
| Plaques, flasques | 2 | 15 % |
| Coxas, tibias, support et étage puissance, élytres, pronotum | 3 | 15 % |
| Colonnes | 4 | 40 % |
| Moyeux, capuchons | 4 | 100 % |
| Patins (TPU) | 3 | 60 % |

Masse prévue du robot : environ 794 g, dont 76 g estimés (modèle 3D, rien de pesé). Tout imprimer à 100 % dépasserait le plafond de 830 g.

