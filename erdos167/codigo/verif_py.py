#!/usr/bin/env python3
# Second certificate checker (pure Python, written independently of verif3.c): reads certificate lines
# "n S P k a,b,c ... C j u,v ..." from the files given, and for every n present checks
# triangles in G, pairwise edge-disjoint, cover edges in G, G-C triangle-free, |C|<=2|P|, and coverage of all S.
import sys, itertools
from math import gcd
from collections import defaultdict
byn=defaultdict(dict)
for fn in sys.argv[1:]:
    for line in open(fn):
        w=line.split(); n=int(w[0]); S=int(w[1]); assert w[2]=='P'; k=int(w[3])
        P=[tuple(sorted(map(int,x.split(',')))) for x in w[4:4+k]]
        assert w[4+k]=='C'; j=int(w[5+k]); C=[tuple(sorted(map(int,x.split(',')))) for x in w[6+k:6+k+j]]
        assert len(P)==k and len(C)==j
        byn[n][S]=(P,C)
tot=0
for n in sorted(byn):
    h=n//2
    def isedge(u,v,S):
        d=abs(u-v); d=min(d,n-d); return u!=v and (S>>(d-1))&1
    for S,(P,C) in byn[n].items():
        used=set()
        for a,b,c in P:
            assert a<b<c and isedge(a,b,S) and isedge(a,c,S) and isedge(b,c,S), ("not a triangle",n,S)
            for e in ((a,b),(a,c),(b,c)):
                assert e not in used, ("edge reused",n,S); used.add(e)
        Cs=set(C); assert len(Cs)==len(C) and all(isedge(u,v,S) for u,v in C), ("bad cover",n,S)
        nb=[set(v for v in range(n) if isedge(u,v,S) and (min(u,v),max(u,v)) not in Cs) for u in range(n)]
        for u in range(n):
            for v in nb[u]:
                if v>u: assert not (nb[u]&nb[v]), ("triangle survives",n,S)
        assert len(C)<=2*len(P), ("|C|>2|P|",n,S)
        tot+=1
    units=[u for u in range(1,n) if gcd(u,n)==1]
    for S in range(1,1<<h):
        ok=False
        for u in units:
            T=0
            for d in range(1,h+1):
                if (S>>(d-1))&1:
                    x=d*u%n; x=min(x,n-x); T|=1<<(x-1)
            if T in byn[n]: ok=True; break
        assert ok, ("not covered",n,S)
    print("n=%d: %d certificates valid, all %d connection sets covered"%(n,len(byn[n]),(1<<h)-1))
print("PYTHON CHECK OK: %d certificates"%tot)
