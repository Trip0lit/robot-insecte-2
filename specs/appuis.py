#!/usr/bin/env python3
"""Appuis reels du scarabee : combien porte le pied le plus charge quand les six hauteurs ne sont pas parfaites ?
Reponse au point B3 de l'audit externe. calculs.py suppose cinq pieds parfaitement a niveau ; ici chaque patte est un ressort
qui ne peut que pousser, avec une erreur de hauteur tiree au hasard. Rien n'a ete mesure : raideurs et erreurs sont des hypotheses, affichees.
Unites : mm, N, kg.cm, V. Repere robot : X avant, Y gauche."""
import math, sys
import numpy as np
COXA, FEMUR, TIBIA, RP = 31., 35., 60., 5.
HIP = {'AVG':(48,38),'MIG':(0,38),'ARG':(-48,38),'AVD':(48,-38),'MID':(0,-38),'ARD':(-48,-38)}; L6 = list(HIP)
YAW = {'AVG':45,'MIG':0,'ARG':-45,'AVD':45,'MID':0,'ARD':-45}
R0, R1, H, HV = 52., 63., 40., 26.          # debout, ventre ; hauteurs de l'axe des femurs
FOULEE, RAD, BETA, DEC = 31., 18., .84, [0,1/3,2/3,.5,5/6,1/6]
W, FD, COEF = .830*9.81, 1.3, .15           # plafond de masse ; facteur dynamique ; effort lateral
PUB90, PUB92, DECOTE = 2.2, 3.4, .70        # couples annonces a 6 V ; 30 % de moins par prudence
ORDRE = ['AVG','ARD','ARG','AVD','MIG','MID']
def dirp(l): s = 1 if HIP[l][1] > 0 else -1; a = math.radians(YAW[l]); return np.array([math.sin(a), s*math.cos(a)])
def ik(r, z):
    x = r-COXA; d2 = x*x+z*z; d = math.sqrt(d2)
    f = math.atan2(z, x)+math.acos((FEMUR**2+d2-TIBIA**2)/(2*FEMUR*d)); return FEMUR*math.cos(f), FEMUR*math.sin(f)
def forces(P, com, e, k):
    """Efforts verticaux : minimum de l'energie elastique, contacts unilateraux (Newton amorti).
    Le patin s'ecrase de COURSE puis bute : au-dela, seule la souplesse de la patte reste."""
    dc = COURSE*K_PATTE/(K_PATTE-k) if k < K_PATTE else 1e9          # enfoncement total quand le patin bute
    f = lambda d: np.where(d <= 0, 0, np.where(d < dc, k*d, k*dc+K_PATTE*(d-dc)))
    U = lambda d: np.where(d <= 0, 0, np.where(d < dc, k*d*d/2, k*dc*dc/2+k*dc*(d-dc)+K_PATTE*(d-dc)**2/2))
    A = np.column_stack([np.ones(len(P)), P[:,0]/50, P[:,1]/50]); b = W*np.array([1, com[0]/50, com[1]/50]); q = np.array([W/len(P)/k+2, 0, 0])
    J = lambda q: U(A@q+e).sum()-b@q
    for _ in range(200):
        d = A@q+e; G = A.T@f(d)-b; K = np.where(d <= 0, 0, np.where(d < dc, k, K_PATTE))
        if np.abs(G).max() < 1e-7*W: break
        s = -np.linalg.solve(A.T@(K[:,None]*A)+1e-6*np.eye(3), G); t, j = 1., J(q)
        while J(q+t*s) > j+1e-4*t*(G@s) and t > 1e-9: t /= 2
        q = q+t*s
    return f(A@q+e)
def marge(F, r, h, volts):
    kx, kz = ik(r, -h); e = r-COXA; Fh = COEF*F
    f = (F*e+Fh*(h+RP))*FD/98.1; g = (F*abs(e-kx)+Fh*(h+RP+kz))*FD/98.1
    return min(DECOTE*PUB92*volts/6/max(f,1e-6), DECOTE*PUB90*volts/6/max(g,1e-6))
def pose(rng, etat, rad):
    """pieds au sol, rayons, hauteur"""
    if etat == 'lever':      # presse du sol : six pattes, pieds ecartes
        S = L6; r = {l:R1 for l in S}; h = rng.uniform(HV, H)
    elif etat == 'ramene':   # une patte en l'air, les autres au rayon 63 ou 52
        i = rng.integers(0, 6); S = [l for l in L6 if l != ORDRE[i]]; r = {l:(R0 if ORDRE.index(l) < i else R1) for l in S}; h = H
    elif etat == 'debout': S = L6; r = {l:R0 for l in S}; h = H
    if etat != 'marche': return S, np.array([np.array(HIP[l])+dirp(l)*r[l] for l in S]), h
    a = rng.uniform(0, 2*math.pi); w = rng.choice([0, 1/40, -1/40, 1/100, -1/100]); c = (math.cos(a), math.sin(a), w) if rng.random() < .85 else (0, 0, rng.choice([-1, 1]))
    n = {l:np.array(HIP[l])+dirp(l)*R0 for l in L6}; st = {l:np.array([c[0]-c[2]*n[l][1], c[1]+c[2]*n[l][0]]) for l in L6}
    k = min(min(FOULEE/max(np.hypot(*st[l]), 1e-9), rad/max(abs(st[l]@dirp(l)), 1e-9)) for l in L6); ph = rng.random()
    S = [l for l, d in zip(L6, DEC) if (ph+d)%1 <= BETA]
    return S, np.array([n[l]+(.5-((ph+DEC[L6.index(l)])%1)/BETA)*k*st[l] for l in S]), H
def tirage(etat, k, err, volts, n=700, graine=1, rad=RAD):
    rng = np.random.default_rng(graine); M = []; F3 = 0; Fm = []
    for _ in range(n):
        S, P, h = pose(rng, etat, rad); F = forces(P, (rng.uniform(-8, 8), rng.uniform(-5, 5)), rng.uniform(-err, err, len(P)), k)
        M.append(min(marge(f, np.hypot(*(p-np.array(HIP[l]))), h, volts) for f, p, l in zip(F, P, S))); F3 += (F > .1).sum() <= 3; Fm.append(F.max())
    M = np.array(M); return np.percentile(M, 50), np.percentile(M, 5), M.min(), 100*F3/n, np.percentile(Fm, 95)

K_PATTE, COURSE = 7., .9            # course du patin avant sa butee, mm ; servos, engrenages et flasques d'une patte, ramenes au pied (hypothese de l'audit : 5 a 10 N/mm)
# anneau symetrique en PETG, epaisseur 0,84, demi-largeur 16, largeur 9 : 3,8 lu dans le test de resistance du modele 3D ; par poutres 2D : 2,6, 3,7 et 4,8 pour un module de 1200, 1700 et 2200 MPa
K_PATIN = {'souple':2.6, 'moyen':3.7, 'ferme':4.8}
def serie(a, b): return a*b/(a+b)
CAS = [('avant : patin plein, hauteurs non reglees', 7., 1.1), ('avant : patin plein, hauteurs reglees', 7., .4),
       ('patin a anneau, hauteurs non reglees', serie(K_PATTE, K_PATIN['moyen']), 1.1),
       ('patin a anneau, reglage moyen', serie(K_PATTE, K_PATIN['moyen']), .7),
       ('RETENU : patin a anneau, hauteurs reglees', serie(K_PATTE, K_PATIN['moyen']), .4),
       ('  idem, anneau souple', serie(K_PATTE, K_PATIN['souple']), .4), ('  idem, anneau ferme', serie(K_PATTE, K_PATIN['ferme']), .4)]
ETATS = {'lever':'se lever, 6 pattes', 'ramene':'ramener les pattes', 'marche':'marcher, 5 pattes', 'debout':'debout, 6 pattes'}
def main():
    from concurrent.futures import ProcessPoolExecutor
    n = 1500
    print("Marge de couple du servo le plus charge, au plafond de 830 g. Couple annonce -30 %, facteur dynamique 1,3, effort lateral 15 %.")
    print(f"{n} tirages par case : hauteur de chaque pied au hasard (+- la valeur indiquee), centre de gravite au hasard (+-8, +-5 mm).")
    print("Lecture : mediane / 5 % des tirages sont pires / le pire. Au-dessous de 1, le servo cale.\n")
    T = [(e, k, h, v) for v in (6.0, 5.7) for _, k, h in (CAS if v == 6.0 else CAS[4:5]) for e in ETATS]
    with ProcessPoolExecutor() as ex: R = dict(zip(T, ex.map(un, T)))
    for v in (6.0, 5.7):
        print(f"--- {v:.1f} V aux servos ({'batterie a mi-decharge, en marche' if v == 6 else 'fin de batterie'})"); print(f"{'':44s}{'raideur':>8s}{'erreur':>8s}  "+"".join(f"{t:>21s}" for t in ETATS.values()))
        for nom, k, h in (CAS if v == 6.0 else CAS[4:5]): print(f"{nom:44s}{k:6.1f}  {h:6.1f}    "+"".join(f"{'%.2f / %.2f / %.2f' % R[e, k, h, v][:3]:>21s}" for e in ETATS))
        print()
    r = R['marche', CAS[4][1], .4, 6.0]; a = R['marche', 7., 1.1, 6.0]
    print(f"En marche, pied le plus charge (95 % des tirages) : {a[4]:.1f} N avant, {r[4]:.1f} N retenu ; appui sur 3 pattes ou moins : {a[3]:.0f} % des tirages avant, {r[3]:.0f} % retenu.")
    m = min(R[e, CAS[4][1], .4, 6.0][1] for e in ETATS); print(f"Critere : 95 % des tirages au-dessus de 1,5 -> {m:.2f} dans l'etat le plus defavorable :", "TENU" if m >= 1.5 else "NON TENU")
def un(t): e, k, h, v = t; return tirage(e, k, h, v, n=1500)
if __name__ == '__main__': main()
