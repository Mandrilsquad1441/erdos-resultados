#!/usr/bin/env python3
"""control_small.py — third, independent program for the Erdős #149 circulant census.
Part A (exact, exhaustive): for every n <= NA and EVERY non-empty S (no symmetry reduction) with more
  than B(D) edges (and for all S when n <= 10) it computes the exact strong chromatic index sq(Circ(n,S))
  by exact colouring of the conflict graph (branch and bound) and checks sq <= B(D),
  B(D) = 5D^2/4 (D even), (5D^2-2D+1)/4 (D odd).
Part B (certificates): reads certificate lines of the C generator (file given as argv[2]) and checks each
  colouring straight from the definition with networkx-free pure Python (distance in the line graph <= 2),
  and that the number of colours used is >= the exact value of Part A when n <= NA.
Usage: python3 -I control_small.py NA [certificates.txt]"""
import sys
from itertools import combinations

def graph(n, S):
    adj = [set() for _ in range(n)]
    for i in range(n):
        for j in range(n):
            if i != j and min((i - j) % n, (j - i) % n) in S:
                adj[i].add(j)
    return adj

def bound(D):
    return 5 * D * D // 4 if D % 2 == 0 else (5 * D * D - 2 * D + 1) // 4

def edges_canonical(n, S):
    E = []
    for d in sorted(S):
        lim = n // 2 if 2 * d == n else n
        for x in range(lim):
            E.append((x, (x + d) % n))
    return E

def conflict(adj, e, f):
    # e, f different edges: at distance <= 2 in the line graph?
    a, b = e; c, d = f
    if len({a, b, c, d}) < 4:
        return True
    return c in adj[a] or d in adj[a] or c in adj[b] or d in adj[b]

def exact_chromatic(N, nb, ub):
    """exact chromatic number of graph on N vertices with neighbour sets nb (list of sets); ub = known upper bound"""
    if N == 0:
        return 0
    best = [ub]
    col = [-1] * N
    # greedy clique as lower bound
    order = sorted(range(N), key=lambda v: -len(nb[v]))
    clique = []
    for v in order:
        if all(v in nb[u] for u in clique):
            clique.append(v)
    lb = len(clique)
    for i, v in enumerate(clique):
        col[v] = i
    def rec(used, ncol):
        if used >= best[0]:
            return
        # choose uncoloured vertex with max saturation
        bv = -1; bs = -1; bd = -1; bfree = None
        for v in range(N):
            if col[v] < 0:
                cs = {col[u] for u in nb[v] if col[u] >= 0}
                s = len(cs)
                if s > bs or (s == bs and len(nb[v]) > bd):
                    bv, bs, bd, bfree = v, s, len(nb[v]), cs
        if bv < 0:
            best[0] = used
            return
        for c in range(min(used + 1, best[0] - 1)):
            if c not in bfree:
                col[bv] = c
                rec(max(used, c + 1), ncol + 1)
                col[bv] = -1
                if best[0] <= lb:
                    return
    rec(lb, lb)
    return best[0]

def greedy(N, nb):
    col = [-1] * N
    for v in sorted(range(N), key=lambda v: -len(nb[v])):
        cs = {col[u] for u in nb[v] if col[u] >= 0}
        c = 0
        while c in cs:
            c += 1
        col[v] = c
    return max(col) + 1 if N else 0

def sq_exact(n, S):
    adj = graph(n, S)
    E = edges_canonical(n, S)
    m = len(E)
    nb = [set() for _ in range(m)]
    for i in range(m):
        for j in range(i + 1, m):
            if conflict(adj, E[i], E[j]):
                nb[i].add(j); nb[j].add(i)
    return exact_chromatic(m, nb, greedy(m, nb)), m, len(adj[0])

NFULL = 10   # for n <= NFULL the exact value is computed for every S, also the trivial ones

def main():
    NA = int(sys.argv[1])
    exact = {}
    worst = {}
    for n in range(3, NA + 1):
        h = n // 2
        cnt = 0; nontriv = 0; mx = 0.0
        for mask in range(1, 1 << h):
            S = {d + 1 for d in range(h) if mask >> d & 1}
            D0 = sum(1 if 2 * d == n else 2 for d in S)
            cnt += 1
            if n * D0 // 2 <= bound(D0) and n > NFULL:
                continue          # at most B edges: nothing to check (every edge its own colour)
            sq, m, D = sq_exact(n, S)
            B = bound(D)
            assert D == D0 and m == n * D // 2
            if m > B:
                nontriv += 1
            if sq > B:
                print("COUNTEREXAMPLE?", n, sorted(S), sq, B); sys.exit(1)
            exact[(n, mask)] = sq
            if D >= 2 and sq / (D * D) > mx:
                mx = sq / (D * D)
        print("exact n=%d sets=%d nontrivial=%d all sq<=B; max sq/D^2 (D>=2) = %.4f" % (n, cnt, nontriv, mx))
        sys.stdout.flush()
    if len(sys.argv) > 2:
        nl = 0; tight = 0
        for line in open(sys.argv[2]):
            p = line.split()
            if not p:
                continue
            n = int(p[0]); mask = int(p[1]); D = int(p[2]); B = int(p[3])
            assert p[4] == 'C', line[:60]
            k = int(p[5]); cols = list(map(int, p[6:]))
            S = {d + 1 for d in range(n // 2) if mask >> d & 1}
            adj = graph(n, S)
            E = edges_canonical(n, S)
            assert len(adj[0]) == D and B == bound(D) and k <= B and len(cols) == len(E)
            assert all(0 <= c < k for c in cols)
            for i, j in combinations(range(len(E)), 2):
                if cols[i] == cols[j]:
                    assert not conflict(adj, E[i], E[j]), ("bad colouring", n, mask, i, j)
            if (n, mask) in exact:
                assert k >= exact[(n, mask)], ("fewer colours than exact value?!", n, mask)
                if k == exact[(n, mask)]:
                    tight += 1
            nl += 1
        print("certificates checked in Python: %d lines OK (%d of them use exactly sq colours, among n<=%d)" % (nl, tight, NA))

main()
