#!/usr/bin/env python3
"""Exact check of the witnesses printed by b317a: for each line 'n=.. B=.. ... pos=a,b,.. neg=c,..'
checks that pos and neg are disjoint subsets of {1..n} and that
sum_{pos} 1/k - sum_{neg} 1/k = B / lcm(1..n) exactly (Fraction arithmetic). Prints a summary."""
import sys
from fractions import Fraction
from math import gcd
bad = 0; cnt = 0
for line in open(sys.argv[1]):
    f = dict(t.split('=', 1) for t in line.split() if '=' in t)
    n = int(f['n']); B = int(f['B'])
    pos = [int(x) for x in f['pos'].split(',') if x]; neg = [int(x) for x in f['neg'].split(',') if x]
    L = 1
    for k in range(1, n + 1): L = L * k // gcd(L, k)
    S = sum((Fraction(1, k) for k in pos), Fraction(0)) - sum((Fraction(1, k) for k in neg), Fraction(0))
    ok = (len(set(pos) | set(neg)) == len(pos) + len(neg) and set(pos).isdisjoint(neg)
          and all(1 <= k <= n for k in pos + neg) and S != 0 and abs(S) == Fraction(B, L))
    cnt += 1
    if not ok: bad += 1; print('BAD', n, B)
print(f'witnesses checked: {cnt}, bad: {bad}')
