#!/usr/bin/env python3
"""Validate the reviewer's symmetry breaking: canonical forms (min over permutations inside equal-size
blocks) of all degree-feasible leaves must be the same set with and without presym/twinfree filters
(twinfree compared against the twin-free subset of the full list)."""
import subprocess, sys
from itertools import permutations, product

def leaves(args):
    out = subprocess.run(["./rv_quot2"] + [str(a) for a in args], capture_output=True, text=True).stdout
    res = []
    for line in out.splitlines():
        if line.startswith("LEAF"):
            a, b = line[5:].split("|")
            sizes = a.split()
            rows = b.split()
            res.append((sizes, rows))
    return res

def canon(sizes, rows):
    k = len(sizes)
    blocks = []
    i = 0
    while i < k:
        j = i
        while j < k and sizes[j].rstrip("*") == sizes[i].rstrip("*"):
            j += 1
        blocks.append(list(range(i, j)))
        i = j
    best = None
    for combo in product(*[permutations(b) for b in blocks]):
        perm = [x for blk in combo for x in blk]   # new position t holds old vertex perm[t]
        key = (tuple(sizes[perm[t]] for t in range(k)),
               tuple(rows[perm[a]][perm[b]] for a in range(k) for b in range(a + 1, k)))
        if best is None or key < best:
            best = key
    return best

def has_twins(rows):
    k = len(rows)
    for a in range(k):
        for b in range(a + 1, k):
            if all(rows[a][c] == rows[b][c] for c in range(k) if c not in (a, b)):
                return True
    return False

for N, k in [(int(x.split(":")[0]), int(x.split(":")[1])) for x in sys.argv[1:]]:
    full = leaves([N, k, k, 2, 0, 0, 0])
    cf = set(canon(s, r) for s, r in full)
    cf_tf = set(canon(s, r) for s, r in full if k < 3 or not has_twins(r))
    pre = leaves([N, k, k, 2, 0, 0, 2])
    cp = set(canon(s, r) for s, r in pre)
    both = leaves([N, k, k, 2, 0, 1, 2])
    cb = set(canon(s, r) for s, r in both)
    tf = leaves([N, k, k, 2, 0, 1, 0])
    ct = set(canon(s, r) for s, r in tf)
    print(f"N={N} k={k}: full leaves={len(full)} classes={len(cf)} | presym leaves={len(pre)} classes={len(cp)} equal={cp == cf}"
          f" | twinfree classes={len(ct)} expected={len(cf_tf)} equal={ct == cf_tf}"
          f" | both leaves={len(both)} classes={len(cb)} equal={cb == cf_tf}")
