# Relecture de la version 6, et ce qu'elle a changé

24/12/2026. Deux relecteurs indépendants, des programmes et non des personnes, ont repris la version 6 (commit `5f61dbb`) : l'un l'électricité et le programme, l'autre la mécanique et l'impression. Chaque constat a été revérifié avant correction. Le résultat est la **version 6.1**.

**Rien n'a encore été imprimé, monté ni essayé en vrai.** Tout ce qui suit est calculé, simulé ou mesuré sur le modèle 3D. Cette relecture ne remplace pas celle d'une personne qualifiée.

## Verdict

La version 6 **n'était pas constructible telle qu'écrite** : 2 points bloquants, 5 majeurs, 14 mineurs. Tous sont confirmés. Tous sont corrigés, sauf un, qui dépendait d'un achat : le TPU. **La version 6.2, le même jour, s'en passe.**
Un seul plateau d'impression change, le plateau 0. Aucune pièce du robot n'est modifiée. Le total reste à 380,60 €, TPU non compris.

## Bloquants

| Constat | Vérification | Correction |
|---|---|---|
| **Le condensateur de 1000 µF ne se vidait pas après la coupure.** W2 restait à plusieurs volts : les essais au multimètre échouaient, même avec un câblage juste, et le bouton vert pouvait ne plus tenir | Confirmé par calcul : 5,6 V après 6 s | Une 330 Ω du sachet déjà acheté, soudée en travers de ses pattes : moins de 0,3 V en 1,0 à 1,3 s. Elle chauffe de 0,16 W au plus, pour 0,25 W admis. 31 soudures au lieu de 29. Délais attendus corrigés partout |
| **Colliers trop courts** : un 2,5 × 100 fait 69 mm de tour au plus, il en faut 69 à 90 | Confirmé sur le modèle | Deux colliers enchaînés, têtes sur les côtés. 11 au lieu de 6, dans le sachet de 100. Les câbles voisins ont été écartés des têtes |

## Majeurs

| Constat | Vérification | Correction |
|---|---|---|
| **Téléphone en veille** : 10 s plus tard, le robot se couche sans rien dire, peut-être pendant que l'on glisse du papier sous ses pieds | Confirmé en simulation | Le délai reste : c'est une protection. Le motif s'affiche, la page et la notice préviennent |
| **W3 enclenchée avant d'être câblée**, dans un couloir de 15 mm | Confirmé | Ses deux fils se posent avant, à la même étape que W2 |
| **Sangles de batterie** impossibles à serrer robot fermé, et la sangle avant passait sous les patins ronds | Confirmé sur le modèle | Bouts vers le bas, sous le ventre ; sangle avant coupée à 7 mm, derrière les patins ; attache-câbles double face |
| **Le TPU manquait dans la liste d'achats** | Confirmé | Quantités de filament écrites. **Réglé en version 6.2** : patins et antennes redessinés en PETG, plus de TPU |
| **Palonniers vissés dans le Levier sans les percer** : le nylon se fend | Confirmé | Perçage à 1,5 mm avant, pour les deux modèles |

## Mineurs

| Constat | Correction |
|---|---|
| Mémoire de l'ESP32 bloquée : la coupure ne partait jamais | GPIO23 est relâchée pendant l'écriture : le circuit est censé couper seul |
| Échelle réglée avant l'horloge : l'erreur comptait deux fois | Ordre inversé |
| Les textes disaient les essais refusés sans capteur de courant | Textes corrigés : le programme ne refuse que sur USB |
| L'ARRÊT effaçait l'alerte « la coupure n'a pas agi » | L'alerte reste |
| En panne, « Centrer » et « Enregistrer » ne répondaient rien | Message « refus : ARRÊT d'abord », avec la panne |
| La 22 kΩ ne se lit pas tout de suite | « Attendre 30 s » |
| Pattes du 1000 µF à gainer, dit nulle part | Ajouté à la soudure |
| MPU6050 à poser à plat ; « étape suivante » fausse | Texte corrigé |
| Papier glissé sous un pied qui porte déjà | Bandes posées avant « Se lever » |
| Essai de couple 8 % trop indulgent, fait vers 6,5 V | 22 et 34 pièces au lieu de 20 et 31 |
| 3MF importés « géométrie seulement » : supports perdus | Mode d'emploi : « Ouvrir un projet » |
| Prise verte jamais rebranchée avant la mise à niveau | Ajouté |
| 12 capuchons à tirer au lieu de 18 | Corrigé |
| Gabarit de la bascule plus mince que le robot | Paroi de 2 mm et trou du pygidium : plateau 0 refait |

L'ancien tableau de lever, sans facteur dynamique, est aussi retiré de `specs/calculs_sortie.txt`.

## Ce que la relecture a refait et retrouvé

- **Marges de couple** à 6,0 V, avec la vraie forme du patin, dans 95 % des cas : 2,19 pour se lever, 1,58 pour ramener les pattes, 2,04 en marche. Critère : 1,5.
- **Fichiers d'impression** : volumes, encombrements, hauteurs et quantités identiques au modèle.
- **Visserie** : modèle, notice et achats concordent.
- **Audit externe** : corrections présentes dans les pièces, le programme et les schémas ; les deux restées à moitié faites (W3, textes des essais) le sont maintenant.

## Contrôles relancés sur la version 6.1

- Programme : 604 contrôles d'états, cinématique, page web dans un navigateur, compilation pour ESP32. Tout passe. Les 6 lignes corrigées, remises en l'état d'avant une par une, sont toutes vues par les essais.
- Modèle : aucune pièce ne se chevauche, ni debout, ni dans 13 poses extrêmes rejouées. Fils de puissance et de bus : 0,3 mm de jeu calculé au moins autour des pièces, sauf les deux fils du bout du PCA9685, à 0,2 mm de son condensateur.
- Les 6 autres plateaux et les cales sont identiques, au triangle près, à ceux de la version 6.

## Ce qui reste ouvert

- **La souplesse des nouveaux patins en PETG** (version 6.2) : calculée, pas mesurée. Le plateau 6 en contient 2 de rechange.
- **Un pied qui accroche** fait caler son servo : marge calculée 0,93, il faudrait 1,5. D'où le sol plat, lisse et dur.
- **Pièces achetées jamais tenues en main** : porte-fusible, bascule, palonniers, seuil OFF du 2808. Le gabarit du plateau 0 et les essais sur table sont là pour ça.
- **Avant toute mise sous tension**, faire vérifier le dessin, le câblage et la batterie par une personne qualifiée.
