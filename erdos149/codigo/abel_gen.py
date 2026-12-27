#!/usr/bin/env python3
"""abel_gen.py — strong edge colourings for the Cayley graphs of the non-cyclic abelian groups that the
proof of Theorem A leaves to a finite check:
   degree 6, three pairs {s,-s} of non-involutions, groups of order 16 and 32;
   degree 7, three such pairs plus one involution, the group Z_2 x Z_10.
(All connection sets are treated, generating or not.)  Output, one line per connection set:
   moduli ; elements of the connection set (indices) ; D ; B ; k ; colours of the edges in canonical order
Elements are indexed in mixed radix: (x_1,...,x_r) -> x_1 + m_1*(x_2 + m_2*(...)).
Canonical edge order: pairs (a,b), a<b, adjacent, in lexicographic order.
Usage: python3 -I abel_gen.py > cert_abel.txt"""
import sys, random
from itertools import combinations, product

def group(mods):
    els = list(product(*[range(m) for m in reversed(mods)]))
    els = [tuple(reversed(e)) for e in els]          # first coordinate fastest
    idx = {e: i for i, e in enumerate(els)}
    N = len(els)
    add = [[idx[tuple((a + b) % m for a, b, m in zip(els[i], els[j], mods))] for j in range(N)] for i in range(N)]
    neg = [idx[tuple((-a) % m for a, m in zip(els[i], mods))] for i in range(N)]
    return N, add, neg

def colour(N, add, Shat, B, rng):
    adj = [set(add[x][s] for s in Shat) for x in range(N)]
    E = [(a, b) for a in range(N) for b in range(a + 1, N) if b in adj[a]]
    m = len(E)
    nb = [[] for _ in range(m)]
    for i in range(m):
        a, b = E[i]
        for j in range(i + 1, m):
            c, d = E[j]
            if a == c or a == d or b == c or b == d or c in adj[a] or d in adj[a] or c in adj[b] or d in adj[b]:
                nb[i].append(j); nb[j].append(i)
    best = None
    for t in range(200):
        col = [-1] * m; sat = [set() for _ in range(m)]
        for _ in range(m):
            v = max((e for e in range(m) if col[e] < 0), key=lambda e: (len(sat[e]), len(nb[e]), rng.random() if t else 0))
            c = 0
            while c in sat[v]: c += 1
            col[v] = c
            for w in nb[v]: sat[w].add(c)
        k = max(col) + 1
        if best is None or k < best[0]: best = (k, col)
        if k <= B: break
    return best

def main():
    rng = random.Random(149)
    jobs = [((2, 8), 3, 0), ((4, 4), 3, 0), ((2, 2, 4), 3, 0),
            ((2, 16), 3, 0), ((4, 8), 3, 0), ((2, 2, 8), 3, 0), ((2, 4, 4), 3, 0), ((2, 2, 2, 4), 3, 0),
            ((2, 10), 3, 1)]
    for mods, k, j in jobs:
        N, add, neg = group(mods)
        inv = [x for x in range(1, N) if neg[x] == x]
        pairs = sorted(set((min(x, neg[x]), max(x, neg[x])) for x in range(1, N) if neg[x] != x))
        cnt = 0; worst = 0
        for P in combinations(pairs, k):
            for I in combinations(inv, j):
                Shat = sorted(set(x for p in P for x in p) | set(I))
                D = len(Shat); B = 5 * D * D // 4 if D % 2 == 0 else (5 * D * D - 2 * D + 1) // 4
                kk, col = colour(N, add, Shat, B, rng)
                if kk > B:
                    print("FAIL", mods, Shat, kk); sys.exit(1)
                print("%s ; %s ; %d ; %d ; %d ; %s" % (" ".join(map(str, mods)), " ".join(map(str, Shat)), D, B, kk, " ".join(map(str, col))))
                cnt += 1; worst = max(worst, kk)
        sys.stderr.write("group %s: %d connection sets, max colours used %d\n" % ("x".join(map(str, mods)), cnt, worst))

main()
