# Audit mécanique et constructibilité : robot scarabée (dossier figé v1)

Auditeur indépendant, 23/12/2026. Aucune pièce du modèle ni aucun fichier du dossier n'a été modifié ; la reconstruction locale a seulement régénéré les deux fichiers de maillage de la copie du modèle. Rien n'a été construit : tout ce qui suit vient de mesures sur le modèle, de calculs ou de recherches.

Chaque chiffre est marqué **[M]** mesuré sur le modèle 3D ou le code exécuté, **[C]** calculé, **[E]** estimé.
Fichiers cités : `spec.md`, `electronique.md`, `nomenclature.csv`, `config.h`, `README.md` du dossier v1 ; `*.part.txt` du modèle.

## Verdict

**Le robot n'est pas constructible tel que dessiné : la fiche des 18 servos ne passe pas dans les trous de câble, et il faut le corriger avant d'imprimer les 12 pièces concernées.** Une fois ce point et les défauts majeurs corrigés, la mécanique est saine (aucune collision en marche, pièces assez résistantes) et la marche sur sol plat est crédible, mais avec une marge de couple inférieure à celle annoncée et un budget réel qui dépasse probablement 200 €.

Bilan : **1 bloquant, 9 majeurs, 14 mineurs.**

## 1. Défauts

### Bloquant

| N° | Défaut | Preuve | Conséquence | Plus petite correction |
|---|---|---|---|---|
| B1 | La fiche des servos ne passe pas dans le trou de sortie de câble (18 fois) | [M] Trou **fermé** de 5,4 × 4,2 mm : `coxa.part` l.61 et 63, `tibia.part` l.54, vérifié par coupe et lancer de rayons. La fiche fait 8 × 2,6 × 14 selon `spec.md` l.36. En biais non plus : la diagonale du trou (6,8 mm au plus) reste sous les 8 mm de la fiche [C]. Jeu du servo dans la poche : 0,2 mm au bout, donc aucun autre chemin | Un servo livré avec sa fiche ne peut pas être posé au fond de sa cage. Seul recours : extraire puis remettre 54 contacts, sans que le dossier le dise. À refaire à chaque remplacement | Élargir les trous à **8,8 × 4,2 mm**. Essayé sur une copie : aucune collision, tenue inchangée (coxa 4,42, tibia 3,21 pour un critère de 3) |

### Majeurs

| N° | Défaut | Preuve | Conséquence | Plus petite correction |
|---|---|---|---|---|
| M1 | Aucun ordre de montage, et l'ordre naturel échoue sur les 18 pivots | La tête fraisée M3 est au fond de la cage, **sous** le servo (`coxa.part` l.57-59, `spec.md` l.40) [M]. L'écrou frein se met de l'autre côté. Rien ne retient la vis : frottement de la tête d'environ 0,03 N·m en tirant à 30 N [C], contre 0,1 à 0,4 N·m pour un écrou frein M3 [E, non sourcé]. Le dossier ne contient pas de notice | Si le servo est posé d'abord, la vis tourne avec l'écrou : pivot impossible à serrer, puis à desserrer | Écrire l'ordre. Un ordre possible existe : **serrer l'écrou, clé dans la cage vide, puis poser le servo**. Hanche : plaque basse et 6 coxas d'abord, servos par le dessus, plaque haute en dernier. Fémur et genou : flasque roulement d'abord, servo, flasque palonnier en dernier |
| M2 | Marge de couple annoncée non tenue, genou milieu oublié | Masse réelle **766 g** (747 à 789) [C/E] contre 695 annoncés et 750 de plafond (`spec.md` l.113). Avec la méthode du dossier (vendeur −30 %, effort latéral 15 %, ×1,3) : **genou milieu en tripode 1,31**, **fémur avant/arrière en marche lente 1,30**, contre 1,5 visé [C]. Le genou milieu (0,88 kg·cm, MG90S) est absent du tableau l.18-22 ; la marche lente, qui charge plus les fémurs avant/arrière, n'a pas été comptée | Sol plat : ça marche, sans réserve pour des servos médiocres. Pied accroché (μ 0,5) : le genou milieu demande 1,73 kg·cm, plus que le couple crédible. Pente de 10° avec effort latéral, en tripode : plus de réserve | Deux constantes : `FOULEE_RAD_MAX` 21 → **10**, `R_DEBOUT` 55,5 → **53**. Rejoué sur les 148 marches : les deux marges remontent à **1,50**, donc tout juste au critère ; aucune pose hors butée, aucun contact (5,3 mm mini, une pose sur 30 contrôlée). Contrepartie : pas latéral plus lent |
| M3 | Table des sens de rotation fausse quel que soit le servo | [M] Pour un angle croissant à gauche, le palonnier vu côté arbre tourne à gauche à la hanche, à gauche au fémur, à droite au genou. Hanche et fémur doivent donc avoir **le même signe**. `config.h` l.42-43 leur donne −1 et +1 | 12 servos sur 18 partent à l'envers si le servo tourne à gauche quand l'impulsion s'allonge (fiche MG90S de Tinytronics), 6 sur 18 sinon. Le test de sens du README (étape 4) le rattrape ; si on le saute, les pattes forcent en butée | `SENS` = `{+1,+1,−1}` à gauche, `{−1,−1,+1}` à droite. Garder le test |
| M4 | Diode chaude et porte-fusible sans aucune fixation, posés sur la batterie | [M] Dissipateur et fusible à **0,4 mm** au-dessus de la batterie, 5 mm sous la plaque haute, aucun trou ni support. Ils occupent aussi la place des sangles : le fusible (Y 14 à 54) couvre toute la sangle arrière (Y 29,5 à 46,5), la diode mord de 2,5 mm sur la sangle avant. `electronique.md` l.16 exige « sans toucher le plastique ni la batterie » | Le dissipateur (environ 1,3 W [C]) repose sur la batterie et frotte à chaque retrait. La sangle arrière n'a que 0,4 mm pour passer | Visser les deux **sous la plaque haute** (5 mm libres) : 2 trous pour la diode avec kit isolant, 2 fentes de collier pour le fusible |
| M5 | La carte ESP32 achetée ne se monte pas sur les plots | Modèle : 4 trous à 47 × 23,4 mm, broches **vers le haut**, plots de 4 mm (`esp32.part` l.9-14) [M]. C'est l'entraxe de la carte 30 broches (47,4 × 23,8 relevés par un utilisateur). La nomenclature (l.10) achète une **DevKitC 38 broches**, sans trous de fixation d'après mes connaissances et les boîtiers publiés [E]. Broches soudées en général **vers le bas** : 8,5 mm pour 4 mm de place | Ni vis ni assise ; les broches butent sur la plaque | Acheter une carte **30 broches à 4 trous** (type DOIT), la monter composants vers le bas, ou porter les plots à 10 mm au moins avec fils soudés (hauteur sous la coque à contrôler) |
| M6 | Réducteur du MG92B au contact de la flasque | [M] Jeu **0,00 mm** entre le petit bossage (jusqu'à 9,2 mm de l'axe) et la flasque palonnier des 2 pattes milieu, à tous les angles. L'évidement prévu ne fait que Ø13 (`femur_palonnier.part` l.23). Jeu de 1,4 mm au moins sur les MG90S | Frottement sur l'articulation la plus chargée ; dur si le servo reçu est plus haut de quelques dixièmes | Lamage **Ø19,6 × 0,8** côté servo, sur la version MG92B. Essayé : jeu 0,59 mm, coefficient 11,7, pas de support |
| M7 | Fil 5 impossible : la voie 15 est déjà prise | `electronique.md` l.29 branche la 2e entrée V+ sur la voie 15 ; l.62 et `config.h` l.40 y mettent le genou arrière droit | L'alimentation de secours de la piste, jugée nécessaire l.91, n'est pas branchable | Souder le fil 5 sous la carte, sur la rangée V+ à l'opposé du bornier |
| M8 | Visserie incomplète dans la nomenclature | [M] Le modèle demande, **en plus** des lignes citées en l.21 : 18 M3×8, 4 M3×12 bombées, 6 M3×16, 18 écrous freins, 36 cales 3×5×0,5, 10 vis M2,5 pour les cartes (trous Ø2,1), 2 M2 pour le télémètre. Manquent aussi : kit isolant TO-220, colliers, colle (orbites, scutellum) | Un assortiment M2/M3 ordinaire ne contient ni M2,5, ni autoformeuses, ni forcément 18 têtes fraisées ou des M3×16 : montage arrêté | Lister chaque vis avec sa quantité (section 4). Des rondelles M3 ordinaires (Ø7) peuvent aller côté collerette (Ø8,1) ; côté corps (Ø6,95 dans un trou de 7,1), garder un Ø5. |
| M9 | 200 € port compris : non tenu en l'état | Addition exacte à 192,48 € [C], donc 7,52 € de marge. Oublis : **2 € de frais de traitement** par catégorie hors UE depuis le 1/11/2026 ; visserie manquante 5 à 10 € [E]. MG92B compté 8,50 € pièce, prix vu seulement par lot de 5 (34,88 à 42,93 €) ; à l'unité : 11,90 € (repli cité par la nomenclature, non revérifié) à 14,85 € (Botland). MG90S à 14,50 € les 6 **non confirmé** ; le repli de la nomenclature ajoute 29,50 € | Total **206 à 217 €** si le prix des MG90S se confirme, **236 à 247 €** sinon, hors port éventuel des MG92B [E] | Confirmer d'abord le prix des servos. Retirer le télémètre (−5,75) et prendre le chargeur au prix bas cité (20,95 €, −8,95) ramène à **191 à 202 €** dans le premier cas ; dans le second, aucune économie trouvée ne suffit |

### Mineurs

| N° | Défaut | Preuve | Conséquence | Correction |
|---|---|---|---|---|
| m1 | Plateaux 3MF faits pour un lit de 256 mm | [M] Emprises 218 × 241, 217 × 173, 214 × 132 mm | Ne tiennent pas sur 180 mm. Chaque pièce seule y tient (118 mm maxi) | Refaire la répartition une fois l'imprimante connue |
| m2 | Longueur de câble juste | [C] Genoux : 190 à 236 mm de chemin avec le mou. Les fiches annoncent 175 à 250 mm | Avec un lot à 175 mm, 4 genoux n'atteignent pas la carte | Mesurer le lot ; prévoir 4 rallonges de 10 cm |
| m3 | Butées indépendantes qui autorisent un choc | [M] Contact tibia/coxa au genou −142° dès que le fémur descend à +10°, et au genou −133° avec le fémur à −20° : poses permises par `config.h` l.22-23. Jamais atteint par les allures (5,9 mm mini) | Seulement si le code évolue | Refuser la pose quand fémur < 25 et genou < −135 |
| m4 | L'entretoise du fémur est souple | [M] Essai personnel « hanche bloquée, 10 N sur un palier » : 2,9 mm et coefficient 2,64 : **échec** de mon critère (1 mm, 3) ; au critère 2 employé pour les autres cas de pied accroché, la résistance passerait, pas la flèche. En marche (3 N) : 0,87 mm et 8,8 : réussi | Le genou se vrille quand un pied s'accroche. Pas de casse attendue | Élargir l'entretoise de 1 à 2 mm si la place le permet |
| m5 | Jeu de 0,2 mm au fond du tenon | [M] Tenon à y = −17,5, fond à −17,7 | En serrant la M3×16, les flasques se rapprochent de 0,2 mm et peuvent pincer l'articulation | Ramener le fond au contact |
| m6 | Alésage des bagues trop juste en FDM | Ø3,15 pour une vis M3 ; un trou imprimé sort souvent 0,1 à 0,2 plus petit [E] | La vis taraude la bague au lieu de tourner | Aléser au foret de 3,2 et l'écrire |
| m7 | Poches de servo justes | [M] Jeu 0,2 et 0,15 mm par côté | Certains lots n'entreront pas | Imprimer d'abord une seule coxa d'essai |
| m8 | Fenêtres de câbles masquées | [M] Les grandes fenêtres sont sous les cartes (4 mm de passage) ; le condensateur couvre la moitié de la fenêtre avant gauche | Passage pénible des fiches | Décaler le condensateur |
| m9 | Condensateur loin du bornier | [M] 27 mm au moins, alors que `electronique.md` demande des « pattes courtes » | Moins efficace | Le souder sur la carte |
| m10 | Horloge du PCA9685 imprécise | Plage usuelle 23 à 27 MHz ; `hexapode.ino` l.48 suppose 25 | Jusqu'à 8 % d'erreur, alors que les 2 genoux milieu, pilotés par l'ESP32, sont justes | Un facteur d'échelle propre au PCA9685 |
| m11 | Changer un servo de hanche oblige à déposer la plaque haute | [M] Coque, 6 vis d'axe, 4 M3×8, 2 M3×12 et tout le câblage. Fémur et genou : 1 vis M3×16 et 2 vis d'axe | Une à deux heures [E] | L'écrire ; étiqueter les fils |
| m12 | Place de la prise MPX non prévue | [M] 12,7 mm entre la batterie et la porte | Prise à loger au-dessus de la batterie, à l'aveugle | Réserver la zone Y −14 à +14 une fois la diode et le fusible déplacés |
| m13 | Spec et modèle divergent | Plaques 3 mm / 2,4 et 2,0 ; fond de cage 2,5 / 3 ; patins −31,5 / −30 ; fémur 2 vis et écrous / 1 vis ; élytres 4 vis / 2 | Aucune sur le fonctionnement : le modèle est cohérent | Mettre la spec à jour |
| m14 | Sangle plus large que sa fente | [M] Fentes de 17 mm (`plaque_basse.part` l.35), sangle de 20 mm (`nomenclature.csv` l.22) | La sangle fronce ou ne passe pas | Acheter une sangle de 16 mm au plus, ou allonger la fente à 21 mm |

## 2. Couples

Méthode : foulées du firmware rejouées (74 combinaisons de vitesse dans chacune des deux allures), répartition du poids entre les pieds au sol, masse 766 g, centre de gravité mesuré à 1 mm du centre et 48 mm au-dessus du sol.

Tension aux servos : 6,55 V − 0,25 V (câbles, 3 A) − 0,45 V (diode) = **5,85 V** en marche, environ 5,2 à 5,4 V en crête [E]. Couple vendeur à 5,85 V : MG90S 2,15 kg·cm, MG92B 3,44. **Je n'ai trouvé aucune mesure indépendante du couple de ces servos.** Je donne donc deux colonnes : « −30 % » (méthode du dossier) et « moitié » (hypothèse prudente pour un servo de bas prix qui tient dans la durée).

| Cas, au pire de la foulée | Exigé (kg·cm) | Marge à −30 % | Marge à la moitié |
|---|---|---|---|
| Fémur milieu, tripode, latéral 15 %, ×1,3 | 1,48 | 1,63 | 1,16 |
| **Genou milieu, tripode, latéral 15 %, ×1,3** | 1,14 | **1,31** | **0,94** |
| **Fémur avant/arrière, marche lente, latéral 15 %, ×1,3** | 1,16 | **1,30** | **0,92** |
| Genou avant/arrière, tripode, latéral 15 %, ×1,3 | 0,77 | 1,95 | 1,40 |
| Hanche, latéral 15 %, ×1,3 | 0,39 | 3,8 | 2,7 |
| Pente 10° seule, tripode, genou milieu (sans ×1,3) | 1,03 | 1,46 | 1,04 |
| Pente 10° et latéral 15 %, tripode, genou milieu (sans ×1,3) | 1,42 | 1,06 | 0,76 |
| Pied qui accroche, μ 0,5, genou milieu (sans ×1,3) | 1,73 | 0,87 | 0,62 |
| Pied qui accroche, μ 0,5, fémur milieu (sans ×1,3) | 1,63 | 1,48 | 1,05 |
| Lever, 6 pattes | 0,52 | 2,9 | 2,1 |
| Lever, une patte en l'air, fémur milieu | 0,94 | 2,6 | 1,8 |
| Lever sur 3 pattes, fémur milieu | 1,48 | 1,63 | 1,16 |

**Conclusion : pour se lever et marcher droit sur sol plat, la marge calculée va de 1,45 (fémurs avant/arrière, marche lente) à 2,4. Elle descend à 1,3 en marche latérale, et il n'y a plus de réserve quand un pied accroche ou sur une pente de 10° avec effort latéral.** Si les servos ne donnent que la moitié du couple vendeur, la marge tombe autour de 1 même en ligne droite. Le virage n'est pas plus sévère que la marche latérale.

## 3. Masse

| Poste | g |
|---|---|
| Pièces achetées dessinées (18 servos 242, batterie 88, cartes, vis) | 434 |
| Pièces imprimées, matière réellement déposée (196 PETG, 53 PLA, 6 TPU) | 255 |
| Non dessiné : 72 vis M2, fils, prises, sangles, petits composants | 49 à 91, retenu 68 [E] |
| Écart entre ce décompte et ma somme pièce par pièce, non résolu | 9 |
| **Total retenu** (757 si l'on s'en tient aux lignes ci-dessus) | **766** |

## 4. Visserie comptée sur le modèle

| Pièce | Quantité | Dans la nomenclature |
|---|---|---|
| M3×12 fraisée (pivots) | 18 | oui |
| Écrou frein M3 | 18 | sans quantité |
| Cale 3 × 5 × 0,5 ou rondelle M3 | 36 | sans quantité |
| M2×8 autoformeuse (oreilles) | 36 | oui |
| M2×6 autoformeuse (palonniers) | 36 | oui |
| M3×8 bombée | 18 | **non** |
| M3×12 bombée (tête, pygidium) | 4 | **non** |
| M3×16 bombée (fémurs) | 6 | **non** |
| M2,5×6 (ESP32 4, PCA9685 4, MPU6050 2) | 10 | **non** |
| M2 (télémètre) | 2 | **non** |
| Palonnier simple | 18 | fourni avec les servos |

Pièces imprimées : les 3MF contiennent exactement ce que montre le modèle (6 coxas, 6 tibias, 12 flasques, 18 bagues, 36 cales, 6 patins, etc.) [M].

## 5. Contrôlé sans défaut

- **Géométrie** : ma cinématique, réécrite à part, retombe sur le modèle à 0,02 mm près. Longueurs, angles de montage, implantation et butées identiques entre `config.h`, spec et modèle. Taille : 256 mm de long mandibules comprises, 214 de large, 105 de haut.
- **Collisions en marche, lever et coucher** : aucune. Jeux minimaux : pattes voisines 5,5 mm, patte/corps et mandibules 6,5, tibia/coxa 5,9. Aux extrêmes des butées : 1,1 mm entre pattes, 1,9 mm avec le corps.
- **Fémur et genou sur toute la plage logicielle** (−20 à +70°, −142 à −80°) : 0,5 mm de jeu au moins entre coxa, flasques et tibia, hors contact tibia/coxa du défaut m3.
- **Hanche dans le châssis** : 0,5 mm de jeu sur 90° de rotation.
- **Stabilité** : 31 mm de marge au moins en tripode, soit environ 33° de basculement statique.
- **Résistance des pièces**, deux fois le poids du robot sur une seule patte, critère 3 : coxa 4,3 ; flasque 10,7 ; tibia 3,2 : réussite estimée. Hanche bloquée avec pied accroché, critère 2 : coxa 4,8 et tibia 4,8. Chocs, fatigue et chaleur non couverts.
- **Impression** : orientations bien choisies. Peu ou pas de supports sauf coxa (56 mm²), tibia (15), pronotum et pygidium.
- **Longueurs de vis** : M2×8, 4,1 mm de prise ; M3×8, 5,6 à 6 ; M3×16, 12,5 ; pivots, la vis dépasse l'écrou de 1 mm.
- **Brochage ESP32** : aucune broche de démarrage ni interdite. GPIO34 en entrée seule, bien utilisé. `/OE` tiré à l'état haut au démarrage.
- **Bus et adresses** : 0x40, 0x68, 0x29, sans conflit. Câblage et `VOIE` concordent pour les 18 servos.
- **Fusible et batterie** : 7,3 A en crête pour 7,5 A, acceptable car bref ; 13,5 à 16 A tous bloqués, le fusible fond en quelques secondes. La batterie (25C) n'est pas limitante.
- **Tests du dossier** : relancés, ils passent (45 240 poses, 82 contrôles).
- **Addition de la nomenclature** : 192,48 € et 75,60 € d'estimés, exacts.

## 6. Non vérifié

- Dimensions réelles des servos et des palonniers (hauteur, pas des trous du bras, épaisseur) : à mesurer sur le lot reçu **avant** d'imprimer coxas, fémurs et tibias.
- Couple réel, sens de rotation et échauffement des servos.
- Couple de l'écrou frein M3 : norme non accessible.
- Pages des vendeurs : la lecture directe est bloquée ici, seuls les extraits de recherche ont été lus. Robbe 1450 mAh vue à 16,95 € mais épuisée chez un autre vendeur. Prix Tinytronics non confirmés.
- **Cisaillement des câbles** : les fils ne sont pas dessinés, donc leur passage entre coxa, flasques et tibia n'a pas pu être contrôlé. À regarder sur la première patte, en balayant chaque articulation à la main.
- L'ordre de montage de M1 est déduit de la géométrie, pas essayé.
- Usure des bagues sur le filet, tenue aux chutes, bruit.
- Réception du signal 3,3 V par les servos alimentés à 5,9 V.

## 7. Ordre conseillé avant d'imprimer

1. Corriger B1, M4, M6 et m5 sur le modèle, M2 et M3 dans le code.
2. Confirmer le prix des servos et l'ESP32 (M5, M9), puis commander **un** servo de chaque pour mesurer.
3. Imprimer une seule patte, la monter dans l'ordre de M1, et peser le couple avec un bras de 10 cm.
4. Lancer le reste.

## Sources

- [Servo Database, MG90S](https://www.servodatabase.com/servo/towerpro/mg90s) ; [Servo Database, MG92B](https://www.servodatabase.com/servo/towerpro/mg92b)
- [Fiche MG90S Tinytronics](https://www.tinytronics.nl/product_files/000263_Data_Sheet_of_MG90S_Analog_Servo_Motor.pdf) (courant bloqué, sens de rotation, extrait)
- [Protosupplies, MG90S](https://protosupplies.com/product/servo-motor-micro-mg90s/) (700 mA bloqué)
- Botland, MG92B 180° : [fiche 24409](https://botland.store/standard-servos/24409-towerpro-mg92b-digital-servo-with-metal-gear.html) et [fiche 2976](https://botland.store/2976-servo-towerpro-mg-92b-micro.html) (l'extrait ne dit pas laquelle porte le prix) ; [eBay.de, lot de 5 MG92B](https://www.ebay.de/itm/265099364352)
- [Elektronicavoorjou, MG90S](https://elektronicavoorjou.nl/en/product/servo-mg90s-180) ; [eBay.de, lot de 6 MG90S](https://www.ebay.de/itm/387435168858)
- [Taxes sur les petits colis, economie.gouv.fr](https://www.economie.gouv.fr/particuliers/mes-droits-conso/bien-consommer/taxes-sur-les-petits-colis-comment-ca-marche)
- [Mesure de la carte DOIT 30 broches](https://forum.fritzing.org/t/doit-esp32-devkit-v1/6158/9)
- [Exemple Adafruit PCA9685](https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library/blob/master/examples/servo/servo.ino) (horloge)
- [studioSPORT, SkyRC e430](https://www.studiosport.fr/products/chargeur-e430-30w-skyrc) ; [Ro-Power 1450 mAh](https://www.schiffsmodelle-shop.de/en/life-battery-pack/33224-ro-power-ultra-life-polymer4-akku-1450mah.html)
