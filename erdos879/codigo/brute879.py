#!/usr/bin/env python3
# Literal brute force for G(n): maximum sum of a pairwise coprime subset of {1..n}, by exhaustive DP over
# (next integer, set of used primes). No structure assumed. Usage: python3 -I brute879.py 60
import sys
from functools import lru_cache
def G(n):
    primes = [p for p in range(2, n + 1) if all(p % d for d in range(2, int(p ** 0.5) + 1))]
    idx = {p: i for i, p in enumerate(primes)}
    mask = [0] * (n + 1)
    for m in range(2, n + 1):
        for p in primes:
            if m % p == 0: mask[m] |= 1 << idx[p]
    sys.setrecursionlimit(10000)
    @lru_cache(maxsize=None)
    def f(m, used):
        if m == 1: return 1
        best = f(m - 1, used)
        if mask[m] & used == 0:
            # primes > n/2 cannot conflict later; keep the state small by not recording them
            add = mask[m]
            best = max(best, m + f(m - 1, used | add))
        return best
    return f(n, 0)
nmax = int(sys.argv[1])
for n in range(1, nmax + 1):
    print(n, G(n))
