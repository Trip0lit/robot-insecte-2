# Audit de sécurité du robot scarabée, version 4

23/12/2026. Objet : `dossier-audite-v4` et copie locale du modèle 3D. Rien n'a été modifié, construit ni essayé sur du vrai matériel. `build_it.tab.txt`, périmé, n'est pas audité.

**[M]** mesuré sur le modèle 3D, lu dans un fichier, ou observé en exécutant le vrai code sur PC avec un matériel simulé. **[C]** calculé. **[E]** estimé, ou lu dans un extrait de recherche.
Une protection citée ici est *censée* agir. Aucune n'a été vue en marche.

## Verdict

**Oui sous conditions.** L'achat est possible en remplaçant le fer à souder ; la construction ne devrait pas commencer avant la correction des trois défauts bloquants, qui tient en un achat, une ligne de code et des consignes.
Une relecture du câblage par une personne qualifiée reste nécessaire avant la première mise sous tension.

## Défauts bloquants

### B1. Fer à souder 230 V sans marque (gravité élevée × probabilité faible à moyenne)
- `achats/liste-achats.md` l.64 : « Marque inconnue ». `sans_outils_v4.md` l.213 et 218 : prise électrique et conformité « non vérifiées » [M].
- Des kits comparables vendus sur Amazon ont fait l'objet de rapports officiels britanniques pour choc électrique (GOV.UK 2312-0010) ou mise à la terre insuffisante (2312-0119) [E, extraits]. Je n'ai pas trouvé de rapport sur ce modèle précis.
- **Correction** : prendre par défaut la station Velleman VTSS7 déjà citée l.64 (27,90 €, soit +9,91 €). Les trois économies « sans aucune perte » (−14,88 €) la financent : environ 377 € [C]. Vérifier qu'un support de fer est fourni.

### B2. Essais sur table : puissance nue, posée en vrac, à côté d'un sac d'eau (moyenne à élevée × forte)
- L'essai de couple a lieu avant l'étape 2 (`liste-achats.md` l.79-84). Or le support des bornes et du 2808 est sur le plateau 2 (`LISEZMOI.md` l.9), ses vis M2 et les colliers sont dans la seconde commande (l.94-95) [M]. Aucun texte ne dit sur quoi poser ni comment tenir les cartes : le 2808, les diodes et les bornes restent libres, sous tension, batterie branchée.
- 150 à 235 ml d'eau sont pesés et accrochés pendant cet essai (`sans_outils_v4.md` l.153-157) [M].
- La polarité n'est mesurée qu'« à la prise » de la batterie (l.138), jamais après le cordon MPX coupé, côté robot [M]. Si elle est inversée, le 2808 est annoncé protégé, mais le SEN0291, placé avant lui, reçoit −6,6 V et serait détruit [C].
- **Correction**
  1. Imprimer d'abord le support et l'étage de puissance (5,0 et 2,6 g pleins [M]) ; bornes et 2808 s'y clipsent. Fixer le tout et les cartes au ruban sur une planche sèche.
  2. Employer les pièces de 50 centimes déjà prévues l.156, pas l'eau. Sinon, sac rempli et fermé dans une autre pièce.
  3. Ajouter une mesure : cordon branché, fusible retiré, pointe rouge sur W1, noire sur W4 : +6,4 à +6,9 V.

### B3. Servo bloqué « ventre au sol » : deux minutes sans coupure (moyenne × forte)
- [M] Vrai code simulé, 0,4 A au repos, un servo bloqué (+0,7 A) : coupure après **119 s**, par la veille et non par la surveillance de courant. Idem avec +1,2 A (un MG92B).
- Cause : `hexapode.ino` l.184-185 applique au ventre posé le seuil de 1,70 A prévu debout. `config.h` l.111 attend 1,1 A dans cet état, alors que les pieds y sont « sans charge » (l.20) ; le modèle du dossier donne environ 0,3 A [C]. Le test livré simule 1,1 A et ne peut donc pas le voir.
- C'est le moment de l'armement, où une patte mal montée se coince. En 120 s : 504 J pour un MG90S, 864 J pour un MG92B, soit +47 et +78 °C en moyenne sur le boîtier, moteur plus chaud [C].
- **Correction** : l.185, `etat == CENTRAGE || etat == VENTRE ? I_CENTRAGE_MAX : …`. [M] Essayée sur une copie : coupure en 2,4 s, et les 247 contrôles passent encore.

## Défauts majeurs

### M1. Le cavalier qui bloque le chargeur sur LiFe n'existe pas (élevée × faible à moyenne)
- `electronique.md` l.120 et `sans_outils_v4.md` l.183 et 188 disent le curseur « bloqué par le cavalier ». La CAO ne l'a pas dessiné : une simple étiquette le remplace (`journal.txt` l.40, `etiquette.part.txt`) [M]. Sur LiPo : 4,2 V par élément au lieu de 3,6 V.
- Le LiFePO4 supporte mieux l'abus qu'un LiPo, mais il peut gonfler, chauffer et dégager des vapeurs [E].
- **Correction** : retirer le mot « cavalier » ; faire bloquer le curseur sur LiFe par du ruban solide, coller l'étiquette, relire le curseur avant chaque charge, et mesurer le pack après : au-dessus de 7,3 V, ne plus l'utiliser.

### M2. Coupure automatique annoncée pour un cas jamais prouvé (moyenne × faible à moyenne)
- `electronique.md` l.98 et `sans_outils_v4.md` l.91 et 97 promettent la coupure si l'ESP32 est « mort » ou « débranché ». C'est incertain si seul son fil VIN est débranché : voir « Cas GPIO23 ». Aucun essai de la notice ne couvre ce cas [M].
- Un revendeur du 2808 reproduit cet avertissement : ne pas l'employer comme coupure d'urgence si un échec peut blesser ou causer des dégâts [E]. Le dossier ne le cite pas. La bascule rouge est bien, elle, l'arrêt d'urgence.
- **Correction** : ajouter l'essai décrit plus bas et reprendre l'avertissement.

### M3. Protection de courant muette si le capteur lit trop bas (moyenne × faible à moyenne)
- [M] Capteur contourné (lit 0 A) ou lisant 5 fois trop peu : 3 servos bloqués en marche tiennent **213 s**, jusqu'au repos forcé. Le code ne signale jamais un courant trop faible.
- [M] Si le vrai courant debout est de 0,6 ou 0,9 A au lieu de 1,1 A, un servo bloqué debout n'est coupé qu'après 125 s ; en marche, après 213 s.
- Le README demande de « recaler » les seuils (l.100) sans dire comment [M].
- **Correction** : refuser de rester debout si la page lit moins de 0,3 A ; donner la règle « seuil debout = courant mesuré debout + 0,35 A ».

### M4. Condensateur de 1000 µF monté à l'envers : aucun contrôle ne le voit (moyenne × faible à moyenne)
- `sans_outils_v4.md` l.136 : « Monte lentement : condensateur dans le bon sens ». Un ohmmètre donne la même montée dans les deux sens : ce critère est faux [E]. Rien ne vérifie le sens du 1000 µF, qui reçoit 6 V et peut s'ouvrir en projetant de l'électrolyte chaud. Les lunettes ne sont demandées que pour souder et couper.
- **Correction** : contrôle visuel, bande claire vers GND, sur photo ; lunettes et visage écarté aux premières mises sous tension.

### M5. Rien sur les enfants ni les animaux (élevée × faible à moyenne)
- [M] Aucun des textes de référence ne contient « enfant » ni « animal ».
- [M] Pièces avalables : patins Ø10 × 14 mm, capuchons Ø12,4 × 1,2, antennes, orbites. Un bourrelet retient désormais les patins, mais **aucune étape ne dit de coller ni de tirer dessus** : la colle est achetée (`liste-achats.md` l.100), son emploi n'est écrit nulle part.
- [M] L'espace tibia-coxa passe de 10,9 mm debout à 4,2 mm en marche : un petit doigt y entre. Force : environ 22 N à 10 mm de l'axe pour un MG90S, 43 N à 5 mm [C]. Douloureux, sous les 140 N admis pour un doigt d'adulte [E].
- **Correction** : avertissement en tête de notice, étape de collage, essai de traction de chaque patin et antenne.

### M6. Pack sans circuit de protection, trois prises sans fusible (élevée × faible)
- Un produit du commerce aurait une carte qui coupe par élément. Ici, JR, équilibrage et MPX restent sous tension avant le fusible ; seule la tension totale est lue (reconnu, `electronique.md` l.113).
- Les bouchons ont des cotes « courantes, à essayer » (`bouchon.part.txt`) [M]. Rien n'est écrit sur le rangement du pack ni sur l'examen après une chute.
- **Correction** : vérifier la tenue des bouchons, sinon ruban isolant ; ajouter les consignes de rangement et d'après-chute.

## Défauts mineurs

1. **« Toucher » le 2808 après 3 min** (`electronique.md` l.141). Élévation de 18 à 27 °C à 2,1 A, mais 51 à 75 °C à 3,5 A, que le code tolère [C] : brûlure possible. Il repose sur du PETG (contact) et passe à 5,6 mm des élytres en PLA [M]. Correction : approcher le dos de la main, ne pas toucher.
2. **Fils trop fins pour les Wago 221-415**, donnés pour 0,14 mm² au moins en souple et 0,2 en rigide [E]. Fil Dupont : 0,08 à 0,13 mm² ; patte de la 22 kΩ : 0,16 à 0,28 mm² [E]. Si celle-ci sort, la coupure automatique disparaît sans bruit. Correction : dénuder le double et replier.
3. **Essai du servo retenu** (`electronique.md` l.133). [M] Avec un seul servo branché, à 0,87 A rien ne coupe avant 57 s ; à 0,97 A, 2,8 s. Correction : lâcher après 5 s et ne pas en conclure que la protection est en panne.
4. **Pattes nues** de la 1N5819 et de la 22 kΩ dans W2 (`sans_outils_v4.md` l.116 et 118) : les gainer jusqu'à 11 mm du bout. Les pattes des 1N5822 dépassent de 2,75 mm de chaque côté [C, d'après le modèle].
5. **Fils de servo fins** : à 10 A, un AWG28 dissipe 22 W/m [C] et un fusible ATO de 7,5 A peut tenir 135 % jusqu'à 600 s [E]. Le code est censé couper à 7,8 A en 0,2 s, tant que l'ESP32 vit.
6. **« Serrer le servo au bord de la table »** (l.153), alors que la bride demande 2 kg de livres posés dessus (`bride_servo.part.txt`) [M].

## Anciens défauts (audit de la v1)

| N° | Défaut | État | Preuve |
|---|---|---|---|
| 1 | Servo bloqué jamais coupé | **atténué** | [M] centrage 2,4 s, debout 2,7 s, marche 38 s ; mais ventre 119 s (B3). Aucun fusible par servo |
| 2 | Dissipateur contre la batterie | **corrigé** | [M] pièce supprimée ; porte-fusible à 5,2 mm du pack avec cloison ; diodes au-dessus de la plaque haute |
| 3 | Patins et antennes sans retenue | **atténué** | [M] bourrelet Ø5,2 dans une gorge Ø4,44 ; ni collage, ni traction, ni avertissement (M5) |
| 4 | Curseur de rotation bloqué | **corrigé** | [M] 32 contrôles de la page repassés, dont `pointercancel` et `lostpointercapture` |
| 5 | Batterie vidée si oubli | **atténué** | [M] simulé : extinction après 10 min, ou 30 s sous 6,0 V. Pas de protection par élément ; cas VIN ouvert |
| 6 | Erreur de chimie | **atténué** | [M] coupe au-dessus de 7,3 V, refuse au-dessus de 6,9 V, porte gravée ; LiPo entre 6,3 et 6,9 V accepté, curseur non bloqué (M1) |
| 7 | Pincement genou-hanche | **non corrigé** | [M] 4,2 à 10,9 mm ; seul « doigts écartés » est écrit |
| 8 | « Centrer » sans garde-fou | **corrigé** | [M] refus si penché, batterie basse ou capteur absent ; appui de 2 s ; 1 min sans appui, 5 min au plus |
| 9 | Bouton ARRÊT lent, impulsions seules | **atténué** | [M] port 81 : 40 ms même si le serveur web est bloqué. MG92B sans impulsion : toujours pas essayé |
| 10 | Chute de table | **atténué** | « Au sol » écrit dans le README l.99 ; rien sur l'examen de la batterie après une chute |
| 11 | Câbles | **atténué** | Colliers achetés ; [M] coxa à 9,7 mm du pack ; câbles « sans mou » (`electronique.md` l.75) |
| 12 | Télémètre muet | **sans objet** | Télémètre retiré ; le robot ne voit aucun obstacle |
| 13 | Pas de notice de montage | **non corrigé** | Notice en cours de réécriture. [M] l'armement est bien refusé tant que les 18 sens ne sont pas validés |

## Cas GPIO23 : VIN de l'ESP32 débranché, GPIO23 toujours relié

**Oui, la coupure automatique peut échouer. Je ne peux ni le confirmer ni l'exclure sans essai.**

- La 22 kΩ ne fournit que 0,25 à 0,30 mA [C]. Ce courant passe par la diode de protection de GPIO23 vers le rail 3,3 V éteint, où pendent l'ESP32, son régulateur et trois modules. OFF se fige à la tension du rail plus 0,45 à 0,6 V [E].
- Tension de OFF selon la résistance équivalente du rail [C], entrée OFF supposée à haute impédance :

| Rail vu comme | 300 Ω | 1 kΩ | 1,5 kΩ | 2 kΩ | 3 kΩ | 5 kΩ | 10 kΩ |
|---|---|---|---|---|---|---|---|
| OFF | 0,53 à 0,68 V | 0,72 à 0,86 V | 0,84 à 0,98 V | 0,96 à 1,10 V | 1,19 à 1,32 V | 1,59 à 1,71 V | 2,37 à 2,47 V |

- Seuil annoncé : « plus de 1 V ». Sous environ 2 kΩ, le 2808 reste donc allumé. Avec le seuil de 1,6 V retenu au plus haut dans `calculs.py`, il faudrait environ 5 kΩ. Si l'entrée OFF tire 10 kΩ vers la masse, ces limites montent encore. L'impédance réelle du rail éteint est inconnue.
- **Ce que devient le robot.** Le PCA9685, alimenté par le même 3,3 V, s'éteint : plus d'impulsions, le robot s'affaisse. Page, Wi-Fi, mesure de courant et de tension disparaissent. Les servos restent sous tension : 0,10 à 0,18 A au repos [E], pack à plat en 6 à 11 h [C], puis décharge profonde. Un servo en défaut n'aurait plus que le fusible de 7,5 A. La bascule rouge coupe toujours : elle est en amont.
- **Essai à ajouter** (`sans_outils_v4.md` §5, après EN/RST) : batterie branchée, moteurs coupés, retirer la fiche Dupont du VIN. W2–W4 doit passer sous 0,3 V en moins de 10 s. Le refaire tous modules branchés.
- **Si l'essai échoue** : un transistor BC547 et une résistance de 10 kΩ, collecteur sur OFF, base vers GPIO23, émetteur à la masse, avec la logique inversée dans le code (haut = reste allumé). Un ESP32 éteint ne pourrait plus retenir OFF. Le transistor inverserait aussi la coupure immédiate, qui passerait à environ 2 s : à revoir avec l'ingénierie. Une diode Schottky en série ne suffit pas : elle ne gagne que 0,17 V environ [C].

## Avertissements à mettre dans la notice

| Étape | Texte |
|---|---|
| En tête | Ce n'est pas un jouet. Petites pièces : tenir hors de portée des enfants de moins de 3 ans et des animaux. Jamais sans la présence d'un adulte. |
| Avant de souder | Surface qui ne brûle pas, fer sur son support, enfants et animaux hors de la pièce, fenêtre ouverte, lunettes, batterie absente. Débrancher le fer en partant. Brûlure : eau fraîche pendant au moins 10 minutes. |
| Gaine | Fût du fer seulement. Ni briquet ni flamme, surtout près de la batterie. |
| Cordon MPX | Couper et isoler les bananes avant tout contact avec la batterie. Ne jamais laisser les deux bouts nus en même temps. |
| Avant le premier branchement | Polarité entre W1 et W4, bande des condensateurs, lunettes, objets métalliques et eau écartés, main sur la bascule rouge, relecture par une personne qualifiée. Odeur, fumée ou chaleur : bascule rouge, puis débrancher la batterie. |
| Centrage | Un servo qui tourne sans s'arrêter est une version 360° : ne pas le monter. |
| Dès l'appui sur Départ | Doigts hors des pattes. Ne pas soulever le robot en marche. |
| Marche | Au sol, jamais sur une table ni près d'un escalier. Le robot ne voit ni obstacle ni vide. |
| Charge | Curseur sur LiFe relu à chaque fois, 1 A, hors du robot, sur du carrelage, sans s'absenter ni dormir. |
| Après usage ou chute | Bascule sur arrêt, batterie sortie, prises coiffées, rangée loin du métal et des enfants. Pack gonflé, percé ou chaud : ne plus charger, l'apporter à un point de collecte. |

## Vérifié sans trouver de défaut

- [M] Perte du Wi-Fi : arrêt en 1,0 s, couché puis coupé, pas de reprise au retour. Aucune impulsion sans ordre au démarrage. Renversement, bus ou capteur muet, batterie effondrée : coupure.
- [M] Deux pages ouvertes : les ordres se mélangent et le robot s'arrête, sans danger particulier.
- Wi-Fi WPA2, mot de passe aléatoire de 12 caractères, 2 appareils au plus. Celui qui le connaît peut tout commander et réarmer.
- [M] Aucune vis dessinée à moins de 8,3 mm de la batterie ; aucun chevauchement de pièces.
- La vis GND du SEN0291, dite « lue nulle part » (`electronique.md` l.145), est citée par un utilisateur sur un forum de revendeur : bornes IN−, GND, IN+ [E].

## Non vérifié

- Tout ce qui demande du vrai matériel : températures, courants de blocage, seuil et impédance de la broche OFF, chien de garde, fusible, tenue des patins.
- Comportement des MG92B sans impulsions.
- Fiches Pololu, DFRobot et SkyRC : sites bloqués d'ici, je n'ai lu que des extraits de recherche. Position d'usine du curseur du e430 inconnue.
- Conformité du fer, de la bascule, du porte-fusible et des servos. Celle de la VTSS7 non plus.
- Brochage réel des prises du pack et du cordon MPX.
- Normes de jouets et seuils de douleur : cités de mémoire.
- Présence, sur l'ESP32 livré, de la diode qui protège le port USB de l'ordinateur si la bascule rouge est oubliée.

## Sources des extraits

[Pololu 2808](https://www.pololu.com/product/2808), [The Pi Hut, version LV](https://thepihut.com/products/pololu-mini-pushbutton-power-switch-with-reverse-voltage-protection-lv), [DFRobot SEN0291](https://wiki.dfrobot.com/SEN0291), [forum Core Electronics](https://forum.core-electronics.com.au/t/gravity-i2c-digital-wattmeter-sen0291/21126?page=2), [Wago 221-415](https://www.farnell.com/datasheets/4559273.pdf), [Littelfuse ATOF](https://datasheet.ciiva.com/7494/littelfuse-fuse-287-atof-cn-7494729.pdf), [1N5822](https://www.farnell.com/datasheets/2182668.pdf), [SkyRC e430](https://www.manualslib.com/manual/1386587/Skyrc-E430.html), [GOV.UK 2312-0010](https://www.gov.uk/product-safety-alerts-reports-recalls/product-safety-report-soldering-iron-kit-sold-via-amazon-2312-0010), [GOV.UK 2312-0119](https://gov.uk/product-safety-alerts-reports-recalls/product-safety-report-waxrhyed-soldering-iron-kit-sold-via-amazon-2312-0119), [TI, alimentation par les diodes de protection](https://ti.com/document-viewer/lit/html/SLAA689), [forum Espressif](https://esp32.com/viewtopic.php?p=106865).
