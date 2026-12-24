# Notice de montage

Copie lisible de l'onglet Build it. **Suivre les étapes dans l'ordre.** À garder ouverts à côté : les [schémas de câblage](CABLAGE.md) et la [vue 3D](README.md#voir-le-robot-en-3d).

> Prototype : rien n'a encore été construit ni essayé en vrai. Faire vérifier la conception, le câblage et la batterie par une personne qualifiée avant la première mise sous tension.

## Outils

- Station de soudage Velleman VTSS7, avec support et éponge (27,90 €)
- Multimètre UT131A (19,90 €)
- Pince à dénuder 0,2 à 3 mm (7,90 €)
- Pince coupante HT109 (7,40 €)
- Tournevis JT02 : PH0, PH1, plats (6,90 €)
- Lunettes de protection EN166 (2,90 €)
- Cutter (2,50 €)
- Clé hexagonale 2 mm, grande branche de 45 mm au moins, livrée avec l'imprimante Bambu Lab
- Outils imprimés des plateaux 0 et 1
- Ordinateur et téléphone
- À la maison : planche en bois sèche, carreau de carrelage pour souder, 2 kg de livres, 34 pièces de 50 centimes, sachet, pince à épiler, règle graduée, ruban de papier et stylo pour les étiquettes, pâte adhésive, petits élastiques fins (facultatif)
- Foret HSS de 1,5 mm, dans son manche imprimé (0,60 €)

Achats : [`achats/liste-achats.md`](achats/liste-achats.md)

## Préparation et essais sur table

### 1. Lire ceci avant de commencer

- Ce n'est pas un jouet. Petites pièces : hors de portée des enfants de moins de 3 ans et des animaux. Jamais sans la présence d'un adulte.
- Prototype : rien n'a encore été construit ni essayé en vrai.
- Seul arrêt d'urgence : la bascule rouge du dos. Le bouton vert ne fait qu'allumer.
- Les autres coupures sont censées agir. Seuls les essais plus loin le montreront.
- Batterie débranchée pour souder, visser ou déplacer un fil. Jamais sans surveillance.
- Avant la première mise sous tension : relecture du câblage par une personne qualifiée.

### 2. Commander l'étape 1 : 374 €

- Liste, quantités et liens : achats/liste-achats.md. Vérifiez chaque prix dans le panier.
- Arrondis : servos forts 79 €, FlashRC 66 €, Gotronic 110 €, Amazon 110 €, magasin 8 €. L'étape 2 ajoute 7 € : 381 € en tout.
- Batterie : « LiFe » et 6,6 V. Jamais LiPo 7,4 V.
- Servos : 180°, jamais 360°.
- Coffret M2 : au moins 50 vis M2×5 et 50 vis M2×8 visibles sur la photo. Écrous frein : 3 sachets de 10. Rallonges de servo : 8, longueur 15 cm à vérifier sur la fiche.
- Clé hexagonale 2 mm de l'imprimante : mesurez sa grande branche. 45 mm ou plus : bon. Plus courte : specs/sans_outils_v4.md, §9.

### 3. Imprimer le plateau 0

- Fichier impression/0-a-imprimer-en-premier.3mf, PETG, sans supports.
- Gabarit des modules, Réglette, un Moyeu, un Capuchon, Bride de servo.
- Gardez les réglages du fichier.
- Ébavurez au cutter, lame vers l'extérieur, lunettes sur le nez.

### 4. Essayer le Moyeu dans la Réglette

- Trois trous, marqués 1, 2 et 3 points.
- Bon : dans le trou à 2 points, le Moyeu tourne sans forcer ni ballotter.
- Il force : réglage « XY hole compensation » à +0,1. Il ballotte : −0,1. Réimprimez la Réglette seule, recommencez.
- Notez la valeur. Aux plateaux 2 et 3, elle ne va que sur la Plaque basse et les 6 Flasques roulement, objet par objet.
- Partout ailleurs : 0. Sinon les trous des vis M2 s'agrandissent aussi, et les vis risquent de ne plus tenir.

### 5. Essayer 2 vis M2 dans la Réglette

- Avant toute pièce du robot. Bloc marqué M2, lunettes.
- 1 vis M2×8 dans le trou du dessus, 1 dans le trou du côté : tournevis PH0 ou PH1.
- Bon : elles mordent, entrent jusqu'à la tête, à la main, et le bloc ne se fend pas. Arrêtez dès que la tête touche. Reprenez les 2 vis.
- Une vis tourne dans le vide ou le bloc se fend : n'imprimez aucune pièce du robot, signalez-le.

### 6. Présenter chaque pièce au gabarit

- ESP32 (composants vers le bas), PCA9685, MPU6050, SEN0291, 2808 : à plat sur leurs picots.
- Batterie, borne Wago, servos, porte-fusible « mini » avec fusible posé et capot refermé : dans leur fente. Batterie plus courte que le trait 92.
- Bascule et bouton : dans leur trou.
- Trous de l'ESP32 : 47 × 23,4 mm, d'autres modèles diffèrent.
- Une pièce n'entre pas : n'imprimez pas la pièce du robot concernée, signalez l'écart.

### 7. Mesurer, puis imprimer les Cales

- Posez un MG90S debout contre l'escalier du gabarit, une oreille au-dessus des marches.
- La plus haute marche qui passe donne l'épaisseur gravée devant. Refaites avec un MG92B. 0 : pas de Cale.
- Imprimez ensuite impression/cales/cales-<valeur>.3mf, PETG : 38 Cales. Il en faut 24 pour les MG90S, 12 pour les MG92B.
- Les deux modèles diffèrent : deux fichiers, deux sachets.
- Cales de 2,4 ou 2,9 : vis M2×10 aux servos, pas M2×8.

### 8. Contrôler le premier servo reçu

- Un MG90S, puis un MG92B. À faire avant les plateaux 2 à 4.
- Servo debout sur le gabarit, contre la marche « FIL 8 ». Bon : son câble sort plus bas que le dessus de la marche.
- Plus haut : n'imprimez pas ces plateaux, signalez-le.
- Longueur du câble, fiche comprise, à la règle : 235 mm, tout passe. Moins : tableau de specs/electronique.md, §3.
- Palonnier simple dans l'empreinte « PALONNIER » : ses trous à 9 et 14 mm de l'axe tombent en face.

### 9. Imprimer les outils et le support des bornes

- impression/1-outils-montage.3mf, PETG, sans supports : Gabarits de patte G et D, 2 Gabarits de hanche et leur Pion, Levier de couple, Tréteau, Étiquette, 2 Bouchons, Manche de foret.
- Puis impression/2-robot-petg-chassis-hanches.3mf dans Bambu Studio, onglet Objets : ne gardez que « Support puissance » et « Étage puissance ».
- Sélectionnez les autres, touche Suppr. Imprimez en PETG. Fermez sans enregistrer : le fichier complet servira plus tard.
- Foret de 1,5 mm : une goutte de colle au fond du Manche, foret enfoncé droit, 10 min.
- Le reste du robot attend l'essai de couple.

### 10. Installer l'IDE Arduino

- Ordinateur : Arduino IDE 2, site arduino.cc.
- Préférences, « URL de gestionnaire de cartes » : l'adresse est dans firmware/README.md, §1.
- Outils > Carte > Gestionnaire : « esp32 par Espressif Systems », version 2.0.17. Pas la version 3.
- Aucune bibliothèque à installer.

### 11. Programmer l'ESP32 seul

- Rien d'autre sur la carte, batterie loin de la table. Câble USB livré avec l'ESP32.
- Ouvrez firmware/hexapode/hexapode.ino. Carte « ESP32 Dev Module », port apparu au branchement, puis →.
- « Connecting… » dure : tenez le bouton BOOT.
- Moniteur série à 115200, bouton EN : « Scarabee, firmware v6.3 ». « ABSENT » est normal.
- Notez le mot de passe Wi-Fi sur papier : robot fermé, il ne s'affiche plus.
- Bon : le téléphone, sur le Wi-Fi « Scarabee », ouvre http://192.168.4.1. Sinon : firmware/README.md, §2.
- Réglez la mise en veille du téléphone sur 10 min ou « jamais ». Écran éteint, la page se tait : après 10 s, le robot se couche et coupe ses servos.

### 12. Préparer le poste de soudure

- Surface qui ne brûle pas (carreau de carrelage), fenêtre ouverte, lunettes. Enfants et animaux hors de la pièce. Batterie ailleurs.
- Fer sur son support, éponge humide. Débranchez-le en partant. Lavez-vous les mains après.
- Brûlure : eau fraîche pendant au moins 10 minutes.
- Gaine : approchez le fût du fer à 2 mm, sans toucher, en tournant. Ni briquet ni flamme.
- Pour tenir les fils : torsadez-les, coincez-les sous un livre, ou pince à épiler.

### 13. S'entraîner à souder sur des chutes

- Coupez un fil Dupont en six bouts : pince coupante. Dénudez 8 mm : pince à dénuder, vis réglée pour ne couper aucun brin.
- Molette sur 350. Mouillez la panne d'étain, essuyez-la sur l'éponge.
- Chauffez les deux fils 1 s, étain sur les fils et non sur la panne, retirez, ne bougez plus 3 s.
- Bon : brillant, lisse, coulé entre les brins. En boule : +20. L'étain fume fort : −20.
- Cinq essais, puis tirez fort. Continuez quand 3 de suite tiennent.

### 14. Couper et repérer les fils

- Pince coupante. Écrivez chaque nom sur un bout de ruban.
- AWG20 rouge : bascule vers IN+ 20 cm, VIN 12, VOUT 8, W3 vers PCA 12, pont PCA 8, queue des genoux 7, pont W2–W3 4.
- AWG20 noir : masse du 2808 vers W4 8 cm, W4 vers PCA 12, pont PCA 8, queue des genoux 7.
- Dupont : 5 coupés au milieu (faisceau, signaux des 2 genoux droits), 3 coupés à 15 cm d'une fiche (VIN, GND, GPIO23 de l'ESP32).
- Un des 5 donne une moitié de rechange. Le fil GND de l'ESP32 et le fil VIN : recoupez-les à 5 cm de la fiche, gardez le reste.
- Dupont sans fiche : 2 fils du bouton vert 12 cm, OFF 6 cm, 4 bouts de 6 cm.
- Écrivez W1, W2, W3 et W4 sur les bornes.

### 15. Soudures 1 à 4 : genoux droits

- 350, 3 à 4 s chacune. Fil sur fil, gaine enfilée d'abord.
- 2 rallonges JR de 15 cm : gardez le côté où la fiche du servo s'enfonce, coupez l'autre au ras de la fiche. Séparez les 3 fils sur 12 cm.
- 1 et 2 : chaque fil orange (ou blanc) sur un demi-fil Dupont, signaux GPIO25 et GPIO26. Gaine 2,4.
- 3 : les 2 rouges ensemble sur la queue rouge AWG20 de 7 cm. 4 : les 2 marrons sur la queue noire. Gaine 4,8.
- Bon : bip d'un bout à l'autre, aucun bip entre rouge et noir, rien ne bouge en tirant.

### 16. Soudures 5 à 8 : le faisceau

- 350, 3 s chacune. 4 torsades : 3V3, GND, SDA, SCL. Gaine 4,8.
- Dans chacune : un demi-fil Dupont pour l'ESP32, un bout de 6 cm pour le MPU6050, un fil du câble du SEN0291. Et un demi-fil pour le PCA9685, sauf dans GND : cette carte prend sa masse à W4 seulement.
- Câble du SEN0291 : gardez le bout au connecteur blanc. Suivez les lettres du module, pas les couleurs.
- Étiquetez chaque fiche.
- Bon : bip entre tous les bouts d'une torsade, aucun bip entre deux torsades.

### 17. Soudures 9 à 12 : le MPU6050

- 350, 2 s chacune. Fil dans trou, sans barrette.
- 3V3 dans VCC, GND dans GND, puis SCL et SDA. Rien dans XDA, XCL, AD0, INT.
- Soudez côté opposé aux composants, coupez à ras.
- Bon : bip de chaque trou à sa torsade, aucun bip entre deux trous voisins.

### 18. Soudures 13 et 14 : le bouton vert

- 350, 2 s chacune. Gaine 2,4 sur les 2 fils.
- Passez chaque fil dans l'œil d'une cosse, repliez, soudez. Pas de sens.
- Bon : bip entre les 2 fils bouton appuyé, rien bouton relâché.

### 19. Soudures 15 et 16 : la bascule rouge

- 380, 3 s au plus par cosse : le plastique fond. Une minute entre les deux. Panne posée par le côté.
- Fusible retiré. Cosse 1 : le fil libre du porte-fusible. Cosse 2 : le fil rouge de 20 cm. Gaine 9,5.
- Bon : bip entre les cosses sur marche, rien sur arrêt. Marquez l'arrêt d'un O.
- La cosse 1 sera refaite au montage : son fil doit traverser le Pygidium.

### 20. Soudures 17 à 19 : l'alimentation de l'ESP32

- 350, 3 s chacune. À la suite : diode 1N5819, fusible réarmable, bout de 5 cm du fil « VIN ». La bande de la diode regarde le fusible réarmable.
- Le second condensateur 470 µF : sa patte + dans la soudure du fil VIN. Sa patte côté bande (−) réunit les deux morceaux du fil « GND ».
- Gaine partout, pattes du condensateur comprises, sauf les 11 derniers millimètres de l'autre patte de la diode.
- Bon : bip de la bande de la diode à la fiche VIN ; aucun bip continu entre les fiches VIN et GND. À l'envers, ce condensateur peut éclater : bande vers GND, relisez.

### 21. Soudures 20 à 26 : le Pololu 2808

- 380, 3 s chacune. Fil dans trou. Lisez les noms imprimés.
- AWG20 : rouge 12 cm dans VIN, rouge 8 cm dans VOUT, noir 8 cm dans GND.
- Fins : un fil du bouton vert dans A, le fil de 6 cm dans OFF. Rien dans B ni dans ON.
- Condensateur 470 µF : patte côté bande (−) dans le second trou GND. L'autre fil du bouton : deux tours sur cette patte, à 5 mm de la carte, soudé, puis gaine. Entre A et la masse, le bouton ne fait qu'allumer.
- Bon : bip entre A et GND bouton appuyé, rien relâché. Aucun bip entre VIN et GND, VOUT et GND, OFF et GND. Un bip bref du condensateur est normal.

### 22. Soudures 27 et 28 : l'épissure OFF

- 350, 4 s. D'abord la 330 Ω (orange, orange, marron) au bout du fil « GPIO23 » : 3 s, gaine 2,4.
- Puis quatre brins torsadés : fil OFF, patte + du 470 µF, une patte de la 22 kΩ, l'autre patte de la 330 Ω. Gaine 4,8.
- Autre patte de la 22 kΩ (rouge, rouge, orange) : repliez-la en deux, gainez jusqu'à 11 mm du bout.
- Bon : environ 22 kΩ entre cette patte et le fil OFF, environ 330 Ω entre OFF et la fiche GPIO23.
- La coupure automatique repose sur cette épissure : tirez dessus deux fois.

### 23. Soudures 29 à 33 : le PCA9685 et son condensateur

- 380, 3 s chacune. Au bout de la carte opposé au bornier : fil rouge de 8 cm dans V+, noir de 8 cm dans GND. L'autre bout ira dans le bornier.
- Bon : aucun bip entre V+ et GND, ni entre V+ et VCC.
- Condensateur 1000 µF : deux 330 Ω (orange, orange, marron) soudées bout à bout, puis en travers de ses deux pattes, juste sous le corps. 350, 3 s par soudure. Coupez ce qui dépasse.
- Gaine 2,4 sur chaque patte, jusqu'à 8 mm du bout. Un tour de ruban isolant autour des résistances.
- Bon : environ 660 Ω entre les deux pattes. Sans elles, le condensateur garde sa tension après la coupure.

### 24. Fixer le montage sur sa planche

- Planche en bois sèche, sinon carton rigide. Ni eau ni objet métallique sur la table.
- Support puissance : 4 vis M2×8 dans le bois, tournevis PH0 ou PH1. Sur du carton : ruban. Ces vis resserviront.
- Les bornes et l'Étage attendent : elles se câblent dans la main, à l'étape « Câbler la puissance ».
- Porte-fusible et cartes : colliers ou ruban isolant. MPU6050 bien à plat, composants dessus : penché, la page refuse « Centrer ». Bascule et bouton vert au bord, faciles à atteindre.
- Bon : planche penchée, rien ne glisse ni ne se touche.

### 25. Préparer la batterie et le cordon

- Cordon MPX loin de la batterie : coupez les deux fiches bananes, isolez aussitôt les deux bouts au ruban.
- Bouchon large sur la prise d'équilibrage, étroit sur la prise JR : elles sont sous tension, sans fusible.
- Secouez : ils doivent tenir. Trop lâches ou trop serrés : ruban isolant.
- Multimètre, tension continue, pointe rouge sur le + de la prise verte : +6,4 à +6,8 V. Signe « − » : ne branchez rien.

### 26. Bloquer le chargeur sur LiFe

- Curseur du chargeur sur LiFe, tenu par du ruban isolant solide.
- Collez l'Étiquette « LiFe / JAMAIS LiPo » à côté.
- Relisez le curseur avant chaque charge : sur LiPo, il dépasserait la tension maximale du pack.

### 27. Charger la batterie hors du robot

- Sur du carrelage, rien d'inflammable autour. Ne vous absentez pas, ne dormez pas.
- Curseur relu : LiFe. Courant : 1 A. Cordon XT60 vers JR, puis prise d'équilibrage.
- Pack gonflé, percé, chaud ou sous 4 V : ne le chargez pas.
- Lampe verte, avant de débrancher : pointes dans la prise verte, 7,1 à 7,3 V. Plus : débranchez aussitôt, n'utilisez plus ce pack, point de collecte.
- Puis débranchez, Bouchons remis, 30 min de repos : 6,8 V au plus. Entre 6,8 et 7,3 V : attendez encore, le robot refuserait.

### 28. Câbler la puissance sur la planche

- Batterie débranchée, fusible retiré. Bornes W : dénudez 11 mm, levier levé, un fil par trou, levier baissé, tirez.
- Cordon MPX : dénudez le rouge à 12 cm, mettez-le dans W1 avec le porte-fusible. Seulement ensuite le noir à 25 cm, dans W4. Jamais deux bouts nus à la fois.
- Bascule : fil de 20 cm sur la vis IN+ du SEN0291. 2808 : VIN sur la vis IN−. Vis GND : libre.
- W2 et W3 dans la main : le pont de 4 cm, 11 mm nus à chaque bout, dans le trou du milieu des deux.
- W2 reçoit aussi VOUT, passé par la fenêtre de l'Étage, la 22 kΩ et la 1N5819. W3 : le fil rouge du PCA9685 et la queue rouge des genoux.
- Tout est branché, chaque fil tient ? Enclenchez-les ensemble : W2 à droite, W3 à gauche.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure).

### 29. Câbler les masses et les signaux

- L'Étage : 2 vis M2×5, le 2808 enclenché.
- W4, dans la main : noir MPX, noir du PCA9685, noir du 2808, queue noire des genoux, fil GND de l'ESP32 replié en deux. Enclenchez-la.
- Bornier du PCA9685, petit tournevis plat, brins torsadés, jamais étamés. V+ : W3, pont rouge, + du 1000 µF avec ses résistances. GND : W4, pont noir, bande du 1000 µF. Tirez sur chaque fil : celui de W4 est la seule masse de cette carte.
- ESP32 : 3V3, GND, 21 vers SDA, 22 vers SCL, 23 vers l'épissure OFF, 27 vers OE, 25 genou avant droit, 26 genou arrière droit, VIN, GND. Ruban isolant sur VIN et GND.
- PCA9685 : 3V3 sur VCC, jamais sur V+ ; rien sur sa broche GND avant. SEN0291 : interrupteurs A0 sur 1, A1 sur 0.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure), [schéma 2, signaux](CABLAGE.md#2-signaux-et-cartes), [schéma 4, ESP32](CABLAGE.md#4-broches-de-lesp32).

### 30. Contrôler sans batterie

- Multimètre. Batterie débranchée, fusible retiré, aucun servo. Jamais le calibre 10 A.
- Bornes W : pointe dans la petite fente d'essai.
- Aucun bip : SDA et SCL, 3V3 et GND, VCC et V+. Entre W2 ou W3 et W4 : pas de bip continu. Bip franc entre W2 et W3.
- Résistance : 1 à 10 kΩ de SDA à 3V3 et de SCL à 3V3. De W2 à W4, pointe rouge sur W2 : 500 à 700 Ω une fois la valeur stable, ce sont les résistances du 1000 µF.
- De OFF à W2 : la valeur monte lentement. Après 30 s, environ 22 kΩ.
- À l'œil, car aucune mesure ne le dit : bande des 3 condensateurs vers GND, bande de la 1N5819 vers l'ESP32.
- Une valeur anormale : arrêtez-vous et cherchez.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure), [schéma 2, signaux](CABLAGE.md#2-signaux-et-cartes).

### 31. Faire relire le câblage

- Obligatoire avant la première mise sous tension.
- Montrez à une personne qualifiée le schéma et le tableau de specs/electronique.md, §1 et §3.
- À regarder ensemble : polarités, fusible 5 A brun clair, diode 1N5819, noir du 2808 dans W4, bouton vert entre A et la masse, bandes des 3 condensateurs, brins qui dépassent, fils fins repliés.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure), [schéma 2, signaux](CABLAGE.md#2-signaux-et-cartes).

### 32. Mesurer la polarité côté robot

- Lunettes, visage écarté, main près de la bascule. Fusible retiré, bascule sur arrêt.
- Branchez la batterie sur le cordon. Pointe rouge sur W1, noire sur W4 : +6,4 à +6,8 V.
- Signe « − » : débranchez, inversez rouge et noir du cordon. Le SEN0291 n'y survivrait pas.
- Bon : débranchez la batterie, puis posez le fusible 5 A.

### 33. Premier essai, sans ESP32 ni servo

- Lunettes, visage écarté, main sur la bascule. Fiches de l'ESP32 débranchées. Pointes sur W2 et W4.
- Branchez la batterie, bascule sur marche : moins de 0,3 V.
- Bouton vert : tension de la batterie pendant 1 à 6 s, puis chute seule sous 0,3 V en moins de 4 s. Elle chute aussitôt : attendez 30 s et recommencez.
- Elle met plus de 4 s : une 330 Ω du 1000 µF est coupée ou mal soudée.
- Elle ne chute pas : bascule sur arrêt, vérifiez la 22 kΩ et le fil OFF. Ne continuez pas.
- Odeur, fumée ou chaleur : bascule rouge, puis débranchez la batterie.

### 34. Essai avec l'ESP32, sans servo

- Bascule sur arrêt, batterie et USB débranchés. Rebranchez l'ESP32, relisez chaque nom, ruban isolant sur VIN et GND.
- Multimètre : bip de 3V3 à VCC du PCA9685, de VIN à la bande de la 1N5819, de GND à W4. Aucun bip continu de VIN à 3V3, de VIN à GND, de 3V3 à GND.
- Alors seulement : batterie, attendez 30 s, marche, bouton vert.
- W2–W4 et W3–W4 restent à la tension de la batterie, à 0,1 V près.
- ESP32 : 5,9 à 6,6 V sur VIN, 3,2 à 3,4 V sur 3V3.
- Page http://192.168.4.1 : tension à 0,1 V près du multimètre, courant de 0,1 à 0,2 A. « Absent » : vérifiez la torsade de ce module.

### 35. Essayer toutes les coupures

- Aucun servo. Pointes sur W2 et W4. Attendez 30 s avant chaque rallumage.
- 1. Tenez le bouton EN de l'ESP32 : sous 0,3 V en moins de 10 s. Sur la planche seulement.
- 2. Page, « Essais de coupure », « Couper toute l'alimentation » : moins de 4 s.
- 3. « Essai carte muette », puis « Essai programme bloqué » : moins de 10 s chacun.
- 4. Bascule rouge : aussitôt. Puis, bascule sur arrêt et câble USB branché : moins de 0,5 V dans la première minute.
- Une seule échoue : bascule rouge, n'allez pas plus loin.

### 36. Essayer le fil VIN débranché

- Aucun servo, tous les modules branchés. Bascule sur arrêt, ôtez le ruban de VIN, rallumez, puis retirez la seule fiche VIN.
- Bon : W2–W4 sous 0,3 V en moins de 12 s.
- Sinon : bascule rouge. C'est possible avec un câblage juste.
- Le robot reste utilisable si vous basculez dès que la page ou la lampe de l'ESP32 s'éteint.
- Bascule sur arrêt, remettez la fiche et son ruban isolant. La bascule rouge reste le seul arrêt d'urgence.

### 37. Installer l'essai de couple

- Bascule sur arrêt. Un MG90S sur la voie 0, fil marron côté GND.
- Servo dans la Bride : 2 vis M2×8, tournevis PH0 ou PH1. Bride au bord de la table, 2 kg de livres posés dessus. Rien à serrer.
- Marche, bouton vert. Téléphone : l'écran ne doit pas s'éteindre. Page, Calibration, « Centrer » (appui de 2 s).
- Il tourne sans s'arrêter : version 360°, ne le montez pas.
- ARRÊT, bascule sur arrêt. Palonnier simple à plat sur du bois, lunettes : agrandissez au foret de 1,5 mm ses trous à 9 et 14 mm de l'axe. Sans cela, la vis M2 le fend.
- Puis dans le Levier : 2 vis M2×5. Posez-le horizontal sur l'axe, puis la vis d'axe du sachet.
- Mains et visage hors du cercle du levier.

### 38. Lever 172 g, puis 265 g

- Pièces de 50 centimes dans un sachet, au crochet du Levier. Pas d'eau près du montage.
- MG90S, voie 0 : 22 pièces. MG92B, voie 1 : 34 pièces, avec le palonnier de son propre sachet, percé de même, vissé dans le Levier. Bascule sur arrêt à chaque changement.
- Page : « Avant droite », puis « Hanche » (voie 0) ou « Fémur » (voie 1). « Centrer », puis +1° (ou −1°) plusieurs fois. Bon : le levier monte et tient 1 à 2 s. Soulagez-le.
- Levier retenu à la main : lâchez après 5 s. Si rien ne coupe, n'en concluez rien : un servo seul tire peu.
- N'enregistrez pas ces réglages : l'ARRÊT les efface.
- Mauvais : renvoyez ce lot. N'imprimez pas les plateaux 2 à 6.

### 39. Régler l'horloge, puis l'échelle

- Sac ôté, règle debout près du crochet.
- Horloge d'abord : bascule sur arrêt, MG90S sur GPIO25, « Centrer », notez la hauteur. Bascule sur arrêt, voie 0, « Centrer ». Plus de 2 mm d'écart : ARRÊT, « Horloge + » ou « − », recommencez.
- Échelle ensuite : « Centrer », 0, puis −5° trois fois, notez la hauteur. +5° six fois, notez de nouveau. ARRÊT. Choisissez l'écart, « Enregistrer l'échelle ». Environ 52 mm.
- Une fois avec le MG90S (voie 0), une fois avec le MG92B (voie 1). Bascule sur arrêt à chaque changement.
- Tout reste en mémoire. Changer l'horloge ou l'échelle plus tard oblige à refaire neutres et sens.

### 40. Acheter l'étape 2 : 7 €

- Seulement si les deux servos ont réussi.
- Velcro de 16 mm au plus, 2 bandes de 20 cm. Graisse silicone. Mousse de 2 mm récupérée.
- Total des deux étapes : 381 €.

## Impression du robot

### 41. Imprimer le plateau 2

- Seulement si tout est bon : Moyeu, vis M2, gabarit, « FIL 8 », essai de couple.
- Fichier impression/2-robot-petg-chassis-hanches.3mf, PETG. Supports : Coxas seulement.
- Support et Étage puissance déjà imprimés : supprimez-les du plateau. Restent 2 Plaques et 6 Coxas.
- « XY hole compensation » : votre valeur sur la Plaque basse, 0 sur les autres. Gardez parois et remplissage : à 100 %, le robot dépasse 830 g.
- Ôtez les supports à la pince à épiler. Bon : le Moyeu d'essai tourne dans les 6 trous de la Plaque basse.

### 42. Imprimer le plateau 3

- Fichier impression/3-robot-petg-pattes.3mf, PETG. Supports : Tibias seulement.
- « XY hole compensation » : votre valeur sur les 6 Flasques roulement, 0 sur les autres. Gardez leurs 3 parois : ils portent les pivots.
- Bon : 6 Tibias, 6 Flasques palonnier, 6 Flasques roulement.

### 43. Imprimer le plateau 4

- Fichier impression/4-robot-petg-petites-pieces.3mf, PETG. Supports : Scutellum seulement.
- Petites pièces, à part : elles se décollent plus souvent. Gardez leurs bordures, ôtez-les au cutter, lunettes.
- « XY hole compensation » : 0. Gardez 100 % de remplissage aux Colonnes et aux Moyeux.
- Bon : 20 Moyeux, 20 Capuchons, 9 Colonnes (2, 2 et 1 de rechange), 4 Cales de batterie, Visière, 2 Orbites, Scutellum, Berceau.

### 44. Vérifier les 36 Cales

- Déjà imprimées à l'épaisseur mesurée au gabarit, impression/cales. Aucune Cale dans les plateaux 2 à 6.
- Bon : 24 Cales pour les MG90S, 12 pour les MG92B, planes, sans bavure.

### 45. Imprimer le plateau 5

- Fichier impression/5-robot-pla-coque.3mf, PLA. Supports : Pronotum et Pygidium.
- Mandibules fixes, à bouts ronds : ébavurez-les au cutter.
- Bon : la Bascule s'enclenche dans le Pygidium, le bouton passe dans la Tête.

### 46. Imprimer le plateau 6

- Fichier impression/6-robot-petg-patins-antennes.3mf, PETG, sans supports. Pas de PLA pour les Patins : il casserait.
- 6 Patins, 2 de rechange, 2 Antennes, 2 de rechange. Ne les tournez pas sur le plateau : couché, le Patin a ses fils dans le sens de son anneau.
- Libérez la semelle : poussez-la une fois vers le manchon, sans forcer. Collée par un fil : cutter dans la fente, lunettes.
- Bon : entre deux doigts, elle remonte tout droit de 0,9 mm, bute, revient, et ne sort pas quand on tire. Anneau blanchi ou fendu : prenez un rechange.
- Facultatif, s'il glisse : un élastique fin (1 à 1,5 mm), un tour serré autour de l'anneau de chaque côté de la semelle, sur les 6 pieds. Pas de colle : elle bloquerait l'anneau.

## Montage

### 47. Trier les pièces gauches et droites

- Une lettre est gravée dans chaque pièce de patte : G, gauche du robot ; D, droite. Elles sont en miroir.
- Coxa : lettre sur le dessus. Tibia : sur le bout opposé au pied.
- Flasque palonnier : face extérieure, près du trou du genou. Flasque roulement : face extérieure, au milieu.
- Bon : 3 tas G et 3 tas D, chacun avec 1 Coxa, 1 Tibia, 1 Flasque palonnier, 1 Flasque roulement.

### 48. Centrer et étiqueter les 18 servos

- 12 MG90S (hanches, genoux), 6 MG92B (fémurs). Sans palonnier, couchés sur la table. Gardez chaque sachet avec son modèle : les palonniers ne sont pas interchangeables.
- Branchez-les par trois, marron côté GND. Bascule sur arrêt à chaque changement. Voies : specs/electronique.md, §3.
- « Centrer » : chacun tourne, puis tient sans trembler. Il tourne sans fin : version 360°, renvoyez-le.
- ARRÊT, bascule sur arrêt, batterie débranchée. Plus aucun servo alimenté jusqu'aux essais, pattes accrochées.
- Ruban de papier et stylo sur chaque fiche : patte, articulation, voie. Ensuite, les cartes les cacheront.

### 49. Glisser les Moyeux et leurs écrous

- Exemple : patte du milieu gauche. À la main.
- 2 écrous frein M3, un par Moyeu, anneau de nylon côté servo.
- 2 Moyeux dans la Coxa, par l'intérieur, collerette carrée dans son logement. Ils sont inaccessibles ensuite.
- Il force : grattez le trou au cutter jusqu'à ce que la collerette soit à fond. Ici il doit être serré, comme dans le Tibia.
- Bon : le Moyeu dépasse dehors de 4 mm et ne tourne pas.

### 50. Monter deux servos dans la Coxa

- Hanche : MG90S, axe vers le haut. Fémur : MG92B, couché, axe vers l'avant.
- Fiche d'abord : passez-la par le trou du fond, puis descendez le servo.
- 1 Cale sous chaque oreille, celle du bon modèle. 4 vis M2×8, deux par servo : tournevis PH0 ou PH1.
- Bon : servo immobile, Cales non écrasées, câbles non pincés.

### 51. Équiper le Tibia

- 1 écrou frein M3 dans le Moyeu, Moyeu par l'intérieur, puis la fiche dans son trou, 2 Cales, servo MG90S.
- 2 vis M2×8 : tournevis PH0 ou PH1.
- Patin : enfoncez-le à fond, sans colle, ses deux joues autour du bout carré du Tibia. Il est symétrique : les deux sens sont bons. Il n'entre pas : grattez son logement au cutter.
- 1 vis M2×8 dans son petit trou, tête vers l'extérieur, jusqu'à toucher : elle passe devant le bourrelet et le retient. Ne forcez pas. Pour le changer, il suffira de l'ôter.
- Bon : le manchon du Patin ne vient pas en tirant fort et ne tourne pas ; la semelle remonte et revient.
- Dessin : [le Patin monté](images/patin.png).

### 52. Visser les palonniers sur le Flasque

- Palonnier simple à plat sur du bois, lunettes : agrandissez au foret de 1,5 mm ses trous à 9 et 14 mm de l'axe, manche tourné à la main. Sans cela, la vis M2 fend le nylon.
- Flasque palonnier, face creuse vers vous, cannelures vers vous. Côté lettre gravée au dos (genou) : palonnier d'un sachet MG90S. À l'autre bout (fémur) : palonnier d'un sachet MG92B.
- 4 vis M2×5, deux par palonnier, par l'autre face : tournevis PH0 ou PH1. Ni M2×6 ni M2×8 : elles toucheraient le servo.
- Trous du Flasque allongés : la vis prend entre 8,2 et 9,8 mm, puis entre 13,2 et 14,8 mm.
- Bon : palonniers à fleur, bras droits.

### 53. Articuler la patte sur ses pivots

- Une noisette de graisse silicone sur les 2 Moyeux qui dépassent.
- Fiche du genou : de l'intérieur vers l'extérieur par la fente du Flasque roulement.
- Enfilez le Flasque roulement sur la Coxa, puis le Tibia dans son autre trou.
- 2 Capuchons, 2 vis M3×8 : clé hexagonale 2 mm. Serrez jusqu'au contact du Moyeu : la vis traverse le nylon de l'écrou. Pas de colle : elle bloquerait le pivot.
- Bon : tout tourne librement, Capuchons impossibles à arracher.

### 54. Caler la patte dans son gabarit

- Servos centrés, batterie débranchée. Gabarit G à gauche, D à droite. Pivots en bas.
- Palonnier de rechange du même modèle sur chaque axe : tournez à la main, lentement, jusqu'à ce que les cannelures tombent en face. Ôtez-le.
- Le Flasque porte 2 palonniers : engagez-les ensemble, à plat, d'un coup.
- 1 vis M3×12 au milieu, clé hexagonale 2 mm. Puis 2 vis d'axe par les trous de 5 mm, PH0 ou PH1.
- L'axe est à 9° au plus de son centre : la page le rattrapera.
- Bon : tenon à fond, la patte sort du gabarit et y revient sans forcer.

### 55. Assembler les cinq autres pattes

- Mêmes gestes. Droites : pièces en miroir, gabarit D. Les 6 Patins sont identiques.
- Par patte : 7 vis M2×8, 4 M2×5, 2 M3×8, 1 M3×12, 3 écrous frein, 2 vis d'axe.
- Il reste 6 Capuchons et 6 vis M3×8 pour les hanches.
- Bon : chaque articulation bouge lentement à la main, sans frottement, câble libre.

### 56. Visser les palonniers de hanche

- 6 palonniers percés comme les autres, foret de 1,5 mm. Plaque haute à l'envers. 1 palonnier simple des sachets MG90S dans chacune des 6 empreintes, cannelures vers vous.
- 12 vis M2×5, deux par palonnier, par l'autre face : tournevis PH0 ou PH1.
- Bon : bras des palonniers à fleur de la plaque.

### 57. Accrocher les deux pattes du milieu

- Batterie débranchée. Tréteau sur un gros livre, Plaque haute dessus, à l'endroit. Pieds dans le vide. Un poids de 300 g au milieu, ou faites-la tenir : la première patte la ferait basculer.
- La patte entre encore dans son gabarit G ou D ? Sinon, ramenez-la lentement à la main.
- Gabarit de hanche droit : Pion dans le trou de 5 mm, fente sur la tête de la première vis du palonnier.
- Même calage : axe tourné à la main, cannelures en face, puis présentez la patte par-dessous.
- La fourche descend sur les 2 Flasques. Ôtez gabarit et Pion. Vis d'axe du sachet par le trou de 5 mm : tournevis PH0 ou PH1.
- Bon : le gabarit remis en place retombe sans forcer.

### 58. Accrocher les quatre pattes de coin

- Même méthode, Gabarit de hanche coudé : 45° vers l'avant devant, 45° vers l'arrière derrière. Retournez-le pour l'autre côté.
- 4 vis d'axe des sachets : tournevis PH0 ou PH1.
- Gauches marquées G, droites D. Tenez la plaque d'une main.
- Bon : les 6 pattes tiennent, aucune ne touche sa voisine.

### 59. Essayer les 18 sens, cartes sur la planche

- Rien n'est encore vissé : l'électronique reste sur sa planche, à plat, à côté du Tréteau. Doigts hors des pattes.
- Une patte branchée à la fois, sur ses voies. Bascule sur arrêt à chaque changement. Câble trop court : ajoutez une rallonge entière.
- « Centrer », choisissez le servo, +5°. Bon : la hanche va vers l'avant, le fémur monte, le pied s'écarte. Puis −5°.
- Sens faux : ARRÊT, « Inverser ce servo », recommencez cet essai.
- Les 18 bons : « Les 18 sens sont bons ». Le robot refuse d'armer avant.

### 60. Régler les 18 neutres au gabarit

- Écran du téléphone toujours allumé. Une patte branchée à la fois. Bascule sur arrêt à chaque changement. Gabarit retiré, puis « Centrer ». La coupure arrive après 1 min : relancez.
- D'abord le gabarit G ou D contre les pivots : réglez le fémur et le genou. Ensuite seulement le gabarit de hanche avec son Pion : réglez la hanche.
- Il ne glisse pas : retirez-le, puis +1° ou −1°. Recommencez jusqu'à ce qu'il glisse sans forcer. Jamais de gabarit en place pendant un appui.
- Le Pion reste 1 à 2 mm plus haut qu'au montage : posé sur la vis d'axe, c'est normal.
- Plus de 9° : bascule sur arrêt, ôtez vis d'axe et palonnier, reprenez d'une dent.
- « Enregistrer les décalages » après chaque patte : couper ou ARRÊT efface le reste. À la fin, photographiez « En mémoire ».

### 61. Visser le MPU6050

- Batterie débranchée. Démontez la planche d'essai, sans défaire les soudures. Les 18 fiches sont étiquetées.
- Un collier de 100 mm est trop court pour le SEN0291 : enchaînez-en deux, la queue de l'un dans la tête de l'autre.
- Enfilez d'abord cette paire, sans la serrer, dans les fentes arrière du SEN0291 : ensuite, le MPU6050 le gênerait.
- MPU6050 sur ses 2 plots à l'avant, composants dessus, fils vers l'arrière. 2 vis M2×5 : tournevis PH0 ou PH1.
- Descendez le connecteur blanc du SEN0291 par la fenêtre avant gauche.
- Bon : la carte est bien à plat. Elle mesure l'inclinaison.

### 62. Visser les 2 Colonnes arrière

- À deux si possible. Plaque à l'envers sur 2 livres de 5 cm, l'arrière dans le vide, pattes en haut.
- Chaque coin arrière a 2 trous. Prenez le plus près du bord : 1 Colonne dessus. L'autre trou est pour le Pygidium.
- 2 vis M3×8 par l'autre face : clé hexagonale 2 mm. Elles taillent leur filet : arrêtez dès que ça serre.
- Maintenant, pas après : le Pygidium cachera ces 2 têtes.
- Bon : les 2 Colonnes sont droites et ne tournent plus.

### 63. Poser le Pygidium

- Plaque toujours à l'envers. 2 écrous frein M3 d'abord : glissez-les à la main dans les 2 fentes du Pygidium, nylon vers le haut du robot, jusqu'au fond.
- Pygidium par-dessous, ses 2 creux sur les têtes des vis des Colonnes.
- 2 vis M3×12 par l'intérieur : clé hexagonale 2 mm. Elles prennent dans les écrous, puis forcent un peu dans le nylon : c'est normal. Arrêtez dès que ça serre.
- Bon : aucun jour entre le Pygidium et la plaque.

### 64. Attacher SEN0291 et porte-fusible

- SEN0291 à l'avant, ses vis vers l'arrière : une paire de colliers dans les fentes, déjà enfilée, une autre dans la fenêtre avant.
- Porte-fusible à l'arrière, capot vers l'arrière, fils vers l'avant. Batterie loin : posez le fusible 5 A maintenant, refermez.
- Puis son Berceau par-dessus : 2 paires de colliers. Il sépare le porte-fusible de la batterie : ne l'oubliez pas.
- Têtes sur les côtés, tout contre la plaque, jamais dessous : la batterie passe là. Serrez à la main, coupez les queues à ras : pince coupante.
- Ouvrez et refermez le capot une fois : robot fermé, un fusible se changera par l'arrière, au-dessus de la Porte, batterie sortie. Il ne s'ouvre pas : coupez la paire arrière et remettez-en une moins serrée.

### 65. Passer la bascule dans le Pygidium

- Coupez d'abord la gaine de la cosse 1 au cutter, lame vers l'extérieur. Chauffez à 380, 3 s au plus, et tirez le fil du porte-fusible.
- Il longe le Berceau, monte par la fenêtre arrière, puis traverse le trou du Pygidium. Gaine 9,5 dessus.
- Le fil rouge de la cosse 2 fait le chemin inverse et ressort sous la plaque.
- Ressoudez la cosse 1 à plus de 5 cm du plastique : 380, 3 s. Gainez, laissez refroidir.
- Enclenchez la bascule à la main, O vers l'arrière.
- Bon : bip entre les deux fils sur marche, rien sur arrêt.

### 66. Refaire les liaisons sous la plaque

- W1 d'abord, dans la main : le rouge du cordon MPX et le fil du porte-fusible. Puis W1 au milieu, trous vers l'arrière, une paire de colliers, têtes sur les côtés.
- Petit tournevis plat. Vis IN+ : fil de la bascule, le long du bord droit.
- Par la fenêtre avant, le fil rouge du 2808 sur la vis IN−. Vis GND : libre. Branchez le connecteur blanc.
- Noir du cordon MPX : bout isolé, le long du bord gauche, puis en haut par la fenêtre avant gauche. Il attend W4.
- Bon : chaque fil résiste quand on tire, aucun brin ne dépasse. La prise verte reste à l'arrière.
- Multimètre, bascule sur marche. Bip : + de la prise verte à W1, puis à la vis IN+ ; − au bout noir, réisolé ensuite. Aucun bip entre + et −. Bascule sur arrêt.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure).

### 67. Équiper la Plaque basse

- 6 Colonnes, 6 vis M3×8 par-dessous : clé hexagonale 2 mm. Les 2 trous du bord arrière restent vides.
- 2 écrous frein M3 sous le bord arrière : posez-les devant les 2 creux, nylon vers l'avant, poussez vers l'arrière, une goutte de colle au bord. La Porte s'y visse.
- 4 Cales de batterie : languette dans sa mortaise, une goutte de colle.
- 2 attache-câbles velcro, chacun par 2 longues fentes : ils passeront sur la batterie, les deux bouts pendent sous le ventre. Celui de devant, coupé à 7 mm de large, passe derrière les 2 patins ronds.
- Bon : la batterie, posée à plat, entre entre les Cales sans forcer. Retirez-la.

### 68. Trier les câbles de servo

- Robot toujours à l'envers. Passez chaque fiche de servo de l'autre côté de la Plaque haute.
- Pattes avant : fente ovale entre la patte avant et celle du milieu, de leur côté. Pattes du milieu : première grande fenêtre rectangulaire. Pattes arrière : la grande fenêtre juste derrière.
- Bon : 18 fiches du côté des cartes, étiquettes lisibles, aucun câble autour d'une Colonne.

### 69. Fermer avec la Plaque basse

- Graisse silicone sur les 6 Moyeux de hanche.
- Posez la Plaque basse : 6 Moyeux dans 6 trous, 2 Colonnes arrière sur leurs 2 trous.
- 6 Capuchons, 6 vis M3×8 : clé hexagonale 2 mm.
- 2 vis M3×8 dans les 2 Colonnes arrière, même clé.
- Tournez lentement à la main les deux hanches arrière d'une butée à l'autre : aucun câble près des Colonnes arrière.
- Bon : chaque hanche tourne sans frotter, aucun câble coincé.

### 70. Remettre le robot sur ses pieds

- Posez-le sur le Tréteau, ses 2 trous ronds vers l'avant : les 4 patins du ventre dans leurs creux, pattes pendantes. Clé hexagonale 2 mm, par-dessus.
- Juste derrière les pattes du milieu : 2 vis M3×8.
- Juste devant, où la plaque est plus épaisse : 2 vis M3×12. Une M3×8 y tiendrait trop peu.
- Les 2 trous de devant attendent la Tête.
- Bon : les plaques ne bougent plus l'une par rapport à l'autre.

### 71. Visser le Support puissance

- Écartez vers l'arrière les fils qui sortent de la fenêtre avant. Bornes ôtées de leur Support, fils dégagés.
- Support puissance sur ses 4 plots : 4 vis M2×8, tournevis PH0 ou PH1. Avant les bornes : elles couvrent les vis.
- Bon : le Support ne bouge pas, aucun fil pincé dessous.

### 72. Câbler W2 et W3 dans la main

- Le couloir ne fait que 15 mm : tout se branche avant d'enclencher.
- Pont de 4 cm dans le trou du milieu de W2 et de W3. Tenez l'Étage au-dessus et passez VOUT du 2808 par sa fenêtre du milieu.
- W2 : VOUT à l'avant, 22 kΩ et 1N5819 à l'arrière. W3 : rouge du PCA9685 et queue rouge des genoux, à l'arrière.
- Tirez sur chaque fil. Bip de chaque fil à sa borne, pointe dans la petite fente d'essai.
- Enclenchez l'ensemble : W2 à droite, W3 à gauche. Bon : rien ne sort, le pont ne force pas.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure).

### 73. Poser l'Étage, W4 et le 2808

- Étage puissance : 2 vis M2×5, tournevis PH0 ou PH1. Aucun fil pincé dessous. Le 2808 à droite, composants dessus.
- W4 dans la main : noir du cordon MPX, noir du PCA9685, noir du 2808, queue noire des genoux, GND de l'ESP32. Tirez sur les 5 fils, puis enclenchez W4 à gauche.
- Condensateur 470 µF couché dans son creux, à l'arrière droit : 1 collier, sans l'écraser. Son épissure OFF derrière, contre lui.
- Rien de plastique posé sur le 2808 : il chauffe.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure).

### 74. Visser le PCA9685 et son condensateur

- Fiches des servos vers l'extérieur gauche, connecteur à 6 broches vers l'avant. 4 vis M2×5 : tournevis PH0 ou PH1.
- Les 18 fiches restent dehors, étiquettes visibles. Bornier, petit tournevis plat. V+ : fil de W3, pont rouge, + du 1000 µF. GND : fil de W4, pont noir, bande du 1000 µF. Brins torsadés, jamais étamés.
- Condensateur debout à côté du bornier, pattes pliées, jamais au-dessus : il gênerait la coque. À l'envers, il peut éclater : comparez à votre photo.
- Tirez sur chaque fil. Celui de W4 est la seule masse des servos : bip de W4 à une broche GND de servo.
- Bon : aucun câble écrasé dessous, les deux pattes ne se touchent pas.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure).

### 75. Visser, puis brancher l'ESP32

- Carte retournée : composants dessous, broches vers vous, prise USB vers l'arrière. 4 vis M2×5 : tournevis PH0 ou PH1.
- Un seul dessin, la carte vue exactement ainsi : CABLAGE.md, §4. D'abord, comparez-le aux noms imprimés sur votre carte.
- Pâte adhésive au dos de la carte, entre les deux rangées : couchez-y le 470 µF de VIN, pattes gainées vers l'avant.
- Enfichez dans l'ordre : 3V3, GND, 21, 22, 23, puis VIN, GND, 27, 26, 25. Ruban isolant sur les fiches VIN et GND.
- Bon : 3V3 et VIN sont voisins des GND. Contrôlez au multimètre avant toute batterie : bip de 3V3 à VCC du PCA9685 et de VIN à la bande de la 1N5819, aucun bip de 3V3 à VIN ni de 3V3 à GND.
- Dessin : [schéma 1, alimentation](CABLAGE.md#1-alimentation-et-coupure), [schéma 4, ESP32](CABLAGE.md#4-broches-de-lesp32).

### 76. Relier le faisceau et OE

- PCA9685, connecteur avant : SCL, SDA, et 3V3 sur VCC. Rien sur V+ ni sur GND : sa masse vient de W4.
- GPIO27 de l'ESP32 vers OE : un fil Dupont entier.
- Rangez les 4 torsades entre les cartes, sans les coincer sous une vis.
- Bon : bip de VCC à 3V3, aucun bip de VCC à V+.
- Dessin : [schéma 2, signaux](CABLAGE.md#2-signaux-et-cartes).

### 77. Équiper la Tête

- Visière devant. Bouton vert à canon fileté : corps derrière la Tête, canon vers l'avant, écrou devant, serré à la main.
- Bouton à collerette, écrou derrière : bon aussi. Dessoudez ses 2 fils, passez-les par la Visière et la Tête, ressoudez à 5 cm du plastique, serrez l'écrou.
- Mandibules : tenon dans son logement, 2 vis M3×8 par-dessus, clé hexagonale 2 mm.
- Orbites enclenchées dans les flancs. LED facultatives, non comptées dans les achats. Antennes : la tige ronde dans son trou, jusqu'à l'épaulement. Elle sera collée.
- Bon : rien ne tourne ni ne bouge.

### 78. Coller, puis tirer sur chaque petite pièce

- Colle cyanoacrylate, une goutte : chaque Antenne, chaque Orbite. Lunettes, pas de colle sur les doigts.
- Après 10 min, tirez doucement sur les 2 Antennes et les 6 Patins, puis fort sur les 2 Orbites et les 18 Capuchons.
- Une pièce vient : recollez, ou resserrez la vis du Patin. Un Capuchon bouge : resserrez sa vis, jamais de colle sur un pivot.
- Bon : aucune ne bouge. Un enfant ou un animal pourrait les avaler.

### 79. Visser la Tête

- Rangez les 2 fils du bouton derrière la Tête, au-dessus de la plaque.
- 2 vis M3×12 à travers ses pattes, dans les Colonnes avant : clé hexagonale 2 mm.
- Bon : la Tête ne bascule pas, le bouton clique.

### 80. Refaire les contrôles sans batterie

- Batterie loin, bascule sur arrêt, aucun servo branché. Le fusible reste en place. Reprenez « Contrôler sans batterie », ligne par ligne.
- Obligatoire, sur l'ESP32 retourné : bip de 3V3 à VCC du PCA9685, bip de VIN à la bande de la 1N5819, aucun bip de 3V3 à VIN.
- En plus : bip de W4 à une broche GND de servo et au − de la prise verte, aucun bip entre son + et son −.
- Puis nouvelle relecture par une personne qualifiée.

### 81. Refaire les essais électriques

- Robot sur le Tréteau, servos débranchés, batterie à côté, bascule sur arrêt. Lunettes, visage écarté.
- Batterie seule : +6,4 à +6,8 V à sa prise verte, pointe rouge sur le +. Bascule sur arrêt, branchez-la : W2–W4 sous 0,3 V.
- Bascule sur marche, bouton vert. Page : tension juste, capteurs présents.
- Page, « Essais de coupure », les trois : tout s'éteint, lampe comprise, en moins de 10 s. Attendez 30 s entre deux. Puis la bascule.
- Une seule échoue : bascule rouge, ne branchez aucun servo. Notez-le : rallumé, le robot accepterait quand même de marcher.
- Bascule sur arrêt, batterie débranchée.

### 82. Brancher les pattes gauches

- Batterie débranchée. Fil marron côté GND, au bord de la carte.
- Avant : hanche 2, fémur 3, genou 4. Un câble tire : une rallonge, voir l'étape suivante.
- Milieu : hanche 8, fémur 9, genou 10.
- Arrière : hanche 11, fémur 12, genou 13.
- Bon : une boucle à chaque articulation, aucun câble tendu d'une butée à l'autre.
- Dessin : [schéma 3, servos](CABLAGE.md#3-où-brancher-les-18-servos).

### 83. Ranger les jonctions des rallonges

- Batterie débranchée. Une jonction : la fiche du servo dans la rallonge, un tour de ruban isolant.
- Genou avant droit : rallonge coupée, jonction en travers, à plat sur la plaque, juste devant l'ESP32, sous le condensateur 470 µF.
- Bord droit, le long de l'ESP32, l'une sur l'autre : genou milieu en bas, fémur avant au milieu, genou arrière (rallonge coupée) en haut. Ruban isolant autour de la pile.
- Fémur arrière droit trop court : en travers, derrière l'ESP32. Patte gauche : bord gauche, le long du PCA9685.
- Câble court : jonction plus près de sa fenêtre. Bon : aucune entre les plaques ni dans une articulation.

### 84. Brancher les pattes droites

- Avant : hanche 0, fémur 1. Milieu : hanche 5, fémur 6, genou 7. Arrière : hanche 14, fémur 15. Câbles sous l'ESP32.
- Rallonges coupées : rouges et noirs déjà réunis dans W3 et W4. Signal du genou avant : GPIO25. Genou arrière : GPIO26.
- Fil marron côté GND.
- Bon : aucun câble tendu, rien ne dépasse du bord de la plaque.
- Dessin : [schéma 3, servos](CABLAGE.md#3-où-brancher-les-18-servos), [schéma 4, ESP32](CABLAGE.md#4-broches-de-lesp32).

### 85. Loger la batterie

- Bascule sur arrêt. Les 2 Bouchons sur leurs prises, secouez pour vérifier.
- Glissez la batterie par l'arrière, câbles vers vous, sous les 2 sangles laissées lâches.
- Posez le robot sur 2 piles de livres, une sous les patins de devant, une sous ceux de derrière : le ventre reste libre. Tirez les bouts de chaque sangle vers le bas, serrez, collez-les à plat sous la plaque.
- Elle bouge : mousse de 2 mm. Rien ne doit descendre plus bas que les patins.
- Porte : 2 vis M3×12 dans les écrous frein, clé hexagonale 2 mm, sans forcer. La prise verte reste à portée, débranchée.
- Bon : robot incliné, rien ne glisse ; aucun fil pincé par la Porte.

### 86. Recontrôler les 18 servos, robot monté

- Robot sur le Tréteau, pattes en l'air. Une main sur la bascule rouge, doigts hors des hanches et des genoux.
- Branchez la prise verte, bascule sur marche, bouton vert. Téléphone : écran toujours allumé.
- Page, Calibration, « Centrer ». Choisissez chaque servo, +5° puis −5°.
- Bon : c'est bien lui qui bouge, dans le bon sens. Un autre bouge : bascule sur arrêt, deux fiches sont inversées.
- Les 6 pattes passent encore au gabarit G ou D. Sinon : gabarit retiré, ±1°, « Enregistrer les décalages » avant tout ARRÊT.
- « En mémoire » dit « 18 sens validés : oui ». Photographiez, puis ARRÊT.

### 87. Essayer pattes en l'air

- Sur le Tréteau. Doigts loin des hanches et des genoux : à l'allumage, chaque patte part d'un coup.
- Page : « Essai pattes en l'air », puis « Alimenter », « Se lever », et chaque direction, lentement.
- En pleine marche : bascule rouge. Tout doit s'arrêter aussitôt.
- Après 2 min, moteurs coupés : approchez le dos de la main des servos et du 2808, sans toucher. Trop chaud : cherchez un frottement.
- Bruit, odeur, patte qui force : bascule rouge. À la fin, ARRÊT et bascule sur arrêt : le mode « pattes en l'air » ne doit pas servir au sol.

### 88. Mettre les six pieds à niveau

- Sol dur et plat : carrelage ou verre. Écran du téléphone toujours allumé. 6 bandes de papier de 3 × 20 cm.
- « Alimenter » : ventre posé, les pieds restent à 2 mm du sol. Glissez une bande sous chacun, dans l'axe de la patte. Retirez les mains, puis « Se lever ».
- Robot immobile : tirez chaque bande de 1 cm, doucement, doigts à plat, loin des pattes.
- Elle file sans frotter : page, « Mise à niveau des pieds », « descendre » cette patte. Elle est coincée bien plus fort que les autres : « monter ».
- Un appui = 0,2 mm, la page fait le compte. Faites deux tours, jusqu'à six frottements semblables, puis « Enregistrer » avant l'ARRÊT. Deux minutes sans appui, ou écran éteint : il se couche, relevez-le.
- Un pied 1 mm trop court ne porte rien, et ses voisins calent. Six appuis au plus dans un sens : au bout, reprenez les neutres de cette patte au gabarit.

### 89. Régler les seuils au sol

- Sans les Élytres ni le Pronotum. Sol plat, lisse et dur. Jamais sur une table ni près d'un escalier : il ne voit ni obstacle ni vide.
- Ventre posé, « Alimenter », attendez 6 s, rien ne force : « Régler le seuil à l'arrêt ». Attendu : 0,3 à 0,4 A lus.
- « Se lever », immobile 3 s, message « contrôle du courant » effacé, rien ne frotte : encore « Régler le seuil à l'arrêt ». Attendu : environ 1,1 A (calculé).
- « C'est beaucoup », « trop bas » ou « refus » s'affiche : bascule rouge, cherchez, recommencez. Comparez au courant vu la fois d'avant ; s'il a doublé, cherchez.
- Sans ces réglages, un servo bloqué pourrait ne pas être vu.

### 90. Faire les premiers pas au sol

- Bascule rouge à portée de main. Jamais de tapis, de joint ni de seuil de porte : sur trois pattes seulement, les servos n'ont aucune réserve de couple.
- Marchez 20 s dans toutes les directions, puis « Régler le seuil de marche ». Attendu : environ 2,2 A (calculé). Bien plus : cherchez ce qui force.
- Il s'arrête 3 à 4 s toutes les 20 s et se couche après 3 min : c'est prévu.
- La page ou la lampe de l'ESP32 s'éteint : bascule rouge. Ne soulevez jamais le robot en marche. Debout, n'appuyez jamais dessus et ne le posez jamais de haut.

### 91. Fermer la carapace

- Bascule sur arrêt, batterie débranchée. Aucun fil au-dessus des bornes ni contre les bords.
- Élytres : 2 vis M3×8 sur les côtés. Pronotum par-dessus leur bord avant : 2 vis M3×8. Clé hexagonale 2 mm.
- Scutellum : une goutte de colle, au milieu du dos.
- Bon : la coque se pose seule. Elle résiste : un fil est dessous, ne forcez pas.
- Le poids a changé : refaites la mise à niveau des pieds et les trois réglages de seuil.

### 92. Arrêter, ranger, recharger

- Après usage : bascule sur arrêt, batterie sortie par la Porte, sangles desserrées par-dessous, prises coiffées, loin du métal et des enfants. Posez le robot à deux mains, jamais de haut, rien dessus.
- Laissez refroidir, puis chargez : hors du robot, curseur relu sur LiFe, 1 A, sans vous absenter. Lampe verte, avant de débrancher : 7,1 à 7,3 V, comme la première fois.
- Après une chute : sortez et regardez la batterie. Gonflée, percée ou chaude : ne la chargez plus, point de collecte.
- Chaque mois : les trois « Essais de coupure » de la page et la bascule, les vis de pivot, les petites pièces, les Patins (anneau blanchi ou fendu, semelle usée : une vis à ôter, un rechange), les câbles aux articulations.
