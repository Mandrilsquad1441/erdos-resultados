#!/usr/bin/env python3
"""Independent check that the Robertson graph (the (4,5)-cage, 19 vertices, 38 edges) has no edge
colouring with 3 colours in which every colour class is P4-free.

For a 4-regular graph G of girth >= 5 with n vertices (so m = 2n) the write-up proves (Lemma 3):
  such a colouring exists  <=>  there is a proper vertex colouring f: V -> {0,1,2} such that, for each
  pair of colours i<j, every connected component of the bipartite graph G[f^-1(i), f^-1(j)] has exactly
  as many edges as vertices (is unicyclic).
This program reads the graph6 string, re-verifies 4-regularity, girth >= 5 and connectivity, enumerates
ALL proper 3-colourings (first vertex fixed to colour 0, second forced to differ) and tests the condition.
It shares no code with ram.c / ram2.c.
"""
import sys
def g6(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for c in s[1:]:
        v=ord(c)-63; bits+=[(v>>i)&1 for i in range(5,-1,-1)]
    E=[];k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: E.append((i,j))
            k+=1
    return n,E
n,E=g6(open(sys.argv[1]).readline())
nb=[set() for _ in range(n)]
for u,v in E: nb[u].add(v); nb[v].add(u)
assert n==19 and len(E)==38 and all(len(x)==4 for x in nb)
for u in range(n):
    for v in range(u+1,n):
        assert len(nb[u]&nb[v])<=1                      # no C4
        if v in nb[u]: assert not (nb[u]&nb[v])         # no triangle
seen={0}; st=[0]
while st:
    u=st.pop()
    for v in nb[u]:
        if v not in seen: seen.add(v); st.append(v)
assert len(seen)==n
# BFS order so that each vertex has an earlier neighbour
order=[0]; inq={0}
for u in order:
    for v in sorted(nb[u]):
        if v not in inq: inq.add(v); order.append(v)
f=[-1]*n; count=0; good=0
def unicyclic_all(f):
    for i in range(3):
        for j in range(i+1,3):
            X=[v for v in range(n) if f[v] in (i,j)]; comp={}
            for s in X:
                if s in comp: continue
                comp[s]=s; st=[s]; vs=0; es=0
                while st:
                    u=st.pop(); vs+=1
                    for w in nb[u]:
                        if f[w] in (i,j) and f[w]!=f[u]:
                            es+=1
                            if w not in comp: comp[w]=s; st.append(w)
                if es//2!=vs: return False
    return True
def rec(k):
    global count,good
    if k==n:
        count+=1
        if unicyclic_all(f): good+=1
        return
    v=order[k]
    for c in range(3):
        if k==0 and c!=0: continue
        if all(f[w]!=c for w in nb[v]):
            f[v]=c; rec(k+1); f[v]=-1
rec(0)
print("proper 3-colourings with f(v0)=0:",count," satisfying the unicyclic condition:",good)
print("Robertson graph is 3-colour Ramsey for P4" if good==0 else "NOT Ramsey")
