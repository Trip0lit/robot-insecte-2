# Robot scarabée

Robot à six pattes en forme de scarabée : 18 servos, un ESP32, une batterie LiFePO4, des pièces imprimées en 3D. Piloté depuis un téléphone, en Wi-Fi. Environ 381 € de pièces et d'outils.

![Le modèle 3D du robot, sous quatre angles](images/robot.png)

**Prototype.** Tout vient de calculs et de simulations. Rien n'a encore été imprimé, monté ni essayé en vrai.

La notice pas à pas (89 étapes) est dans [`NOTICE.md`](NOTICE.md). La version avec les vues 3D et le câblage est l'onglet **Build it** de [la page du robot](https://claude.ai/artifact/ESCb4xPUMpykbgqaDFt3jS), que seul son propriétaire peut ouvrir.

## Avant toute mise sous tension

**Faire vérifier le dessin, le câblage de puissance et la batterie par une personne qualifiée** (électronicien, club de modélisme, fablab), sur la table puis de nouveau dans le robot. La notice dit quand.

## L'ordre

1. **Acheter l'étape 1** de `achats/liste-achats.md` (environ 374 €). Vérifier chaque prix, chaque stock et chaque longueur dans le panier avant de payer.
2. **Imprimer le plateau 0** : `impression/0-a-imprimer-en-premier.3mf`. Contrôler avec lui les pièces reçues.
3. **Câbler sur la table et essayer un servo de chaque modèle.** Un lot trop faible se renvoie. Attendre ce résultat avant d'imprimer le robot.
4. **Acheter l'étape 2** (environ 7 €), imprimer la suite et monter, dans l'ordre de la notice.

## Ce qu'il faut savoir

- **La bascule rouge du dos est le seul arrêt d'urgence.** Les autres coupures sont censées agir ; les essais de la notice servent à le constater.
- **Batterie LiFe 6,6 V seulement, jamais LiPo.** Curseur du chargeur sur LiFe. Jamais de charge sans surveillance, batterie sortie du robot.
- **Sol plat, lisse et dur seulement.** Sur trois pattes, les servos n'ont pas assez de couple (marge calculée 0,93, il faudrait 1,5).
- **Doigts, enfants et animaux loin des pattes** : au genou, l'espace descend à 4 mm.
- Vitesse prévue : 12 mm par seconde. Il marche, il ne court pas.

## Le dossier

| Dossier | Contenu |
|---|---|
| `achats/` | la liste, avec les liens et les prix relevés |
| `impression/` | 6 plateaux pour Bambu A1, P1 ou X1, les cales, et leur mode d'emploi |
| `firmware/` | le programme de l'ESP32 et son mode d'emploi pour débutant |
| `specs/` | le schéma électrique, les contrôles au multimètre, les calculs et le journal de conception. `spec.md` est en partie périmé, c'est écrit dedans |
| `modele-3d/` | les fichiers source du modèle (format 3D Builds) et de ses essais de résistance |
| `audits/` | les relectures des versions 1, 4 et 5. Les défauts que cite la dernière ont été corrigés ou atténués ensuite, sauf mention contraire dans la notice |
