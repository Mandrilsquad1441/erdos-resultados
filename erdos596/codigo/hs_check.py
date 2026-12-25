#!/usr/bin/env python3
"""Builds the Hoffman-Singleton graph (Robertson's pentagons/pentagrams construction), checks it is
7-regular with no triangle and no 4-cycle, then deletes a closed neighbourhood N[v] and checks that
the remaining graph H42 has 42 vertices, is 6-regular, connected, with no triangle and no 4-cycle.
Theorem C (r = 4: 6-regular, triangle-free, 4 does not divide 42) then gives: every 4-colouring of
E(H42) contains a monochromatic P4.  Also Theorem B applies to HS itself (min degree 7 >= 5, 175 > 150).
Finally prints H42 as an edge list."""
import itertools, sys
V=[('P',h,j) for h in range(5) for j in range(5)]+[('Q',i,j) for i in range(5) for j in range(5)]
idx={v:k for k,v in enumerate(V)}; n=len(V); nb=[set() for _ in range(n)]
def add(a,b): nb[idx[a]].add(idx[b]); nb[idx[b]].add(idx[a])
for h in range(5):
    for j in range(5):
        add(('P',h,j),('P',h,(j+1)%5))      # pentagons
        add(('Q',h,j),('Q',h,(j+2)%5))      # pentagrams
for h in range(5):
    for i in range(5):
        for j in range(5):
            add(('P',h,j),('Q',i,(h*i+j)%5))
def check(nb,verts,d):
    for u in verts:
        assert len(nb[u])==d,(u,len(nb[u]))
        assert u not in nb[u]
    for u,v in itertools.combinations(verts,2):
        c=len(nb[u]&nb[v])
        assert c<=1                       # no C4
        if v in nb[u]: assert c==0        # no triangle
    seen={verts[0]}; st=[verts[0]]
    while st:
        x=st.pop()
        for y in nb[x]:
            if y not in seen: seen.add(y); st.append(y)
    assert len(seen)==len(verts)
check(nb,list(range(n)),7)
m=sum(len(x) for x in nb)//2
print("Hoffman-Singleton: n=%d m=%d 7-regular, triangle-free, C4-free, connected: OK"%(n,m))
for v in range(n):                       # every choice of v (the graph is vertex-transitive, but we check all)
    dele={v}|nb[v]; keep=[u for u in range(n) if u not in dele]
    nb2={u:nb[u]-dele for u in keep}
    check(nb2,keep,6)
    assert len(keep)==42
print("HS - N[v] for all 50 choices of v: 42 vertices, 126 edges, 6-regular, triangle-free, C4-free, connected: OK")
print("42 mod 4 =",42%4,"=> Theorem C with r=4 applies")
dele={0}|nb[0]; keep=[u for u in range(n) if u not in dele]; ren={u:k for k,u in enumerate(keep)}
E=sorted((ren[u],ren[w]) for u in keep for w in nb[u]-dele if u<w)
print("H42 edges:",' '.join("%d-%d"%e for e in E))
