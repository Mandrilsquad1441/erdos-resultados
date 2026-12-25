#!/usr/bin/env python3
"""verify.py -- independent check #3 (pure Python, standard library only).
Reads witness lines "mask nv u-v u-v ..." and, for each graph, recomputes the set of
simple-cycle lengths by an explicit recursive search over simple paths rooted at the
largest vertex of the cycle (a different rooting than verify_dfs.c), using Python sets.
Checks: labels in range(nmax), no loops, no repeated edges, mask agreement, distinctness.
usage: python3 -I verify.py NMAX file [file ...]"""
import sys

def cycle_lengths(nbrs, n):
    lengths = set()
    sys.setrecursionlimit(10000)
    for r in range(n):                      # r = largest vertex on the cycle
        if len(nbrs[r]) < 2:
            continue
        allowed = {v for v in range(r)}     # other vertices must be < r
        onpath = [False] * n
        onpath[r] = True
        def extend(v, k):                   # k = number of vertices on the path r..v
            for w in nbrs[v]:
                if w == r and k >= 3:
                    lengths.add(k)
                elif w in allowed and not onpath[w]:
                    onpath[w] = True
                    extend(w, k + 1)
                    onpath[w] = False
        extend(r, 1)
    return lengths

def main():
    nmax = int(sys.argv[1])
    seen = {}
    total = bad = 0
    for fn in sys.argv[2:]:
        with open(fn) as fh:
            for lineno, line in enumerate(fh, 1):
                parts = line.split()
                if not parts:
                    continue
                total += 1
                mask = int(parts[0]); nv = int(parts[1])
                assert 0 <= nv <= nmax, (fn, lineno)
                nbrs = [set() for _ in range(nmax)]
                ok = True
                for tok in parts[2:]:
                    a, b = tok.split('-')
                    u, v = int(a), int(b)
                    if not (0 <= u < nmax and 0 <= v < nmax) or u == v or v in nbrs[u]:
                        ok = False
                        break
                    nbrs[u].add(v); nbrs[v].add(u)
                if not ok:
                    bad += 1
                    print('bad graph', fn, lineno)
                    continue
                L = cycle_lengths(nbrs, nmax)
                m = sum(1 << l for l in L)
                if m != mask:
                    bad += 1
                    print('MISMATCH', fn, lineno, mask, m)
                    continue
                if mask in seen:
                    bad += 1
                    print('DUPLICATE', fn, lineno, seen[mask])
                    continue
                seen[mask] = (fn, lineno)
    print(f'verify.py: lines={total} distinct_verified={len(seen)} errors={bad}')
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
