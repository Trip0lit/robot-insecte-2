# Décisions v3 : ce qui change l'encombrement et les fixations

Repère CAO (−Y avant, +X gauche, Z = 0 sur l'axe des fémurs). Cotes en mm. Rien n'est essayé : dimensions de modules à mesurer sur les pièces reçues.

## 1. Une « carte de puissance » au-dessus de la plaque haute, à l'avant

Elle porte la diode, la coupure générale et les petits composants qui flottaient. La plaque haute la sépare de la batterie.

- Circuit à pastilles FR4 **50,8 × 25,4 × 1,6**, centre **(0 ; −37,2)**, dessous à **Z = 27,0** : elle passe au-dessus du MPU6050, qui ne bouge pas.
- **4 plots Ø6** de la plaque haute jusqu'à Z = 27,0, axes **(±19,05 ; −41,0) et (±19,05 ; −28,3)**, avant-trou Ø2,1 profond de 8 (ne pas percer sous Z = 18). Vis M2,5×6. L'entraxe 38,1 × 12,7 tombe sur la grille de 2,54.
- Enveloppe des composants : tout le circuit, **20 de haut** (Z ≤ 48,6). Voûte du pronotum mesurée à 49,4 au plus bas au-dessus de (±28 ; −50), 52 à 58 au-dessus de la carte.
- **Diode + dissipateur 20 × 16 × 12** (pièce actuelle) couchés sur la carte, 20 suivant X, centre **(+12 ; −36)**, base à Z = 31,6 : entretoise isolante de 3 sous le dissipateur, **vis M3×16 traversante, canon et feuille isolants TO-220, écrou frein sous la carte**. Dessus à 43,6. Distance à la batterie : 36 mm, plaque haute entre les deux. Au moins 8 mm d'air jusqu'au PLA.
- Masse : circuit et petits composants 12 g, diode et dissipateur 8 g (déjà comptés).

## 2. Capteur de courant INA226 sous la plaque haute, à l'avant

- Enveloppe, module dans sa gaine : **26 (X) × 30 (Y) × 8**, centre **(0 ; −38)**, Z de 4,5 à 12,5. Froid (moins de 0,6 W) et isolé. 4 g.
- Colliers de 2,5 : un par les fenêtres existantes (±11,5 ; −46,5), un par **2 fentes neuves 2 (X) × 4 (Y) en (±14 ; −34)**.

## 3. Porte-fusible sous la plaque haute, à l'arrière

- Même place en plan, centre (0 ; 34), **remonté de 5 : Z de 0,5 à 12,5**, contre la plaque.
- Colliers : un par les fenêtres existantes en Y = 27, un par **2 fentes neuves 2 (X) × 4 (Y) en (±12 ; 41)**.
- Zone Y de −14 à +14 laissée libre pour la prise MPX et les deux prises coiffées.

## 4. Cartes

- **ESP32 30 broches à 4 trous**, 51,5 × 28,3, trous Ø3 à **47 × 23,4**. Broches soudées vers le bas chez presque tous les vendeurs : monter la carte **retournée, composants dessous, broches et fiches vers le haut**. Plots à **6,5** au lieu de 4 (Z = 21,4). USB vers l'arrière. Broches et fiches Dupont jusqu'à Z ≈ 46 : contrôler sous les élytres.
- **Condensateur 1000 µF soudé sur le PCA9685**, debout, à côté du bornier : centre **(8 ; 27)**, Z de 20,5 à 40,5. Son emplacement actuel disparaît, la fenêtre avant gauche est dégagée.

## 5. Télémètre

Retiré de la version de base : le budget va d'abord aux protections. La Visière reste, tenue par ses 2 vis M2×6 ; garder la fenêtre et les trous de la tête pour l'ajouter plus tard. Try it ne doit plus montrer d'arrêt devant un obstacle.

## 6. Souhaits sans effet sur l'encombrement

- Gravure sur la Porte : « LiFePO4 6,6 V SEULEMENT », 0,6 de profondeur, lisible à 30 cm.
- Pose debout du modèle : **r = 52,0**, fémur +33,8°, genou −131,5°. Ventre posé : r = 63, fémur +64,4°, genou −138,1°.

## Pourquoi ces choix

**Servo bloqué.** Un fusible réarmable par patte ne voit rien : il doit laisser passer trois servos (1,1 A) et un seul servo bloqué ajoute 0,75 A. Un par servo tombe entre deux limites : le servo le plus chargé prend environ 0,28 A efficaces en marche, un servo bloqué 0,7 à 0,9 A. Un 0,30 A ne tient plus que 0,25 A à 40 °C : il peut couper en marche. Un 0,40 A n'est garanti déclenché qu'à 0,80 A, et ses 0,7 Ω coûtent 4 à 9 % de couple. S'y ajoutent 36 soudures dans les câbles. Retenu : capteur de courant global lu par l'ESP32, plus un vrai interrupteur électronique. Limite : en marche, un seul servo bloqué ne se distingue pas du courant normal ; d'où un arrêt de contrôle forcé à intervalle court, où il se voit.

**Interrupteur oublié.** La veille profonde seule ne suffit pas : cartes et servos au repos consomment encore environ 100 mA. Une carte de protection 2S LiFePO4 surveille chaque élément mais coûte 4 à 6 €, demande de câbler la prise d'équilibrage et ne coupe pas un servo bloqué. Retenu : un MOSFET canal P auto-maintenu, qui coupe tout (servos et ESP32) quand le programme lâche une broche. Un seul montage, environ 2 € de composants, est censé couvrir la décharge profonde, le servo numérique qui resterait raide sans impulsion, et le blocage du programme. Limite : tension surveillée pour le pack entier, pas par élément.

**Diode gardée** plutôt que remplacée par le MOSFET : elle abaisse aussi la tension des servos, sinon 6,9 V après la charge pour des MG90S donnés à 6 V.
