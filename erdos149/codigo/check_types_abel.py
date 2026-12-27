#!/usr/bin/env python3
"""check_types_abel.py — tests of the lemmas behind Theorem A on Cayley graphs of general finite abelian
groups (cyclic and non-cyclic), degrees 4..7.  For each sampled (group, connection set):
 (1) the conflict relation between two edges of the same type, computed from the definition, equals the
     description of Lemma 1 (difference in T_s; for an involution u, adjacency in the quotient by <u>);
 (2) each H_s is coloured with the palette size used in the proof (DSATUR, then exact backtracking), the
     strong edge colouring 'one palette per type' is assembled and verified from the definition.
Palettes (k = pairs of non-involutions, j = involutions in the connection set; n' = order of the
subgroup generated):   D=4: 10 per pair, 4 per involution;   D=5: (2,1) 12 and 4 [n' not in 10,13,14,26];
(1,3) 13 and 5; (0,5) 5;   D=6: (3,0) 15 [n' not in 16,17,32]; other cases 16 and 6;
D=7: (3,1) 18 and 6 [n' not in 14,19,20,38]; (2,3) 19 (20 if n'=20) and 6; (1,5) 20 and 6; (0,7) 7.
Usage: python3 -I check_types_abel.py SAMPLES [MAXORDER]      (random sample, cyclic and non-cyclic groups)
       python3 -I check_types_abel.py all MAXORDER           (all non-cyclic groups of order <= MAXORDER)"""
import sys, random
from itertools import combinations, product

def group(mods):
    els = [tuple(reversed(e)) for e in product(*[range(m) for m in reversed(mods)])]
    idx = {e: i for i, e in enumerate(els)}; N = len(els)
    add = [[idx[tuple((a + b) % m for a, b, m in zip(els[i], els[j], mods))] for j in range(N)] for i in range(N)]
    neg = [idx[tuple((-a) % m for a, m in zip(els[i], mods))] for i in range(N)]
    return N, add, neg

def dsatur(N, nbr):
    col = [-1] * N; sat = [set() for _ in range(N)]
    for _ in range(N):
        v = max((x for x in range(N) if col[x] < 0), key=lambda x: (len(sat[x]), len(nbr[x])))
        c = 0
        while c in sat[v]: c += 1
        col[v] = c
        for w in nbr[v]: sat[w].add(c)
    return max(col) + 1, col

def kcolour(N, nbr, k, limit=3000000):
    col = [-1] * N; nb = [set(x) for x in nbr]; cnt = [0]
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

def palettes(D, k, j, n1):
    """(palette per pair, palette per involution, True if n1 is an exceptional order left to the census)"""
    if D == 4: return 10, 4, (k == 2 and n1 == 11)
    if D == 5:
        if k == 2: return 12, 4, n1 in (10, 13, 14, 26)
        return 13, 5, False
    if D == 6:
        if k == 3: return 15, 0, n1 in (16, 17, 32)
        return 16, 6, False
    if D == 7:
        if k == 3: return 18, 6, n1 in (14, 19, 20, 38)
        if k == 2: return (20 if n1 == 20 else 19), 6, False
        if k == 1: return 20, 6, False
        return 0, 7, False

def subgroup_order(N, add, gens):
    seen = {0}; stack = [0]
    while stack:
        x = stack.pop()
        for g in gens:
            y = add[x][g]
            if y not in seen: seen.add(y); stack.append(y)
    return len(seen)

def analyse(mods, N, add, neg, Shat):
    D = len(Shat); A = set(Shat) | {0}
    inv = [s for s in Shat if neg[s] == s]; pairs = sorted(set((min(s, neg[s]), max(s, neg[s])) for s in Shat if neg[s] != s))
    k, j = len(pairs), len(inv); n1 = subgroup_order(N, add, Shat)
    Po, Pi, exc = palettes(D, k, j, n1)
    adj = [set(add[x][s] for s in Shat) for x in range(N)]
    colouring = {}; total = 0
    for (s, ms) in pairs:
        T = set(add[a][e] for a in A for e in (0, s, ms)) - {0}
        assert len(T) <= 3 * D - 2
        for x in range(1, N):                       # Lemma 1 from the definition
            e = (0, s); f = (x, add[x][s])
            conf = len({0, s, x, add[x][s]}) < 4 or any(q in adj[p] for p in e for q in f)
            assert conf == (x in T), ("Lemma 1", mods, Shat, s, x)
        nbr = [[add[x][t] for t in T] for x in range(N)]
        kk, col = dsatur(N, nbr)
        if kk > Po:
            c2 = kcolour(N, nbr, Po)
            if c2 is not None: kk, col = Po, c2
        if kk > Po and not exc: return ("OVER", mods, Shat, s, kk, Po, n1)
        for x in range(N): colouring[frozenset((x, add[x][s]))] = (s, col[x])
        total += kk
    for u in inv:
        # quotient by <u>: classes {x, x+u}
        rep = [min(x, add[x][u]) for x in range(N)]
        reps = sorted(set(rep)); pos = {r: i for i, r in enumerate(reps)}
        C = set(Shat) - {u}
        nbr = [sorted(set(pos[rep[add[r][c]]] for c in C)) for r in reps]
        assert all(i not in nbr[i] for i in range(len(reps))) and max(len(x) for x in nbr) <= D - 1
        for r in reps[1:]:                           # Lemma 1 for the involution type
            e = (0, u); f = (r, add[r][u])
            conf = any(q in adj[p] for p in e for q in f)
            assert conf == (pos[r] in nbr[0]), ("Lemma 1 inv", mods, Shat, u, r)
        kk, col = dsatur(len(reps), nbr)
        if kk > Pi:
            c2 = kcolour(len(reps), nbr, Pi)
            if c2 is not None: kk, col = Pi, c2
        if kk > Pi and not exc: return ("OVER", mods, Shat, u, kk, Pi, n1)
        for r in reps: colouring[frozenset((r, add[r][u]))] = (u, col[pos[r]])
        total += kk
    E = list(colouring); assert len(E) == N * D // 2
    byc = {}
    for e in E: byc.setdefault(colouring[e], []).append(tuple(e))
    for c, L in byc.items():
        for e, f in combinations(L, 2):
            assert len(set(e) | set(f)) == 4 and not any(q in adj[p] for p in e for q in f), ("not strong", mods, Shat)
    return (D, k, j, total, exc)

def exhaustive(maxorder):
    """all non-cyclic abelian groups of order <= maxorder; for each (k, j) all connection sets if there are
    at most 20000 of them, otherwise 2000 random ones"""
    from math import comb, gcd
    rng = random.Random(2026)
    shapes = set()
    def rec(pre, last, prod):
        if len(pre) >= 2: shapes.add(tuple(pre))
        m = last
        while prod * m <= maxorder:
            rec(pre + [m], m, prod * m); m += last          # invariant factors: each divides the next
    for a in range(2, maxorder + 1): rec([a], a, a)
    stats = {}; over = []; ngroups = 0
    for mods in sorted(shapes, key=lambda t: (eval("*".join(map(str, t))), t)):
        N, add, neg = group(mods); ngroups += 1
        inv = [x for x in range(1, N) if neg[x] == x]
        pairs = sorted(set((min(x, neg[x]), max(x, neg[x])) for x in range(1, N) if neg[x] != x))
        for D in (4, 5, 6, 7):
            for k in range(0, D // 2 + 1):
                j = D - 2 * k
                if j > len(inv) or k > len(pairs): continue
                total = comb(len(pairs), k) * comb(len(inv), j)
                if total <= 20000:
                    it = ((P, I) for P in combinations(pairs, k) for I in combinations(inv, j)); full = True
                else:
                    it = ((rng.sample(pairs, k), rng.sample(inv, j)) for _ in range(2000)); full = False
                for P, I in it:
                    Shat = sorted(set(x for p in P for x in p) | set(I))
                    r = analyse(mods, N, add, neg, Shat)
                    if r[0] == "OVER": over.append(r); continue
                    s = stats.setdefault((D, k, j), [0, 0, 0, True])
                    s[0] += 1; s[3] = s[3] and full
                    if r[4]: s[2] += 1
                    else: s[1] = max(s[1], r[3])
    print("non-cyclic abelian groups of order <= %d: %d groups" % (maxorder, ngroups))
    print("case (D, pairs, involutions): [graphs, max sum of palettes outside exceptional orders, graphs of exceptional order, exhaustive?]")
    for key in sorted(stats): print("  ", key, stats[key])
    print("palette of the proof not reached outside the exceptional orders:", over[:5], len(over))

def main():
    if sys.argv[1] == "all": return exhaustive(int(sys.argv[2]))
    samples = int(sys.argv[1]); maxorder = int(sys.argv[2]) if len(sys.argv) > 2 else 72
    rng = random.Random(1492)
    shapes = [m for m in ([a] for a in range(5, maxorder + 1))]
    for a in range(2, 13):
        for b in range(a, 40):
            if a * b <= maxorder: shapes.append([a, b])
            for c in range(b, 20):
                if a * b * c <= maxorder: shapes.append([a, b, c])
    shapes += [[2, 2, 2, 2], [2, 2, 2, 4], [2, 2, 2, 2, 2], [2, 2, 2, 2, 3], [2, 2, 2, 6], [2, 2, 2, 2, 4], [2, 2, 2, 8]]
    cache = {}
    stats = {}; over = []
    for it in range(samples):
        mods = tuple(rng.choice(shapes))
        if mods not in cache: cache[mods] = group(mods)
        N, add, neg = cache[mods]
        D = rng.choice((4, 5, 6, 7))
        inv = [x for x in range(1, N) if neg[x] == x]
        pairs = sorted(set((min(x, neg[x]), max(x, neg[x])) for x in range(1, N) if neg[x] != x))
        opts = [(k, D - 2 * k) for k in range(0, D // 2 + 1) if D - 2 * k <= len(inv) and k <= len(pairs)]
        if not opts: continue
        k, j = rng.choice(opts)
        Shat = sorted(set(x for p in rng.sample(pairs, k) for x in p) | set(rng.sample(inv, j)))
        r = analyse(mods, N, add, neg, Shat)
        if r[0] == "OVER": over.append(r); continue
        D, k, j, total, exc = r
        key = (D, k, j); s = stats.setdefault(key, [0, 0, 0])
        s[0] += 1
        if exc: s[2] += 1
        else: s[1] = max(s[1], total)
    print("case (D, pairs, involutions): [graphs, max sum of palettes outside exceptional orders, graphs of exceptional order]")
    for key in sorted(stats): print("  ", key, stats[key])
    print("palette of the proof not reached outside the exceptional orders:", over[:5], len(over))

main()
