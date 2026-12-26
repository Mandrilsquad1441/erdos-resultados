#!/usr/bin/env python3
"""Verificador 2 (independiente del 1): por PARES, solo biblioteca estandar.
Todo circulo de radio R con >=3 puntos pasa por algun par {p,q} con |p-q|<2R y su centro es uno de los dos puntos a
distancia R de p y de q. Para cada par se calculan esos dos centros en coma flotante (coordenadas euclidianas reales)
y se agrupan en dos rejillas de lado 1e-6 desplazadas media celda. Un centro con k>=3 puntos recibe C(k,2)>=3 pares.
Cada celda con >=3 pares es candidata y se CONFIRMA de forma exacta (Fraction): centro exacto a partir de tres puntos,
comparacion exacta del radio^2 y recuento exacto de incidencias sobre todos los puntos.
Coordenadas: 'eis' (x,y) -> (X/2, Y*sqrt(3)/2) con X=2x+y, Y=y, y dist^2 = (dX^2 + 3 dY^2)/4 ; 'sq' (x,y) -> (x,y)."""
import sys, json, math
from fractions import Fraction as F
from itertools import combinations
def run(rec):
    lat=rec['lattice']
    w,s=(3,4) if lat=='eis' else (1,1)
    rn,rd=map(int,rec['R2'].split('/')); R2=F(rn,rd)
    raw=[tuple(map(int,t.split(','))) for t in rec['pts'].split()]
    P=[(2*x+y,y) for x,y in raw] if lat=='eis' else raw
    n=len(P); assert len(set(P))==n, 'puntos repetidos'
    fl=[(X/2.0, Y*math.sqrt(3)/2.0) for X,Y in P] if lat=='eis' else [(float(X),float(Y)) for X,Y in P]
    R=math.sqrt(rn/rd)
    g1={}; g2={}
    for i,j in combinations(range(n),2):
        (ax,ay),(bx,by)=fl[i],fl[j]
        dx,dy=bx-ax,by-ay; d=math.hypot(dx,dy)
        if d>=2*R: continue
        h=math.sqrt(R*R-d*d/4); mx,my=(ax+bx)/2,(ay+by)/2; ux,uy=-dy/d,dx/d
        for sg in (1,-1):
            cx,cy=mx+sg*h*ux, my+sg*h*uy
            k1=(math.floor(cx*1e6),math.floor(cy*1e6)); k2=(math.floor(cx*1e6+0.5),math.floor(cy*1e6+0.5))
            g1.setdefault(k1,[]).append((i,j)); g2.setdefault(k2,[]).append((i,j))
    def d2(c,p): return ((F(p[0])-c[0])**2 + w*(F(p[1])-c[1])**2)/s
    exact=set()
    for g in (g1,g2):
        for key,prs in g.items():
            if len(prs)<3: continue
            pts=sorted(set(v for pr in prs for v in pr))
            for a,b,c in combinations(pts,3):
                pa,pb,pc=P[a],P[b],P[c]
                a11=2*(pb[0]-pa[0]); a12=2*w*(pb[1]-pa[1]); b1=pb[0]**2-pa[0]**2+w*(pb[1]**2-pa[1]**2)
                a21=2*(pc[0]-pa[0]); a22=2*w*(pc[1]-pa[1]); b2=pc[0]**2-pa[0]**2+w*(pc[1]**2-pa[1]**2)
                det=a11*a22-a12*a21
                if det==0: continue
                cX=F(b1*a22-a12*b2,det); cY=F(a11*b2-a21*b1,det)
                if d2((cX,cY),pa)!=R2: continue
                fx,fy=(float(cX)/2.0, float(cY)*math.sqrt(3)/2.0) if lat=='eis' else (float(cX),float(cY))
                if abs(fx-key[0]/1e6)>1e-5 or abs(fy-key[1]/1e6)>1e-5: continue
                inc=sum(1 for p in P if d2((cX,cY),p)==R2)
                if inc>=3: exact.add((cX,cY))
                break
    return len(exact)
if __name__=='__main__':
    ok=True
    for line in open(sys.argv[1]):
        if not line.strip(): continue
        rec=json.loads(line); c=run(rec)
        st='OK' if c==rec['circles'] else 'DISCREPANCIA'
        if c!=rec['circles']: ok=False
        print(rec['n'],rec['lattice'],rec['R2'],'circulos=',c,'declarados=',rec['circles'],st,flush=True)
    print('TODO OK' if ok else 'HAY DISCREPANCIAS')
