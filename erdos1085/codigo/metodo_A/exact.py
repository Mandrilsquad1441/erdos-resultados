# Exact propagation prover (frame: squared unit distance U=2, rational coordinates).
import sys, itertools
from fractions import Fraction as Fr
from filt import g6dec
U=Fr(2)
def sub(a,b): return tuple(x-y for x,y in zip(a,b))
def add(a,b): return tuple(x+y for x,y in zip(a,b))
def mul(t,a): return tuple(t*x for x in a)
def dot(a,b): return sum(x*y for x,y in zip(a,b))
def cross(a,b): return (a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0])
def d2(a,b): d=sub(a,b); return dot(d,d)
def refl(q,a,b,c):
    n=cross(sub(b,a),sub(c,a)); nn=dot(n,n)
    return sub(q, mul(2*dot(sub(q,a),n)/nn, n))
def apexes(a,b,c):
    # regular-tetrahedron apexes over unit triangle abc (valid since U/2 is a square: h/|n| = (2/3)sqrt(2/U) = 2/3)
    g=mul(Fr(1,3),add(add(a,b),c)); n=cross(sub(b,a),sub(c,a))
    t=Fr(2,3)*(2/U)**0  # placeholder exactness check below
    t=Fr(2,3)
    P=[add(g,mul(t,n)), sub(g,mul(t,n))]
    for p in P: assert d2(p,a)==U and d2(p,b)==U and d2(p,c)==U
    return P
TET=[(Fr(1),Fr(0),Fr(0)),(Fr(0),Fr(1),Fr(0)),(Fr(0),Fr(0),Fr(1)),(Fr(1),Fr(1),Fr(1))]
def consistent(pl,adj):
    vs=list(pl)
    for a,b in itertools.combinations(vs,2):
        if pl[a]==pl[b]: return ('coincide',a,b)
        if adj[a][b] and d2(pl[a],pl[b])!=U: return ('edge-not-unit',a,b,d2(pl[a],pl[b]))
    return None
log=[]
def solve(pl,adj,n,depth=0):
    c=consistent(pl,adj)
    if c: log.append('  '*depth+'contradiction %s'%(c,)); return []
    if len(pl)==n: return [dict(pl)]
    best=None
    for v in range(n):
        if v in pl: continue
        P=[w for w in pl if adj[v][w]]
        # rule 1: unit triangle among placed neighbours
        for a,b,c in itertools.combinations(P,3):
            if adj[a][b] and adj[a][c] and adj[b][c]:
                best=(v,'apex',(a,b,c),apexes(pl[a],pl[b],pl[c])); break
        if best: break
        # rule 2: known placed point q at unit distance from three placed nbrs a,b,c
        for a,b,c in itertools.combinations(P,3):
            nrm=cross(sub(pl[b],pl[a]),sub(pl[c],pl[a]))
            if dot(nrm,nrm)==0: best=(v,'collinear',(a,b,c),[]); break
            for q in pl:
                if q in (a,b,c): continue
                if all(d2(pl[q],pl[x])==U for x in (a,b,c)):
                    best=(v,'reflect q=%d'%q,(a,b,c),[refl(pl[q],pl[a],pl[b],pl[c])]); break
            if best: break
        if best: break
    if not best: log.append('  '*depth+'STUCK placed=%s'%sorted(pl)); return None
    v,rule,abc,C=best
    sols=[]
    for i,p in enumerate(C):
        log.append('  '*depth+'place %d by %s on %s: cand %d = %s'%(v,rule,abc,i,tuple(str(x) for x in p)))
        pl2=dict(pl); pl2[v]=p
        r=solve(pl2,adj,n,depth+1)
        if r is None: return None
        sols+=r
    if not C: log.append('  '*depth+'no candidate for %d (%s)'%(v,rule))
    return sols
def start_configs(adj,n):
    out=[]
    for S in itertools.combinations(range(n),4):
        if all(adj[a][b] for a,b in itertools.combinations(S,2)):
            out.append(('tetra %s'%(S,),{S[i]:TET[i] for i in range(4)}))
    # octahedron: pair (x,y) with 4 common nbrs forming a 4-cycle c1c2c3c4 in G
    for x,y in itertools.combinations(range(n),2):
        C=[v for v in range(n) if v not in (x,y) and adj[x][v] and adj[y][v]]
        for Q in itertools.permutations(C,4):
            c1,c2,c3,c4=Q
            if c1==min(Q) and c2<c4 and adj[c1][c2] and adj[c2][c3] and adj[c3][c4] and adj[c4][c1]:
                O={x:(Fr(0),Fr(0),Fr(1)),y:(Fr(0),Fr(0),Fr(-1)),c1:(Fr(1),Fr(0),Fr(0)),c2:(Fr(0),Fr(1),Fr(0)),c3:(Fr(-1),Fr(0),Fr(0)),c4:(Fr(0),Fr(-1),Fr(0))}
                out.append(('octa apex %s cycle %s'%((x,y),Q),O))
    return out
if __name__=='__main__':
    for line in open(sys.argv[1]):
        n,adj=g6dec(line); verdict=None
        for name,pl in start_configs(adj,n):
            log.clear(); log.append('start '+name)
            r=solve(pl,adj,n)
            if r is None: continue
            verdict=('EXCLUDED' if not r else 'REALIZED'); break
        print('=====',line.strip(),verdict)
        print('\n'.join(log))
