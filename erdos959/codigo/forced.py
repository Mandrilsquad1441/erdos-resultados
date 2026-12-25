# Forced-equality analysis for unit-distance embeddings of a graph.
# Rigorous implications used:
#  (R1) 4-cycle a-b-c-d  =>  b-a = c-d  and  c-b = d-a   (rhombus lemma)
#  (R2) triangle a,b,c   =>  c-a = w^s (b-a), s=+1 or -1  (w = exp(i pi/3))
# All arithmetic exact in Q(w), w^2 = w - 1.
import sys, itertools
from fractions import Fraction as F
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from g6 import parse

class Q:  # element a + b w of Q(w)
    __slots__=("a","b")
    def __init__(s,a=0,b=0): s.a=a; s.b=b      # ints or Fractions (exact in both cases)
    def __add__(s,o): return Q(s.a+o.a,s.b+o.b)
    def __sub__(s,o): return Q(s.a-o.a,s.b-o.b)
    def __neg__(s): return Q(-s.a,-s.b)
    def __mul__(s,o): # (a+bw)(c+dw)=ac+(ad+bc)w+bd(w-1)
        return Q(s.a*o.a-s.b*o.b, s.a*o.b+s.b*o.a+s.b*o.b)
    def iszero(s): return s.a==0 and s.b==0
    def inv(s): # conj of w is 1-w ; norm = a^2+ab+b^2
        n=F(s.a*s.a+s.a*s.b+s.b*s.b)
        return Q((s.a+s.b)/n, -s.b/n)
    def key(s): return (s.a,s.b)
W=[Q(1,0)]
for k in range(5): W.append(W[-1]*Q(0,1))
assert W[3].key()==(-1,0) and (W[5]*Q(0,1)).key()==(1,0)

def rot6(v):
    """the six vectors w^k * v (k=0..5) as tuples of (a,b) pairs; (a+bw)*w = -b + (a+b)w"""
    t=tuple((x.a,x.b) for x in v); out=[t]
    for _ in range(5):
        t=tuple((-b,a+b) for a,b in t); out.append(t)
    return out

def analyse(n,E,want_all=False,out=None):
    """returns list of results, one per consistent orientation class:
       (maxclass, classes of forced-equal non-edges, forced_unit_nonedges)"""
    E=[tuple(sorted(e)) for e in E]
    eid={e:i for i,e in enumerate(E)}
    adj=[set() for _ in range(n)]
    for a,b in E: adj[a].add(b); adj[b].add(a)
    m=len(E)
    def dz(a,b):  # directed edge a->b as (edge index, exponent): z(a->b)=w^exp * z_e
        return (eid[(a,b)],0) if a<b else (eid[(b,a)],3)
    # weighted DSU with rollback: val[x] = w^off[x] * val[parent]
    par=list(range(m)); off=[0]*m; trail=[]
    def find(x):
        o=0
        while par[x]!=x: o=(o+off[x])%6; x=par[x]
        return x,o
    def union(x,ex,y,ey):  # w^ex z_x = w^ey z_y ; returns False on contradiction
        rx,ox=find(x); ry,oy=find(y)
        # z_x = w^ox z_rx ; z_y = w^oy z_ry ; => w^(ex+ox) z_rx = w^(ey+oy) z_ry
        if rx==ry: return (ex+ox-ey-oy)%6==0
        par[rx]=ry; off[rx]=(ey+oy-ex-ox)%6; trail.append(rx); return True
    def rollback(k):
        while len(trail)>k:
            r=trail.pop(); par[r]=r; off[r]=0
    def rel(d1,d2,k):  # z(d1) = w^k z(d2)
        return union(d1[0],d1[1],d2[0],(d2[1]+k)%6)
    # 4-cycles
    ok=True
    for b in range(n):
        for d in range(b+1,n):
            com=sorted(adj[b]&adj[d])
            for a,c in itertools.combinations(com,2):
                # cycle a-b-c-d : b-a = c-d ; d-a = c-b
                ok&=rel(dz(a,b),dz(d,c),0); ok&=rel(dz(a,d),dz(b,c),0)
    if not ok: return []
    tris=[(a,b,c) for a in range(n) for b in adj[a] if b>a for c in adj[a]&adj[b] if c>b]
    res=[]
    def finish():
        # generators = DSU roots
        roots=sorted({find(e)[0] for e in range(m)})
        gi={r:i for i,r in enumerate(roots)}; G=len(roots)
        def vec(a,b):
            e,ex=dz(a,b); r,o=find(e); v=[Q() for _ in range(G)]; v[gi[r]]=W[(ex+o)%6]; return v
        pos=[None]*n; rels=[]
        # components: each extra component gets a free (non-unit) translation generator
        comp=[-1]*n; nc=0
        for s0 in range(n):
            if comp[s0]<0:
                comp[s0]=nc; st=[s0]
                while st:
                    u=st.pop()
                    for v in adj[u]:
                        if comp[v]<0: comp[v]=nc; st.append(v)
                nc+=1
        Gu=G; G=G+nc-1
        def vec(a,b):
            e,ex=dz(a,b); r,o=find(e); v=[Q() for _ in range(G)]; v[gi[r]]=W[(ex+o)%6]; return v
        for s in range(n):
            if pos[s] is not None: continue
            pos[s]=[Q() for _ in range(G)]
            if comp[s]>0: pos[s][Gu+comp[s]-1]=Q(1)
            st=[s]
            while st:
                u=st.pop()
                for v in adj[u]:
                    if pos[v] is None:
                        d=vec(u,v); pos[v]=[x+y for x,y in zip(pos[u],d)]; st.append(v)
        for a,b in E:
            d=vec(a,b); r=[pos[b][i]-pos[a][i]-d[i] for i in range(G)]
            if any(not x.iszero() for x in r): rels.append(r)
        # gaussian elimination over Q(w): express pivots through free gens
        piv={}  # col -> row (normalized)
        for r in rels:
            r=r[:]
            for c,pr in piv.items():
                if not r[c].iszero():
                    f=r[c]; r=[x-f*y for x,y in zip(r,pr)]
            nz=[i for i in range(G) if not r[i].iszero()]
            if not nz: continue
            c=nz[0]; iv=r[c].inv(); r=[x*iv for x in r]
            for c2 in list(piv):
                pr=piv[c2]
                if not pr[c].iszero():
                    f=pr[c]; piv[c2]=[x-f*y for x,y in zip(pr,r)]
            piv[c]=r
        def red(v):
            v=v[:]
            for c,pr in piv.items():
                if not v[c].iszero():
                    f=v[c]; v=[x-f*y for x,y in zip(v,pr)]
            return v
        # a generator forced to 0 -> infeasible
        for g in range(Gu):
            e=[Q() for _ in range(G)]; e[g]=Q(1)
            if all(x.iszero() for x in red(e)): return
        free=[g for g in range(G) if g not in piv]
        P=[red(p) for p in pos]
        unitkeys=set()
        for g in range(Gu):
            e=[Q() for _ in range(G)]; e[g]=Q(1); e=red(e)
            for kk in rot6(e): unitkeys.add(kk)
        classes={}; forced_unit=[]
        Eset=set(E)
        for a in range(n):
            for b in range(a+1,n):
                d=[x-y for x,y in zip(P[b],P[a])]
                if all(x.iszero() for x in d): return   # coincident points -> infeasible
                if (a,b) in Eset: continue
                keys=rot6(d)
                if keys[0] in unitkeys: forced_unit.append((a,b))
                classes.setdefault(min(keys),[]).append((a,b))
        cl=sorted(classes.values(),key=len,reverse=True)
        res.append((len(cl[0]) if cl else 0, cl, forced_unit, len(free), G))
        if out is not None: out.append(dict(P=P,free=free,G=G,Gu=Gu,npiv=len(piv)))
    def rec(i):
        if i==len(tris): finish(); return
        a,b,c=tris[i]
        for s in (1,5):
            k=len(trail)
            if rel(dz(a,c),dz(a,b),s) and rel(dz(b,c),dz(a,b),(2*s)%6):
                rec(i+1)
            rollback(k)
    rec(0)
    return res

if __name__=="__main__":
    for line in open(sys.argv[1]):
        nn,s=line.split()[:2]
        n,E=parse(s)
        if n>int(sys.argv[2]) if len(sys.argv)>2 else False: continue
        R=analyse(n,E)
        # exact-graph embeddings: discard orientation classes with a forced unit non-edge
        Rv=[r for r in R if not r[2]]
        summ=sorted({(r[0],r[3],r[4]) for r in Rv})
        print(n,s,"e=%d"%len(E),"orient.classes=%d valid=%d"%(len(R),len(Rv)),"(maxForcedClass,freeGens,gens):",summ)
