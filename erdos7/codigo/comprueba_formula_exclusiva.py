#!/usr/bin/env python3
"""Compares u(M) with the exclusive-range formula (McNew-Setty complementary Bell expression, as used
in Fang, Hexagon 2611.01337, Theorem 2 and the density formula after it):
  if M = prod p_i^{a_i} (k primes) satisfies p_i >= k for all i, with a_i = 1 when p_i = k, then
  u(M)/M = sum_{I subset [k]} b_{|I|} prod_{i in I} X_i,  X_i = sum_{e=1..a_i} p_i^{-e},
  b_h = sum over set partitions pi of [h] of (-1)^{|pi|}.
Usage: python3 -I bell_check.py table.csv   (columns M,u,...)"""
import sys, csv
from fractions import Fraction
from itertools import combinations
def fac(n):
    f = {}; p = 2
    while p * p <= n:
        while n % p == 0: f[p] = f.get(p, 0) + 1; n //= p
        p += 1
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
def stirling2(n, k):
    S = [[0] * (k + 1) for _ in range(n + 1)]; S[0][0] = 1
    for i in range(1, n + 1):
        for j in range(1, k + 1): S[i][j] = j * S[i - 1][j] + S[i - 1][j - 1]
    return S[n][k]
def b(h): return sum((-1) ** j * stirling2(h, j) for j in range(0, h + 1))
def exclusive(f):
    k = len(f)
    return all(p > k or (p == k and a == 1) for p, a in f.items())
def bell_u(M, f):
    ps = sorted(f); X = [sum(Fraction(1, p ** e) for e in range(1, f[p] + 1)) for p in ps]
    s = Fraction(0)
    for h in range(len(ps) + 1):
        for I in combinations(range(len(ps)), h):
            t = Fraction(b(h))
            for i in I: t *= X[i]
            s += t
    v = s * M
    assert v.denominator == 1
    return int(v)
n_ex = n_ok = 0; bad = []
for r in csv.DictReader(open(sys.argv[1])):
    M, u = int(r["M"]), int(r["u"]); f = fac(M)
    if exclusive(f):
        n_ex += 1
        if bell_u(M, f) == u: n_ok += 1
        else: bad.append((M, u, bell_u(M, f)))
print("b_h for h=0..5:", [b(h) for h in range(6)])
print("M in the exclusive range:", n_ex, " formula agrees:", n_ok, " disagreements:", bad[:10])
