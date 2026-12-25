#!/usr/bin/env python3
# brute.py FILE : literal check from the definition (only for small graphs).
# Every A-subset of vertices must contain an arc; no ordered triple (x,y,z) with x->y, y->z, x->z (for M=3);
# for general M every M-subset must fail to be a transitive tournament.
import sys
from itertools import combinations, permutations
f = open(sys.argv[1]); N, A, M = map(int, f.readline().split())
arc = set()
for line in f:
    if line.strip():
        u, v = map(int, line.split()); assert u != v and (u, v) not in arc and (v, u) not in arc; arc.add((u, v))
nb = [[(u, v) in arc or (v, u) in arc for v in range(N)] for u in range(N)]
bad_ind = 0
for c in combinations(range(N), A):
    if not any(nb[a][b] for a, b in combinations(c, 2)): bad_ind += 1
bad_tt = 0
for c in combinations(range(N), M):
    if all(nb[a][b] for a, b in combinations(c, 2)):
        # tournament on c: transitive iff out-degrees inside c are all different
        deg = sorted(sum((a, b) in arc for b in c if b != a) for a in c)
        if deg == list(range(M)): bad_tt += 1
print("%s: N=%d independent %d-sets=%d transitive %d-tournaments=%d -> %s" % (sys.argv[1], N, A, bad_ind, M, bad_tt, "OK" if bad_ind == 0 and bad_tt == 0 else "FAIL"))
