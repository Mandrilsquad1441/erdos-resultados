#!/usr/bin/env python3
"""Literal check of B(n) for small n: the set of ALL values N = sum_k d_k*L/k (d_k in {-1,0,1})
is built as a boolean array over [-L*H_n, L*H_n]; B(n) is its least positive element.
No decomposition, no congruences. Usage: python3 -I brute317.py nmax"""
import sys, site
sys.path.append(site.getusersitepackages())
import numpy as np
from math import gcd
nmax = int(sys.argv[1])
for n in range(1, nmax + 1):
    L = 1
    for k in range(1, n + 1): L = L * k // gcd(L, k)
    R = sum(L // k for k in range(1, n + 1))
    a = np.zeros(2 * R + 1, dtype=bool); a[R] = True
    for k in range(1, n + 1):
        s = L // k; b = a.copy(); b[s:] |= a[:-s]; b[:-s] |= a[s:]; a = b
    pos = np.nonzero(a[R + 1:])[0]
    print(n, int(pos[0]) + 1)
