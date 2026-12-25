#!/usr/bin/env python3
# Literal checker: reads "n m" + m edge lines (lines starting with # ignored).
# Checks: simple graph, max degree <= D, and for EVERY pair of distinct edges e,f
# min over endpoints dist(x,y) <= t-1, by plain BFS from every vertex. Usage: check_bfs.py file D t
import sys
from collections import deque
from itertools import combinations
def main():
    fn, D, t = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    rows = [l.split() for l in open(fn) if l.strip() and not l.startswith('#')]
    n, m = int(rows[0][0]), int(rows[0][1])
    edges = [(int(a), int(b)) for a, b in rows[1:]]
    assert len(edges) == m, "edge count mismatch"
    seen = set(); adj = [[] for _ in range(n)]
    for a, b in edges:
        assert 0 <= a < n and 0 <= b < n and a != b, "loop or range"
        key = (min(a, b), max(a, b)); assert key not in seen, "multi-edge"; seen.add(key)
        adj[a].append(b); adj[b].append(a)
    maxdeg = max(len(x) for x in adj); assert maxdeg <= D, "degree"
    INF = 10**9; dist = []
    for s in range(n):
        dd = [INF]*n; dd[s] = 0; q = deque([s])
        while q:
            u = q.popleft()
            for v in adj[u]:
                if dd[v] == INF: dd[v] = dd[u]+1; q.append(v)
        dist.append(dd)
    hist = {}; worst = 0
    for (a, b), (c, e) in combinations(edges, 2):
        dm = min(dist[a][c], dist[a][e], dist[b][c], dist[b][e])
        hist[dm] = hist.get(dm, 0)+1
        if dm > worst: worst = dm
    degs = {}
    for x in adj: degs[len(x)] = degs.get(len(x), 0)+1
    ok = worst <= t-1
    print(f"{'OK' if ok else 'FAIL'} n={n} edges={m} maxdeg={maxdeg} degseq={sorted(degs.items())} max_min_endpoint_dist={worst} (need <= {t-1}) hist={sorted(hist.items())}")
    if ok: print(f"=> h_{t}({D}) >= {m+1}")
    sys.exit(0 if ok else 1)
main()
