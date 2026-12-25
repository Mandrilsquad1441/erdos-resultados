#!/usr/bin/env python3
# brute.py -- literal recomputation of rho_n for small n with exact fractions (no pruning tricks):
# enumerate every Golomb ruler 0=b_0<...<b_n whose prefix values max b_k/k^2 stay below the best
# value found so far; the best value at the end is rho_n.  Usage: brute.py NMAX
import sys
from fractions import Fraction as F
def rho(n):
    best = [F(3, 2), None]
    b = [0]; used = set()
    def rec(k, cur):
        # cur = max_{1<=i<k} b_i/i^2
        x = b[-1] + 1
        while F(x, k * k) < best[0]:
            ds = [x - y for y in b]
            if not any(d in used for d in ds):
                v = max(cur, F(x, k * k))
                if k == n:
                    best[0] = v; best[1] = b + [x]
                else:
                    used.update(ds); b.append(x)
                    rec(k + 1, v)
                    b.pop(); used.difference_update(ds)
                    if cur >= best[0]: return
            x += 1
    rec(1, F(0))
    return best
for n in range(1, int(sys.argv[1]) + 1):
    v, w = rho(n)
    print(n, v, w, flush=True)
