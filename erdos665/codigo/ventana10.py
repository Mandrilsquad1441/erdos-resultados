#!/usr/bin/env python3
# Erdos #665, ventana 92 <= n <= 109. Programa V1: construye dentro de PG(2,11) (coordenadas sobre F_11) un PBD
# propio sobre n puntos con bloque minimo k:
#   k=9: n = 99,100,101,102,108,109 (haz: 9 rectas completas por un punto c, sin c, mas t_j puntos en otras rectas por c)
#        n = 103 (complemento de los lados de un triangulo, conservando un punto no vertice de cada lado)
#   k=8: n = 92,96,97,98,104,105,106,107 (haz con 8 rectas completas)
#        n = 93,94,95 (complemento de 4 rectas en posicion general, conservando un punto no vertice en 2, 3 o 4 de ellas)
# Comprueba directamente que cada par esta en exactamente un bloque y escribe ../datos/pbd_n<n>.txt
import itertools, os, sys
q=11
pts=[(1,y,z) for y in range(q) for z in range(q)]+[(0,1,z) for z in range(q)]+[(0,0,1)]
lines=[[i for i,(x,y,z) in enumerate(pts) if (a*x+b*y+c*z)%q==0] for (a,b,c) in pts]
V=q*q+q+1
assert len(pts)==V and all(len(l)==q+1 for l in lines)
c=pts.index((0,0,1)); haz=[l for l in lines if c in l]; assert len(haz)==q+1
def haz_X(k,ts):
    X=set()
    for l in haz[:k]: X|=set(l)-{c}
    for l,t in zip(haz[k:],ts): X|=set(sorted(set(l)-{c})[:t])
    return X
def poligono_X(coefs,conservar):
    ls=[lines[pts.index(a)] for a in coefs]
    vert=set()
    for a,b in itertools.combinations(ls,2):
        i=set(a)&set(b); assert len(i)==1; vert|=i
    assert len(vert)==len(ls)*(len(ls)-1)//2          # posicion general: vertices distintos
    D=set().union(*map(set,ls))
    for l in ls[:conservar]: D.discard(min(set(l)-vert))
    return set(range(V))-D
tri=[(1,0,0),(0,1,0),(0,0,1)]; cuad=tri+[(1,1,1)]
casos={99:(9,'h',(0,0,0)),100:(9,'h',(1,0,0)),101:(9,'h',(1,1,0)),102:(9,'h',(1,1,1)),108:(9,'h',(9,0,0)),109:(9,'h',(9,1,0)),
       103:(9,'p',(tri,3)),
       92:(8,'h',(1,1,1,1)),96:(8,'h',(8,0,0,0)),97:(8,'h',(8,1,0,0)),98:(8,'h',(8,1,1,0)),
       104:(8,'h',(8,8,0,0)),105:(8,'h',(8,8,1,0)),106:(8,'h',(8,8,1,1)),107:(8,'h',(9,8,1,1)),
       93:(8,'p',(cuad,2)),94:(8,'p',(cuad,3)),95:(8,'p',(cuad,4))}
out=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','datos'); ok=True
for n in sorted(casos):
    k,tipo,par=casos[n]
    X=haz_X(k,par) if tipo=='h' else poligono_X(*par)
    assert len(X)==n,(n,len(X))
    bloques=[sorted(set(l)&X) for l in lines]; bloques=[b for b in bloques if len(b)>=2]
    cnt={}
    for b in bloques:
        for p in itertools.combinations(b,2): cnt[p]=cnt.get(p,0)+1
    pares_ok=len(cnt)==n*(n-1)//2 and set(cnt.values())=={1}
    tam=sorted(set(map(len,bloques))); good=pares_ok and max(tam)<n and min(tam)==k; ok&=good
    ren={p:i for i,p in enumerate(sorted(X))}
    with open(os.path.join(out,'pbd_n%d.txt'%n),'w') as f:
        for b in bloques: f.write(' '.join(str(ren[p]) for p in b)+'\n')
    print('n=%d bloque_min=%d tamanos=%s bloques=%d pares_una_vez=%s %s'%(n,min(tam),{t:sum(1 for b in bloques if len(b)==t) for t in tam},len(bloques),pares_ok,'OK' if good else 'FALLO'))
print('TODO OK' if ok else 'HAY FALLOS'); sys.exit(0 if ok else 1)
