# Électronique du scarabée

Rien n'a été monté ni mesuré. Courants et chutes de tension **calculés** (`calculs.py`) ; délais mesurés sur le vrai programme avec un matériel **simulé**. Une protection décrite ici **est censée** agir : elle ne vaut que si l'essai du §7 la montre en marche. **La bascule rouge est le seul arrêt d'urgence.** Faire relire le câblage de puissance et de la batterie par une personne qualifiée avant la première mise sous tension.

Soudures, réglages du fer et mesures attendues : `sans_outils_v4.md`, §4 et §5. Réglages et calibration : `../firmware/README.md`.

## 1. Alimentation

Les mêmes liaisons, dessinées : [`CABLAGE.md`](../CABLAGE.md).

```
Batterie LiFe 2S ─ prise MPX ─[W1]─ fusible 5 A ─ bascule rouge ─ IN+ [SEN0291] IN− ─ VIN [Pololu 2808] VOUT ─[W2]
[W2] ─ pont de fil rouge ─[W3] ─ PCA9685 V+  (et queue rouge des 2 genoux droits)
PCA9685 V+ ─ 1000 µF ─ masse, avec 2 × 330 Ω bout à bout en travers de ses pattes : vide la tension après la coupure
[W2] ─ 1N5819 ─ RUEF090 (0,9 A) ─ fiche Dupont ─ ESP32 VIN          ESP32 VIN ─ 470 µF ─ GND de l'ESP32
Bouton vert : entre la broche A du 2808 et la masse. Broches B et ON : libres
[W2] ─ 22 kΩ ─ broche OFF du 2808 ─ 330 Ω ─ GPIO23          OFF ─ 470 µF ─ masse
[W4] masse : batterie −, PCA9685, 2808, ESP32, queue noire des 2 genoux droits.  Vis GND du SEN0291 : libre
```

| Grandeur calculée | Debout | Marche (moyenne) | Marche (pointe) | 18 servos bloqués |
|---|---|---|---|---|
| Courant | 1,2 A | 2,2 A | 5,8 A | 16,2 A |
| Tension aux servos, batterie à 6,6 V | 6,4 V | 6,3 V | 5,8 V | coupure en 0,2 s, sinon le fusible |
| Chaleur dans le 2808 | 0,05 W | 0,2 W | 1,3 W, brève | — |

- **Autonomie calculée : 24 min de marche**, en tranches de 3 min, ou 46 min debout (80 % de 1100 mAh).
- **Fusible lame mini 5 A**, au plus près du + de la batterie. Il protège les fils et la batterie d'un court-circuit, **pas d'une surcharge modérée** : entre 5 et 7 A il peut tenir longtemps. Au-dessus de 7,8 A, le programme est censé couper en 0,2 s.
- **Plus de diode entre W2 et W3 (v6).** Les deux 1N5822 perdaient 0,4 V en marche et 0,6 V en pointe, et chauffaient à côté du 2808. Le pont rend cette tension aux servos.
  - Contrepartie : batterie pleine, les servos voient jusqu'à 6,8 V à vide. Le MG92B est donné pour 6,6 V. Le MG90S est donné pour 6,0 V sur certaines fiches, 6,6 V sur d'autres : **il peut s'user plus vite**. D'où l'armement refusé au-dessus de 6,8 V et les 30 min de repos après la charge.
  - Courant renvoyé par les servos : la batterie l'absorbe. La 1N5819 isole toujours l'ESP32.
  - Repli si des MG90S chauffent ou lâchent : une diode Schottky de 8 A au moins à la place du pont, bande vers W3. Pas deux petites en parallèle.
- **RUEF090** : fusible réarmable de l'ESP32, 0,9 A à 23 °C, environ 0,65 A à 60 °C (extrait de fiche). Le RXEF050 de la v5 tombait vers 0,3 A à chaud, moins que les pointes Wi-Fi.
- **Deux 330 Ω bout à bout (660 Ω) en travers du 1000 µF** : quand le 2808 coupe, rien d'autre ne vide ce condensateur. Sans elles, W2 garderait plusieurs volts pendant des minutes (calculé), et la 22 kΩ rechargerait OFF : le bouton vert pourrait ne plus tenir. Avec elles : sous 0,3 V en 2,1 à 2,5 s. Elles tirent 10 mA et chauffent de 0,04 W chacune au plus, pour 0,25 W admis. La seule 330 Ω de la version 6.2 chauffait de 0,16 W, sous du ruban, contre le condensateur.
- **470 µF entre VIN et GND de l'ESP32, après la diode** : il adoucit les pointes très courtes du Wi-Fi et des servos. **Il ne porte pas la carte pendant un vrai creux** : 0,5 V perdu en 0,7 ms à 0,35 A, 1,6 ms à 0,15 A (calculé). Batterie à 6,0 V et pointe de 5,8 A : 4,7 V sur VIN, pour 4,5 V demandés. À 5,8 V : 4,5 V, un redémarrage est possible. D'où la vitesse réduite sous 6,1 V et le coucher sous 5,8 V.
  - Il se charge aussi par la prise USB, d'un coup bref. Un ordinateur qui coupe sa prise à ce moment : en essayer une autre.
- **330 Ω entre GPIO23 et OFF** : limite à 10 mA ce que la broche reçoit du condensateur de 470 µF, au lieu de plus de 100 mA sans elle.
- **Seuils (sous charge)** : armement de 6,3 à 6,8 V ; vitesse réduite < 6,1 V ; se couche < 5,8 V pendant 2 s ; coupe net < 5,5 V ; moteurs coupés et < 6,0 V pendant 30 s : tout s'éteint.

## 2. Allumer, éteindre

- **Allumer** : bascule rouge sur marche, puis **bouton vert**. La bascule seule n'allume rien.
- **Éteindre** : page, Essais de coupure, « Couper toute l'alimentation », ou bascule rouge. **Bascule rouge sur arrêt après chaque usage.**
- **Rallumer après une coupure** : attendre **30 s** (le condensateur doit se vider : 25 s calculées), puis bouton vert.
- **Le bouton vert ne fait qu'allumer** : il relie la broche **A** à la masse. Un rebond ou un second appui n'éteint plus rien. Entre A et B, comme jusqu'à la version 6.2, il allumait et éteignait tour à tour. C'est le montage que décrit [Pololu](https://www.pololu.com/product/2808) (lu par extraits de recherche, page bloquée d'ici). Ne pas le brancher sur ON : cette broche attend une tension, pas la masse. Ce bouton n'est pas un arrêt d'urgence.
- GPIO23 : **bas = reste allumé, haut = tout couper, relâchée = tout est censé se couper seul**.

## 3. Câblage fil à fil

W1 à W4 = bornes à leviers Wago 221-415. Dénuder à 11 mm, un fil par trou, tirer dessus pour vérifier. Fils fins (Dupont, rallonges de servo, patte de la 22 kΩ) : dénuder 22 mm, replier en deux avant de les engager.

| N° | De | Vers | Fil |
|---|---|---|---|
| 1 | Prise MPX, + (cordon de charge, bananes coupées) | **W1** | rouge du cordon, le plus court possible |
| 2 | W1 | Porte-fusible | rouge du porte-fusible |
| 3 | Porte-fusible | Bascule rouge, cosse 1 | rouge du porte-fusible |
| 4 | Bascule rouge, cosse 2 | SEN0291, vis **IN+** | AWG20 rouge |
| 5 | SEN0291, vis **IN−** | 2808, **VIN** | AWG20 rouge |
| 6 | 2808, **GND** | **W4** | AWG20 noir, 8 cm |
| 7 | 2808, **VOUT** | **W2** | AWG20 rouge |
| 8 | W2 | **W3** | pont AWG20 rouge, 4 cm, 11 mm nus à chaque bout, dans le trou du milieu des deux |
| 9 | W3 | PCA9685, bornier **V+** | AWG20 rouge |
| 10 | Prise MPX, − | **W4** | noir du cordon |
| 11 | W4 | PCA9685, bornier **GND** | AWG20 noir. **Seule masse de cette carte** |
| 12 | PCA9685, bornier V+ et GND | PCA9685, trous V+ et GND **du bout opposé** | AWG20 rouge et noir |
| 13 | Condensateur 1000 µF, + et − (**bande = − = GND**, à vérifier à l'œil) | PCA9685, bornier V+ et GND, avec les fils 9 et 11 | pattes gainées, **condensateur debout à côté du bornier, jamais au-dessus** ; **deux 330 Ω bout à bout en travers des deux pattes**, sous le corps |
| 14 | W2 | ESP32 **VIN** | 1N5819 (bande côté ESP32, patte gainée jusqu'à 11 mm du bout), RUEF090, fil Dupont |
| 15 | W4 | ESP32 **GND** | fil Dupont coupé à 5 cm de la fiche et ressoudé avec la patte − du fil 26 |
| 16 | 2808, **A**, et **masse** (patte − du 470 µF du fil 19, à 5 mm de la carte) | Bouton vert, 2 cosses | AWG26, sans polarité. B et ON restent libres |
| 17 | W2 | Épissure OFF | résistance 22 kΩ, patte repliée et gainée jusqu'à 11 mm du bout |
| 18 | 2808, **OFF** | Épissure OFF | AWG26 |
| 19 | Condensateur 470 µF : + à l'épissure OFF, **bande (−) au second trou GND du 2808** | | pattes gainées |
| 20 | ESP32 **GPIO23** | Épissure OFF | fil Dupont, puis résistance **330 Ω** soudée au bout |
| 21 | ESP32 **3V3, GND, GPIO21 (SDA), GPIO22 (SCL)** | VCC, GND, SDA, SCL du MPU6050 et du SEN0291 ; VCC, SDA, SCL du PCA9685, **pas son GND** | faisceau de 4 torsades, < 20 cm |
| 22 | ESP32 **GPIO27** | PCA9685 **OE** | fil Dupont |
| 23 | ESP32 **GPIO25** / **GPIO26** | Signal (orange) du genou avant droit / arrière droit | Dupont soudé à la rallonge coupée |
| 24 | W3 et W4 | + (rouge) et − (marron) de ces 2 genoux | une queue AWG20 rouge et une noire, 7 cm, chacune soudée aux 2 fils des rallonges coupées |
| 25 | *Facultatif* : GPIO32 / GPIO33 | LED gauche / droite par 220 Ω, vers GND | AWG26 |
| 26 | Second condensateur 470 µF : + à la soudure du fil 14, **bande (−) à celle du fil 15** | | pattes gainées ; couché au dos de l'ESP32, entre les deux rangées de fiches |

Occupation des bornes : W1 2/5, W2 4/5, W3 3/5, W4 5/5.

- **Ne jamais relier VCC et V+ du PCA9685** : VCC est en 3,3 V, V+ en 6 V.
- **Aucun fil sur la broche GND avant du PCA9685** (v6.3). Jusqu'à la version 6.2, un fil du faisceau y allait aussi : une partie du retour des servos passait par ce fil fin, avec les signaux. Contrepartie : si le fil 11 lâche, la carte et ses 16 servos n'ont plus de masse. D'où « tirer dessus » et le bip de W4 à une broche GND de servo.
- **Bornier à vis du PCA9685 : brins torsadés, jamais étamés.** L'étain s'écrase et la vis se desserre toute seule.
- **Masse du 2808 sur W4, jamais sur le SEN0291** : dans la v5, tout son courant de retour passait par un fil Dupont du faisceau, avec les signaux I2C.
- SEN0291 : interrupteurs **A0 = 1, A1 = 0** (adresse 0x41), sinon conflit avec le PCA9685. Son câble Gravity à 4 fils sert de branche au faisceau ; suivre les lettres du module, pas les couleurs.
- MPU6050 : AD0, INT, XDA et XCL restent libres.
- **Bascule rouge sur arrêt pendant tout branchement USB.**
- Coiffer les prises JR et d'équilibrage de la batterie : elles sont sous tension, sans fusible.
- Étiqueter les 18 fiches **avant de visser les cartes** : elles passent dessous et ne se lisent plus ensuite.
- **Câbler W2 et W3 dans la main**, avec leur pont, puis les enclencher ensemble : le couloir entre elles ne fait que 15 mm. Les vérifier avant de poser l'étage, qui bloque ensuite leurs leviers. **W4 aussi se câble dans la main.** Tirer sur chaque fil, puis bip de chaque fil à sa borne.

| Patte | Hanche (MG90S) | Fémur (**MG92B**) | Genou (MG90S) |
|---|---|---|---|
| Avant droite | 0 | 1 | **GPIO25** |
| Avant gauche | 2 | 3 | 4 |
| Milieu droite | 5 | 6 | 7 |
| Milieu gauche | 8 | 9 | 10 |
| Arrière gauche | 11 | 12 | 13 |
| Arrière droite | 14 | 15 | **GPIO26** |

### Broches de l'ESP32, carte retournée

L'ESP32 est monté composants vers le bas : ses inscriptions sont cachées. Voici ce que l'on voit **du dessus du robot**, broches vers soi. **■ = fil à brancher**, · = rien.

```
              AVANT DU ROBOT
        (antenne métallique dessous)

 gauche du robot              droite du robot
 épissure OFF  ■ 23          EN  ·
          SCL  ■ 22          VP  ·
               · TX0         VN  ·
               · RX0         34  ·
          SDA  ■ 21          35  ·
               · 19          32  ·   (œil gauche, facultatif)
               · 18          33  ·   (œil droit, facultatif)
               · 5           25  ■   signal genou avant droit
               · 17          26  ■   signal genou arrière droit
               · 16          27  ■   OE du PCA9685
               · 4           14  ·
               · 2           12  ·
               · 15          13  ·
 GND faisceau  ■ GND        GND  ■   W4
 3V3 faisceau  ■ 3V3        VIN  ■   W2, par la diode et le RUEF090

                PRISE USB
            ARRIÈRE DU ROBOT
```

**3V3 et VIN sont chacun à côté d'un GND** : une broche d'écart, et c'est un court-circuit. Ordre des ESP32 à 30 broches courants ; **comparer aux noms imprimés sur votre carte avant de la retourner**, et photographier. Un autre ordre : suivre les noms, pas ce dessin.

**C'est le seul dessin à suivre** : la carte se visse d'abord, puis les fiches s'enfichent, broches vers soi. Ensuite, **avant toute batterie, trois contrôles obligatoires** : bip de 3V3 à VCC du PCA9685 ; bip de VIN à la bande de la 1N5819 ; aucun bip de 3V3 à VIN. Une permutation de VIN et 3V3 détruirait l'ESP32 et les trois modules.

### Câbles de servo : longueur minimale

Du boîtier au bout de la fiche, à la règle, sur le premier servo de chaque lot. Trajet dans le modèle 3D, jonctions aux places données plus bas, + 15 mm de mou, à 15 mm près ; rien n'a été essayé avec de vrais câbles.

| Patte | Hanche | Fémur | Genou |
|---|---|---|---|
| Avant droite | 125 | 235, ou **160 avec rallonge** | 205, dans une rallonge coupée |
| Avant gauche | 110 | 150 | 190 |
| Milieu droite | 135 | 200 | 235, ou **185 avec rallonge** |
| Milieu gauche | 110 | 125 | 180 |
| Arrière gauche | 105 | 140 | 175 |
| Arrière droite | 135 | 225 | 200, dans une rallonge coupée |

**8 rallonges de 15 cm** : 2 coupées pour les genoux droits avant et arrière, 2 posées d'office (fémur avant droit, genou milieu droit), 4 pour les câbles trop courts de votre lot, fémur arrière droit d'abord. Elles suffisent pour un lot de 175 mm (calculé). **Moins de 175 mm : compter avec ce tableau les rallonges qui manquent, avant d'imprimer les pattes.** 
**15 cm épuisées : une autre marque de 15 cm, ou 20 cm** (le mou se range sous la coque). **Pas de 10 cm** : les genoux droits demanderaient deux rallonges bout à bout, et la place de ces jonctions n'a jamais été vérifiée.

**Place des jonctions**, sur la plaque haute, jamais entre les plaques ni dans une articulation, un tour de ruban isolant sur chacune :

| Jonction | Place |
|---|---|
| Genou avant droit (rallonge coupée) | en travers, à plat, juste devant l'ESP32, sous le condensateur 470 µF |
| Genou milieu droit | bord droit, le long de l'ESP32, en bas de la pile |
| Fémur avant droit | même pile, au milieu |
| Genou arrière droit (rallonge coupée) | même pile, en haut |
| Fémur arrière droit, si son câble est court | en travers, derrière l'ESP32 |
| Patte gauche, si un câble est court | bord gauche, le long du PCA9685 |

Volumes libres calculés pour une jonction de 9 × 7 × 34 mm, coque fermée. Câble court : poser la jonction plus près de la fenêtre où il sort, la rallonge fait le reste. Non essayé avec de vraies fiches.

## 4. Bus et signaux

- I2C à 400 kHz, 3,3 V : PCA9685 0x40, SEN0291 (INA219, 10 mΩ) 0x41, MPU6050 0x68.
- Servos : 50 Hz, 700 à 2300 µs, 10 µs par degré d'usine, réglable de 8 à 12 par modèle. Horloge du PCA9685 : 23 à 27 MHz selon l'exemplaire ; les 2 voies directes de l'ESP32 n'ont pas ce défaut.
- **Réglages faits depuis la page, gardés en mémoire et bornés** : 18 sens, 18 décalages (mise à niveau des pieds comprise), 2 échelles, horloge, 3 seuils. Une valeur illisible ou hors bornes est remplacée par celle d'usine. Sens, échelle et horloge ne se changent que servos relâchés, et annulent la validation « Les 18 sens sont bons » : le robot refuse alors d'armer. L'ARRÊT efface les décalages d'essai non enregistrés. La mise à niveau est limitée à 3° par patte, soit six appuis : la page affiche le compte et refuse au-delà.
- Départs des impulsions étalés sur les 16 voies : 2 au plus en même temps au lieu de 16 (simulé), donc des pointes de courant moins hautes.
- OE haut = 16 servos sans impulsion. À l'allumage, le PCA9685 n'envoie rien tant qu'il n'a pas été réglé. Si l'ESP32 redémarre en marche, ces 16 servos gardent leur dernière position moins d'une seconde (estimé), puis tout est coupé.
- Le robot ne voit ni obstacle ni vide.

## 5. Protections

| Événement | Réaction prévue | Délai |
|---|---|---|
| **Bascule rouge** | tout est coupé. **C'est l'arrêt d'urgence** : ni Wi-Fi ni programme | immédiat |
| **ESP32 alimenté mais figé, ou en redémarrage sans fin ; fil GPIO23 débranché** | plus personne ne tient OFF à la masse : le 2808 est censé tout couper, seul | ~2 s, calculé de 1,4 à 6 s |
| **ESP32 privé de son fil VIN, GPIO23 toujours relié** | **aucune coupure promise** : la puce éteinte peut retenir OFF. Les 16 servos du PCA9685 sont censés perdre leurs impulsions, la page disparaît, le courant reste. **Bascule rouge** | — |
| Programme bloqué | chien de garde (3 s), redémarrage, puis coupure totale | 3,6 s simulé pour l'essai de la page ; démarrage réel non mesuré |
| Bouton ARRÊT de la page | impulsions coupées dès que la connexion arrive, sur un port séparé | 40 ms au plus après réception ; Wi-Fi en plus, non mesuré ; **aucun effet si la liaison est tombée** |
| Doigt levé, appel, onglet caché | vitesse nulle envoyée aussitôt | 0,2 s (simulé) |
| Liaison perdue, **écran du téléphone en veille** | la marche s'arrête ; après 10 s il se couche et coupe, et la page dit pourquoi | 1 s |
| 1 servo bloqué, au centrage, ventre au sol ou debout immobile | impulsions coupées | 2,2 à 2,7 s (simulé) ; 5 s s'il l'est dès l'armement |
| 1 servo bloqué en marche | courant à moins de 0,25 A du seuil pendant 2 s : pose de contrôle aussitôt. Sinon à la pose suivante, toutes les 20 s de marche | 8 s (simulé), environ 26 s au pire (calculé) |
| 1 servo bloqué pendant « Se lever » | vu une fois debout ; impulsions coupées | environ 11 s (calculé) |
| 3 servos bloqués en marche | impulsions coupées | 3 s (simulé) |
| Courant lu sous 0,3 A, debout au sol et immobile (capteur contourné ou faux) | le robot refuse de marcher, se couche, coupe et l'affiche. Sur le tréteau, bouton « Essai pattes en l'air » : limites 0,05 et 0,90 A, jusqu'à l'ARRÊT, la coupure ou le redémarrage. Oublié au sol, un robot qui tire 0,6 à 0,8 A n'est pas arrêté | 2,5 s, puis le temps de se coucher |
| Plus de 7,8 A | tout est coupé | 0,2 s |
| Courant > 0,6 A malgré l'arrêt des impulsions | tout est coupé | 1,5 s |
| 3 min de marche cumulée | se couche, repos d'environ 1 min | — |
| Centrage : 1 min sans appui, 5 min au total | impulsions coupées | — |
| Moteurs coupés, 10 min sans ordre, ou < 6,0 V | tout s'éteint | — |
| Bus ou capteur muet, renversement, batterie vide | impulsions coupées, réarmement manuel | < 1,5 s |

**Pourquoi le cas du fil VIN reste ouvert.**
Un BC547 et une 10 kΩ entre GPIO23 et OFF, commande inversée, le couvriraient par le calcul : une puce éteinte ne pourrait plus retenir OFF.
Mais ils ajoutent 3 soudures sur un composant à 3 pattes serrées, dont l'ordre change d'un modèle à l'autre, et font passer la coupure commandée (essai, surintensité) de 0,2 s à 2 s environ, 6 s au pire.
D'autres valeurs de 22 kΩ et de 470 µF ne suffisent pas : la résistance du 3,3 V éteint est inconnue. Le montage reste donc tel quel, sans promesse, avec un essai (§7) et du ruban sur la fiche VIN.

**Ce qu'aucune protection automatique ne couvre** : fil VIN de l'ESP32 débranché avec GPIO23 relié ; ESP32 grillé avec GPIO23 collé à la masse ; résistance de 22 kΩ débranchée ; 2808 en court-circuit ; élément de batterie faible (seule la tension totale est lue). Reste la bascule rouge.

- **Seuils de courant estimés, à régler au premier essai au sol**, depuis la page : ventre posé (lu + 0,35 A, entre 0,65 et 0,90 ; refusé au-dessus de 0,55 A lu), debout (lu + 0,35 A, entre 0,65 et 1,70), en marche (plus forte moyenne vue + 0,50 A, entre 1,50 et 3,00). Sans le réglage debout, un robot qui ne tire que 0,6 à 0,9 A laisserait un servo bloqué sans coupure.
- **Pack LiPo monté par erreur** : au-dessus de 7,3 V, tout se coupe en 0,2 s, à l'allumage comme ensuite (0,28 s simulé, démarrage de l'ESP32 en plus) ; de 6,8 à 7,3 V, le robot refuse d'armer. Les servos voient donc ce pack un court instant : ce délai limite les dégâts, il ne les exclut pas. **Entre 6,3 et 6,8 V, un LiPo presque vide a la même tension qu'un LiFePO4 : le robot ne peut pas le reconnaître.** Seule l'étiquette du pack le dit.

## 6. Batterie et charge

- Charger **hors du robot**, curseur du e430 sur **LiFe** (tenu par du ruban solide, étiquette imprimée collée à côté, à relire avant chaque charge), 1 A, prise d'équilibrage branchée, sur du carrelage, **sans s'absenter**. Sur LiPo, le chargeur dépasserait la tension maximale des éléments.
- Principal : prise JR de la batterie, par le cordon XT60 vers JR.
- Marquer la batterie et la porte « LiFePO4 6,6 V SEULEMENT ».
- Ne pas charger un pack gonflé, percé, chaud ou descendu sous 4 V. **Lampe verte, avant de débrancher : 7,1 à 7,3 V à la prise verte. Plus : débrancher aussitôt, ne plus l'utiliser, point de collecte.** Puis 30 min de repos : 6,8 V au plus ; entre 6,8 et 7,3 V, attendre encore. Au repos seul, un pack trop chargé peut repasser sous 7,3 V et tromper.
- Cordon MPX : couper et isoler les fiches bananes **avant** de l'approcher de la batterie. Jamais deux bouts nus à la fois.
- Le pack n'a pas de carte de protection connue. Bouchons des prises JR et d'équilibrage : vérifier qu'ils tiennent, sinon ruban isolant.
- Rangement et examen après une chute : `sans_outils_v4.md`, §8.

## 7. Essais, dans cet ordre

Tout est fixé sur une planche sèche. Lunettes, visage écarté, main sur la bascule rouge.

1. **Batterie débranchée** : toutes les mesures de continuité de `sans_outils_v4.md`, §5, et le sens des condensateurs **à l'œil**. Puis, sur la planche, cordon branché, **fusible retiré** : +6,4 à +6,8 V entre W1 et W4. Dans le robot, W1 et le fusible sont hors d'atteinte : fusible posé avant d'attacher son Berceau, polarité contrôlée au bip pendant le câblage, puis batterie seule à sa prise et W2–W4 sous 0,3 V, bascule sur arrêt.
2. **Sans ESP32 ni servo** : bouton vert, W2 monte à la tension de la batterie, coupe seul **après 1 à 6 s**, puis passe sous 0,3 V en moins de 4 s. Chute lente : une 330 Ω du 1000 µF est coupée ou mal soudée. Chute immédiate : attendre 30 s et recommencer. S'il reste allumé : 22 kΩ ou fil OFF mal branché. Ne pas continuer.
3. **Avec l'ESP32 programmé**. Avant d'allumer, batterie et USB débranchés : bip de 3V3 à VCC du PCA9685, de VIN à la bande de la 1N5819 et de GND à W4 ; aucun bip continu de VIN à 3V3, de VIN à GND, de 3V3 à GND. Puis W2 reste. Tenir le bouton **EN/RST** : W2 sous 0,3 V en moins de 10 s. **Sur la planche seulement** : dans le robot, ce bouton est sous la carte.
4. **Page, « Essais de coupure », les trois** : « Couper toute l'alimentation » (W2 sous 0,3 V en moins de 4 s) ; « Essai carte muette », qui relâche GPIO23 (moins de 10 s) ; « Essai programme bloqué », qui fige vraiment le programme jusqu'au chien de garde (moins de 10 s). **À refaire robot monté, puis une fois par mois** : ils remplacent l'essai EN. Attendre 30 s entre deux. Encore allumé après 12 s : bascule rouge, ne plus utiliser le robot. **Seulement sur batterie** : bascule sur arrêt et USB branché, la page les refuse. Capteur de courant absent, elle ne peut pas le savoir : débrancher l'USB soi-même.
   Puis, sur la planche, tous modules branchés, ruban ôté bascule sur arrêt, **retirer la seule fiche VIN** : W2–W4 sous 0,3 V en moins de 12 s. Échec possible : bascule rouge, puis conduite à tenir dans `sans_outils_v4.md`, §5.
5. **Couple d'un servo de chaque type**, sur la table : 172 g à 10 cm pour un MG90S, 265 g pour un MG92B (`sans_outils_v4.md`, §6). En dessous, renvoyer le lot.
6. **Servo retenu à la main** par le levier, centrage en cours : les impulsions sont censées être coupées en 3 s environ. **Lâcher après 5 s.** Un seul servo branché tire peu : si rien ne coupe, n'en rien conclure.
7. Pattes en l'air, puis au sol, coque ôtée : **mettre les six pieds à niveau** (`../firmware/README.md`, §6), régler les trois seuils, marcher. Refaire le tout coque posée.

## 8. Points faibles connus

1. **Aucun couple mesuré.** Pieds parfaitement à niveau, 830 g : 1,84 en marche, 1,67 au lever, pour un critère de 1,5. **Aucun robot imprimé n'a des pieds parfaitement à niveau.** Avec des écarts réalistes (`appuis.py`, 1500 tirages, 6 V) : patins à anneau et mise à niveau faite, 95 % des tirages restent au-dessus de 1,59, le pire à 1,35. **Sans la mise à niveau : 1,24 à 5 %, 1,08 au pire.** Ce réglage n'est donc pas facultatif.
2. **Un pied qui accroche** fait tomber la marge à 0,93 : le servo peut caler. **Sol plat et lisse : jamais de tapis, de joint ni de seuil de porte.**
3. Un servo bloqué en marche peut chauffer environ 26 s avant d'être vu, si le courant de marche est très au-dessous de son seuil.
4. **2808** : 6 A annoncés avec 150 °C d'échauffement, 3 A avec 55 °C. Marche en pointe à 5,8 A : le laisser à l'air libre, rien de plastique posé dessus. Après 3 min de marche, moteurs coupés, **approcher le dos de la main, ne pas toucher** : brûlure possible.
5. La coupure automatique repose sur le seuil et la résistance d'entrée de la broche OFF, non publiés : seuls les essais 2 à 4 disent si elle agit. Les revendeurs du 2808 déconseillent de s'en servir comme coupure d'urgence (extrait cité par l'audit) : c'est le rôle de la bascule rouge.
6. Un faux contact sur le fil GPIO23 éteint le robot en marche : il s'affaisse.
7. Piste V+ du PCA9685 : tenue non garantie sur les copies, d'où les fils 12.
8. À l'armement, chaque patte rejoint sa position d'un coup, ventre au sol. Doigts écartés.
9. Servos reliés directement à la batterie : voir §1, contrepartie du pont W2–W3.
10. Sens de rotation déduits du modèle, jamais essayés sur un servo : le robot refuse d'armer tant que l'essai des 18 sens n'est pas validé sur la page. Un sens faux s'y inverse, sans ordinateur.
11. **Robot fermé, la prise USB est hors d'atteinte.** Reprogrammer demande d'ôter la coque et de dévisser l'ESP32.
