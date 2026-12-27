#!/usr/bin/env python3
"""Independent enumeration of cyclic (translation-invariant) linear spaces on Z_n.
Method (different from the C census): repeatedly take the smallest directed difference d not yet covered and
choose the line through 0 and d: either a subgroup H containing d, or a set L containing 0 and d whose
differences are pairwise distinct and all uncovered (then its n translates are lines).  Counts distinct
spaces (= up to translation, since a space is a translation-invariant set of lines) and classes under
multipliers x -> ux, using a canonical form computed from the full line set."""
import sys
from math import gcd

def spaces(n):
    subgroups = []
    for h in range(2, n + 1):
        if n % h == 0:
            g = n // h
            subgroups.append(frozenset(range(0, n, g)))
    res = []
    def rec(used, orbits):
        d = next((x for x in range(1, n) if x not in used), None)
        if d is None:
            res.append(list(orbits)); return
        for H in subgroups:
            if d in H and not (H - {0}) & used:
                orbits.append(('H', tuple(sorted(H)))); rec(used | (H - {0}), orbits); orbits.pop()
        # full orbits through 0 and d
        if 2 * d % n == 0:
            return
        base = [0, d]; diffs = {d, n - d}
        if diffs & used: return
        def grow(L, D, start):
            orbits.append(('F', tuple(sorted(L)))); rec(used | D, orbits); orbits.pop()
            for x in range(start, n):
                if x in L: continue
                nd = set(); ok = True
                for y in L:
                    a, b = (x - y) % n, (y - x) % n
                    if a == b or a in D or b in D or a in used or b in used or a in nd or b in nd:
                        ok = False; break
                    nd.add(a); nd.add(b)
                if ok:
                    grow(L + [x], D | nd, x + 1)
        grow(base, diffs, 1)
    rec(frozenset(), [])
    return res

def expand(n, orbits):
    lines = set()
    for kind, B in orbits:
        for t in range(n):
            lines.add(frozenset((b + t) % n for b in B))
    return lines

def canon(n, lines):
    best = None
    for u in range(1, n):
        if gcd(u, n) != 1: continue
        img = tuple(sorted(tuple(sorted((u * x) % n for x in L)) for L in lines))
        if best is None or img < best: best = img
    return best

if __name__ == '__main__':
    lo, hi = int(sys.argv[1]), int(sys.argv[2])
    for n in range(lo, hi + 1):
        S = spaces(n)
        full = set(); cls = set()
        for o in S:
            L = expand(n, o)
            key = tuple(sorted(tuple(sorted(x)) for x in L))
            assert key not in full
            full.add(key); cls.add(canon(n, L))
        print(f"n={n} spaces(up to translation)={len(full)} classes(up to multipliers)={len(cls)}", flush=True)
