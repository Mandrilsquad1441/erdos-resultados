#!/usr/bin/env python3
# verify1.py FILE : first line "N A M", then one arc "u v" per line (u -> v).
# Checks: oriented graph (no loops, no repeated arcs, no 2-cycles); exact independence number (must be <= A-1);
# largest transitive tournament (must be <= M-1).  Bitmask branch and bound; no symmetry is used.
import sys
sys.setrecursionlimit(10000)
f = open(sys.argv[1]); N, A, M = map(int, f.readline().split())
out = [0] * N; inn = [0] * N; arcs = 0
for line in f:
    if not line.strip(): continue
    u, v = map(int, line.split())
    assert 0 <= u < N and 0 <= v < N and u != v, "bad arc"
    assert not (out[u] >> v) & 1, "repeated arc"
    assert not (out[v] >> u) & 1, "2-cycle"
    out[u] |= 1 << v; inn[v] |= 1 << u; arcs += 1
adj = [out[v] | inn[v] for v in range(N)]
best = 0
def mis(cand, size):
    global best
    if size > best: best = size
    while cand:
        if size + bin(cand).count('1') <= best: return
        v = cand.bit_length() - 1
        cand &= ~(1 << v)
        mis(cand & ~adj[v], size + 1)
mis((1 << N) - 1, 0)
alpha = best
def tt(cand, size):          # longest chain v1 -> v2 -> ... with all forward arcs present
    b = size
    c = cand
    while c:
        v = c.bit_length() - 1
        c &= ~(1 << v)
        b = max(b, tt(cand & out[v], size + 1))
    return b
ttmax = tt((1 << N) - 1, 0)
ok = alpha <= A - 1 and ttmax <= M - 1
print("%s: N=%d arcs=%d alpha=%d (need <= %d) largest transitive tournament=%d (need <= %d) -> %s"
      % (sys.argv[1], N, arcs, alpha, A - 1, ttmax, M - 1, "OK" if ok else "FAIL"))
sys.exit(0 if ok else 1)
