#!/usr/bin/env python3
# Erdos #665. Programa 1: construye, dentro de PG(2,7) con coordenadas sobre F_7, un diseno equilibrado
# por pares (PBD) propio sobre n puntos con bloque minimo k, para
#   k=5: n = 35,...,41     k=4: n = 32,33,34
# (n=39: PG(2,7) menos los lados de un triangulo, conservando un punto no vertice de cada lado; los demas: haz de rectas)
# y comprueba directamente (sin usar que PG(2,7) es un plano) que cada par esta en exactamente un bloque.
# Escribe los disenos en ../datos/pbd_n<n>.txt  (una linea por bloque).   Uso: python3 -I construir_pbd.py
import itertools, os, sys
q=7
pts=[(1,y,z) for y in range(q) for z in range(q)]+[(0,1,z) for z in range(q)]+[(0,0,1)]
lines=[[i for i,(x,y,z) in enumerate(pts) if (a*x+b*y+c*z)%q==0] for (a,b,c) in pts]
assert len(pts)==57 and all(len(l)==8 for l in lines)
c=pts.index((0,0,1))                       # centro
haz=[l for l in lines if c in l]           # las 8 rectas por c
assert len(haz)==8
def conjunto(llenas,ts):
    X=set()
    for l in haz[:llenas]: X|=set(l)-{c}
    for l,t in zip(haz[llenas:],ts):
        X|=set(sorted(set(l)-{c})[:t])
    return X
casos={35:(5,(0,0,0)),36:(5,(1,0,0)),37:(5,(1,1,0)),38:(5,(1,1,1)),40:(5,(5,0,0)),41:(5,(5,1,0)),
       32:(4,(4,0,0,0)),33:(4,(4,1,0,0)),34:(4,(4,1,1,0)),39:(5,'triangulo')}
out=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','datos')
ok=True
for n in sorted(casos):
    k,ts=casos[n]
    if ts=='triangulo':
        l1,l2,l3=lines[pts.index((1,0,0))],lines[pts.index((0,1,0))],lines[pts.index((0,0,1))]   # x=0, y=0, z=0
        vert=(set(l1)&set(l2))|(set(l1)&set(l3))|(set(l2)&set(l3)); assert len(vert)==3
        D=set(l1)|set(l2)|set(l3)
        for l in (l1,l2,l3): D.discard(min(set(l)-vert))      # se conserva un punto no vertice de cada lado
        X=set(range(57))-D
    else: X=conjunto(k,ts)
    assert len(X)==n
    bloques=[sorted(set(l)&X) for l in lines]; bloques=[b for b in bloques if len(b)>=2]
    cnt={}
    for b in bloques:
        for p in itertools.combinations(b,2): cnt[p]=cnt.get(p,0)+1
    pares_ok = len(cnt)==n*(n-1)//2 and set(cnt.values())=={1}
    tam=sorted(set(map(len,bloques))); propio=max(tam)<n
    good = pares_ok and propio and min(tam)==k
    ok&=good
    ren={p:i for i,p in enumerate(sorted(X))}
    with open(os.path.join(out,'pbd_n%d.txt'%n),'w') as f:
        for b in bloques: f.write(' '.join(str(ren[p]) for p in b)+'\n')
    print('n=%d bloque_min=%d tamanos=%s bloques=%d pares_exactamente_una_vez=%s propio=%s %s'%(n,min(tam),{t:sum(1 for b in bloques if len(b)==t) for t in tam},len(bloques),pares_ok,propio,'OK' if good else 'FALLO'))
print('TODO OK' if ok else 'HAY FALLOS'); sys.exit(0 if ok else 1)
