#!/usr/bin/env python3
"""Program C (literal brute force, written separately from A and B).
G_m is given as an explicit edge list built from the textual description; every one of the 2^n
two-colourings is tried (no symmetry, no twins, no Gray code).  m = 2 (n = 12) and m = 3 (n = 17)."""
import sys
def graph(m):
    V = [('A',i,j) for i in range(5) for j in range(m)] + ['x','y']
    idx = {v:k for k,v in enumerate(V)}
    E = set()
    for i in range(5):
        for j in range(m):
            for k in range(m):
                E.add(frozenset((idx[('A',i,j)], idx[('A',(i+1)%5,k)])))
    a1, a4 = idx[('A',1,0)], idx[('A',4,0)]
    E.add(frozenset((idx['x'],a1))); E.add(frozenset((idx['x'],a4))); E.add(frozenset((idx['x'],idx['y'])))
    for j in range(1,m):
        E.add(frozenset((idx['y'],idx[('A',1,j)]))); E.add(frozenset((idx['y'],idx[('A',4,j)])))
    return len(V), [tuple(sorted(e)) for e in E]
for m in (2,3):
    n,E = graph(m)
    nb = [set() for _ in range(n)]
    for u,v in E: nb[u].add(v); nb[v].add(u)
    assert all(not (nb[u] & nb[v]) for u,v in E)          # triangle-free
    best = min(sum(1 for u,v in E if (c>>u)&1 == (c>>v)&1) for c in range(1<<n))
    print("m=%d n=%d edges=%d D2=%d m^2+1=%d" % (m,n,len(E),best,m*m+1)); sys.stdout.flush()
    assert best == m*m+1
