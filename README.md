# Robot scarabée

Robot à six pattes en forme de scarabée : 18 servos, un ESP32, une batterie LiFePO4, des pièces imprimées en 3D. Piloté depuis un téléphone, en Wi-Fi. Environ 381 € de pièces et d'outils.

![Le modèle 3D du robot, sous quatre angles](images/robot.png)

**Prototype.** Tout vient de calculs et de simulations. Rien n'a encore été imprimé, monté ni essayé en vrai.

- [**Notice pas à pas**](NOTICE.md), 92 étapes
- [**Schémas de câblage**](CABLAGE.md)
- [**Vue 3D**](#voir-le-robot-en-3d)

La notice animée, étape par étape en 3D, est l'onglet **Build it** de [la page du robot](https://claude.ai/artifact/ESCb4xPUMpykbgqaDFt3jS), que seul son propriétaire peut ouvrir.

## Voir le robot en 3D

- **Tout de suite, sur GitHub** : ouvrir [`vue-3d/robot.stl`](vue-3d/robot.stl) et tourner avec la souris. Une seule couleur, sans les fils. Fichier d'aperçu, à ne pas imprimer.
- **En couleur, avec les fils** : télécharger [`docs/index.html`](docs/index.html) (bouton « Download raw file ») et l'ouvrir dans un navigateur. Il marche sans internet. On peut masquer la coque, écarter les pièces, et toucher un fil pour savoir où il va.
- **En ligne, sans rien télécharger** : le propriétaire du dépôt active la page une seule fois. *Settings*, *Pages*, *Deploy from a branch*, branche `main`, dossier `/docs`, *Save*. Elle s'ouvre ensuite à l'adresse <https://trip0lit.github.io/robot-insecte-2/>.

![Le robot, pièces écartées](images/eclate-3d.png)

## Avant toute mise sous tension

**Faire vérifier le dessin, le câblage de puissance et la batterie par une personne qualifiée** (électronicien, club de modélisme, fablab), sur la table puis de nouveau dans le robot. La notice dit quand.

## L'ordre

1. **Vérifier vos filaments** : 450 g de PETG et 75 g de PLA environ. **Pas besoin de TPU** : les patins sont des ressorts en PETG. Voir `achats/liste-achats.md`.
2. **Acheter l'étape 1** de `achats/liste-achats.md` (environ 374 €). Vérifier chaque prix, chaque stock et chaque longueur dans le panier avant de payer.
3. **Imprimer le plateau 0** : `impression/0-a-imprimer-en-premier.3mf`. Contrôler avec lui les pièces reçues.
4. **Câbler sur la table et essayer un servo de chaque modèle.** Un lot trop faible se renvoie. Attendre ce résultat avant d'imprimer le robot.
5. **Acheter l'étape 2** (environ 7 €), imprimer la suite et monter, dans l'ordre de la notice.

## Ce qu'il faut savoir

- **La bascule rouge du dos est le seul arrêt d'urgence.** Les autres coupures sont censées agir ; les essais de la notice servent à le constater.
- **Batterie LiFe 6,6 V seulement, jamais LiPo.** Curseur du chargeur sur LiFe. Jamais de charge sans surveillance, batterie sortie du robot.
- **Mettre les six pieds à niveau avant de marcher**, comme le dit la notice. Sans ce réglage, quelques pattes portent tout et leurs servos peuvent caler.
- **Sol plat, lisse et dur seulement.** Un pied qui accroche fait caler le servo (marge calculée 0,93, il faudrait 1,5).
- **Doigts, enfants et animaux loin des pattes** : au genou, l'espace descend à 4 mm.
- Vitesse prévue : 12 mm par seconde. Il marche, il ne court pas.

## Le dossier

| Dossier | Contenu |
|---|---|
| `achats/` | la liste, avec les liens et les prix relevés |
| `impression/` | 7 plateaux pour Bambu A1, P1 ou X1, les cales, et leur mode d'emploi |
| `schemas/` | les 4 schémas de câblage, réunis et expliqués dans [`CABLAGE.md`](CABLAGE.md) |
| `docs/`, `vue-3d/` | la vue 3D interactive et le fichier d'aperçu |
| `firmware/` | le programme de l'ESP32 et son mode d'emploi pour débutant |
| `specs/` | le tableau des 26 fils, les contrôles au multimètre, les calculs et le journal de conception. `spec.md` est en partie périmé, c'est écrit dedans |
| `modele-3d/` | les fichiers source du modèle (format 3D Builds) et de ses essais de résistance |
| `audits/` | les relectures des versions 1, 4 et 5 ; [la réponse à l'audit externe](audits/reponse-audit-externe.md) (version 6) ; [la relecture de la version 6](audits/relecture-v6.md) et ce qu'elle a changé (version 6.1) ; [la réponse à l'audit de la version 6.2](audits/reponse-audit-v6.2.md) (version 6.3) |
