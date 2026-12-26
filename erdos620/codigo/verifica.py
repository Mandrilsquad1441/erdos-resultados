#!/usr/bin/env python3
# Independent checker for Erdos #620 witnesses (written separately from the C search programs).
# For each graph in the witness file: (1) no K4; (2) no triangle-free induced set of size t+1; (3) a triangle-free set of size t exists.
# Witness file format, one graph per line:   name n t  u-v u-v ...
# Method: explicit adjacency sets; search over vertices in decreasing-degree order; a vertex v may join S iff
# no two neighbours of v inside S are adjacent.  For small graphs an additional literal check over all subsets.
import sys, itertools, time
sys.setrecursionlimit(10000)
def load(fn):
    out=[]
    for line in open(fn):
        p=line.split()
        if not p or p[0].startswith('#'): continue
        name,n,t=p[0],int(p[1]),int(p[2]); E=[tuple(map(int,e.split('-'))) for e in p[3:]]
        out.append((name,n,t,E))
    return out
def check(name,n,t,E,literal_limit=6_000_000):
    assert all(0<=a<n and 0<=b<n and a!=b for a,b in E) and len({frozenset(e) for e in E})==len(E)
    N=[set() for _ in range(n)]
    for a,b in E: N[a].add(b); N[b].add(a)
    # (1) K4-free: for every edge ab, the common neighbourhood must be independent
    for a,b in E:
        C=N[a]&N[b]
        for c in C:
            if N[c]&C: return "FAIL: K4 on %s"%str((a,b,c,min(N[c]&C)))
    order=sorted(range(n),key=lambda v:(-len(N[v]),v))
    best=[0,None]; nodes=[0]
    def tf_ok(S,v):
        A=N[v]&S
        for a in A:
            if N[a]&A: return False
        return True
    def search(i,S,target):
        nodes[0]+=1
        if len(S)>=target: best[0]=len(S); best[1]=set(S); return True
        if len(S)+(n-i)<target: return False
        v=order[i]
        if tf_ok(S,v):
            S.add(v)
            if search(i+1,S,target): return True
            S.discard(v)
        return search(i+1,S,target)
    t0=time.time()
    if search(0,set(),t+1): return "FAIL: triangle-free set of size %d: %s"%(t+1,sorted(best[1]))
    n1=nodes[0]
    if not search(0,set(),t): return "FAIL?: no triangle-free set of size %d (alpha_tri<%d)"%(t,t)
    W=sorted(best[1])
    # re-check the size-t witness literally
    for a,b,c in itertools.combinations(W,3):
        assert not (b in N[a] and c in N[a] and c in N[b])
    lit=""
    import math
    if math.comb(n,t+1)<=literal_limit:
        # literal check: every (t+1)-subset contains a triangle (bitmask arithmetic, no search tree)
        NB=[sum(1<<j for j in N[i]) for i in range(n)]
        for S in itertools.combinations(range(n),t+1):
            m=0
            for x in S: m|=1<<x
            ok=False
            for a in S:
                r=NB[a]&m
                if r:
                    for b in S:
                        if b>a and (r>>b)&1 and (NB[b]&r): ok=True; break
                    if ok: break
            if not ok: return "FAIL (literal): %s"%str(S)
        for S in itertools.combinations(range(n),4):
            if all(b in N[a] for a,b in itertools.combinations(S,2)): return "FAIL (literal K4)"
        lit=" [also literal check of all C(%d,%d) subsets and all 4-sets]"%(n,t+1)
    degs=sorted(len(x) for x in N)
    return "OK  n=%d edges=%d deg=%d..%d  K4-free, alpha_tri = %d (no triangle-free %d-set; nodes=%d, %.1fs)%s"%(n,len(E),degs[0],degs[-1],t,t+1,n1,time.time()-t0,lit)
if __name__=='__main__':
    bad=0
    for name,n,t,E in load(sys.argv[1]):
        r=check(name,n,t,E); print(name,r,flush=True); bad+=not r.startswith('OK')
    print("ALL OK" if not bad else "%d FAILURES"%bad)
