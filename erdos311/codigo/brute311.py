#!/usr/bin/env python3
"""brute311.py -- literal check of delta(N) for small N (no reduction at all).
All subsets of {1..N}: sums scaled by lcm(1..N) are exact 64-bit integers; meet in the middle over the two
halves of {1..N} (numpy sort + nearest neighbour), minimum nonzero |sum - lcm|.  usage: brute311.py NMAX (<=40)"""
import sys
from math import gcd
from fractions import Fraction
import numpy as np
def delta(N):
    L = 1
    for n in range(1, N + 1):
        L = L * n // gcd(L, n)
    w = [L // n for n in range(1, N + 1)]
    assert sum(w) < 2**62
    h = N // 2
    def sums(ws):
        a = np.zeros(1, dtype=np.int64)
        for x in ws:
            a = np.concatenate([a, a + x])
        return a
    a = np.unique(sums(w[:h])); b = sums(w[h:])   # unique: sorted, no repeated values
    best = None
    for chunk in np.array_split(b, max(1, len(b) // (1 << 20))):
        t = L - chunk                       # want a-value nearest to t, but not equal
        pos = np.searchsorted(a, t)
        for shift in (-2, -1, 0, 1):
            p = np.clip(pos + shift, 0, len(a) - 1)
            d = np.abs(a[p] - t)
            d = d[d > 0]
            if len(d):
                m = int(d.min())
                best = m if best is None else min(best, m)
    return Fraction(best, L)
if __name__ == '__main__':
    for N in range(2, int(sys.argv[1]) + 1):
        d = delta(N)
        print(f"N={N} delta={d.numerator}/{d.denominator}", flush=True)
