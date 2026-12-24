# Câblage

Quatre schémas. Les numéros des fils sont ceux du tableau de [`specs/electronique.md`, §3](specs/electronique.md#3-câblage-fil-à-fil), qui donne aussi la section et la couleur de chaque fil.

> **Rien n'a été essayé en vrai.** Batterie débranchée pendant tout le câblage. Faire vérifier le montage par une personne qualifiée (électronicien, club de modélisme, fablab) avant la première mise sous tension.

## 1. Alimentation et coupure

![Schéma de l'alimentation : batterie, fusible, bascule rouge, wattmètre, interrupteur, bornes W1 à W4](schemas/1-alimentation.svg)

- **La diode et les condensateurs ont un sens.** La bande de la 1N5819 regarde l'ESP32. La bande des condensateurs est le côté −.
- **Deux 330 Ω, bout à bout, sont soudées en travers des pattes du 1000 µF** : elles le vident en deux à trois secondes après la coupure. Sans elles, les essais au multimètre échoueraient, même avec un câblage juste.
- **Le bouton vert va entre A et la masse du 2808**, pas entre A et B : il ne fait qu'allumer. B et ON restent libres.
- **Il y a deux condensateurs de 470 µF** : un sur la broche OFF, un entre VIN et GND de l'ESP32.
- **W2, W3 et W4 se câblent dans la main**, avant d'être enclenchées : le couloir entre W2 et W3 ne fait que 15 mm.
- **Le noir du 2808 va dans W4**, jamais sur le SEN0291 : la vis GND du SEN0291 reste libre.
- Le fusible est un **mini 5 A** (brun clair). Il protège les fils d'un court-circuit, pas les servos.
- **Ne jamais relier VCC et V+ du PCA9685** : 3,3 V d'un côté, 6 V de l'autre.
- La bascule rouge est le seul arrêt d'urgence.

## 2. Signaux et cartes

![Schéma des signaux entre l'ESP32, le PCA9685, le MPU6050 et le SEN0291](schemas/2-signaux.svg)

## 3. Où brancher les 18 servos

![Les 18 servos vus de dessus, avec leur voie sur le PCA9685 ou leur broche sur l'ESP32](schemas/3-servos.svg)

## 4. Broches de l'ESP32

**Un seul dessin, et c'est ce que vous avez sous les yeux** : carte retournée, broches vers vous, prise USB vers l'arrière du robot. Vissez d'abord la carte, enfichez ensuite.

![Les 30 broches de l'ESP32, carte retournée, broches vers vous, avec les fils à brancher](schemas/4-esp32.svg)

**Avant de visser**, comparez ce dessin aux noms imprimés sur votre carte. Un autre ordre : suivez les noms.

**Après avoir enfiché, batterie débranchée, au multimètre. Obligatoire :**

| Entre | Et | Attendu |
|---|---|---|
| 3V3 | VCC du PCA9685 | bip |
| VIN | bande de la diode 1N5819 | bip |
| 3V3 | VIN | **aucun bip** |
| 3V3 | GND | aucun bip continu |

VIN reçoit environ 6,4 V, 3V3 en supporte 3,6. Les permuter détruirait l'ESP32 et les trois modules.

## Dans le robot

Où se trouve chaque composant, coque enlevée et pattes transparentes. Les tracés des fils sont indicatifs. Le porte-fusible est caché ici ; les gros cylindres noirs de gauche sont les jonctions des rallonges.

![Vue 3D du câblage dans le robot, avec le nom des composants](images/cablage-3d.png)

Le + de la batterie aux cartes, sans les pattes :

![Vue 3D de l'alimentation, avec le nom des composants](images/energie-3d.png)

Pour tourner autour et suivre un fil précis, ouvrir la [vue 3D interactive](README.md#voir-le-robot-en-3d).
