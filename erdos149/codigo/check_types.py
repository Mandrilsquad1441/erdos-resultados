#!/usr/bin/env python3
"""check_types.py — tests of the 'one palette per edge type' lemma used for Erdős #149 on circulants.
For Circ(n,S) with D in {4,5,6,7}:
 (1) [definition check] the conflict relation between two edges of the same type s, computed from the
     definition of strong edge colouring, equals 'difference in T_s \\ {0}', T_s = A + {0,s,-s} (A = S u -S u {0});
     for the type u = n/2 it equals adjacency in Cay(Z_{n/2}, image of S u -S minus u).
 (2) [colouring check] colours each H_s properly (DSATUR, then exact backtracking with the palette size of the proof), assembles the strong edge colouring
     (type, colour) and verifies it from the definition; reports sum of palette sizes versus the target
     20 / 28 / 45 / 60, and the orders n' of the exceptions predicted by the proof.
Usage: python3 -I check_types.py NMAX [random_samples] [NRAND]"""
import sys, random
from itertools import combinations
from math import gcd
from functools import reduce

TARGET = {4: 20, 5: 28, 6: 45, 7: 60}
PER = {4: 10, 5: 12, 6: 15, 7: 18}       # palette per non-involution type
PERU = {5: 4, 7: 6}                      # palette for the involution type
EXC = {4: {11}, 5: {10, 13, 14, 26}, 6: {16, 17}, 7: {14, 19, 20, 38}}
LEMMAK = [0]

def dsatur(N, nbr, tries=1, rng=None):
    best = None
    for t in range(tries):
        col = [-1] * N; sat = [set() for _ in range(N)]
        for _ in range(N):
            bv = max((v for v in range(N) if col[v] < 0),
                     key=lambda v: (len(sat[v]), len(nbr[v]), rng.random() if (rng and t) else 0))
            c = 0
            while c in sat[bv]: c += 1
            col[bv] = c
            for w in nbr[bv]: sat[w].add(c)
        k = max(col) + 1
        if best is None or k < best[0]: best = (k, col)
    return best

def kcolour(N, nbr, k, limit=2000000):
    """exact decision: proper colouring with k colours (backtracking, most-saturated first). returns colouring or None"""
    col = [-1] * N
    nb = [set(x) for x in nbr]
    cnt = [0]
    def rec(used):
        cnt[0] += 1
        if cnt[0] > limit: raise RuntimeError("limit")
        bv = -1; bs = -1; bfree = None
        for v in range(N):
            if col[v] < 0:
                cs = {col[u] for u in nb[v] if col[u] >= 0}
                if len(cs) > bs: bv, bs, bfree = v, len(cs), cs
        if bv < 0: return True
        for c in range(min(used + 1, k)):
            if c not in bfree:
                col[bv] = c
                if rec(max(used, c + 1)): return True
                col[bv] = -1
        return False
    return col if rec(0) else None

def best_colouring(N, nbr, want, tries, rng):
    k, col = dsatur(N, nbr, tries, rng)
    if k > want:
        c2 = kcolour(N, nbr, want)
        if c2 is not None: return want, c2
    return k, col

def cayley(N, C):
    return [[(x + c) % N for c in C] for x in range(N)]

def analyse(n, S, rng, defcheck=True, tries=2):
    """S: set of distances in 1..n//2. returns (D, n', sum of palettes, list of (type, d_s, k_s))"""
    Shat = set()
    for d in S: Shat.add(d % n); Shat.add((-d) % n)
    D = len(Shat); A = Shat | {0}
    g = reduce(gcd, list(S) + [n]); n1 = n // g
    adj = [set((x + a) % n for a in Shat) for x in range(n)]
    colouring = {}
    info = []; total = 0
    for s in sorted(S):
        if 2 * s != n:
            T = set((a + e) % n for a in A for e in (0, s, -s)) - {0}
            assert len(T) <= 3 * D - 2
            nbr = cayley(n, sorted(T))
            k, col = best_colouring(n, nbr, PER[D], tries, rng)
            for x in range(n): colouring[(x, (x + s) % n)] = (s, col[x])
            if defcheck:
                for x in range(1, n):   # edge at 0 versus edge at x, same type
                    e = (0, s); f = (x, (x + s) % n)
                    conf = len({0, s, x, (x + s) % n}) < 4 or any(q in adj[p] for p in e for q in f)
                    assert conf == (x in T), (n, S, s, x)
            info.append((s, len(T), k)); total += k
            # Lemma K check: a clique of size d = |T| through 0 (d-1 of the d neighbours pairwise adjacent, or all d)
            Tl = sorted(T); d = len(Tl)
            if d >= 3:
                bad = [sum(1 for y in Tl if y != x and (y - x) % n not in T) for x in Tl]
                tot = sum(bad) // 2
                hasKd = (tot == 0) or any(tot - bad[i] == 0 for i in range(d))
                if hasKd:
                    LEMMAK[0] += 1
                    Tz = T | {0}
                    subgroup = all((x + y) % n in Tz for x in Tz for y in Tz)
                    if not subgroup:
                        # must be (Q minus 0) plus an involution outside the subgroup Q, |Q| = d
                        assert n % 2 == 0 and (n // 2) in T, ("Lemma K fails", n, S, s)
                        Q = Tz - {n // 2}
                        assert all((x + y) % n in Q for x in Q for y in Q) and len(Q) == d and d % 2 == 1, ("Lemma K fails", n, S, s)
        else:
            h = n // 2
            C = set(a % h for a in Shat if a != s)
            assert 0 not in C and len(C) <= D - 1
            nbr = cayley(h, sorted(C))
            k, col = best_colouring(h, nbr, PERU[D], tries, rng)
            for x in range(h): colouring[(x, x + h)] = (s, col[x])
            if defcheck:
                for x in range(1, h):
                    e = (0, h); f = (x, x + h)
                    conf = any(q in adj[p] for p in e for q in f)
                    assert conf == (x in C), (n, S, s, x)
            info.append((s, len(C), k)); total += k
    # verify the assembled colouring from the definition
    E = list(colouring)
    assert len(E) == n * D // 2
    byc = {}
    for e in E: byc.setdefault(colouring[e], []).append(e)
    for c, L in byc.items():
        for e, f in combinations(L, 2):
            assert len(set(e) | set(f)) == 4 and not any(q in adj[p] for p in e for q in f), ("bad", n, S, c)
    return D, n1, total, info

def main():
    NMAX = int(sys.argv[1]); nrand = int(sys.argv[2]) if len(sys.argv) > 2 else 0
    NR = int(sys.argv[3]) if len(sys.argv) > 3 else 400
    rng = random.Random(149)
    stats = {D: [0, 0, 0] for D in TARGET}   # graphs, max total outside exceptions, exceptions seen
    over = []
    excseen = {D: set() for D in TARGET}
    def handle(n, S, defcheck):
        D, n1, total, info = analyse(n, S, rng, defcheck)
        stats[D][0] += 1
        if n1 in EXC[D]:
            stats[D][2] += 1
            if total > TARGET[D]: excseen[D].add(n1)
        else:
            stats[D][1] = max(stats[D][1], total)
            if total > TARGET[D]: over.append((n, sorted(S), D, total, info))
    for n in range(5, NMAX + 1):
        h = n // 2; non = [d for d in range(1, h + 1) if 2 * d != n]
        for r in (2, 3):
            for c in combinations(non, r):
                handle(n, set(c), True)
                if n % 2 == 0: handle(n, set(c) | {h}, True)
        print("n=%d done" % n, {D: tuple(v) for D, v in stats.items()}, "over:", len(over)); sys.stdout.flush()
    for _ in range(nrand):
        n = rng.randrange(40, NR)
        h = n // 2; non = [d for d in range(1, h + 1) if 2 * d != n]
        r = rng.choice((2, 3))
        S = set(rng.sample(non, r))
        if n % 2 == 0 and rng.random() < 0.5: S.add(h)
        handle(n, S, False)
    print("FINAL graphs / max sum of palettes outside exceptions / graphs with exceptional n':")
    for D in sorted(stats): print("  D=%d target %d:" % (D, TARGET[D]), stats[D], "exceptional orders where the type scheme exceeded the target:", sorted(excseen[D]))
    print("Lemma K: cliques K_d found in", LEMMAK[0], "graphs H_s; structure as predicted in all of them")
    print("cases over target outside the predicted exceptions:", over[:10], len(over))

main()
