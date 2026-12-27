#!/usr/bin/env python3
"""Reviewer (Claude Opus 5.5), TEAM-712. Independent graph toolkit.

Graphs are lists of int bitmasks: adj[v] has bit u set iff uv is an edge.
Everything here is written from the lemma statements of Bluskov-de Heer-Sidorenko
(arXiv:2205.13905), not from the solver's code.
"""
from itertools import combinations
from math import comb


def empty(n):
    return [0] * n


def clique(n):
    full = (1 << n) - 1
    return [full & ~(1 << v) for v in range(n)]


def complement(g):
    n = len(g)
    full = (1 << n) - 1
    return [(full & ~g[v]) & ~(1 << v) for v in range(n)]


def union(*gs):
    out = []
    off = 0
    for g in gs:
        out.extend(a << off for a in g)
        off += len(g)
    return out


def substitute(q, parts):
    """Q[G_1,...,G_k]: replace vertex i of q (bitmask list) by graph parts[i]."""
    k = len(q)
    assert len(parts) == k
    offs = []
    off = 0
    for p in parts:
        offs.append(off)
        off += len(p)
    n = off
    block = [((1 << len(parts[i])) - 1) << offs[i] for i in range(k)]
    adj = [0] * n
    for i in range(k):
        ext = 0
        for j in range(k):
            if q[i] >> j & 1:
                ext |= block[j]
        for v, a in enumerate(parts[i]):
            adj[offs[i] + v] = (a << offs[i]) | ext
    return adj


def rook3():
    """3x3 rook graph K3 x K3 (Cartesian): cells (r,c), index 3r+c."""
    q = [0] * 9
    for a in range(9):
        for b in range(9):
            if a != b and (a // 3 == b // 3 or a % 3 == b % 3):
                q[a] |= 1 << b
    return q


def grid(parts):
    return substitute(rook3(), parts)


def degrees(g):
    return [bin(a).count("1") for a in g]


def is_simple(g):
    n = len(g)
    for v in range(n):
        if g[v] >> v & 1:
            return False
        for u in range(n):
            if (g[v] >> u & 1) != (g[u] >> v & 1):
                return False
    return True


def induced_c5_count(g, stop_at=None):
    """Number of 5-sets inducing a 5-cycle (= 2-regular induced subgraph on 5 vertices)."""
    n = len(g)
    cnt = 0
    for S in combinations(range(n), 5):
        m = 0
        for v in S:
            m |= 1 << v
        ok = True
        for v in S:
            if bin(g[v] & m).count("1") != 2:
                ok = False
                break
        if ok:
            cnt += 1
            if stop_at is not None and cnt >= stop_at:
                return cnt
    return cnt


def tri_antitri(g):
    n = len(g)
    t = 0
    for a, b, c in combinations(range(n), 3):
        e = (g[a] >> b & 1) + (g[a] >> c & 1) + (g[b] >> c & 1)
        if e == 0 or e == 3:
            t += 1
    return t


def goodman_M(n):
    if n % 2 == 0:
        m = n // 2
        return 2 * comb(m, 3)
    m = (n - 1) // 2
    if m % 2 == 0:
        return (2 * m + 1) * m * (m - 2) // 6
    return (2 * m - 3) * (m - 1) * (m + 1) // 6


# ---------------- constructions of the parts ----------------

def H_plus(d):
    """K_{d+2} minus (d+1)/2 disjoint edges: d+1 vertices of degree d, one of degree d+1 (paper, Lemma 7)."""
    n = d + 2
    g = clique(n)
    for t in range((d + 1) // 2):
        a, b = 2 * t, 2 * t + 1
        g[a] &= ~(1 << b)
        g[b] &= ~(1 << a)
    return g


def H_minus(d):
    """Reviewer's own: K_{d+2} minus (P3 + (d-1)/2 disjoint edges):
    d+1 vertices of degree d, one vertex (index 1, the middle of P3) of degree d-1."""
    n = d + 2
    g = clique(n)
    rem = [(0, 1), (1, 2)] + [(3 + 2 * t, 4 + 2 * t) for t in range((d - 1) // 2)]
    for a, b in rem:
        g[a] &= ~(1 << b)
        g[b] &= ~(1 << a)
    return g


def reg(n, d):
    """C5-free d-regular graph on n vertices, or None when we claim none exists (n<=26)."""
    if n <= 0 or d < 0 or d > n - 1 or (n * d) % 2:
        return None
    if n % 2 == 0:
        m = n // 2
        if d == m - 1:
            return union(clique(m), clique(m))
        if d <= m - 2:
            r = d + 1 if (d + 1) % 2 == 0 else d + 2
            a, b = reg(r, d), reg(n - r, d)
            return None if a is None or b is None else union(a, b)
        c = reg(n, n - 1 - d)
        return None if c is None else complement(c)
    m = (n - 1) // 2
    if d != m:
        if d <= m - 1:
            a = reg(n - d - 1, d)
            return None if a is None else union(a, clique(d + 1))
        c = reg(n, n - 1 - d)
        return None if c is None else complement(c)
    # d == m == (n-1)/2, even
    if n == 1:
        return [0]
    if m % 4 == 0:  # Lemma 5
        r = m // 4
        P = [(1, 0), (r, r - 1), (r, r - 1), (r, r - 1), (r, 0), (r, 0), (r, r - 1), (r, 0), (r, 0)]
        return grid([reg(a, b) for a, b in P])
    if m % 6 == 4 and m >= 10:  # Lemma 6 case 1, m = 6r-2
        r = (m + 2) // 6
        P = [(2 * r - 1, 0)] * 3 + [(r, r - 1)] * 6
        return grid([reg(a, b) for a, b in P])
    return None  # n = 5, 13 claimed impossible; larger n not needed here


def almost_minus(n, d):
    """C5-free graph on n vertices: n-1 vertices of degree d, one of degree d-1 (or None)."""
    if n == 1 and d == 1:
        return [0]
    if n % 2 == 0 or d % 2 == 0 or d < 1 or d > n - 2:
        return None
    m = (n - 1) // 2
    if d < m:
        a = reg(n - d - 2, d)
        return None if a is None else union(H_minus(d), a)
    if d > m:
        c = almost_plus(n, n - 1 - d)
        return None if c is None else complement(c)
    # d == m odd
    if n == 3:
        return [0b010, 0b001, 0b000]  # edge 0-1, vertex 2 isolated
    if n == 19:  # Lemma 8, m=9
        P = [None, (2, 0), (2, 0), (2, 0), (2, 1), (2, 1), (2, 0), (2, 1), (2, 1)]
    elif n == 23:  # Lemma 8, m=11
        P = [None, (3, 0), (3, 0), (2, 1), (3, 2), (2, 0), (2, 1), (2, 0), (3, 2)]
    else:
        return None  # n = 7, 11, 15 claimed impossible
    parts = [almost_minus(3, 1)] + [reg(a, b) for a, b in P[1:]]
    return grid(parts)


def almost_plus(n, d):
    """n-1 vertices of degree d, one of degree d+1."""
    if n % 2 == 0 or d % 2 == 0 or d < 1 or d > n - 2:
        return None
    m = (n - 1) // 2
    if d < m:
        a = reg(n - d - 2, d)
        return None if a is None else union(H_plus(d), a)
    c = almost_minus(n, n - 1 - d)
    return None if c is None else complement(c)
