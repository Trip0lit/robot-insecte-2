#!/usr/bin/env python3
"""Nomenclature v6.3 : ecrit nomenclature.csv. Prix TTC lus dans des extraits de recherche le 23/12/2026 (R),
jamais sur la page du marchand ; E = estime, aucun prix trouve. Trois prix par ligne : bas, probable, haut."""
import pathlib,sys
R,E='relevé dans une recherche','estimé'
AZ='https://www.amazon.fr/dp/'; GO='https://www.gotronic.fr/'; FL='https://www.flashrc.com/'; GX='https://www.guixmodel.fr/'; IM='https://www.intermodel.fr/'
L=[ # rubrique, vendeur, article, quantite, bas, probable, haut (unitaires), statut du prix probable, lien, remarque
('Robot','Guixmodel','Servo MG92B Tower Pro 180° (6 fémurs)',6,9.92,11.90,22.42,R,GX+'modelisme/radio-servos/servos/servo-mg92b-tower-pro-detail','Bas : FlashRC (stock contradictoire). Haut : Power HD 1810MG chez FlashRC. Refuser la version 360°'),
('Robot','Guixmodel','Port Guixmodel',1,0,7.50,0,E,GX+'livraison','Zéro si FlashRC a les 6 MG92B'),
('Robot','Amazon.fr','Servo MG90S 180°, engrenages métal, lot de 8 (12 montés + 4 de rechange)',2,17.99,17.99,21.99,R,AZ+'B0FF4DV9CF','Un seul modèle : la hauteur des oreilles change d’un lot à l’autre'),
('Robot','FlashRC','Batterie LiFePO4 2S 6,6 V 1100 mAh MaxPro, JR/MPX, 90,5 × 34,3 × 15,8 mm',1,10.75,10.75,16.90,R,FL+'fr/batteries-de-reception/1007694-batterie-life-maxpro-66v-1100mah-25c-jrmpx.html','Jamais un pack LiPo 7,4 V. Rechange : EGOBATT 1100 mAh chez Intermodel, 16,90 €'),
('Robot','FlashRC','Chargeur équilibreur secteur SkyRC e430, position LiFe',1,26.42,31.70,31.90,R,FL+'en/chargers/23387-charger-e430-2-4s-3a-lipo-life-30w-220v-sky-rc.html','Pas le e3 (LiPo seulement). Rechange : Intermodel, 28,90 €'),
('Robot','FlashRC','Cordon de charge MPX 6 broches (les fiches bananes sont coupées : devient la prise du robot)',1,4.30,4.58,6.65,R,FL+'fr/pour-batteries-de-propulsion/36411-cordon-de-charge-mpx-6-broches-8596450026926.html','Couper les bananes AVANT de l’approcher de la batterie'),
('Robot','FlashRC','Cordon de charge XT60 vers prise JR',1,2.42,2.42,4.58,R,FL+'en/for-propulsion-batteries/36498-charging-cable-xt60-female-servo-jack-jr-uni-30cm-4251577105780.html','Relie le e430 à la prise JR de la batterie'),
('Robot','FlashRC','Rallonge de servo JR 15 cm',8,.79,.79,2.49,R,FL+'en/servo-extensions/36200-servo-extension-10cm-jr-033mm-flat-wire.html','L’adresse dit 10 cm, le titre lu dans un extrait dit 15 : vérifier la longueur sur la fiche. 2 à couper (genoux droits avant et arrière), 6 entières au plus. Rechange : autre marque de 15 ou 20 cm. Pas de 10 cm : trop courtes pour les genoux droits'),
('Robot','FlashRC','Fil silicone 0,5 mm² (AWG20) : 2 m rouge, 2 m noir',1,3.62,3.62,8.68,R,FL+'en/3761-cables-for-batteries-motors-etc','0,60 € (promotion) et 1,21 € le mètre. L’AWG18 n’entre pas dans les trous du 2808'),
('Robot','FlashRC','Port FlashRC',1,5.90,7.00,7.90,E,'','Offert dès 149 €'),
('Robot','Gotronic','Pololu 2808, bouton-poussoir ON-OFF 6 A (34128)',1,5.95,5.95,5.95,R,GO+'art-module-bouton-poussoir-on-off-6a-2808-24231.htm','Coupure générale. Pas de rechange dans la liste de base'),
('Robot','Gotronic','Wattmètre I2C DFRobot SEN0291 (36319)',1,7.80,7.80,7.80,R,GO+'art-module-wattmetre-i2c-gravity-sen0291-29538.htm','Interrupteurs : A0 = 1, A1 = 0'),
('Robot','Gotronic','Diode 1N5819 (44016)',2,.15,.15,.15,R,GO+'art-1n5819-104.htm','Une de rechange'),
('Robot','Gotronic','Fusible réarmable RUEF090, 0,9 A (22730)',1,.35,.35,.70,R,GO+'art-polyswitch-ruef090-11358.htm','Alimente l’ESP32. Rechange : RXEF075 (09754), 0,70 €. Pas de RXEF050'),
('Robot','Gotronic','Bouton vert R1829G, perçage 7,3',1,1.20,1.20,1.20,R,GO+'art-bp-vert-r1829g-4253.htm','Bouton « Départ »'),
('Robot','Gotronic','Condensateur 470 µF 16 V (04947)',2,.20,.20,.20,R,GO+'art-condensateur-radial-470uf-16v-3386.htm','Un sur la broche OFF : coupe tout si l’ESP32 est mort. L’autre sur l’entrée de l’ESP32 : adoucit les creux de tension'),
('Robot','Gotronic','Condensateur 1000 µF 16 V (04952)',1,.35,.35,.35,R,GO+'art-condensateur-radial-1000uf-16v-230.htm','Pattes vissées au bornier du PCA9685, deux 330 Ω bout à bout soudées en travers'),
('Robot','Gotronic','Résistances 22 kΩ, sachet de 10 (04052)',1,.20,.20,.20,R,GO+'art-10-resistances-1-4w-22k-8486-2585.htm',''),
('Robot','Gotronic','Résistances 330 Ω, sachet de 10 (04030)',1,.20,.20,.20,R,GO+'art-10-resistances-1-4w-330-8486-2570.htm','Trois servent : une entre GPIO23 et la broche OFF, deux bout à bout en travers du condensateur 1000 µF'),
('Robot','Gotronic','Borne à leviers Wago 221-415 (48709)',4,1.20,1.20,1.20,R,GO+'art-borne-a-leviers-wg415-24510.htm',''),
('Robot','Gotronic','40 fils Dupont femelle-femelle 20 cm (12322)',1,3.95,3.95,3.95,R,GO+'cat-cables-de-connexion-rapide-1733.htm',''),
('Robot','Gotronic','Port Gotronic, point relais',1,4.50,4.50,5.90,R,'',''),
('Robot','Amazon.fr','ESP32 WROOM-32, 30 broches, USB-C, avec câble',1,8.99,11.99,17.99,R,AZ+'B0D1JYD3RF','Bas : DollaTek sans câble. Le robot attend 4 trous à 47 × 23,4 : à contrôler au gabarit'),
('Robot','Amazon.fr','PCA9685 16 voies, connecteurs et bornier soudés',1,6.99,6.99,11.99,R,AZ+'B0BKZC1XWR','Refuser les barrettes en sachet : 50 soudures de plus'),
('Robot','Amazon.fr','MPU6050 GY-521',1,6.99,6.99,7.99,R,AZ+'B07NP2WF7J','Barrette à part : normal, inutilisée'),
('Robot','Amazon.fr','Porte-fusibles « mini » en ligne 16 AWG, lot de 5, avec fusibles 3 à 20 A et pince',1,7.38,8.99,12.00,R,AZ+'B078X89XNL','On monte le 5 A (brun clair). Vérifier sur la fiche qu’il y en a un. Bas : lot Aiqeer'),
('Robot','Amazon.fr','Interrupteur à bascule rouge KCD1, 2 cosses, 15 × 21',1,5.00,6.50,9.00,E,AZ+'B0FJN9BBGZ','Vendu par lot. Sans voyant'),
('Robot','Amazon.fr','Coffret de vis M3 six pans creux (50 bombées M3×8, 50 M3×12)',1,9.98,9.98,9.98,R,AZ+'B0CJ5JMC1D','Besoin : 36 M3×8 et 14 M3×12 bombées'),
('Robot','Gotronic','Écrous frein M3 (nylstop), sachets de 10 (11525)',3,.35,.35,2.50,R,GO+'art-10-ecrous-a-blocage-m3-6512.htm','22 nécessaires, 8 de rechange. Autre source : lot de 60, Amazon, 7,49 €'),
('Robot','Amazon.fr','Coffret de 1200 vis autotaraudeuses M2, tête ronde',1,10.49,10.49,10.49,R,AZ+'B09PG7PBYV','Besoin : 48 M2×5 (pas M2×6) et 46 M2×8. Nombre par longueur non lu sur la fiche : vérifier au moins 50 M2×5 et 50 M2×8 sur la photo'),
('Robot','Magasin','Attache-câbles velcro double face ≤ 16 mm, 2 × 20 cm',1,2.00,3.00,5.00,E,'','Mousse de 2 mm : la récupérer dans un emballage'),
('Robot','Amazon.fr','Ports Amazon et vendeurs tiers',1,0,3.00,8.00,E,'','Souvent offert dès 35 € si expédié par Amazon'),
('Robot','','Pièces imprimées PETG, PLA',1,0,0,0,'filament non compté','','À avoir : 450 g de PETG, 75 g de PLA (estimé, supports compris)'),
('Outils','Gotronic','Station de soudage Velleman VTSS7, 48 W, 160 à 480 °C',1,27.90,27.90,29.95,R,GO+'art-station-vtss7-26014.htm','Remplace un kit sans marque. Panne de 1,2 mm fournie (fiche) ; support de fer et éponge fournis (notice Velleman). Extraits de recherche'),
('Outils','Gotronic','Multimètre UNI-T UT131A (bip de continuité : notice)',1,19.90,19.90,24.79,R,GO+'art-multimetre-digital-ut131a-39561.htm','Rechange : UT33C+'),
('Outils','Gotronic','Pince à dénuder réglable 0,2 à 3 mm (13808)',1,7.90,7.90,16.84,R,GO+'cat-pinces-a-denuder-178.htm','Couvre l’AWG26 et l’AWG20. Régler la vis sur une chute'),
('Outils','Gotronic','Pince coupante HT109 (13801)',1,7.40,7.40,7.40,R,GO+'art-pince-coupante-ht109-7546.htm',''),
('Outils','Gotronic','Jeu de 6 tournevis JT02 : PH0, PH1, plats (13816)',1,6.90,6.90,8.30,R,GO+'art-jeu-de-6-tournevis-jt02-7561.htm','Clé hexagonale 2,0 : livrée avec l’imprimante Bambu Lab, grande branche de 45 mm au moins'),
('Outils','Gotronic','Lunettes de protection B302, EN166 (30357)',1,2.90,2.90,9.24,R,GO+'art-lunettes-de-securite-48036.htm','Rechange : Goodway EN166, Amazon, 9,24 €'),
('Outils','Gotronic','Foret HSS 1,5 mm (13269 ou 30385)',1,.60,.60,1.50,R,GO+'art-foret-hss-1-5-mm-7173.htm','Agrandir à la main les trous des palonniers ; manche imprimé'),
('Outils','Magasin','Cutter',1,0,2.50,4.00,E,'',''),
('Consommables','Amazon.fr','Étain sans plomb 0,8 mm avec flux, 100 g',1,9.55,9.55,16.99,R,AZ+'B0C6PYFPWY','La station VTSS7 n’en contient pas. Rechange : Stannol HF32'),
('Consommables','Gotronic','Gaine thermorétractable 1,20 m : Ø 2,4 ; 4,8 ; 9,5',1,3.00,4.30,6.56,E,GO+'cat-gaine-thermoretractable-1029.htm','1,00 € à 1,95 € la longueur relevés selon le diamètre'),
('Consommables','Gotronic','100 colliers nylon 2,5 × 100 (11800)',1,1.20,1.20,3.30,R,GO+'art-100-colliers-tf3-100-6656.htm','11 pour le robot, quelques-uns pour la planche d’essai'),
('Consommables','Magasin','Ruban isolant d’électricien, un rouleau',1,1.50,2.50,4.00,E,'','Prises de la batterie, curseur du chargeur, planche d’essai'),
('Consommables','Magasin','Colle cyanoacrylate',1,2.00,3.00,4.90,E,'',''),
('Consommables','Magasin','Graisse silicone, petit tube',1,3.00,4.00,14.16,E,'','Rayon plomberie. Pas de graisse au pétrole sur le PETG'),
]
n=lambda v:f'{v:.2f}'.replace('.',',')
q=lambda t:'"'+t.replace('"','""')+'"' if ';' in t or '"' in t else t
RUB=('Robot','Outils','Consommables')
def totaux(L=L): return {r:[round(sum(k*p[i] for rr,_,_,k,*p in L if rr==r),2) for i in (0,1,2)] for r in RUB}
T=totaux(); G=[round(sum(T[r][i] for r in RUB),2) for i in range(3)]; EST=[round(sum(l[3]*l[4+i] for l in L if l[7]==E),2) for i in range(3)]
VEND={}
for l in L:
    if l[1]: VEND[l[1]]=round(VEND.get(l[1],0)+l[3]*l[5],2)
def variante(modif):
    """total probable apres remplacement {article commencant par : (quantite, prix probable)} ; prix negatif = economie"""
    t=G[1]
    for debut,(k,p) in modif.items():
        c=[l for l in L if l[2].startswith(debut)]; assert len(c)<=1,debut
        t+=k*p-(c[0][3]*c[0][5] if c else 0)
    return round(t,2)
V=[('FlashRC a les 6 MG92B (plus de commande Guixmodel)',variante({'Servo MG92B':(6,9.92),'Port Guixmodel':(1,0)})),
 ('2 MG92B seulement, avec 2 MG90S de rechange et une balance',variante({'Servo MG92B':(2,11.90),'2 MG90S':(1,8.49),'Balance':(1,6.95)})),
 ('2 MG92B seulement, sans rechange ni balance',variante({'Servo MG92B':(2,11.90)})),
 ('8 MG92B chez AliExpress (48,74 $, soit 42 € environ, + 5 € de droit et de frais)',variante({'Servo MG92B':(1,47),'Port Guixmodel':(1,0)})),
 ('Kit fer sans marque à la place de la station',variante({'Station de soudage':(1,17.99)})),
 ('Sans MPU6050 (robot sans détection de chute)',variante({'MPU6050':(1,0)})),
 ('Chargeur SkyRC e3S à la place du e430',variante({'Chargeur':(1,20.99),'Cordon de charge XT60':(1,0)})),
 ('Station YIHUA, étain Stannol et UT33C+ déjà commandés',variante({'Station de soudage':(1,50.99),'Étain':(1,16.99),'Multimètre':(1,24.79)}))]
if __name__=='__main__':
    out=['Rubrique;Vendeur;Article;Qté;Prix unitaire bas (€);probable (€);haut (€);Total bas (€);Total probable (€);Total haut (€);Prix probable;Lien;Remarque']
    for g,v,a,k,b,p,h,s,u,rem in L: out.append(';'.join(map(q,(g,v,a,str(k),n(b),n(p),n(h),n(k*b),n(k*p),n(k*h),s,u,rem))))
    for r in RUB: out.append(f'TOTAL {r};;;;;;;'+';'.join(map(n,T[r]))+';;;')
    out.append('TOTAL GÉNÉRAL;;;;;;;'+';'.join(map(n,G))+f';;;dont estimé : {n(EST[0])} / {n(EST[1])} / {n(EST[2])} €')
    for t,v in V: out.append(q('Variante : '+t)+f';;;;;;;;{n(v)};;;;écart {n(v-G[1])} €')
    pathlib.Path(__file__).with_name('nomenclature.csv').write_text('\n'.join(out)+'\n',encoding='utf8')
    print(T,G,'estimé',EST); print(VEND); [print(t,v,round(v-G[1],2)) for t,v in V]
