# Independent checker (written separately from the C programs).
# usage: python3 -I verify_py.py witness.txt t
#   witness.txt: first line "N M", then M lines "i j" (0-based), the graph itself.
# Checks: (1) simple graph; (2) no C4: every pair of vertices has at most one common neighbour;
# (3) no independent set of size t+1 (branching on a vertex of maximum degree, bound alpha <= |P| - |matching|);
# (4) exhibits an independent set of size t (so alpha = t exactly).
import sys
sys.setrecursionlimit(10000)
f=open(sys.argv[1]); N,M=map(int,f.readline().split()); t=int(sys.argv[2])
nb=[0]*N; edges=set()
for _ in range(M):
    a,b=map(int,f.readline().split())
    assert a!=b and 0<=a<N and 0<=b<N and (min(a,b),max(a,b)) not in edges
    edges.add((min(a,b),max(a,b))); nb[a]|=1<<b; nb[b]|=1<<a
# (2) C4-freeness: a 4-cycle exists iff two distinct vertices have >= 2 common neighbours
for u in range(N):
    for v in range(u+1,N):
        assert bin(nb[u]&nb[v]).count('1')<=1, ('C4 through',u,v)
def matching_bound(P):
    # greedy maximal matching inside P
    rest=P; m=0
    while rest:
        v=(rest&-rest).bit_length()-1; rest&=~(1<<v)
        c=nb[v]&rest
        if c:
            u=(c&-c).bit_length()-1; rest&=~(1<<u); m+=1
    return bin(P).count('1')-m
nodes=0
def exists(P,k):
    """is there an independent set of size >= k inside vertex set P?"""
    global nodes; nodes+=1
    if k<=0: return True
    if bin(P).count('1')<k: return False
    if matching_bound(P)<k: return False
    # take isolated vertices of G[P] for free
    best=-1; bd=-1; Q=P
    while Q:
        v=(Q&-Q).bit_length()-1; Q&=~(1<<v)
        d=bin(nb[v]&P).count('1')
        if d==0: return exists(P&~(1<<v),k-1)
        if d>bd: bd=d; best=v
    v=best
    # either v is in the set (drop its neighbours) or it is not
    if exists(P&~(1<<v)&~nb[v],k-1): return True
    return exists(P&~(1<<v),k)
ALL=(1<<N)-1
no_t1 = not exists(ALL,t+1); n1=nodes; nodes=0
has_t = exists(ALL,t)
print(f"N={N} M={M} C4-free=yes  no independent {t+1}-set: {no_t1} (nodes {n1})  independent {t}-set exists: {has_t}")
assert no_t1
