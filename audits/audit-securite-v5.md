# Audit de sécurité du robot scarabée, version 5

24/12/2026. Objet : `dossier-audite-v5`, la notice `build_it.tab.txt` (89 étapes, empreinte 6bd4ddd4…) et une copie locale du modèle 3D. Rien n'a été modifié, construit ni essayé sur du vrai matériel.

**[M]** mesuré sur le modèle, lu dans un fichier, ou observé en exécutant le vrai code sur PC avec un matériel simulé. **[C]** calculé. **[E]** estimé, ou lu dans un extrait de recherche.
Une protection citée ici est *censée* agir. Aucune n'a été vue en marche. Numéro d'étape = rang sur 89.

## Verdict

**Oui après corrections.** Les dangers graves de la v4 (fer sans marque, essais en vrac avec de l'eau) sont traités. Il reste une étape infaisable telle qu'écrite, au moment du dernier contrôle de polarité, et trois contrôles ou réglages qui ne prouvent pas ce qu'ils annoncent.
Tout se corrige par du texte et une constante du programme ; aucun achat, aucune pièce à changer. La relecture du câblage par une personne qualifiée reste nécessaire.

## Bloquant

### B1. Étapes 78 et 79 : contrôle de polarité et pose du fusible hors d'atteinte
- L'étape 62 attache le porte-fusible **vide** sous la plaque haute, Berceau par-dessus, 2 colliers. L'étape 67 ferme la Plaque basse. L'étape 78 demande un bip sur W1, l'étape 79 une tension sur W1 puis « posez le fusible 7,5 A ».
- [M] W1 est entre les plaques (z 4,1 à 12,5). Porte et batterie ôtées, sans compter aucun câble, 35 directions sur 7 470 laissent passer une pointe de Ø2 sur 100 mm jusqu'à la face d'entrée, et 1 sur 7 470 une pointe de Ø4 ; face opposée : 29 et 0 sur 7 575.
- [M] Le porte-fusible touche la plaque dessus et le Berceau dessous : seuls ses deux bouts sont libres. Aucun texte ne dit de tourner son capuchon vers l'arrière.
- Conséquence : le débutant saute le seul contrôle de polarité après le recâblage, ou démonte hanches et plaque. Polarité inversée : le SEN0291 est détruit [E].
- **Correction (texte seul)**
  - Étape 62, remplacer la ligne du porte-fusible par : « Porte-fusible à l'arrière, capuchon vers l'arrière. Batterie loin : posez le fusible 7,5 A maintenant, refermez. Puis son Berceau par-dessus : 2 colliers. Robot fermé, vous ne l'atteindrez peut-être plus sans ôter la Plaque basse. »
  - Étape 64, ajouter : « Multimètre en bip, bascule sur marche : contact + de la prise verte avec W1, puis avec la vis IN+ ; contact − avec le bout noir. Aucun bip entre + et −. Bascule sur arrêt. »
  - Étape 78 : « Bascule sur arrêt, aucun servo branché. Reprenez « Contrôler sans batterie ». En plus : bip du − de la prise verte à W4, aucun bip entre son + et son −. »
  - Étape 79, remplacer la ligne « Fusible retiré… » par : « Batterie seule : +6,4 à +6,9 V à sa prise verte, pointe rouge sur le +. Bascule sur arrêt, branchez-la : W2–W4 sous 0,3 V. »

## Majeurs

### M1. Le seuil « ventre au sol » se règle trop haut : l'ancien B3 peut revenir
- `config.h` l.112 accepte jusqu'à 0,85 A lu, pour 0,3 à 0,4 A attendus. Le seuil monte alors à 1,20 A, reste en mémoire et sert aussi au centrage. L'étape 86 ne donne aucune valeur attendue pour cet état.
- [M] Réglage fait avec une patte qui force un peu (0,80 A lu, accepté sans avertissement, seuil 1,15 A) : ensuite, un MG90S bloqué ventre au sol tient **116 s**, et 56 s au centrage. Avec le seuil d'usine : 2,4 s.
- **Correction** : l.112, `constexpr float I_VENTRE_LU_MAX = 0.55f;`. Le réglage ne peut plus dépasser le seuil d'usine (0,90 A). [M] Sur une copie : refus à 0,65 et 0,80 A lus, coupure en 2,1 à 2,7 s. 2 contrôles sur 483 échouent parce qu'ils supposent 0,6 A lu (`test_etats.cpp` l.139) ; avec 0,5 A, les 483 passent. Aligner README l.164 et `electronique.md` l.183 (0,55 lu ; 0,65 à 0,90).
  Étape 86, ligne « Ventre posé » : « « Alimenter », attendez 6 s, rien ne force : « Régler le seuil à l'arrêt ». Attendu : 0,3 à 0,4 A lus. »

### M2. Le contrôle après la charge ne prouve pas que le curseur était sur LiFe
- Étape 27 : 10 min de repos, puis « au-dessus de 7,3 V » seulement. Une cellule LiFePO4 redescend au repos [E] : un pack chargé en position LiPo (8,4 V en fin de charge [C]) peut repasser sous 7,3 V.
- [M] Entre 6,9 et 7,3 V la notice ne dit rien, le robot refuse d'armer, et le README l.95 donne une troisième limite : 7 V.
- **Correction**, étape 27, dernières lignes : « Lampe verte, avant de débrancher : pointes dans la prise verte, 7,1 à 7,3 V. Plus : débranchez aussitôt, n'utilisez plus ce pack, point de collecte. Puis débranchez, Bouchons remis, 10 min de repos : 6,9 V au plus. Entre 6,9 et 7,3 V : attendez encore. » (fin de charge LiFe annoncée : 3,6 V ± 0,02 par élément [E, extrait de la notice du e430]). README l.95 : remplacer 7 V par 7,3 V.

### M3. Étapes 33 et 34 : dix fiches rebranchées après la relecture, puis mise sous tension sans contrôle
- La personne qualifiée relit à l'étape 31. L'étape 33 débranche toutes les fiches de l'ESP32, l'étape 34 les fait rebrancher et allume. Aucune mesure entre les deux ; VIN et 3V3 se ressemblent, chacun à côté d'un GND.
- VIN sur 3V3 : environ 6,3 V sur le rail de 3,3 V [C]. ESP32 et capteurs détruits, et GPIO23 peut rester collé, donc plus de coupure automatique [E].
- **Correction**, début de l'étape 34 : « Bascule sur arrêt, batterie et USB débranchés. Rebranchez l'ESP32, relisez chaque nom, ruban isolant sur VIN et GND. Multimètre : bip de 3V3 à VCC du PCA9685 et de GND à W4 ; aucun bip de VIN à 3V3, de VIN à GND, de 3V3 à GND. Alors seulement : batterie, marche, bouton vert. »

## Mineurs

1. **Servos changés sous tension** : étapes 38, 39, 46 et 58 ne disent pas de couper (la 57 le dit). Ajouter : « Bascule sur arrêt à chaque changement. » Étape 58, ajouter : « Enregistrez après chaque patte : couper efface le reste. »
2. **Horloge faussée**, étape 39. [M] Après l'échelle, ARRÊT laisse +15° sur la voie 0 : GPIO25 et voie 0 diffèrent de 26 mm sans que l'horloge soit fausse. Remplacer par : « Horloge : bascule sur arrêt, MG90S sur GPIO25, « Centrer », notez la hauteur. Bascule sur arrêt, voie 0, « Centrer ». »
3. **Bon servo renvoyé**, étape 38. [M] La page s'ouvre sur « Avant gauche, Hanche » (voie 2) : +1° ne bouge pas la voie 0. Ajouter : « Page : « Avant droite », puis « Hanche » (voie 0) ou « Fémur » (voie 1). »
4. **Levier vissé sur un servo alimenté**, étape 37. Écrire : « ARRÊT, bascule sur arrêt. Posez le Levier horizontal… »
5. **Bouton vert** : « ne sait qu'allumer » (étape 1, `electronique.md` §2). Pololu annonce qu'un second appui éteint [E, extrait]. Écrire : « Le bouton vert allume ; un second appui peut éteindre. Ce n'est pas un arrêt d'urgence. » Étape 33 : « chute seule en 1 à 6 s. Immédiate : rebond ou second appui, attendez 15 s et recommencez. »
6. **Étape 36** : le ruban posé sur VIN et GND s'ôte sous tension. Écrire : « Bascule sur arrêt, ôtez le ruban de VIN, rallumez, puis retirez la seule fiche VIN. »
7. **Boutons Horloge sans confirmation.** [M] 8 appuis décalent 16 servos de 12°, les 18 sens restent « validés ». `page.h`, boutons `hm` et `hp` : `onclick="confirm('Changer l’horloge ? Seulement avant le calage des pattes.')&&cal('horloge&v=-1')"` (et `v=1`). Deux contrôles de page sont à adapter.
8. **« Essai pattes en l'air » oublié au sol** : le README §6 dit que le robot coupe en quelques secondes. [M] Vrai à 1,1 A (2,7 s), faux à 0,8 et 0,6 A : il reste debout. Un servo bloqué y est tout de même coupé en 2,1 à 2,3 s. Écrire : « Au sol, coupez et rallumez avant de l'utiliser. »
9. **Seuil debout réglé avec un servo déjà bloqué** : [M] robot tirant 0,6 A, 1,15 A lus, aucun avertissement, puis blocage tenu 120 s. Étape 86, ajouter : « Comparez au courant vu la fois d'avant ; s'il a doublé, cherchez. »
10. **Essai de coupure raté puis oublié** : [M] après redémarrage, la page l'affiche une fois et le robot réarme. Seul le texte l'interdit.
11. **Étape 63** : la cosse 1 est sous gaine depuis l'étape 19. Ajouter : « Coupez d'abord la gaine au cutter, lame vers l'extérieur. »
12. **Servo bloqué pendant « Se lever »** : [M] vu après 12,3 s, absent du tableau de `electronique.md` §5.
13. **Colonnes arrière, nouvelles en v5** : [M] 2,2 à 3,9 mm entre la colonne et la coxa arrière sur sa course ; un câble de servo (Ø2,4) peut s'y pincer. Étape 67, ajouter : « Tournez à la main les deux hanches arrière d'une butée à l'autre : aucun câble près des Colonnes arrière. »

## Anciens défauts (audit de la v4)

| N° | État | Preuve |
|---|---|---|
| B1 fer sans marque | **corrigé** | station VTSS7, support et éponge ; aucun rappel trouvé [E], conformité non vérifiée |
| B2 essais en vrac, eau, polarité | **corrigé sur la planche** | étapes 9, 24, 32, 38 ; dans le robot, voir B1 ci-dessus |
| B3 servo bloqué, ventre au sol | **atténué** | [M] 2,2 à 2,4 s d'usine ; 116 s après un mauvais réglage (M1) |
| M1 cavalier du chargeur | **atténué** | étape 26 : ruban et étiquette ; contrôle final insuffisant (M2) |
| M2 fil VIN débranché | **atténué** | étape 36 l'essaie, aucune promesse ; la bascule rouge reste seule |
| M3 capteur qui lit trop bas | **atténué** | [M] sous 0,3 A debout : refus de marcher ; seuils réglables |
| M4 condensateur à l'envers | **corrigé** | étapes 30, 32 et 72 : contrôle à l'œil, lunettes, visage écarté |
| M5 enfants, animaux | **corrigé dans les textes** | étapes 1, 12, 49 et 76 ; pincement restant de 3,8 mm au genou [M] |
| M6 pack sans circuit de protection | **atténué** | étapes 25, 83 et 89 ; tension par élément toujours pas lue |
| m1, m2, m3, m4, m6 | **corrigés** | étapes 85 ; 15, 22, 28 ; 38 ; 20, 22 ; 37 |
| m5 fils fins derrière 7,5 A | **non corrigé** | AWG26 à AWG28 des servos ; le programme est censé couper à 7,8 A en 0,2 s |

## Firmware v5 : ce qui a été exécuté

- [M] Compilé pour ESP32 (cœur 2.0.17). 483 contrôles d'états, cinématique et page : tout passe sur une copie.
- [M] Mémoire corrompue (NaN, infini, 1e9, sens hors de ±1) : valeurs d'usine reprises. Un sens basculé en mémoire : le robot refuse d'armer. Décalages perdus mais sens intacts : il arme avec des décalages à 0, donc jusqu'à 9° d'écart.
- [M] « Essai carte muette » et « Essai programme bloqué » sont refusés moteurs alimentés et demandent une confirmation.

## Non vérifié

- Tout ce qui demande du vrai matériel : courants réels (tous les délais ci-dessus en dépendent), températures, seuil de la broche OFF, chien de garde, tenue des patins collés.
- Forme du porte-fusible livré et côté de son capuchon ; brochage de la prise verte ; tension au repos d'un LiFePO4 surchargé.
- Pages Pololu, revendeurs et SkyRC : sites bloqués d'ici, extraits seulement.
- Sur le modèle, seuls ont été mesurés l'accès aux bornes et au fusible et les colonnes arrière. Arêtes, résistance des pièces et passage réel des câbles : non repris ici.

## Sources des extraits

[Pololu 2808](https://www.pololu.com/product/2808), [Pololu, interrupteurs à MOSFET](https://www.pololu.com/blog/537/new-mosfet-based-power-switches), [notice SkyRC e430](https://www.manualslib.com/manual/1386587/Skyrc-E430.html), [notice Velleman VTSS7](https://cdn.velleman.eu/downloads/1/vtss7a6v05.pdf), [relaxation des LiFePO4](https://arpi.unipi.it/retrieve/e0d6c92c-4d7f-fcf8-e053-d805fe0aa794/2015_I2MTC_OCV_measurement_checked.pdf).
