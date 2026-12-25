# Brute force checks for Erdos #236.  (1) literal trial division for all n <= N1;
# (2) numpy sieve for n = 6t+3 <= N2, histogram of f.
import sys, site; sys.path.append(site.getusersitepackages()) if hasattr(site,"getusersitepackages") else None
import numpy as np
from math import isqrt
def isprime_td(m):
    if m < 2: return False
    if m % 2 == 0: return m == 2
    for d in range(3, isqrt(m)+1, 2):
        if m % d == 0: return False
    return True
def f_td(n):
    c, p = 0, 1
    while p < n:
        c += isprime_td(n-p); p <<= 1
    return c
N1 = int(sys.argv[1]); N2 = int(sys.argv[2])
# (1) literal, all n (not only 6t+3): check parity lemma and mod-3 bound too
h1 = {}; bad = 0; tight = {}
for n in range(1, N1+1):
    f = f_td(n)
    if n % 6 == 3 and n > 3: h1[f] = h1.get(f, 0) + 1
    if n % 2 == 0 and f > 2: bad += 1
    K = n.bit_length() - 1 if (1 << (n.bit_length()-1)) < n else n.bit_length() - 2  # max k with 2^k < n
    if n % 3 and n % 2 and n > 3:
        # bound: n%3==1 -> odd k in [1,K] + 1 ; n%3==2 -> even k in [2,K] + 1
        b = K//2 + 1                      # Lemma 1: f(n) <= floor(K/2) + 1 when 3 does not divide n
        if f > b: bad += 1
        if f == b: tight[n % 3] = tight.get(n % 3, 0) + 1
print("LITERAL N1=%d violations=%d tight(by n mod 3)=%s" % (N1, bad, sorted(tight.items())))
for v in sorted(h1): print("LIT f=%d %d" % (v, h1[v]))
# (2) numpy
s = np.ones(N2+1, dtype=bool); s[:2] = False
for p in range(2, isqrt(N2)+1):
    if s[p]: s[p*p::p] = False
n = np.arange(9, N2+1, 6, dtype=np.int64)
f = np.zeros(n.shape, dtype=np.int32)
k = 0
while (1 << k) < N2:
    m = n - (1 << k); ok = m > 0
    f[ok] += s[m[ok]]
    k += 1
vals, cnts = np.unique(f, return_counts=True)
for v, c in zip(vals, cnts): print("NP f=%d %d" % (v, c))
