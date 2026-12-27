#!/usr/bin/env python3
# Control (third, independent implementation, pure Python): for every nonempty connection set S of Z_n,
# n <= NMAX, compute EXACT nu (max edge-disjoint triangles) and tau (min edges meeting all triangles) by
# exhaustive branch and bound, assert tau <= 2 nu, and compare with the certificate file produced by circ1
# (certificate packing size <= nu, certificate cover size >= tau, both valid). Usage: control_small.py NMAX certfile...
import sys, itertools
from math import gcd
def graph(n,S):
    E=set()
    for i in range(n):
        for j in range(i+1,n):
            d=min(j-i,n-(j-i))
            if (S>>(d-1))&1: E.add((i,j))
    T=[(a,b,c) for a,b,c in itertools.combinations(range(n),3) if (a,b) in E and (a,c) in E and (b,c) in E]
    return E,T
def nu_exact(E,T):
    # branch on the lowest undecided edge: leave it unused, or use one triangle through it.
    # bound: every vertex uses an even number of its free edges, each triangle uses 3 edges.
    El=sorted(E); idx={e:i for i,e in enumerate(El)}
    Te=[(idx[(a,b)],idx[(a,c)],idx[(b,c)]) for a,b,c in T]
    by=[[] for _ in El]
    for t in Te:
        for e in t: by[e].append(t)
    best=0
    def rec(i,free,k):
        nonlocal best
        if k>best: best=k
        deg={}
        for e in range(len(El)):
            if free>>e&1:
                u,v=El[e]; deg[u]=deg.get(u,0)+1; deg[v]=deg.get(v,0)+1
        if k+sum(d-(d&1) for d in deg.values())//6<=best: return
        while i<len(El) and not (free>>i&1): i+=1
        if i==len(El): return
        for t in by[i]:
            m=(1<<t[0])|(1<<t[1])|(1<<t[2])
            if free&m==m: rec(i+1,free&~m,k+1)
        rec(i+1,free&~(1<<i),k)
    rec(0,(1<<len(El))-1,0); return best
def tau_exact(T,ub):
    Te=[[(a,b),(a,c),(b,c)] for a,b,c in T]
    best=ub
    def rec(C,k):
        nonlocal best
        if k>=best: return
        # lower bound: greedy family of pairwise edge-disjoint uncovered triangles
        unc=[t for t in Te if not (t[0] in C or t[1] in C or t[2] in C)]
        if not unc: best=k; return
        used=set(); g=0
        for t in unc:
            if not (t[0] in used or t[1] in used or t[2] in used): used.update(t); g+=1
        if k+g>=best: return
        for e in unc[0]:
            C.add(e); rec(C,k+1); C.remove(e)
    rec(set(),0); return best
def canon(n,S):
    h=n//2; best=S
    for u in range(1,n):
        if gcd(u,n)==1:
            Tm=0
            for d in range(1,h+1):
                if (S>>(d-1))&1:
                    x=d*u%n; x=min(x,n-x); Tm|=1<<(x-1)
            best=min(best,Tm)
    return best
NMAX=int(sys.argv[1]); cert={}
for fn in sys.argv[2:]:
    for line in open(fn):
        w=line.split(); n=int(w[0]); S=int(w[1]); k=int(w[3]); P=[tuple(map(int,x.split(','))) for x in w[4:4+k]]
        assert w[4+k]=='C'; j=int(w[5+k]); C=[tuple(map(int,x.split(','))) for x in w[6+k:6+k+j]]
        cert[(n,S)]=(P,C)
tot=0; eq=[]
for n in range(3,NMAX+1):
    for S in range(1,1<<(n//2)):
        E,T=graph(n,S)
        P,C=cert[(n,canon(n,S))] if (n,canon(n,S)) in cert else (None,None)
        nu=nu_exact(E,T); tau=tau_exact(T,len(E)+1) if T else 0
        assert tau<=2*nu, ("TUZA VIOLATED",n,S,nu,tau)
        if S==canon(n,S):
            assert P is not None, ("missing certificate",n,S)
            assert len(P)<=nu and len(C)>=tau and len(C)<=2*len(P), (n,S,nu,tau,len(P),len(C))
            if T and tau==2*nu: eq.append((n,S,nu,tau))
        tot+=1
print("control OK: n<=%d, %d connection sets, exact nu,tau computed, tau<=2nu always; certificates consistent"%(NMAX,tot))
print("canonical classes with tau=2nu (n,S,nu,tau):",eq)
