# Programmer et régler le scarabée

Ce guide suppose que vous n'avez jamais programmé de carte. Compter une heure la première fois, surtout du téléchargement (estimé).

Câblage : `../specs/electronique.md`.

**Une fois le robot fermé, la prise USB est hors d'atteinte.** Tout ce qui se règle ensuite se fait depuis la page et reste en mémoire : sens, décalages, mise à niveau des pieds, échelle, horloge, seuils. Rien à modifier dans `config.h`.

**La règle à ne jamais oublier : bascule rouge sur ARRÊT avant de brancher le câble USB.**

**La bascule rouge est le seul arrêt d'urgence.** Le bouton ARRÊT de la page et les coupures du programme sont censés agir ; rien ne l'a encore montré sur un vrai robot.

## 1. Préparer l'ordinateur

Il faut un ordinateur (Windows, Mac ou Linux) et un **câble USB de données**. Un câble de simple charge allume la carte mais ne la programme pas ; celui livré avec l'ESP32 devrait convenir.

1. Télécharger **Arduino IDE 2** sur [arduino.cc/en/software](https://www.arduino.cc/en/software) et l'installer.
2. L'ouvrir. Menu **Fichier > Préférences** (sur Mac : **Arduino IDE > Réglages**). Dans « URL de gestionnaire de cartes supplémentaires », coller :

   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. Menu **Outils > Carte > Gestionnaire de cartes**. Chercher `esp32`. Sur « esp32 par Espressif Systems », choisir la version **2.0.17** dans la liste, puis **Installer**. Attendre la fin.
   **Pas la version 3** : ce programme n'y compile pas. Si l'IDE propose une mise à jour, refuser.

**Aucune bibliothèque à installer.**

## 2. Premier téléversement, l'ESP32 seul sur la table

À faire avant tout câblage : si quelque chose cloche, ce n'est que l'ordinateur ou le câble.

1. Brancher l'ESP32 à l'ordinateur. Une petite lampe s'allume.
2. **Fichier > Ouvrir**, choisir `firmware/hexapode/hexapode.ino`. Garder les 4 fichiers du dossier `hexapode` ensemble.
3. **Outils > Carte > esp32 > ESP32 Dev Module**. Laisser les autres réglages.
4. **Outils > Port** : choisir le port apparu au branchement (`COM3`, `COM5`… sous Windows ; `/dev/cu.usbserial…` ou `/dev/cu.SLAB…` sur Mac).
5. **Outils > Moniteur série**, vitesse **115200 baud**.
6. Bouton **→ (Téléverser)**. La première compilation prend quelques minutes.
7. Si « Connecting........ » reste affiché, **tenir le bouton BOOT** de la carte jusqu'à voir des pourcentages.
8. À « Hard resetting… », c'est fini. Appuyer une fois sur **EN** (ou RST) : le moniteur doit afficher

   ```
   Scarabee, firmware v6.3
   Wi-Fi : Scarabee   mot de passe : ............   page : http://192.168.4.1
   MPU6050 ABSENT, capteur de courant ABSENT
   ```

   « ABSENT » est normal : rien n'est branché. **Noter le mot de passe sur un papier gardé avec la batterie** : une fois le robot fermé, il ne s'affiche plus nulle part. Il est propre à cette carte et ne change plus.
9. Sur le téléphone : Wi-Fi **Scarabee**, ce mot de passe, puis ouvrir `http://192.168.4.1`. Le téléphone dira « pas d'Internet » : rester connecté, et couper les données mobiles si la page ne vient pas.

### Si ça échoue

| Ce que vous voyez | À faire |
|---|---|
| Aucun port dans la liste | Changer de câble (cause la plus fréquente), puis de prise USB. Sinon installer le pilote : puce marquée CP2102, [pilote Silicon Labs](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers) ; CH340, [pilote WCH Windows](https://www.wch-ic.com/downloads/CH341SER_EXE.html) ou [Mac](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html). Débrancher, rebrancher |
| « Failed to connect to ESP32 » ou « Wrong boot mode » | Relancer en tenant **BOOT** dès « Connecting… » |
| « port busy », « Access denied » | Fermer tout autre logiciel qui utilise le port, débrancher, rebrancher |
| Linux : « Permission denied » | Ajouter votre compte au groupe `dialout`, puis se reconnecter |
| « 'ledcSetup' was not declared » | La version 3 est installée. Gestionnaire de cartes : revenir à **2.0.17** |
| « config.h: No such file » | Un fichier manque : rouvrir `hexapode.ino` dans son dossier complet |
| L'envoi s'arrête en route | **Outils > Upload Speed > 115200**, câble plus court |
| Caractères illisibles | Mettre le moniteur à **115200 baud** |
| « Brownout detector was triggered » en boucle | La prise USB ne fournit pas assez : en changer, éviter les multiprises USB |
| Moniteur vide | Appuyer sur EN |

## 3. L'ESP32 dans le montage

Faire d'abord toutes les mesures de `../specs/sans_outils_v4.md`, §5. Puis :

1. **USB retiré.** Montage fixé sur sa planche, lunettes, visage écarté, main sur la bascule. Bascule rouge sur marche, puis **bouton vert**. La lampe de l'ESP32 reste allumée.
2. La page affiche la tension de la batterie. Écart de plus de 0,1 V avec le multimètre : vérifier la vis IN− et le faisceau du SEN0291.
3. Courant affiché, servos coupés : 0,1 à 0,2 A. S'il est 10 fois faux : lire la grosse résistance du SEN0291. R010 = 0,010 dans `SHUNT_OHM` (`config.h`).
4. **Tenir EN** : tout doit s'éteindre en 1 à 10 s. Attendre 30 s, bouton vert. Cet essai ne se fait que sur la planche : dans le robot, EN est sous la carte.
5. Page, **Essais de coupure**, les trois, l'un après l'autre. Attendre 30 s et rappuyer sur le bouton vert entre deux. **USB débranché.** Bascule sur arrêt et USB branché, la page les refuse. Capteur de courant absent, elle les lance quand même, sans pouvoir dire si la coupure a agi.

   | Bouton | Ce qu'il fait vraiment | Résultat attendu |
   |---|---|---|
   | **Couper toute l'alimentation** | GPIO23 passe à l'état haut | tout s'éteint en moins de 4 s |
   | **Essai carte muette** | GPIO23 est relâchée : plus rien ne retient la coupure, comme avec EN | tout s'éteint en moins de 10 s |
   | **Essai programme bloqué** | la tâche de commande entre dans une vraie boucle sans fin, GPIO23 encore tenue ; seul le chien de garde peut agir, au bout de 3 s | tout s'éteint en moins de 10 s (3,6 s simulé jusqu'à l'ordre de coupure). Au rallumage, la page affiche en principe « Dernière extinction : redémarrage anormal : programme bloqué » |

   La lampe de l'ESP32 doit s'éteindre aussi, et la page perdre la liaison.
6. Servos débranchés, tous les modules branchés, bascule sur arrêt, ôter le ruban de la fiche VIN de l'ESP32, rallumer, puis **retirer cette seule fiche** : W2–W4 doit passer sous 0,3 V en moins de 12 s. Bascule sur arrêt avant de la remettre.

**Si 4 ou un seul essai de 5 échoue : bascule rouge, ne pas aller plus loin.** Vérifier la résistance de 22 kΩ, celle de 330 Ω, le fil OFF et le fil GPIO23.
La page affiche l'échec une seule fois : rallumé, le robot accepterait de marcher. Le noter, et ne plus l'utiliser avant d'avoir réussi l'essai.
**Robot monté, refaire les trois essais de la page une fois par mois**, moteurs coupés, robot posé.
**Si 6 échoue** (possible avec un câblage juste) : bascule rouge. Le robot reste utilisable si vous basculez dès que la page ou la lampe de l'ESP32 s'éteint, et si la batterie sort après chaque usage. Un tour de ruban isolant tient les fiches VIN et GND. Détail : `../specs/electronique.md`, §5.

| Message de la page | Cause probable |
|---|---|
| capteur de courant absent | faisceau SDA/SCL, ou interrupteurs du SEN0291 (A0 = 1, A1 = 0) |
| capteur d'inclinaison absent | faisceau du MPU6050 |
| carte servos absente | faisceau du PCA9685 |
| batterie trop basse | recharger |
| tension trop haute | entre 6,8 et 7,3 V : attendre encore, au moins 30 min après la charge. Au-dessus de 7,3 V, tout se coupe en 0,2 s, avant même que la page réponde : **mauvais pack ou curseur mal placé, ne plus l'utiliser** |
| pas de batterie, le robot est sur l'USB | bascule rouge sur arrêt, USB branché : normal |
| ENCORE ALLUMÉ | un ordre d'extinction n'a rien coupé, et le capteur de courant est absent : le programme ne peut pas mesurer. **Bascule rouge**, puis vérifier GPIO23, OFF et le SEN0291 |
| courant trop fort : servo bloqué ou patte coincée ? | **bascule rouge**, puis chercher la patte qui force ou frotte |
| courant lu trop bas pour un robot debout | sur un support : « Essai pattes en l'air » oublié. Au sol : vis IN+ et IN− du SEN0291, fils inversés ou qui se touchent. Ne pas marcher avant d'avoir trouvé |
| LA COUPURE N'A PAS AGI | **bascule rouge tout de suite**, puis vérifier le fil GPIO23 et la broche OFF |
| LA COUPURE AUTOMATIQUE N'A PAS AGI | **bascule rouge tout de suite**, puis vérifier la résistance de 22 kΩ dans W2 et l'épissure OFF |
| liaison perdue 10 s | l'écran du téléphone s'est mis en veille, ou il est trop loin. Régler sa mise en veille sur 10 min ou « jamais » |
| refus : ARRÊT d'abord. Panne : … | un bouton a été pressé pendant une panne. Lire la panne, ARRÊT, corriger, recommencer. L'ARRÊT efface les décalages non enregistrés |
| vérifiez d'abord les 18 sens de rotation | essai des sens jamais validé, ou un sens, une échelle ou l'horloge changés depuis : §5 |
| se couche dès la fin du pas | « Se coucher » a été pressé pendant un pas : il le termine, puis se couche |
| refus : patte déjà déplacée de 3° | six appuis de mise à niveau dans le même sens : c'est son neutre qui est faux, §5.1 |
| décalages non enregistrés : effacés par l'ARRÊT | normal pendant les essais. Un décalage à garder s'enregistre avant l'ARRÊT |

## 4. Essai de couple

Un servo de chaque type, avant d'imprimer les pattes en série. Le brancher sur la voie **0** (page : Avant droite, Hanche) pour un MG90S, sur la voie **1** (Avant droite, Fémur) pour un MG92B. **Bascule sur arrêt à chaque changement de servo, et pour visser le levier.** Pour le MG92B, visser dans le levier un palonnier de son propre sachet : ceux du MG90S n'ont pas les mêmes cannelures. **Percer d'abord les trous des deux palonniers au foret de 1,5 mm**, sinon la vis les fend. Suivre `../specs/sans_outils_v4.md`, §6 : pièces de 50 centimes, pas d'eau près du montage. La page s'ouvre sur un autre servo : choisir d'abord la patte et l'articulation. Employer celui de **+1°** ou **−1°** qui fait monter le levier. **Ne pas enregistrer** ces décalages : l'ARRÊT les efface.

**Horloge de la carte servos, d'abord.** Sac ôté, règle debout près du crochet, MG90S, levier en place. Réglée après l'échelle, son erreur compterait deux fois. Bascule sur arrêt, le brancher sur la rallonge du genou avant droit (GPIO25), **Centrer**, repérer la hauteur du crochet. Bascule sur arrêt, voie 0, **Centrer**. Écart de plus de 2 mm : ARRÊT, **Horloge +** ou **−** d'un cran (la page demande confirmation), recommencer.

**Échelle, ensuite.** Même installation, levier de 100 mm :

1. **Centrer**, **0**, puis **−5°** trois fois. Noter la hauteur du crochet.
2. **+5°** six fois. Noter la nouvelle hauteur.
3. ARRÊT. Choisir l'écart en millimètres dans la liste, **Enregistrer l'échelle**. 52 mm si tout est juste.

Une fois pour un MG90S (voie 0), une fois pour un MG92B (voie 1). Moins de 43 ou plus de 64 mm : le programme refuse. Refaire la mesure ; si elle se confirme, ce n'est pas un servo de 180° : renvoyer le lot.

**Horloge et échelle se règlent avant le calage des pattes.** Changées après, elles déplacent les neutres : le programme annule « Les 18 sens sont bons » et refuse d'armer. Refaire alors les neutres au gabarit (§5.1, points 5 à 7), puis valider de nouveau. Une échelle déjà juste à 1 % près n'est pas modifiée.

## 5. Calage et calibration

**Quand ?** Points 1 à 4 : sur la table pour les fémurs et les genoux, puis en accrochant chaque patte à la plaque haute pour les hanches. Points 5 à 8 et essai des sens : **les 6 pattes accrochées, l'électronique encore sur sa planche d'essai**, posée à plat à côté. Un câble trop court pour atteindre la planche : y ajouter une rallonge entière. Les gabarits de hanche passent, et l'USB reste libre. Une patte branchée à la fois, sur ses voies définitives.

### 5.1 Le calage, une seule méthode

La même pour les hanches, les fémurs et les genoux.

1. **Centrer** les servos à 1500 µs, sans palonnier : page, « Centrer » (appui de 2 s). Un servo qui tourne sans s'arrêter est une version 360° : ne pas le monter.
2. **Couper** : ARRÊT, bascule rouge sur arrêt, batterie débranchée. Aucun servo alimenté dans un gabarit : il forcerait.
3. Patte dans son gabarit (G ou D ; gabarit de hanche pour la hanche). Palonniers : MG90S aux hanches et aux genoux, MG92B aux fémurs, jamais l'un pour l'autre. **Tourner l'axe du servo à la main**, lentement, avec un palonnier de rechange emboîté dessus, jusqu'à ce que les cannelures tombent en face du palonnier à poser. Ôter le palonnier de rechange.
   **Le flasque palonnier porte deux palonniers, fémur et genou, à engager ensemble** : préparer les deux axes, présenter le flasque sur les deux, puis l'enfoncer d'un coup, à plat.
4. Vis d'axe. L'axe est maintenant à **9° au plus** de son centre (21 dents, une tous les 17°) : c'est normal, les décalages le rattrapent.
5. **Retirer le gabarit**, rallumer. Essayer d'abord les sens (§5.2), puis « Centrer ». La patte bouge de quelques degrés.
6. **−1°** ou **+1°**, puis présenter le gabarit. Il ne glisse pas : **le retirer avant l'appui suivant**. Recommencer jusqu'à ce qu'il glisse sans forcer. **D'abord le gabarit G ou D**, pour le fémur et le genou. **Ensuite seulement le gabarit de hanche** : tant que le fémur est faux d'un degré, sa fourche bute sur la vis du fémur, et la hanche paraîtrait fausse. Le pion reste 1 à 2 mm plus haut qu'au montage : il est posé sur la vis d'axe, c'est normal.
7. **Enregistrer les décalages** après chaque patte, **puis** ARRÊT. L'ARRÊT et la bascule effacent ce qui n'est pas enregistré ; la coupure au bout d'une minute, non.
8. **Il faudrait plus de 9°** : bascule sur arrêt, vis d'axe et palonnier ôtés, reprendre d'une dent dans ce sens, puis repartir du point 5.

Angles donnés par les gabarits : hanche avant +45°, milieu 0°, arrière −45° ; **fémur +25°** au-dessus de l'horizontale ; **genou −111°**.

### 5.2 Sens de rotation

1. Robot sur le tréteau, pattes libres, gabarits ôtés. « Centrer », choisir le servo, **+5°** : la hanche va vers l'avant, le fémur monte, le tibia s'écarte. Puis **−5°** pour revenir (**0** effacerait un décalage déjà réglé).
2. Un sens est faux : **ARRÊT**, servo toujours choisi dans la liste, **« Inverser ce servo »**. Le programme refuse tant que les servos sont alimentés. L'inversion remet le décalage de ce servo à 0 et annule la validation : refaire son essai et son décalage.
3. Les 18 essayés un par un : **« Les 18 sens sont bons »**. Le robot refuse d'armer avant.

Faire les sens **avant** les décalages. Rien à téléverser.

### 5.3 Garder une trace

En bas de la page, « En mémoire » liste les sens inversés, l'échelle, l'horloge, les seuils et les 18 décalages. **La photographier** : après un changement de carte, tout est à ressaisir. « Revenir aux réglages d'usine » efface tout sauf le mot de passe.

## 6. Première marche

**Sans les élytres ni le pronotum**, pour voir et atteindre les cartes. La bascule rouge, elle, est en place dans le pygidium. Doigts hors des pattes dès l'appui sur le bouton vert : au genou, l'espace descend à 4 mm. Ne jamais soulever le robot en marche, ne jamais appuyer dessus quand il est debout, ne jamais le poser de haut : le reposer à deux mains, moteurs coupés.

**Sol plat, lisse et dur : parquet ou lino. Jamais de tapis, de joint de carrelage ni de seuil de porte.** Pieds pas à niveau, deux ou trois pattes portent tout et leurs servos calent. Marge calculée la plus basse, à 830 g (critère 1,5 ; en dessous de 1, le servo cale) : **1,59 pour 95 % des cas une fois les pieds réglés, 1,24 sans ce réglage**, 1,08 au pire (`../specs/appuis.py` ; rien de mesuré).

1. Robot sur le tréteau, pieds dans le vide, moteurs coupés : page, Calibration, **« Essai pattes en l'air »**. Puis Alimenter, Se lever, essayer chaque direction. Sans ce bouton, le robot trouve son courant trop faible et se recouche. Le mode s'annule à l'ARRÊT, à toute coupure et au redémarrage. **Au sol, coupez et rallumez avant d'utiliser le robot** : avec ce mode oublié, un robot qui ne tire que 0,6 à 0,8 A reste debout sans rien signaler.
2. Au sol, ventre posé. Une main près de la bascule rouge, l'autre loin des pattes. « Alimenter », attendre 6 s, rien ne force : **« Régler le seuil à l'arrêt »**. C'est le seuil ventre au sol.
3. « Se lever ». **Mettre les six pieds à niveau** (encadré ci-dessous). Puis, debout, immobile depuis 3 s, message « contrôle du courant » effacé, rien ne frotte : de nouveau **« Régler le seuil à l'arrêt »**. C'est le seuil debout.
4. Marcher 20 s, dans toutes les directions, puis **« Régler le seuil de marche »**.
5. Après 2 min, moteurs coupés, **approcher le dos de la main** des servos et du 2808, sans toucher le 2808. Trop chaud : chercher un frottement.
6. Bascule sur arrêt, batterie sortie, coque fermée. Refaire les points 2 à 4, mise à niveau comprise : le poids a changé.

### Mettre les six pieds à niveau

Un pied imprimé, un palonnier et un jeu de pivot font facilement 1 mm d'écart. Un pied 1 mm trop court ne porte rien, et ses voisins calent.

1. Sol dur et plat : carrelage ou verre. Écran du téléphone toujours allumé : éteint, le robot se couche après 10 s.
2. « Alimenter » : ventre posé, les pieds restent à 2 mm du sol. Glisser alors une bande de papier de 3 × 20 cm sous chacun, dans l'axe de la patte. Retirer les mains, **puis** « Se lever ». Sous un pied qui porte déjà, le papier n'entre pas.
   Robot debout et immobile, tirer chaque bande de 1 cm, doucement. Doigts à plat, loin des pattes.
3. Page, **« Mise à niveau des pieds »**. Le papier file sans frotter : **descendre** cette patte. Il est coincé bien plus fort que sous les autres : **monter**. Un appui = 0,5° au fémur, environ 0,2 mm au pied. La page affiche pour chaque patte le sens, les millimètres et le nombre d'appuis.
4. Deux tours, jusqu'à six frottements semblables. **« Enregistrer la mise à niveau » avant l'ARRÊT**, qui efface le reste. Deux minutes sans appui : il se couche. Le relever, rien n'est perdu.
5. **Six appuis au plus dans un sens** (3°, 1,1 mm) : au-delà, la page refuse. C'est son neutre qui est faux : reprendre §5.1 au gabarit.

À refaire coque posée, puis après tout changement de servo, de patin ou de patte.

| Seuil | Devient | Bornes | Attendu (calculé) |
|---|---|---|---|
| Ventre au sol | courant lu + 0,35 A ; refusé au-dessus de 0,55 A lu | 0,65 à 0,90 A | 0,3 à 0,4 A lu |
| Debout | courant lu + 0,35 A | 0,65 à 1,70 A | 1,1 A lu |
| Marche | plus forte moyenne vue + 0,50 A | 1,50 à 3,00 A | 2,2 A vu |

« C'est beaucoup » s'affiche, ou le courant est très au-dessus de l'attendu : ne pas insister, chercher ce qui force, recommencer.
**Comparer au courant vu la fois d'avant ; s'il a doublé, chercher.** Un robot léger dont un servo est déjà bloqué peut passer sous toutes les limites : le programme ne le voit pas.

Il s'arrête 3 à 4 s toutes les 20 s (contrôle du courant), plus tôt si le courant approche du seuil, et se couche après 3 min : c'est prévu.
**En fin de séance : bascule rouge sur arrêt, batterie sortie, prises coiffées.**

## 7. Remplacer un servo, reprogrammer

**Servo.**
1. Bascule rouge sur arrêt, batterie sortie. Étiqueter la fiche.
2. Hanche : retirer la coque puis la plaque haute, sortir le servo par le dessus. Fémur ou genou : retirer le flasque palonnier.
3. Reprendre §5.1 en entier pour ce servo, puis son essai de sens.
4. Autre modèle ou autre lot : refaire aussi l'échelle (§4), avant de le monter. Si elle change, tous les neutres et les 18 sens sont à revalider.

**Reprogrammer**, si une nouvelle version sort : bascule sur arrêt, batterie sortie, coque ôtée. Dévisser l'ESP32 (4 vis), le retourner sans défaire ses fiches ni forcer sur son condensateur, brancher l'USB. Les réglages en mémoire restent.

## 8. Ce qui a été vérifié

- **Compilé et lié pour ESP32**, cœur 2.0.17, sans avertissement ni bibliothèque externe : 844 ko, 64 % de la place. Fait avec un script reprenant les options du cœur, **pas avec l'IDE Arduino**.
- **Cinématique et allures** sur PC : 43 056 poses, 254 466 essais de la butée du genou, stabilité, lever et coucher.
- **Vrai programme avec un matériel simulé** : 650 contrôles. Sur la version 5, 42 erreurs introduites exprès : 41 détectées, la dernière sans effet. Épreuve refaite sur les lignes corrigées : 6 détectées sur 6 en version 6.1, 16 sur 16 en version 6.3.
- **Page web dans un navigateur** : 65 contrôles.
- **Nouveautés de la version 6** : chien de garde à 3 s qui ne surveille plus que la tâche de commande ; départs des impulsions étalés ; motif d'extinction écrit avant la coupure ; pose de contrôle toutes les 20 s ; mise à niveau des pieds.
- **Nouveautés de la version 6.1** : une mémoire bloquée n'empêche plus la coupure (GPIO23 est relâchée pendant l'écriture) ; motif affiché quand le téléphone se met en veille ; l'ARRÊT n'efface plus l'alerte « la coupure n'a pas agi » ; en panne, un bouton refusé le dit.
- **Nouveautés de la version 6.3** : pack au-dessus de 7,3 V coupé en 0,2 s au lieu de 3 s, sur la tension brute, et dès l'allumage ; mise à niveau affichée patte par patte et limitée à 3° ; un seul ordre d'ARRÊT par appui, et le message « décalages effacés » reste lisible ; « Se coucher » pressé pendant un pas est retenu ; « Essai pattes en l'air » refusé en panne le dit ; le filtre des pointes de courant vaut aussi pour la première mesure.
- **Jamais exécuté sur une vraie carte ni avec de vrais servos.** Wi-Fi, mémoire, chien de garde, capteur et coupure réels restent à essayer. Les délais de coupure viennent d'un modèle du circuit. Les étapes de l'IDE ci-dessus viennent de sa documentation et n'ont pas été rejouées.

Relancer les tests (facultatif), depuis `tests/` :

```bash
g++ -std=c++17 -O2 -I../hexapode test_pc.cpp -o test_pc && ./test_pc
```

```bash
g++ -std=c++17 -O2 -w -Isimulacre -I../hexapode test_etats.cpp -o test_etats && ./test_etats
```

```bash
g++ -std=c++17 -I../hexapode page/extrait_page.cpp -o extrait_page && ./extrait_page > page.html && node page/test_page.cjs page.html page.png
```
