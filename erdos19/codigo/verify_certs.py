#!/usr/bin/env python3
"""Independent verifier for the cyclic EFL census certificates.
Each line:  n;orbit orbit ...;E:s1,s2,...   or   n;orbit ...;G:<one char per line, colour = ord(ch)-48>
An orbit is a comma-separated list of residues (optionally ending in 's').  The lines of the space are all
translates of the listed sets.  We check: (1) the translates form a linear space on Z_n (every pair of points
in exactly one line, lines of size >= 2), (2) the colouring uses colours 0..n-1 and lines of equal colour are
disjoint, (3) no two listed structures are equivalent under a multiplier x -> ux (our own canonical form).  Prints per-n counts."""
import sys, gzip
from math import gcd

def orbit_lines(n, base):
    """translates base+t, t=0,1,..., in order, stopping when a translate repeats (closed orbit)"""
    out = []; seen = set()
    for t in range(n):
        L = frozenset((b + t) % n for b in base)
        if L in seen: break
        seen.add(L); out.append(L)
    return out

def canon_space(n, lines):
    best = None
    for u in range(1, n):
        if gcd(u, n) != 1: continue
        img = tuple(sorted(tuple(sorted((u * x) % n for x in L)) for L in lines))
        if best is None or img < best: best = img
    return best

def check(path):
    stats = {}
    seen_by_n = {}
    with gzip.open(path, 'rt') as f:
        for lineno, raw in enumerate(f, 1):
            raw = raw.strip()
            if not raw: continue
            ns, orbs, colpart = raw.split(';', 2)
            n = int(ns)
            bases = []
            for tok in orbs.split():
                tok = tok.rstrip('s')
                bases.append([int(x) for x in tok.split(',')])
            lines = []; orb_lines = []
            for B in bases:
                assert len(set(x % n for x in B)) == len(B) and len(B) >= 2, (lineno, B)
                ol = orbit_lines(n, B); orb_lines.append(ol); lines.extend(ol)
            assert len(set(lines)) == len(lines), f"line {lineno}: repeated line"
            # linear space check
            cover = {}
            for L in lines:
                Ls = sorted(L)
                for i in range(len(Ls)):
                    for j in range(i + 1, len(Ls)):
                        p = (Ls[i], Ls[j])
                        assert p not in cover, f"line {lineno}: pair {p} covered twice"
                        cover[p] = L
            assert len(cover) == n * (n - 1) // 2, f"line {lineno}: not all pairs covered"
            # translation invariance
            S = set(lines)
            assert all(frozenset((x + 1) % n for x in L) in S for L in lines)
            # colouring
            kind, data = colpart.split(':', 1)
            colours = []
            if kind == 'E':
                sig = [int(x) for x in data.split(',')]
                assert len(sig) == len(bases)
                for B, ol, s in zip(bases, orb_lines, sig):
                    assert len(ol) == n, f"line {lineno}: equivariant colouring on a short orbit"
                    for t, L in enumerate(ol):
                        colours.append((L, (t + s) % n))
            elif kind == 'G':
                assert len(data) == len(lines), f"line {lineno}: colour string length"
                for L, ch in zip(lines, data):
                    c = ord(ch) - 48
                    assert 0 <= c < n
                    colours.append((L, c))
            else:
                raise AssertionError('kind')
            used = {}
            for L, c in colours:
                assert 0 <= c < n
                for x in L:
                    key = (x, c)
                    assert key not in used, f"line {lineno}: colour {c} used twice at point {x}"
                    used[key] = L
            # canonicity / uniqueness
            can = canon_space(n, lines)
            sset = seen_by_n.setdefault(n, set())
            assert can not in sset, f"line {lineno}: two listed structures are equivalent under a multiplier"
            sset.add(can)
            st = stats.setdefault(n, [0, 0, 0])
            st[0] += 1; st[1 if kind == 'E' else 2] += 1
    return stats

if __name__ == '__main__':
    tot = 0
    for p in sys.argv[1:]:
        st = check(p)
        for n, (a, e, g) in sorted(st.items()):
            print(f"{p}: n={n} structures={a} equivariant={e} general={g} ALL OK")
            tot += a
    print("total structures verified:", tot)
