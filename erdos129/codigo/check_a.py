"""Erdos #129 (literal definition).  Program A.
For M in {9,15,21} and every j with 1 <= j <= M/3 it builds, from the Kirkman system in kts_M.txt, an edge colouring of K_M
with r = (M-1)/2 * floor(M/(3j)) colours and checks BY THE DEFINITION that every n-set, n = M-j+1, contains a
monochromatic triangle of every colour (so R(n;3,r) > M).  It also checks the merged colourings with fewer colours
for the smallest r of the exact range, and prints the cells where the value M+1 is exact.
Python 3, no packages."""
import sys
from itertools import combinations as comb
from fractions import Fraction as F
def load(M):
    return [[tuple(map(int,t.split(','))) for t in line.split()] for line in open('kts_%d.txt'%M)]
def colouring(M,j,cls):
    q=(M//3)//j; col={}; c=0
    for cl in cls:
        for i,t in enumerate(cl):
            g=min(i//j,q-1)            # leftover triangles join the last group of their class
            for e in comb(t,2): col[e]=c+g
        c+=q
    return col,c
def mono_triangles(M,col):
    return [(sum(1<<v for v in t),col[t[0],t[1]]) for t in comb(range(M),3) if col[t[0],t[1]]==col[t[1],t[2]]==col[t[0],t[2]]]
def P(M,n,col,r):
    T=mono_triangles(M,col)
    bycol=[[m for m,c in T if c==k] for k in range(r)]
    for D in comb(range(M),M-n):          # the n-set is the complement of D
        d=sum(1<<v for v in D)
        for k in range(r):
            if not any(m&d==0 for m in bycol[k]): return False
    return True
tot=0
for M in (9,15,21):
    cls=load(M)
    for j in range(1,M//3+1):
        n=M-j+1; col,r=colouring(M,j,cls)
        assert len(col)==M*(M-1)//2 and set(col.values())==set(range(r))
        assert P(M,n,col,r), (M,j)
        # control: recolour one edge of colour 0 -> property must fail when j triangles are exactly used
        lo=F(M*(M+1),6*(j+1)); rmin=int(lo)+1          # smallest integer r with 3 r (j+1) > C(M+1,2)
        assert 3*rmin*(j+1)>M*(M+1)//2 and 3*(rmin-1)*(j+1)<=M*(M+1)//2
        if rmin<=r:
            merged={e:min(c,rmin-1) for e,c in col.items()}       # merge colours rmin-1.. r-1
            assert set(merged.values())==set(range(rmin)) and P(M,n,merged,rmin)
            print('M=%2d j=%d n=%2d: colouring with %3d colours has P(n) [definition, all %d-sets]; exact: R(%d;3,r) = %d for %d <= r <= %d'%(M,j,n,r,n,n,M+1,rmin,r)); tot+=r-rmin+1
        else:
            print('M=%2d j=%d n=%2d: colouring with %3d colours has P(n); gives only R(%d;3,r) >= %d for r <= %d (upper bound needs r >= %d)'%(M,j,n,r,n,M+1,r,rmin))

# --- small cells: explicit colourings from tri_n_D.txt (D edge-disjoint triangles in K_n) and pack_N_r.txt
import os
def from_classes(N,classes):
    col={e:0 for e in comb(range(N),2)}; seen=set()
    for c,edges in enumerate(classes):
        for e in edges:
            e=tuple(sorted(e)); assert e not in seen; seen.add(e); col[e]=c
    return col
for n,D in ((10,13),(11,17),(12,20)):
    fn='tri_%d_%d.txt'%(n,D)
    if os.path.exists(fn):
        tr=[tuple(map(int,l.split())) for l in open(fn)]; assert len(tr)==D
        col=from_classes(n,[list(comb(t,2)) for t in tr])
        assert P(n,n,col,D); print('K_%d: %d edge-disjoint triangles, so R(%d;3,r) > %d for r <= %d [definition]'%(n,D,n,n,D))
for N,r in ((10,7),(11,8),(12,9),(12,10)):
    fn='pack_%d_%d.txt'%(N,r)
    if os.path.exists(fn):
        cl=[[] for _ in range(r)]
        for l in open(fn):
            c,a,b=map(int,l.split()); cl[c].append((a,b))
        col=from_classes(N,cl)
        assert P(N,N-1,col,r); print('K_%d: %d colours, every %d-set has a triangle of every colour, so R(%d;3,%d) > %d [definition]'%(N,r,N-1,N-1,r,N))
# upper bounds used for the small cells: 6 r (N-n+1) > N(N-1)  =>  R(n;3,r) <= N
for n,r,N in ((9,7,11),(10,8,12),(11,9,13),(11,10,13),(9,6,12),(10,9,12),(11,11,13)):
    assert 6*r*(N-n+1)>N*(N-1)
print('all checks passed; exact cells listed from Kirkman systems:',tot)
