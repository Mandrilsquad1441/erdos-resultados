#!/usr/bin/env python3
"""Exact, self-contained checker for a claimed T(27,5,3) <= 644 certificate (reviewer, TEAM-712).

Usage: python3 -I check712.py GRAPHFILE [--n N]
GRAPHFILE: either N lines of N characters 0/1 (adjacency matrix), or lines "u v" (edge list,
0-based, vertices 0..N-1). Lines starting with '#' are ignored.

Checks, from scratch (no shared code):
  1. simple graph on N vertices (symmetric, loopless);
  2. degree multiset: N-1 vertices of degree (N-1)/2 and one of degree (N-1)/2 +- 1
     (for N = 27: 26 x 13 and one 12 or 14);
  3. S = {triangles} U {anti-triangles}; reports |S| (must be 644 = M(27) for N = 27);
  4. Turan property checked directly on all C(N,5) five-sets: every 5-set contains a triple of S;
  5. independently, the number of 5-sets inducing a 5-cycle (must be 0).
Exit code 0 iff all checks pass and |S| equals the target (644 for N=27, else printed only).
"""
import sys
from itertools import combinations
from math import comb


def read_graph(path, n_hint=None):
    rows = []
    with open(path) as f:
        for line in f:
            s = line.strip()
            if not s or s.startswith("#"):
                continue
            rows.append(s)
    if all(set(r) <= {"0", "1"} and " " not in r for r in rows) and len(rows) == len(rows[0]):
        n = len(rows)
        A = [[int(ch) for ch in r] for r in rows]
        return n, A
    edges = [tuple(int(x) for x in r.replace(",", " ").split()) for r in rows]
    n = n_hint if n_hint else 1 + max(max(e) for e in edges)
    A = [[0] * n for _ in range(n)]
    for u, v in edges:
        if A[u][v]:
            raise SystemExit("FAIL: repeated edge %d %d" % (u, v))
        A[u][v] = A[v][u] = 1
    return n, A


def main():
    path = sys.argv[1]
    n_hint = None
    if "--n" in sys.argv:
        n_hint = int(sys.argv[sys.argv.index("--n") + 1])
    n, A = read_graph(path, n_hint)
    ok = True
    for i in range(n):
        if A[i][i]:
            print("FAIL: loop at", i)
            ok = False
        for j in range(n):
            if A[i][j] != A[j][i]:
                print("FAIL: asymmetric", i, j)
                ok = False
    deg = [sum(r) for r in A]
    D = (n - 1) // 2
    hist = {}
    for d in deg:
        hist[d] = hist.get(d, 0) + 1
    print("n =", n, " degree histogram:", dict(sorted(hist.items())))
    almost = (n % 2 == 1 and hist.get(D, 0) == n - 1 and (hist.get(D - 1, 0) == 1 or hist.get(D + 1, 0) == 1))
    regular = (n % 2 == 1 and hist.get(D, 0) == n)
    print("almost (n-1)/2-regular:", almost, "  (n-1)/2-regular:", regular)
    # triple system
    S = set()
    for a, b, c in combinations(range(n), 3):
        e = A[a][b] + A[a][c] + A[b][c]
        if e == 0 or e == 3:
            S.add((a, b, c))
    goodman = comb(n, 3) - sum(d * (n - 1 - d) for d in deg) // 2
    print("|S| = #triangles + #anti-triangles =", len(S), " Goodman formula:", goodman)
    if len(S) != goodman:
        print("FAIL: Goodman identity mismatch")
        ok = False
    bad5 = 0
    c5 = 0
    for Q in combinations(range(n), 5):
        if not any(t in S for t in combinations(Q, 3)):
            bad5 += 1
        if all(sum(A[v][u] for u in Q) == 2 for v in Q):
            c5 += 1
    print("5-sets checked:", comb(n, 5), " 5-sets with no triple of S:", bad5, " induced 5-cycles:", c5)
    if bad5 or c5:
        ok = False
    target = {27: 644}.get(n)
    if target is not None:
        print("target |S| =", target, "->", "MET" if len(S) == target else "NOT MET")
        if len(S) != target or not almost:
            ok = False
    print("RESULT:", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
