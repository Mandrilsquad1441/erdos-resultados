#!/usr/bin/env python3
"""Verificador 1 (exacto, por TERNAS), solo biblioteca estandar.
Entrada: fichero JSON-lines; cada linea {"n","lattice","R2","circles","pts"}.
 lattice "eis": punto (x,y) -> x + y*e^{i*pi/3}, con |.|^2 = x^2+xy+y^2.
 lattice "sq" : punto (x,y) -> x + y*i,          con |.|^2 = x^2+y^2.
 R2: cuadrado del radio (racional) en esas unidades. Escalando por 1/sqrt(R2) los circulos pasan a ser unitarios.
Para cada terna no colineal se filtra primero con la formula exacta R^2 = N(a)N(b)N(c)/(16K^2) y se resuelve con enteros el circuncentro c = p + w, w = (Ns,Nt)/det, y se compara
exactamente |w|^2 con R2. Se agrupan los centros exactos (fracciones reducidas). Todo circulo de radio R con >=3
puntos es circuncirculo de alguna terna, asi que el recuento es EXACTO. Tambien se da el histograma de puntos por
circulo, recontando las incidencias de cada centro sobre todos los puntos."""
import sys, json
from fractions import Fraction as F
from itertools import combinations
def setup(lat):
    if lat=='eis':
        # forma entera Q2 = 2|.|^2 ; matriz de Gram [[2,1],[1,2]]
        return (2,1,2), 2
    return (1,0,1), 1
def check(rec):
    (ga,gb,gc),k=setup(rec['lattice'])
    rn,rd=map(int,rec['R2'].split('/'))
    P=[tuple(map(int,t.split(','))) for t in rec['pts'].split()]
    n=len(P); assert len(set(P))==n, 'puntos repetidos'; assert n==rec['n'], 'n no coincide'
    target_num=k*rn  # Q2(w) == k*R2  <=>  Q2(Ns,Nt)*rd == k*rn*det^2
    centers={}
    # filtro exacto previo (formula R = abc/(4K)): R^2 = N(u)N(v)N(u-v) / (16 K^2), con 16K^2 = kk*det^2
    kk = 3 if rec['lattice']=='eis' else 4
    def N(x,y): return (x*x+x*y+y*y) if rec['lattice']=='eis' else (x*x+y*y)
    for i in range(n):
        px,py=P[i]
        for j in range(i+1,n):
            ux=P[j][0]-px; uy=P[j][1]-py; nu=N(ux,uy)
            qu=ga*ux*ux+2*gb*ux*uy+gc*uy*uy
            a11=2*(ga*ux+gb*uy); a12=2*(gb*ux+gc*uy)
            for l in range(j+1,n):
                vx=P[l][0]-px; vy=P[l][1]-py
                dt=ux*vy-uy*vx
                if dt==0: continue
                if nu*N(vx,vy)*N(vx-ux,vy-uy)*rd != kk*dt*dt*rn: continue
                qv=ga*vx*vx+2*gb*vx*vy+gc*vy*vy
                a21=2*(ga*vx+gb*vy); a22=2*(gb*vx+gc*vy)
                det=a11*a22-a12*a21
                Ns=qu*a22-a12*qv; Nt=a11*qv-a21*qu
                if (ga*Ns*Ns+2*gb*Ns*Nt+gc*Nt*Nt)*rd != target_num*det*det:
                    raise SystemExit('incoherencia entre las dos formulas del radio')
                c=(px+F(Ns,det), py+F(Nt,det))
                centers[c]=1
    hist={}
    R2=F(rn,rd)
    for (cx,cy) in centers:
        m=0
        for (x,y) in P:
            dx=x-cx; dy=y-cy
            if (ga*dx*dx+2*gb*dx*dy+gc*dy*dy)==k*R2: m+=1
        hist[m]=hist.get(m,0)+1
    return len(centers), hist
if __name__=='__main__':
    ok=True
    nmin=int(sys.argv[2]) if len(sys.argv)>2 else 0
    for line in open(sys.argv[1]):
        if not line.strip(): continue
        rec=json.loads(line)
        if rec['n']<nmin: continue
        cnt,hist=check(rec)
        st='OK' if cnt==rec['circles'] else 'DISCREPANCIA'
        if cnt!=rec['circles']: ok=False
        print(rec['n'],rec['lattice'],rec['R2'],'circulos=',cnt,'declarados=',rec['circles'],'puntos_por_circulo=',dict(sorted(hist.items())),st,flush=True)
    print('TODO OK' if ok else 'HAY DISCREPANCIAS')
