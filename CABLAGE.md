# Câblage

Cinq schémas. Les numéros des fils sont ceux du tableau de [`specs/electronique.md`, §3](specs/electronique.md#3-câblage-fil-à-fil), qui donne aussi la section et la couleur de chaque fil.

> **Rien n'a été essayé en vrai.** Batterie débranchée pendant tout le câblage. Faire vérifier le montage par une personne qualifiée (électronicien, club de modélisme, fablab) avant la première mise sous tension.

## 1. Alimentation et coupure

![Schéma de l'alimentation : batterie, fusible, bascule rouge, wattmètre, interrupteur, bornes W1 à W4](schemas/1-alimentation.svg)

- **La diode et les condensateurs ont un sens.** La bande de la 1N5819 regarde l'ESP32. La bande des condensateurs est le côté −.
- **Une 330 Ω est soudée en travers des pattes du 1000 µF** : elle le vide en une seconde après la coupure. Sans elle, les essais au multimètre échoueraient, même avec un câblage juste.
- **W2, W3 et W4 se câblent dans la main**, avant d'être enclenchées : le couloir entre W2 et W3 ne fait que 15 mm.
- **Le noir du 2808 va dans W4**, jamais sur le SEN0291 : la vis GND du SEN0291 reste libre.
- Le fusible est un **mini 5 A** (brun clair). Il protège les fils d'un court-circuit, pas les servos.
- **Ne jamais relier VCC et V+ du PCA9685** : 3,3 V d'un côté, 6 V de l'autre.
- La bascule rouge est le seul arrêt d'urgence.

## 2. Signaux et cartes

![Schéma des signaux entre l'ESP32, le PCA9685, le MPU6050 et le SEN0291](schemas/2-signaux.svg)

## 3. Où brancher les 18 servos

![Les 18 servos vus de dessus, avec leur voie sur le PCA9685 ou leur broche sur l'ESP32](schemas/3-servos.svg)

## 4. Broches de l'ESP32, pour enficher les fils

Composants vers vous, prise USB vers vous.

![Les 30 broches de l'ESP32, composants vers vous, avec les fils à brancher](schemas/4-esp32-a-enficher.svg)

## 5. Broches de l'ESP32, une fois la carte retournée

Dans le robot, la carte est montée à l'envers : **gauche et droite sont inversées** par rapport au schéma 4. Ce dessin sert à contrôler les fils en place, pas à les enficher.

![Les 30 broches de l'ESP32, carte retournée, vues du dessus du robot](schemas/5-esp32-retournee.svg)

## Dans le robot

Où se trouve chaque composant, coque enlevée et pattes transparentes. Les tracés des fils sont indicatifs. Le porte-fusible est caché ici ; les gros cylindres noirs de gauche sont les jonctions des rallonges.

![Vue 3D du câblage dans le robot, avec le nom des composants](images/cablage-3d.png)

Le + de la batterie aux cartes, sans les pattes :

![Vue 3D de l'alimentation, avec le nom des composants](images/energie-3d.png)

Pour tourner autour et suivre un fil précis, ouvrir la [vue 3D interactive](README.md#voir-le-robot-en-3d).
