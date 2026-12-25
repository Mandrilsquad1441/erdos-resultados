#!/usr/bin/env python3
"""Exact (Fraction) verification of the window-energy certificate, independent of ref_lb.c.
c(q) computed by the direct formula; lambda = exact slopes of the least concave majorant;
LB evaluated by the Abel-summation formula literally as stated in the proof.
usage: ref_exact.py m u [u ...]"""
import sys
from fractions import Fraction as F


def c_direct(m, u):
    L, R = -u + 1, m * m
    sq = [k * k for k in range(1, m + 1)]
    out = []
    for q in range(L, R + 2):
        s = 0
        for k2 in sq:
            v = q - k2 + u - 1
            if v > 0:
                s += u if v > u else v
        out.append(s)
    return out  # index i <-> q = L + i


def hull_lambda(c):
    n = len(c)
    # least concave majorant via repeated "max slope from current vertex" (different algorithm from monotone chain)
    lam = [None] * (n - 1)
    i = 0
    verts = [0]
    while i < n - 1:
        best_j, best = None, None
        for j in range(i + 1, n):
            s = F(c[j] - c[i], j - i)
            if best is None or s >= best:  # >= : take the farthest point achieving the max slope
                best, best_j = s, j
        for t in range(i, best_j):
            lam[t] = best
        i = best_j
        verts.append(i)
    return lam, verts


def hull_lambda_fast(c):
    n = len(c)
    h = []
    for i in range(n):
        while len(h) >= 2:
            x0, x1 = h[-2], h[-1]
            if (x1 - x0) * (c[i] - c[x0]) - (c[x1] - c[x0]) * (i - x0) >= 0:
                h.pop()
            else:
                break
        h.append(i)
    lam = [None] * (n - 1)
    for a, b in zip(h, h[1:]):
        s = F(c[b] - c[a], b - a)
        for t in range(a, b):
            lam[t] = s
    return lam, h


def UB(m, u):
    T = min(m - 2, u - 1)
    return u * m + u * (u - 1) + 2 * sum(u - d for d in range(1, T + 1))


def LB(m, u, c, lam):
    # LB = 2[lam_R u m + sum_{y=L+1}^{R} (lam_{y-1}-lam_y) c(y)] - sum_{y in Y} lam_y^2
    nY = len(lam)
    assert all(lam[j] <= lam[j - 1] for j in range(1, nY)), "lambda not nonincreasing"
    S = lam[nY - 1] * (u * m)
    for j in range(1, nY):
        S += (lam[j - 1] - lam[j]) * c[j]
    return 2 * S - sum(l * l for l in lam)


def distZ2(l):
    fl = l.numerator // l.denominator
    r = l - fl
    d = min(r, 1 - r)
    return d * d


if __name__ == "__main__":
    m = int(sys.argv[1])
    for u in map(int, sys.argv[2:]):
        c = c_direct(m, u)
        assert c[0] == 0 and c[-1] == u * m
        lam, h = hull_lambda_fast(c)
        if len(c) < 4000:
            lam2, _ = hull_lambda(c)
            assert lam2 == lam, "hull algorithms disagree"
        lb = LB(m, u, c, lam)
        ub = UB(m, u)
        lbi = lb + sum(distZ2(l) for l in lam)
        # also check LB == sum of (dc)^2/dx over hull segments (relaxed optimum value)
        alt = sum(F((c[b] - c[a]) ** 2, b - a) for a, b in zip(h, h[1:]))
        print(f"m={m} u={u} hull vertices={len(h)} UB={ub}")
        print(f"  LB exact = {lb.numerator}/{lb.denominator} ~ {float(lb):.6f}; equals sum dc^2/dx: {alt == lb}")
        print(f"  LB - UB = {float(lb - ub):.6f}  (LB > UB: {lb > ub})")
        print(f"  LB+sum dist(lam,Z)^2 - UB = {float(lbi - ub):.6f}  (>0: {lbi > ub})")
