#!/usr/bin/env python3
"""Dimensionnement de l'hexapode scarabee, VERSION 6.3 (6 MG92B aux femurs, coupure Pololu 2808, capteur SEN0291, pont W2-W3 sans diode). v3 : archive/calculs_v3.py.
Pieds supposes parfaitement a niveau : le cas reel, hauteurs inegales, est dans appuis.py. Unites : mm, g, kg.cm, A, V.
Repere robot : X avant, Y gauche, Z haut, origine au centre du chassis, Z=0 = axe des femurs."""
import math, itertools
import numpy as np
# --- geometrie (doit rester identique a spec.md et firmware/config.h)
COXA, FEMUR, TIBIA = 31.0, 35.0, 60.0
HX, HY = 48.0, 38.0                 # entraxe hanches
H = 40.0                            # hauteur axe femur au-dessus du CENTRE du pied (sphere R5)
RP = 5.0                            # rayon du pied : le sol est a H + RP sous l'axe des femurs
R0 = 52.0                           # rayon pied neutre depuis l'axe de hanche
NEUTRE = {'AVG':45,'MIG':0,'ARG':-45,'AVD':45,'MID':0,'ARD':-45}  # deg, + = vers l'avant
HIP = {'AVG':(HX,HY),'MIG':(0,HY),'ARG':(-HX,HY),'AVD':(HX,-HY),'MID':(0,-HY),'ARD':(-HX,-HY)}
TRI = [('AVG','MID','ARG'),('AVD','MIG','ARD')]
R1 = 63.0                           # rayon pied, ventre pose
FOULEE = 31.0
# --- couples : chiffre vendeur, puis valeur retenue
SERVO = {'MG90S':dict(pub=2.2,ret=0.70*2.2),    # 6 V ; -30 % : lots generiques
         'MG92B':dict(pub=3.4,ret=0.70*3.4)}    # 3,1 a 4,8 V et 3,5 a 6,6 V, interpole a 6 V
import sys
DEUX = '--deux' in sys.argv        # variante economique : MG92B aux 2 femurs du milieu seulement
FEM = {k:('MG92B' if k[:2]=='MI' or not DEUX else 'MG90S') for k in HIP}
LOURD = 2 if DEUX else 6
# --- masses (g) : relevees sur le modele CAO (filament reel, remplissage compris), plus ce qui n'est pas dessine
MASSE = {f'{18-LOURD} MG90S':(18-LOURD)*13.4,f'{LOURD} MG92B':LOURD*13.8,'batterie LiFe 2S 1100':88,
 'cartes, bornes, porte-fusible, bascule, bouton, condensateurs':73,'vis, ecrous, palonniers, colliers':55,
 'imprime : PETG':237,'imprime : PLA (coque)':52,
 'non dessine : fils, faisceau, rallonges, vis de cartes, colle (estime)':76}
W = sum(MASSE.values())/1000
W_SEVERE = .830                     # plafond ; masse du modele 3D v6.3, filament reel compris, + 76 g estimes
M_FEMUR, M_TIBIA = .0085, .0245     # kg portes au-dela de l'axe du femur : flasques ; tibia + servo + pivot + patin
# --- allures, identiques au firmware : part au sol, dephasages, foulee radiale max (coin, milieu)
L6 = ['AVG','MIG','ARG','AVD','MID','ARD']
ALLURE = {'tripode (rapide)':(.56,[0,.5]*3,16,7,1.1),'une patte a la fois (lente)':(.84,[0,1/3,2/3,.5,5/6,1/6],18,18,2.6)}
def pied_neutre(l):
    s = 1 if HIP[l][1]>0 else -1; a=math.radians(NEUTRE[l]); hx,hy=HIP[l]
    return np.array([hx+R0*math.sin(a), hy+s*R0*math.cos(a)])
def ik(r,z):
    x=r-COXA; d2=x*x+z*z; d=math.sqrt(d2)
    if d>FEMUR+TIBIA or d<TIBIA-FEMUR: return None
    f=math.atan2(z,x)+math.acos((FEMUR**2+d2-TIBIA**2)/(2*FEMUR*d))
    kx,kz=FEMUR*math.cos(f),FEMUR*math.sin(f)
    t=math.atan2(z-kz,x-kx)                      # angle absolu du tibia
    return math.degrees(f),math.degrees(t),kx,kz
def accroche(mu=.5,pire=1.3):
    """Un pied bute : effort horizontal mu x F au lieu de 0,15 x F, allure lente, masse severe."""
    global COEF; av=COEF,FD; COEF=mu; globals()['FD']=pire
    m=min(v[0] for v in marche('une patte a la fois (lente)',False).values()); COEF=av[0]; globals()['FD']=av[1]; return m
COEF,FD=.15,1.3                     # effort lateral, facteur dynamique
def reactions(pieds,com):
    A=np.vstack([np.ones(len(pieds)),[p[0] for p in pieds],[p[1] for p in pieds]])
    b=np.array([W,W*com[0],W*com[1]])
    return np.linalg.lstsq(A,b,rcond=None)[0]
def directions():
    for a in range(0,360,15):
        for w in (0,-1/40,1/40,-1/100,1/100): yield math.cos(math.radians(a)),math.sin(math.radians(a)),w
    yield 0,0,1; yield 0,0,-1
def marges(P,sup,pire,h=H,poids_patte=True):
    """P : pieds (repere du corps). Garde pour chaque articulation la plus petite marge apres facteur 1,3."""
    pin=np.linalg.pinv(np.array([[1]*len(P),[p[0] for p in P],[p[1] for p in P]]))
    for cx,cy in itertools.product((-10,0,10),(-6,0,6)):          # erreur de centre de gravite
        for l,p,F in zip(sup,P,pin@np.array([W,W*cx,W*cy])):
            F=max(F,0); r=math.hypot(p[0]-HIP[l][0],p[1]-HIP[l][1]); f,t,kx,kz=ik(r,-h); e=r-COXA; Fh=COEF*F
            tf=(F*e+Fh*(h+RP))/10-((M_FEMUR/2+M_TIBIA)*kx/10 if poids_patte else 0)   # la patte pesee au sol ne charge pas son propre femur
            tk=(F*abs(e-kx)+Fh*(h+RP+kz))/10; th=.5*F*r/10*.5
            for n,v in (('femur',tf),('genou',tk),('hanche',th)):
                sv=FEM[l] if n=='femur' else 'MG90S'; m=SERVO[sv]['ret']/max(v,1e-6)/FD
                if m<pire.get((n,l[:2]),(99,))[0]: pire[(n,l[:2])]=(m,v,F,r,sv)
def marche(al,poids_patte=True):
    beta,dec,rc,rm,T=ALLURE[al]; pire={}; n={l:pied_neutre(l) for l in L6}
    for cx,cy,cw in directions():
        k=1e9; st={}
        for l in L6:
            sx,sy=cx-cw*n[l][1],cy+cw*n[l][0]; u=(n[l]-np.array(HIP[l]))/R0; st[l]=np.array([sx,sy])
            k=min(k,FOULEE/max(math.hypot(sx,sy),1e-9),(rm if l[:2]=='MI' else rc)/max(abs(st[l]@u),1e-9))
        for i in range(24):
            sup=[l for l,d in zip(L6,dec) if (i/24+d)%1<=beta]
            if al[:3]=='tri' and len(sup)>3: sup=[l for l in sup if L6.index(l)%2==(0 if i<12 else 1)]   # appui double : on garde le cas a 3 pieds
            if len(sup)<3: continue
            marges([n[l]+(.5-((i/24+dec[L6.index(l)])%1)/beta)*k*st[l] for l in sup],sup,pire,poids_patte=poids_patte)
    return pire
ORDRE=['AVG','ARD','ARG','AVD','MIG','MID']
PENCHE={'AVG':(-4,-16),'MIG':(0,0),'ARG':(6,-6),'AVD':(-6,6),'MID':(0,0),'ARD':(2,14)}   # utile seulement avec 2 MG92B (v3) ; firmware v4 : aucun
def sequence(penche=True,poids_patte=True):
    """Se lever : une patte levee, les cinq autres portent, corps penche a l'oppose."""
    r={l:R1 for l in L6}; pire={}
    for l in ORDRE:
        b=np.array(PENCHE[l] if penche else (0,0)); sup=[k for k in L6 if k!=l]
        marges([np.array(HIP[k])+(pied_neutre(k)-np.array(HIP[k]))*r[k]/R0-b for k in sup],sup,pire,poids_patte=poids_patte); r[l]=R0
    return pire
def main():
    global W
    print(f"Masse totale : {W*1000:.0f} g (modele CAO + non dessine)"); [print(f"   {k:54s}{v:6.0f}") for k,v in MASSE.items()]
    print("\nMarges de couple. Toutes directions + rotations combinees, CdG decale de +-10/+-6 mm, effort lateral 15 %, facteur dynamique 1,3.")
    print("Critere : marge >= 1,5. Couple retenu = couple vendeur - 30 %.")
    w0=W
    for titre,w,pp in (("NOMINAL",w0,True),("CAS LE PLUS SEVERE (critere) : plafond de masse, sans deduire le poids de la patte",W_SEVERE,False)):
        W=w; print(f"\n=== {titre} : {w*1000:.0f} g")
        for al in ALLURE:
            pire=marche(al,pp); print(f"\n {al} :\n  articulation   couple   F pied  servo   retenu   marge")
            for (n,l),(m,v,F,r,s) in sorted(pire.items()): print(f"  {n:7s}{l:3s} {v:8.2f}  {F:6.2f}   {s:7s}{SERVO[s]['ret']:5.2f}  {m:6.2f}")
            m=min(v[0] for v in pire.values()); print("  minimum %.2f ->"%m,"TENU" if m>=1.5 else "NON TENU")
        for p in (True,False): print(f"\n Se lever / se coucher, {'corps penche (firmware v3)' if p else 'corps droit  (firmware v4 et suivants)'} : marge minimale %.2f"%min(v[0] for v in sequence(p,pp).values()),end='')
        print()
    print("\nAttention : ces marges supposent des pieds parfaitement a niveau. Hauteurs inegales : appuis.py.")
    print("\nPied qui bute, frottement 0,5 (%.0f g, allure lente, rien deduit) : marge %.2f, ou %.2f sans le facteur dynamique 1,3. Critere 1,5 NON TENU : le servo peut caler."%(W*1000,accroche(),accroche(pire=1.)))
    p=marche('tripode (rapide)',False); besoin={k:max(v[1]*FD*1.5 for v in p.values() if v[4]==k) for k in SERVO}
    print("Allure rapide : couple a mesurer pour revenir a 1,5 : MG90S %.2f kg.cm, MG92B %.2f kg.cm"%(besoin['MG90S'],besoin['MG92B']))
    W=w0
    print("\nMarge minimale selon la masse (cas le plus severe) :\n   masse   marche   lever (droit)   lever (penche)   rapide")
    for g in (720,750,825,830,900,920):
        W=g/1000; f=lambda d:min(v[0] for v in d.values())
        print(f"   {g:4d} g   {f(marche('une patte a la fois (lente)',False)):5.2f}   {f(sequence(False,False)):8.2f}   {f(sequence(True,False)):12.2f}   {f(marche('tripode (rapide)',False)):10.2f}")
    W=w0
    print("\nLever du corps depuis le ventre au sol, pieds inegaux et facteur dynamique compris : appuis.py.")
    print("\nAngles articulaires :")
    for nom,r,z in (('debout',R0,-H),('pied leve 13',R0+12,-H+13),('ventre au sol',R1,-26),('foulee ext.',R0+9,-H),('foulee int.',R0-9,-H),('corps haut',R0,-56),('corps bas',R0,-32)):
        f,t,kx,kz=ik(r,z); print(f"  {nom:14s} femur {f:6.1f}  tibia absolu {t:7.1f}  genou relatif {t-f:7.1f}  genou a r={COXA+kx:.0f} z={kz:.0f}")
    # collisions entre pattes voisines (rectangles 2D femur+coxa : r 23..78, demi-largeur 20)
    def rect(l,a):
        hx,hy=HIP[l]; a=math.radians(a); u=np.array([math.sin(a),math.cos(a)]); n=np.array([u[1],-u[0]]); o=np.array([hx,hy])
        return [o+u*r+n*w for r,w in ((22.8,-20),(76,-20),(76,20),(22.8,20))]
    def sep(A,B):
        for P in (A,B):
            for i in range(4):
                e=P[(i+1)%4]-P[i]; n=np.array([-e[1],e[0]])/np.linalg.norm(e)
                a=[q@n for q in A]; b=[q@n for q in B]; g=max(min(b)-max(a),min(a)-max(b))
                if g>0: yield g
        yield -1
    print("\nJeu (mm) entre patte milieu (lacet m) et patte avant (lacet f), 0 = lateral :")
    print("        "+"".join(f"f={f:4d} " for f in (15,20,25,30,45,65)))
    for m in (-20,0,10,15,20,25): print(f"  m={m:4d} "+"".join(f"{max(sep(rect('MIG',m),rect('AVG',f))):6.1f} " for f in (15,20,25,30,45,65)))
    print("\nJeu genou/hanche dans le plan de la patte (cage servo femur r 22.8..39.2, z -23.3..12.2 ; cage genou +-8.2, tibia +-5) :")
    B=[np.array(q,float) for q in ((22.8,-23.3),(39.2,-23.3),(39.2,12.2),(22.8,12.2))]
    for nom,r,z in (('debout',R0,-H),('leve 15, r neutre',R0,-H+15),('leve 13, r +12',R0+12,-H+13),('ventre au sol',R1,-26),('corps bas -34',R0,-34)):
        f,t,kx,kz=ik(r,z); u=np.array([math.cos(math.radians(t)),math.sin(math.radians(t))]); n=np.array([-u[1],u[0]]); K=np.array([COXA+kx,kz])
        g=[max(sep(B,[K+u*a+n*b for a,b in ((-12.2,-w),(e,-w),(e,w),(-12.2,w))])) for w,e in ((8.2,23.3),(5,TIBIA))]
        print(f"  {nom:22s} femur {f:5.1f} tibia {t:6.1f} jeu {min(g):5.1f} mm")
    print("\nEncombrement debout :"); 
    ext=max(abs(pied_neutre('MIG')[1])+5, HY+COXA+ik(R0,-H)[2]+9); print(f"  largeur {2*ext:.0f} mm ; pieds avant/arriere x = +-{pied_neutre('AVG')[0]+5:.0f}")
main()

def electrique():
    """Courants et autonomie, modele lineaire I = I_mouvement + I_blocage * couple/couple_vendeur."""
    I0,IS90,IS92=0.12,0.75,1.2      # A ; a vide en mouvement, blocage MG90S, blocage MG92B (estimes)
    def i(c,s): return (IS92*c/3.4 if s=='MG92B' else IS90*c/2.2)
    w6=W/6; e=(R0-COXA)/10
    debout=sum(i(w6*e,FEM[k])+i(w6*.5,'MG90S')+i(.05,'MG90S') for k in HIP)+18*.01+.12
    marche=0.                                                  # allure lente : 5 pattes portent, 1 avance
    for leve in HIP:
        P={l:pied_neutre(l) for l in HIP if l!=leve}; R=reactions(list(P.values()),(0,0))
        marche+=sum(i(max(F,0)*e+.05*F*H/10,FEM[l])+i(max(F,0)*.5+.05*F*6,'MG90S')+i(.15*max(F,0)*R0/10,'MG90S') for l,F in zip(P,R))/6
    marche+=(3+15*.3)*I0+.20                                   # 3 servos rapides, 15 lents ; cartes et Wi-Fi
    creux=marche*2.6
    bloc=(18-LOURD)*IS90+LOURD*IS92
    print("\nCourants estimes (rail 6 V) :"); print(f"  debout {debout:.2f} A ; marche moyenne {marche:.2f} A ; crete de marche ~{creux:.1f} A ; 18 servos bloques {bloc:.1f} A (fusible 5 A)")
    cap=1.10*.8
    print(f"  autonomie sur 80 % de 1100 mAh : marche {cap/marche*60:.0f} min, debout {cap/debout*60:.0f} min")
    for nom,I in (('debout',debout),('marche',marche),('crete',creux)):
        # pack 20 mohm, AWG20 33 mohm/m sur 0,6 m, fusible mini 5 A et contacts 45, shunt 10, Pololu 2808 ~40 (estime, prudent), pont en fil : negligeable
        ri,fil,cont,sh,mos=.020,.033*.6,.045,.010,.040
        print(f"  chute a {I:.1f} A : pack {ri*I*1000:.0f} mV, fils AWG20 {fil*I*1000:.0f} mV, fusible+contacts ~{cont*I*1000:.0f} mV, shunt {sh*I*1000:.0f} mV, 2808 ~{mos*I*1000:.0f} mV -> rail {6.6-(ri+fil+cont+sh+mos)*I:.2f} V ; 2808 {mos*I*I:.2f} W")
    print(f"  avec les 2 diodes 1N5822 de la v5, le rail perdait en plus {.30+.10*marche/2:.2f} V en marche, {.30+.10*creux/2:.2f} V en pointe")
    print("  rail a vide, batterie pleine et reposee : 6,6 a 6,8 V. Le MG92B est donne pour 6,6 V, le MG90S pour 6,0 ou 6,6 V selon la fiche : usure plus rapide possible.")
    i_esp=.35                                                   # pointe Wi-Fi moyennee par les condensateurs de la carte (estime)
    v=6.6-(ri+fil+cont+sh+mos)*creux; print(f"  VIN de l'ESP32 au creux : {v:.2f} - 1N5819 0,45 - RUEF090 {.22*i_esp:.2f} = {v-.45-.22*i_esp:.2f} V ; le regulateur demande environ 4,5 V")
    for vb in (6.0,5.8): v=vb-(ri+fil+cont+sh+mos)*creux; print(f"    batterie a {vb:.1f} V, meme creux : VIN {v-.45-.22*i_esp:.2f} V"+("" if v-.45-.22*i_esp>=4.5 else "  SOUS 4,5 V : redemarrage possible"))
    print(f"    condensateur 470 uF sur VIN : 0,5 V de baisse en {470e-6*.5/i_esp*1000:.1f} ms a {i_esp} A, {470e-6*.5/.15*1000:.1f} ms a 0,15 A. Il adoucit les pointes, il ne porte pas l'ESP32 pendant un creux long")
    print(f"  fusible rearmable : 0,9 A tenus a 23 degC, environ 0,65 A a 60 degC (extrait de fiche, a verifier) ; l'ESP32 tire {i_esp} A en pointe, 0,15 A en moyenne")
def minuterie():
    """Broche OFF du 2808 : 22 k vers VOUT, 470 uF vers la masse. L'ESP32 tient OFF bas ; s'il se tait, le condensateur monte et coupe.
    Entree OFF supposee entre 10 k vers la masse et haute impedance (non documentee) ; seuil annonce : plus de 1 V."""
    C,R1,V=470e-6,22e3,6.6
    print("\nCoupure si l'ESP32 est mort (condensateur 470 uF +-20 %, seuil 1,0 a 1,6 V) :")
    for nom,Rin in (('entree haute impedance',1e9),('entree 10 k vers la masse',1e4)):
        vf=V*Rin/(R1+Rin); rp=R1*Rin/(R1+Rin)
        t=[rp*C*k*math.log(vf/(vf-s)) if vf>s else float('inf') for k,s in ((.8,1.0),(1,1.0),(1.2,1.6))]
        print(f"  {nom:26s} tension finale {vf:.1f} V ; coupure en {t[0]:.1f} s au plus tot, {t[1]:.1f} s typique, {t[2]:.1f} s au plus tard")
    print("Coupure commandee par GPIO23 (3,3 V, 330 ohms en serie, 470 uF) :")
    t=[330*C*k*math.log(3.3/(3.3-s)) for k,s in ((.8,1.0),(1,1.0),(1.2,1.6))]; print(f"  {t[0]:.2f} s au plus tot, {t[1]:.2f} s typique, {t[2]:.2f} s au plus tard ; courant dans la broche : {3.3/330*1000:.0f} mA au plus")
    print(f"  si la broche passe a la masse condensateur charge a 3,3 V : {3.3/330*1000:.0f} mA au lieu de plus de 100 mA sans la resistance")
    print(f"Rallumage : le condensateur se vide par 22 k, tau = {R1*C:.0f} s ; sous 0,3 V en {R1*C*math.log(3.3/.3):.0f} s -> attendre 30 s")
    print("  L'ESP32 doit mettre GPIO23 a la masse avant ce delai : setup() le fait en premier, vers 0,3 a 0,7 s (estime).")
    print("Tension sur W2 et W3 apres la coupure (1000 uF, seules charges : la 22 k et la resistance soudee sur ses pattes) :")
    for nom,R in (('sans resistance',None),('avec 2 x 330 ohms, 1000 uF',660.),('avec 2 x 330 ohms, 1200 uF (+20 %)',660.)):
        C1=1200e-6 if '1200' in nom else 1000e-6; w,off,t,s,v=6.6,1.0,0.,None,{}
        while t<60 and s is None or t<6.1:
            i=(w-off)/R1; w-=(i+(w/R if R else 0))*1e-3/C1; off+=i*1e-3/C; t+=1e-3
            for k in (1,6): v.setdefault(k,w) if t>=k else None
            if s is None and w<.3: s=t
        print(f"  {nom:32s} {v[1]:.2f} V apres 1 s, {v[6]:.2f} V apres 6 s ; sous 0,3 V "+(f"en {s:.1f} s" if s else "jamais en 60 s"))
    print(f"  2 x 330 ohms en serie : {6.6/660*1000:.0f} mA en permanence, {6.6**2/1320:.3f} W par resistance a 6,6 V, {7.3**2/1320:.3f} W a 7,3 V, pour 0,25 W admis (une seule : {6.6**2/330:.2f} W)")
def colonnes():
    """8 colonnes PETG imprimees debout, vis M3 autotaraudees dans un trou de 2,5. Patte bloquee : 26 N lateraux entre les deux plaques."""
    F,L=26.,34.; print("\nColonnes, flexion entre plaques, 26 N lateraux partages par 8 :")
    for d in (6.,8.): Z=math.pi*(d**4-2.5**4)/32/d; print(f"  D{d:.0f} : {F/8*L/2/Z:.1f} MPa entre couches (PETG debout : 20 a 30 MPa, ordre de grandeur) ; paroi autour de la vis {(d-2.5)/2:.2f} mm")
electrique(); minuterie(); colonnes()
