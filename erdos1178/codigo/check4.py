#!/usr/bin/env python3
"""check4.py -- second, independently written checker for f_3(n,7,4) witnesses.
Reads a file: first token n, then triples (0-based).  Verifies, over ALL 4-subsets of
the triples, that their union has at least 8 points.  Standard library only.
Usage: python3 -I check4.py file [file ...]"""
import sys
from itertools import combinations


def load(path):
    tok = open(path).read().split()
    n = int(tok[0])
    vals = list(map(int, tok[1:]))
    assert len(vals) % 3 == 0
    tri = [frozenset(vals[i:i + 3]) for i in range(0, len(vals), 3)]
    return n, tri


def check(n, tri):
    assert all(len(t) == 3 for t in tri), "a triple with repeated point"
    assert all(0 <= v < n for t in tri for v in t), "point out of range"
    assert len(set(tri)) == len(tri), "repeated triple"
    smallest = min((len(a | b | c | d) for a, b, c, d in combinations(tri, 4)), default=99)
    return smallest


if __name__ == '__main__':
    ok = True
    for p in sys.argv[1:]:
        n, tri = load(p)
        s = check(n, tri)
        lin = all(len(a & b) <= 1 for a, b in combinations(tri, 2))
        print(f'{p}: n={n} triples={len(tri)} min_union_of_4={s} linear={lin} ->',
              'FREE' if s >= 8 else 'NOT FREE')
        ok &= s >= 8
    sys.exit(0 if ok else 1)
