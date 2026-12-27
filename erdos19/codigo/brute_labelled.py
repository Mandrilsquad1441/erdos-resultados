#!/usr/bin/env python3
"""Brute-force control for tiny n: enumerate EVERY linear space on the labelled point set {0..n-1}
(partition of all pairs into lines of size >= 2, every pair in exactly one line), with no symmetry
assumption, then keep those invariant under x -> x+1 mod n.  Also checks, by exhaustive search, that each
cyclic one has a proper n-colouring of its lines.  Prints the number of cyclic spaces and of multiplier classes."""
import sys
from itertools import combinations
from math import gcd

def all_linear_spaces(n):
    pairs_left = {(a, b) for a in range(n) for b in range(a + 1, n)}
    out = []
    def rec(lines, left):
        if not left:
            out.append(list(lines)); return
        a, b = min(left)
        others = [x for x in range(n) if x != a and x != b and (min(a, x), max(a, x)) in left and (min(b, x), max(b, x)) in left]
        # choose any subset S of others such that all pairs inside {a,b}+S are uncovered
        def grow(L, idx):
            # emit line L
            Lp = {(min(x, y), max(x, y)) for x, y in combinations(L, 2)}
            lines.append(frozenset(L)); rec(lines, left - Lp); lines.pop()
            for j in range(idx, len(others)):
                x = others[j]
                if all((min(x, y), max(x, y)) in left for y in L):
                    grow(L + [x], j + 1)
        grow([a, b], 0)
    rec([], frozenset(pairs_left))
    return out

def colourable(n, lines):
    lines = sorted(lines, key=len, reverse=True)
    col = [None] * len(lines)
    def rec(i):
        if i == len(lines): return True
        used = {col[j] for j in range(i) if lines[j] & lines[i]}
        top = max([c for c in col[:i] if c is not None], default=-1)
        for c in range(min(n, top + 2)):
            if c not in used:
                col[i] = c
                if rec(i + 1): return True
        col[i] = None
        return False
    return rec(0)

for n in range(int(sys.argv[1]), int(sys.argv[2]) + 1):
    allsp = all_linear_spaces(n)
    cyc = []
    for sp in allsp:
        S = set(sp)
        if all(frozenset((x + 1) % n for x in L) in S for L in sp):
            cyc.append(sp)
    classes = set()
    for sp in cyc:
        best = min(tuple(sorted(tuple(sorted((u * x) % n for x in L)) for L in sp)) for u in range(1, n) if gcd(u, n) == 1)
        classes.add(best)
    ok = all(colourable(n, sp) for sp in cyc)
    print(f"n={n} labelled_linear_spaces={len(allsp)} cyclic={len(cyc)} classes={len(classes)} all_colourable={ok}", flush=True)
