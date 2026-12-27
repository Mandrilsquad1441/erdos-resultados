#!/usr/bin/env python3
"""Build the Ma-Zhao/vltanh class construction for given class sizes and number E of red Y1Q pairs
(spread evenly), and verify by brute force: |H| and that every 5-set contains a triple of H.
Usage: python3 mz_verify.py X1 X2 X3 Y1 P Q S Y2 Z2 Y3 Z3 E
"""
import sys
from itertools import combinations

names = ["X1", "X2", "X3", "Y1", "P", "Q", "S", "Y2", "Z2", "Y3", "Z3"]
sz = [int(a) for a in sys.argv[1:12]]
E = int(sys.argv[12])
cls = []
for c, s in enumerate(sz):
    cls += [c] * s
n = len(cls)
inside = {0, 1, 2, 3, 5, 6, 7, 9}
red_pairs = set()
def rp(a, b):
    red_pairs.add((a, b)); red_pairs.add((b, a))
rp(0, 1); rp(0, 2); rp(1, 2)
rp(0, 3); rp(1, 7); rp(2, 9)
for i in (4, 5, 6):
    rp(1, i); rp(2, i)
rp(0, 8); rp(2, 8); rp(0, 10); rp(1, 10)
for i in (4, 5, 6):
    for j in (7, 8, 9, 10):
        rp(i, j)
rp(4, 5); rp(4, 6)
rp(7, 10); rp(8, 9); rp(7, 8); rp(9, 10)
A = [[0] * n for _ in range(n)]
for u in range(n):
    for v in range(n):
        if u == v:
            continue
        cu, cv = cls[u], cls[v]
        if cu == cv:
            A[u][v] = 1 if cu in inside else 0
        elif (cu, cv) in red_pairs:
            A[u][v] = 1
Y1 = [v for v in range(n) if cls[v] == 3]
Q = [v for v in range(n) if cls[v] == 5]
# E red Y1Q pairs spread evenly: pair (i,j) red iff (i + j*len(Y1)) ... use round-robin diagonal fill
if E:
    y, q = len(Y1), len(Q)
    cells = []
    for k in range(y * q):
        i = k % y
        j = (k // y + k % y) % q
        cells.append((i, j))
    used = set()
    cnt = 0
    for (i, j) in cells:
        if cnt == E:
            break
        if (i, j) in used:
            continue
        used.add((i, j))
        A[Y1[i]][Q[j]] = A[Q[j]][Y1[i]] = 1
        cnt += 1
    assert cnt == E
deg = [sum(r) for r in A]
H = set()
for a, b, c in combinations(range(n), 3):
    e = A[a][b] + A[a][c] + A[b][c]
    if e in (0, 3) and sorted((cls[a], cls[b], cls[c])) != [0, 1, 2]:
        H.add((a, b, c))
bad = 0
for S5 in combinations(range(n), 5):
    if not any(t in H for t in combinations(S5, 3)):
        bad += 1
print("n=%d |H|=%d bad5sets=%d degrees=%s" % (n, len(H), bad, sorted(deg)))
