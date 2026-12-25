# Isomorphism test between the tournaments T^oo(A,B,C) listed in FOUND lines (bick hex format or alt2 list format,
# fp mode, m=(p-1)/2) and the Paley tournament P_p (x->y iff y-x is a nonzero square mod p, p = 3 mod 4).
# P_p is arc-transitive (x -> a x + b, a a square), so if T ~ P_p some isomorphism sends a fixed arc t0->t1 of T
# to the arc 0->1 of P_p; we fix that and backtrack over the rest with candidate bitsets.
# usage: python3 iso_paley.py p FOUNDFILE [FOUNDFILE ...]
import sys, re
sys.setrecursionlimit(10000)
p=int(sys.argv[1]); m=(p-1)//2
Q={x*x%p for x in range(1,p)}
outP=[sum(1<<y for y in range(p) if y!=x and (y-x)%p in Q) for x in range(p)]
inP=[sum(1<<y for y in range(p) if y!=x and (x-y)%p in Q) for x in range(p)]
def parse(line):
    if ',' in line:
        g=lambda k: [int(t) for t in re.search(k+r'=([0-9,]*)',line).group(1).split(',') if t!='']
        return set(g('A')),set(g('B')),set(g('C'))
    h=lambda k: int(re.search(k+r'=([0-9a-f]+)',line).group(1),16)
    f=lambda x: {j for j in range(m) if x>>j&1}
    return f(h('A')),f(h('B')),f(h('C'))
def build(A,B,C):
    n=2*m+1; arc=[[False]*n for _ in range(n)]
    for i in range(m):
        for j in range(m):
            d=(j-i)%m
            if i!=j and d in A: arc[i][j]=True
            if i!=j and d in B: arc[m+i][m+j]=True
            if d in C: arc[i][m+j]=True
            else: arc[m+j][i]=True
    for i in range(m): arc[2*m][i]=True; arc[m+i][2*m]=True
    for u in range(n):
        for v in range(u+1,n): assert arc[u][v]!=arc[v][u]
    return arc
def iso(arc):
    n=p; outT=[sum(1<<y for y in range(n) if arc[x][y]) for x in range(n)]
    t0=0; t1=next(y for y in range(n) if arc[t0][y])
    full=(1<<n)-1
    def cands(phi,x):
        c=full
        for u,pu in phi.items():
            c&= outP[pu] if arc[u][x] else inP[pu]
        used=0
        for pu in phi.values(): used|=1<<pu
        return c&~used
    def rec(phi):
        if len(phi)==n: return dict(phi)
        best=None;bc=None
        for x in range(n):
            if x in phi: continue
            c=cands(phi,x); k=bin(c).count('1')
            if k==0: return None
            if best is None or k<bc[1]: best=x; bc=(c,k)
        c=bc[0]
        while c:
            y=(c&-c).bit_length()-1; c&=c-1
            phi[best]=y; r=rec(phi)
            if r: return r
            del phi[best]
        return None
    phi=rec({t0:0,t1:1})
    if phi:  # verify the isomorphism arc by arc
        for u in range(n):
            for v in range(n):
                if u!=v: assert arc[u][v]==(((phi[v]-phi[u])%p) in Q)
    return phi is not None
for fn in sys.argv[2:]:
    tot=yes=0
    for line in open(fn):
        if not line.startswith('FOUND'): continue
        tot+=1; yes+=iso(build(*parse(line)))
    print(fn,'found lines:',tot,'isomorphic to P_%d:'%p,yes)
