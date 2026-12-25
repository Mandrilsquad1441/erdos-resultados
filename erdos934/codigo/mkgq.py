#!/usr/bin/env python3
# W(q) (q prime) point-line incidence graph, optionally plus j edge-disjoint perfect matchings of non-incident (point,line) pairs.
# usage: mkgq.py q j   -> "n m" + edges; points 0..N-1, lines N..2N-1
import sys, itertools
q=int(sys.argv[1]); j=int(sys.argv[2])
def norm(v):
    for x in v:
        if x: 
            inv=pow(x,q-2,q); return tuple((y*inv)%q for y in v)
pts=sorted({norm(v) for v in itertools.product(range(q),repeat=4) if any(v)})
pid={p:i for i,p in enumerate(pts)}
def B(x,y): return (x[0]*y[1]-x[1]*y[0]+x[2]*y[3]-x[3]*y[2])%q
lines=set()
for a in pts:
    for b in pts:
        if a<b and B(a,b)==0:
            L=frozenset(pid[norm(tuple((s*a[i]+t*b[i])%q for i in range(4)))] for s in range(q) for t in range(q) if (s,t)!=(0,0))
            lines.add(L)
lines=sorted(sorted(L) for L in lines); N=len(pts); assert len(lines)==N and all(len(L)==q+1 for L in lines)
inc=[set() for _ in range(N)]   # inc[line] = points
for li,L in enumerate(lines): inc[li]=set(L)
edges=[(p,N+li) for li,L in enumerate(lines) for p in L]
used=[set(inc[li]) for li in range(N)]
for _ in range(j):
    match=[-1]*N  # match[point]=line
    def aug(li,seen):
        for p in range(N):
            # deterministic order rotated by line index to spread
            pp=(p+7*li+3)%N
            if pp in used[li] or pp in seen: continue
            seen.add(pp)
            if match[pp]<0 or aug(match[pp],seen): match[pp]=li; return True
        return False
    sys.setrecursionlimit(10000)
    for li in range(N): assert aug(li,set())
    for p in range(N): edges.append((p,N+match[p])); used[match[p]].add(p)
print(2*N,len(edges))
for a,b in edges: print(a,b)
print("# W(%d) incidence graph plus %d matching(s) of non-incident point-line pairs"%(q,j))
