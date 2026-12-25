# check3.py -- Program C (Python standard library only, independent of A and B).
# For each n read from a file, factors the window n+1 .. n+K (K = 2560) by a small segmented
# sieve with all primes <= sqrt(n+K) and checks tau(n+k) <= 3k for every k <= K.
# By Lemma 1 of the write-up this decides n in A_3 for n <= 1e12.
import sys
from math import isqrt
K = 2560
ns = [int(l) for l in open(sys.argv[1]) if l.strip()]
lo = int(sys.argv[2]) if len(sys.argv) > 2 else 0
ns = [n for n in ns if n > lo]
top = max(ns) + K
L = isqrt(top) + 1
f = bytearray([1]) * (L + 1); f[0] = f[1] = 0
for i in range(2, isqrt(L) + 1):
    if f[i]: f[i * i::i] = bytearray(len(f[i * i::i]))
primes = [i for i in range(L + 1) if f[i]]
ok = 0; bad = []
for n in ns:
    rem = list(range(n + 1, n + K + 1)); tau = [1] * K
    lim = isqrt(n + K)
    for p in primes:
        if p > lim: break
        i = (-(n + 1)) % p
        while i < K:
            e = 0; r = rem[i]
            while r % p == 0: r //= p; e += 1
            rem[i] = r; tau[i] *= e + 1
            i += p
    good = True
    for i in range(K):
        t = tau[i] * (2 if rem[i] > 1 else 1)
        if t > 3 * (i + 1): good = False; break
    if good: ok += 1
    else: bad.append(n)
print('checked %d values > %d: %d satisfy tau(n+k) <= 3k for all k <= %d; failures: %s' % (len(ns), lo, ok, K, bad[:10]))
