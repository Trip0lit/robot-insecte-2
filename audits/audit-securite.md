# Audit de sécurité du robot scarabée

Objet : dossier figé `dossier-audite-v1` et copie locale du modèle 3D. Rien n'a été construit ni essayé sur du vrai matériel.

Chaque chiffre porte son origine :

- **[M]** mesuré sur le modèle 3D avec le noyau de CAO, ou observé en exécutant le vrai code sur PC avec un matériel simulé ;
- **[C]** calculé ;
- **[E]** estimé, ou valeur de catalogue ou de mémoire, non vérifiée sur vos pièces.

Hypothèse d'usage : au sol ou sur une table, dans un logement où passent des enfants et des animaux.

## Classement (gravité × probabilité)

| N° | Défaut | Gravité | Probabilité | Correction minimale |
|---|---|---|---|---|
| 1 | Un servo bloqué n'est jamais coupé : ni limite de temps en marche et en centrage, ni protection par branche | élevée (brûlure, fumée, fil fondu) | moyenne, forte pendant la calibration | limites de temps dans le code + un fusible réarmable par servo |
| 2 | Le dissipateur chaud, sous tension, est posé à 0,4 mm de la batterie et rien ne le tient | élevée (batterie) | forte si on monte comme dessiné | support vissé + écran isolant |
| 3 | Les 6 patins et les 2 antennes ne sont retenus par rien et tiennent dans la bouche d'un jeune enfant | très élevée (étouffement) | faible à moyenne, selon le public | retenue mécanique + essai de traction |
| 4 | Le curseur de rotation reste bloqué si le téléphone interrompt le geste : le robot tourne seul, sans fin | moyenne | moyenne | un mot dans `page.h` |
| 5 | Interrupteur oublié : la batterie se vide complètement | moyenne (à la recharge) | forte | carte de protection 2S LiFePO4 |
| 6 | Erreur de chimie : chargeur en position LiPo, ou pack LiPo accepté par le code | moyenne | faible à moyenne | bloquer le sélecteur, marquer la baie |
| 7 | Pincement entre genou et hanche | faible | forte | consigne, pièce souple |
| 8 | « Centrer » utilisable robot au sol, penché ou batterie faible | moyenne | faible | mêmes refus que pour l'armement |
| 9 | Le bouton ARRÊT de la page peut attendre 5 s, et il ne coupe que les impulsions | moyenne | faible | consigne : interrupteur rouge d'abord ; essai des MG92B |
| 10 | Chute de table | moyenne | moyenne | usage au sol |

---

## 1. Un servo bloqué n'est jamais coupé

**Preuves**

- [M] Code réel exécuté sur PC, une heure simulée, page ouverte. En **centrage** : 18 servos toujours alimentés après 3 600 s. En **marche avant tenue** : 18 servos toujours alimentés après 3 600 s, aucun message. À l'arrêt debout ou ventre au sol, la coupure arrive bien, après 124 s et 119 s.
- Cause : `hexapode.ino` lignes 164-166. La veille ne compte que dans les états DEBOUT et VENTRE, et seulement si la marche est immobile.
- [M] En centrage, le code ignore aussi un renversement à 90°, un capteur d'inclinaison muet et une batterie à 5,6 V pendant 20 s (lignes 136-138).
- Le fusible de 7,5 A ne voit rien : un servo bloqué prend 0,75 A selon le dossier, 0,7 à 0,9 A selon les fiches trouvées [E]. Il faudrait environ 10 servos bloqués pour atteindre 7,5 A, et un fusible lame tient ce courant-là très longtemps [C].
- [C] 0,75 A sous 6,1 V font 4,6 W dans un boîtier de 21,5 cm². Échauffement moyen du boîtier : **environ +50 °C en 2 min, +90 à +105 °C en 5 min, +140 à +210 °C en régime établi**. Le PETG ramollit vers 80 °C [E] : ce point est atteint en 2 à 3 min. Le bobinage est plus chaud que le boîtier. Convection supposée 10 à 15 W/m²K, inertie 700 J/kg·K.
- [C] Les fils fins n'ont pas de protection propre. À 7,5 A, un AWG26 monte d'environ +150 °C et un AWG28, section supposée d'un câble de servo [E], d'environ +265 °C : un défaut partiel (circuit de servo ou régulateur de l'ESP32 abîmé, isolant entamé) peut fondre sans faire sauter le fusible.
- `electronique.md` § 6 point 2 reconnaît le défaut mais ne le traite pas.

**Ce qui peut arriver.** Une patte coincée sous un meuble, tenue par un enfant ou un palonnier monté décalé. Le servo fume, la cage se ramollit, on se brûle en le touchant. La calibration est le moment le plus exposé : c'est là que se font les erreurs de montage, et rien n'y limite la durée.

**Correction minimale**

1. Code : couper le centrage après 60 s sans appui ; en marche continue, se coucher et couper après 3 min ; appliquer au centrage les surveillances d'inclinaison et de batterie.
2. Matériel : un fusible réarmable (PTC) d'environ 0,4 A de maintien en série dans le + de chaque servo MG90S, un peu plus pour les MG92B, et un de 0,5 A à 1 A dans le fil 10 (ESP32). Environ 5 à 6 € [E], pour une marge de 7,52 €. Un PTC ne déclenche à coup sûr que vers le double de son courant de maintien : l'essayer sur un servo bloqué, et vérifier qu'il ne gêne pas la marche.

Une limite de temps seule ne protège pas un servo bloqué pendant ces 3 min : elle réduit la durée, les PTC traitent la cause.

## 2. Dissipateur nu, chaud et sous tension, au-dessus de la batterie

**Preuves**

- [M] Dissipateur de la diode à **0,4 mm** de la batterie, 5 mm sous la plaque haute. Le porte-fusible est lui aussi à 0,4 mm de la batterie.
- [M] Aucune pièce du modèle ne le tient : ni vis, ni plot, ni clip. L'assemblage le place seulement par un repère (`plaque_basse.part`, `frame diode`, z1 + 16 pour une batterie haute de 15,6).
- `electronique.md` ligne 16 exige pourtant l'air libre, « sans toucher le plastique ni la batterie », et rappelle que la languette est reliée au + des servos. Le dessin rend la consigne intenable : au premier pas, il repose sur le pack.
- [C] En marche à 2,8 A : 1,2 W, soit +24 à +35 °C au-dessus de l'air de la baie, pour un petit dissipateur de 20 à 30 °C/W [E]. À 7 A, plusieurs servos forcés, fusible intact : 3,5 W, soit **+70 à +105 °C**. Une batterie LiFePO4 ne devrait pas dépasser environ 60 °C [E].

**Ce qui peut arriver.** Les ailettes chaudes frottent la gaine du pack et l'isolant des câbles qui passent là. Échauffement ou perçage d'un élément, ou court-circuit du + servos. Le LiFePO4 s'emballe moins facilement qu'un LiPo, mais un élément percé chauffe et dégage des vapeurs.

**Correction minimale.** Visser le TO-220 sur la plaque, languette isolée (rondelle et mica), loin de la batterie : au moins 10 mm d'air, ou une cloison isolante résistant à la chaleur entre les deux. Attacher le porte-fusible. Autre voie : un MOSFET canal P anti-inversion, qui chaufferait nettement moins et éviterait le dissipateur (à dimensionner).

## 3. Patins et antennes : petites pièces sans retenue

**Preuves**

- [M] Tenon du tibia Ø4,0 dans un trou de Ø4,3 : glissant, 0,15 mm de jeu au rayon, 6 mm d'emboîtement, ni cran ni vis. 6 patins de Ø10 × 14 mm.
- [M] Antenne : tige carrée de 2,4 mm (3,4 mm en diagonale) dans un trou de Ø3,5, enfoncée de 3 mm.
- Aucune colle dans `nomenclature.csv`, `spec.md`, `electronique.md` ou `README.md`. Deux commentaires du modèle disent les orbites et le scutellum « collés », sans colle prévue.
- [C] Patins, antennes, orbites (Ø9) et scutellum (23 × 22 × 3 mm) entrent tous dans le cylindre d'essai des petites pièces des jouets (Ø31,7 mm) [E, valeur de mémoire].

**Ce qui peut arriver.** Un patin tombe ou se fait arracher ; un enfant de moins de 3 ans ou un animal le porte à la bouche. Sans patin, la patte glisse et finit sur un tenon de 4 mm.

**Limite.** Un trou imprimé en TPU sort souvent plus serré que dessiné : la tenue réelle dépend de l'imprimante. Elle n'est ni conçue ni vérifiée.

**Correction minimale.** Bourrelet sur le tenon (environ Ø4,6) dans un trou de Ø4,0 qui le serre, ou une petite vis traversante ; trou d'antenne serré et collé ; colle ajoutée à la liste. Puis tirer sur chaque pièce : les essais de jouets utilisent 50 à 90 N [E, de mémoire]. Écrire aussi : « ne convient pas à un enfant de moins de 3 ans, petites pièces ».

---

## Autres défauts sérieux

### 4. Le robot peut tourner seul, sans fin

- [M] Page réelle dans Chromium en mode tactile : curseur de rotation tenu à −0,84, puis geste interrompu par le téléphone (`touchCancel`). Le curseur **reste à −0,84** et la page continue d'envoyer l'ordre. Le joystick, lui, revient bien à 0.
- [M] Le code, avec cet ordre, tourne encore après 20 min simulées : 90 tours à 27 °/s, 18 servos alimentés.
- Cause : `page.h` ligne 9, le curseur ne traite que `onpointerup`. Quitter l'application ou éteindre l'écran arrête bien le robot.
- Correction, essayée sur PC : `$('w').onpointerup=$('w').onpointercancel=…`. Le curseur revient alors à 0.

### 5. Batterie vidée si l'interrupteur reste sur marche

- Aucune mise en sommeil dans le code. Après la coupure « batterie faible », les servos s'arrêtent mais l'ESP32 et son Wi-Fi continuent.
- [C] Les 20 % restants (290 mAh) sont consommés en 2 à 4 h, à 80 à 150 mA [E]. Les éléments descendent ensuite sous leur minimum.
- Recharger un élément trop déchargé peut le faire gonfler ou créer un court-circuit interne. La consigne « ne pas charger sous 4 V » suppose un multimètre à chaque fois.
- Correction : petite carte de protection 2S **LiFePO4** (coupure basse et haute par élément), environ 4 à 6 € [E]. Le budget ne couvre pas à la fois cette carte et les PTC : à arbitrer. À défaut, multimètre avant chaque charge.

### 6. Erreurs de chimie

- Le chargeur SkyRC e430 choisit LiPo ou LiFe par un **curseur** facile à déplacer. En position LiPo il monte à 4,2 V par élément au lieu de 3,6 V, soit 17 % de trop [C]. Correction : bloquer le curseur sur LiFe avec une goutte de colle ou un cache, et l'étiqueter.
- [M] Le code n'écarte un pack LiPo 2S qu'**au-dessus de 7,0 V**. À 6,40, 6,80 et 6,98 V (3,2 à 3,5 V par élément), il arme normalement, puis coupe à 5,8 V, soit 2,9 V par élément : trop bas pour un LiPo. Un LiPo plein (8,4 V) est refusé, mais les servos reçoivent environ 8 V dès l'interrupteur fermé. Correction : marquer « LiFePO4 6,6 V uniquement » dans la baie.
- Le pack est annoncé avec trois sorties (MPX, JR et XH). Le dossier ne parle que de la prise MPX. Les deux autres restent sous tension, **avant** le fusible et l'interrupteur ; la prise JR a la forme d'une fiche de servo et pourrait être branchée sur le PCA9685. Correction : les coiffer d'un capuchon isolant. Le câblage exact du pack n'a pas pu être vérifié.

### 7. Pincement

- [M] Sur les allures réelles (51 poses échantillonnées), l'espace entre genou et hanche varie de **14,6 mm à 6,0 mm**, et descend à 4,9 mm en butée logicielle. Un doigt d'enfant entre et se fait serrer.
- [C] Force au point de pincement : environ 11 N par le genou, et jusqu'à 27 N (MG90S) ou 43 N (MG92B) à 8 mm d'un axe. C'est douloureux, bien en dessous de l'ordre de grandeur admis pour un doigt d'adulte (140 N [E, de mémoire]). Je n'ai pas de seuil pour un enfant.
- [M] Entre pattes voisines : 11,4 mm au plus près, sur 24 poses de marche rapide échantillonnées. Entre l'entretoise du fémur et la coxa : 2,9 à 3,5 mm en permanence, un doigt n'y entre pas.
- Le servo continue de serrer tant que l'ordre dure (voir n° 1). Correction : surveiller les enfants, et une bande souple sur l'arête du genou.

### 8. « Centrer » sans garde-fou

- [M] Accepté robot couché sur le flanc, capteur muet ou batterie à 5,6 V. L'armement, lui, refuse ces cas.
- [C] Au sol, cette pose met les pieds 45 mm sous l'axe au lieu de 26 : le robot saute d'environ 19 mm, à la vitesse maximale des servos. Une confirmation s'affiche, c'est tout.
- Correction : mêmes refus que pour « Alimenter », et ne proposer le centrage qu'après un appui long.

### 9. Bouton ARRÊT de la page

- [M] Dans **les 8 états**, l'arrêt coupe toutes les impulsions, en 60 à 80 ms dans la simulation, et rien ne repart seul.
- Mais le serveur web ne traite qu'un client à la fois et attend jusqu'à **5 s** une connexion restée muette (`WebServer.h` 2.0.17, ligne 49). Certains navigateurs ouvrent de telles connexions. Pendant ce temps l'arrêt attend. La marche s'arrête quand même par perte de liaison, en 1,2 s [M], mais les servos continuent de forcer.
- Cet arrêt coupe les impulsions, pas l'alimentation. Les MG92B sont vendus comme **numériques** : certains servos numériques gardent leur position sans impulsion. Je n'ai pas trouvé la réponse pour ce modèle. À essayer avant montage : signal coupé, l'axe doit devenir libre.
- L'interrupteur rouge ne dépend de rien de tout cela. Il est sur le dessus arrière, accessible sans passer entre les pattes. C'est lui l'arrêt d'urgence.

### 10. Chute de table

- [C] 0,73 kg tombant de 75 cm : 5,4 J, sur un pied ou un enfant. Le robot ne voit pas le vide : le dire à ceux qui s'en servent, et le faire marcher au sol. Après une chute, sortir la batterie et la regarder avant de recharger.

### 11. Câbles

- [M] La coxa balaie à **5,7 mm** de la batterie et à 0,5 mm de la plaque basse : les câbles de hanche passent dans cette zone. Aucun serre-câble dans la nomenclature, alors que les pièces prévoient des guides et que le texte demande une boucle de mou.
- [C] Un court-circuit franc sur un câble de servo donne environ 29 A, près de 4 fois le calibre du fusible : il doit sauter en une fraction de seconde. Le risque est le contact partiel (voir n° 1).
- Correction : colliers souples de part et d'autre de chaque articulation, bords des passages ébavurés, essai à la main sur toute la course avant la mise sous tension.

### 12. Télémètre muet

- [M] Si le VL53L0X est absent ou tombe en panne, le robot avance quand même vers un obstacle à 60 mm, et la page affiche « Obstacle : non ». Vitesse 24 à 48 mm/s, donc choc faible. Correction : afficher « capteur absent ».

### 13. Pas de notice de montage

Le dossier contient le câblage, la calibration et la première mise en marche, mais pas d'étapes d'assemblage. Rien ne dit donc comment fixer la diode, les patins, le condensateur ou les câbles. Plusieurs défauts ci-dessus viennent de là. Le code n'empêche pas non plus d'armer avant que les 18 sens de rotation soient vérifiés.

---

## Vérifié sans trouver de défaut

- **Inversion de polarité de la batterie** : les deux diodes la bloquent, vers les servos et vers l'ESP32. Les condensateurs sont après elles [analyse du schéma].
- **Fusible et gros fils** : 7,5 A pour AWG18, +14 °C à 7,5 A [C]. Le fil non protégé fait 5 cm au plus, hors câbles propres au pack (voir n° 6).
- **Démarrage, redémarrage** : aucune impulsion sans ordre [M]. La résistance sur /OE tient les 16 voies coupées, les deux voies directes ont leur rappel à la masse [schéma].
- **Perte de liaison**, essayée dans 6 états : coupure complète en 4,7 à 15,7 s ; marche arrêtée en 1,2 à 1,5 s ; pas de reprise au retour de la liaison [M].
- **Renversement, bus I2C muet, capteur d'inclinaison muet, batterie effondrée** : coupure et réarmement manuel, hors centrage [M].
- **Blocage du programme** : redémarrage prévu après 1 s, servos muets [lecture du code, non essayé].
- **Wi-Fi** : WPA2, mot de passe aléatoire de 12 caractères, 2 appareils au plus, pas de mise à jour à distance. Celui qui a le mot de passe peut tout commander, et réarmer aussitôt après un arrêt.
- **Arrêt devant un obstacle** : 15 mm en allure rapide, pour un seuil de 130 mm [M].
- **Mandibules** : bouts arrondis d'environ 3 mm de rayon, arêtes chanfreinées, 7 mm d'épaisseur [M]. Pas de pointe vive trouvée. Les tiges M3 dépassent d'environ 1 mm des écrous de pivot.
- **Batterie** : accessible seulement en dévissant deux vis.
- Les 82 contrôles et les essais de cinématique livrés avec le code passent chez moi aussi.

## Ce que je n'ai pas pu vérifier

- Tout ce qui demande du vrai matériel : températures, courant de blocage, couples, temps de fusion du fusible, brouillage, chute.
- Le comportement des MG92B et des copies de MG90S quand les impulsions cessent.
- La fiche du pack Robbe et la notice du chargeur : sites inaccessibles d'ici. Les prises et tensions citées viennent de résultats de recherche.
- La réaction du chargeur à un cordon inversé ou à un pack trop déchargé.
- Le Wi-Fi et la page servis par une vraie carte. La page a été essayée dans un navigateur de bureau en mode tactile, pas sur un téléphone.
- La tenue réelle des patins et la solidité des pièces, qui relèvent de l'audit mécanique.
- La conformité aux normes de jouets : seuils cités de mémoire, normes non consultées.

Aucun de ces points ne permet de dire que le robot est sans danger. Faire relire le montage électrique et la batterie par une personne compétente avant la première mise sous tension.
