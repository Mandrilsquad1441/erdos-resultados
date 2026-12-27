#!/usr/bin/env python3
"""abel_ver.py — independent check of the certificates written by abel_gen.py.
For every line: rebuilds the group and the Cayley graph from the definition, checks that the connection
set is symmetric, has no 0, has the declared degree D, that k <= B(D), and that the colouring is a strong
edge colouring (two different edges with the same colour share no vertex and no edge joins them).
At the end checks coverage: for each group in the list, every choice of 3 pairs {s,-s} of non-involutions
(plus one involution for Z_2 x Z_10) appears exactly once.
Usage: python3 -I abel_ver.py cert_abel.txt"""
import sys
from math import comb

def bound(D): return 5 * D * D // 4 if D % 2 == 0 else (5 * D * D - 2 * D + 1) // 4

def dec(i, mods):
    out = []
    for m in mods:
        out.append(i % m); i //= m
    return tuple(out)

def enc(t, mods):
    i = 0
    for x, m in zip(reversed(t), reversed(mods)): i = i * m + x
    return i

def plus(i, j, mods): return enc(tuple((a + b) % m for a, b, m in zip(dec(i, mods), dec(j, mods), mods)), mods)

EXPECT = {(2, 8): (3, 0), (4, 4): (3, 0), (2, 2, 4): (3, 0), (2, 16): (3, 0), (4, 8): (3, 0), (2, 2, 8): (3, 0),
          (2, 4, 4): (3, 0), (2, 2, 2, 4): (3, 0), (2, 10): (3, 1)}
seen = {g: set() for g in EXPECT}
maxk = {}
for line in open(sys.argv[1]):
    f = [p.split() for p in line.split(";")]
    mods = tuple(map(int, f[0])); S = list(map(int, f[1])); D = int(f[2][0]); B = int(f[3][0]); k = int(f[4][0]); col = list(map(int, f[5]))
    assert mods in EXPECT
    N = 1
    for m in mods: N *= m
    assert all(0 < s < N for s in S) and len(set(S)) == len(S) == D and B == bound(D) and k <= B
    Sset = set(S)
    neg = {s: next(t for t in range(N) if plus(s, t, mods) == 0) for s in S}
    assert all(neg[s] in Sset for s in S)
    ninv = sum(1 for s in S if neg[s] == s); npairs = (D - ninv) // 2
    assert (npairs, ninv) == EXPECT[mods]
    adj = [[False] * N for _ in range(N)]
    for x in range(N):
        for s in S: adj[x][plus(x, s, mods)] = True
    assert all(adj[x][y] == adj[y][x] and not adj[x][x] for x in range(N) for y in range(N))
    E = [(a, b) for a in range(N) for b in range(a + 1, N) if adj[a][b]]
    assert len(E) == N * D // 2 == len(col) and all(0 <= c < k for c in col)
    cls = {}
    for e, c in zip(E, col): cls.setdefault(c, []).append(e)
    for c, L in cls.items():
        for i in range(len(L)):
            for j in range(i + 1, len(L)):
                (a, b), (x, y) = L[i], L[j]
                assert len({a, b, x, y}) == 4 and not (adj[a][x] or adj[a][y] or adj[b][x] or adj[b][y]), ("not strong", mods, S)
    key = frozenset(S)
    assert key not in seen[mods]
    seen[mods].add(key); maxk[mods] = max(maxk.get(mods, 0), k)
for mods, (kp, ji) in EXPECT.items():
    N = 1
    for m in mods: N *= m
    inv = sum(1 for x in range(1, N) if plus(x, x, mods) == 0)
    pairs = (N - 1 - inv) // 2
    want = comb(pairs, kp) * comb(inv, ji)
    assert len(seen[mods]) == want, (mods, len(seen[mods]), want)
    print("group %s (order %d): %d connection sets, all certified; max colours %d" % (" x ".join("Z_%d" % m for m in mods), N, want, maxk[mods]))
print("VERIFIED")
