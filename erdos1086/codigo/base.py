# Cotas implicadas por lo publico: (i) rejillas rectangulares a x b = n; (ii) extension voraz, punto a punto,
# de la configuracion publica de 16 puntos (148) de armchair-mathematics.
from itertools import combinations
def hist(P):
    h={}
    for a,b,c in combinations(P,3):
        d=abs((b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])); h[d]=h.get(d,0)+1
    return h
print("rejillas a x b:")
for n in range(17,31):
    best=None
    for a in range(2,n):
        if n%a==0 and a<=n//a:
            b=n//a; h=hist([(x,y) for x in range(b) for y in range(a)])
            m=max((v,d) for d,v in h.items() if d>0)
            if best is None or m[0]>best[0]: best=(m[0],m[1],a,b)
    print(n,best)
P=[(11,4),(10,6),(9,4),(10,4),(10,7),(10,5),(13,10),(13,8),(9,2),(12,7),(12,9),(12,6),(11,6),(10,3),(11,8),(12,8)]
def cnt(P,D=2): return hist(P).get(D,0)
assert cnt(P)==148
print("extension voraz desde la configuracion publica de 16 puntos (D=2):")
cur=list(P)
for n in range(17,31):
    xs=[p[0] for p in cur]; ys=[p[1] for p in cur]; best=(-1,None)
    for x in range(min(xs)-6,max(xs)+7):
        for y in range(min(ys)-6,max(ys)+7):
            if (x,y) in cur: continue
            g=0
            for a,b in combinations(cur,2):
                if abs((a[0]-x)*(b[1]-y)-(a[1]-y)*(b[0]-x))==2: g+=1
            if g>best[0]: best=(g,(x,y))
    cur.append(best[1]); print(n,cnt(cur))
