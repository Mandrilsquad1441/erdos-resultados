#!/usr/bin/env python3
# Erdos #889: spot check far from the C programs.  For chosen and random n it finds, by trial division
# with the primes < 10^5, the least k with three known distinct primes > k dividing n+k
# (primes < 10^5 that divide n+k, plus one more if the cofactor is > 1: every prime of the cofactor is > 10^5 > k).
# usage: python3 -I spot889.py [count] [seed]
import sys, random
L = 100000
sv = bytearray([1]) * L; sv[0] = sv[1] = 0
for i in range(2, 317):
    if sv[i]: sv[i*i::i] = bytes(len(range(i*i, L, i)))
PR = [i for i in range(L) if sv[i]]
def known_primes(m):
    r = []
    for p in PR:
        if p * p > m: break
        if m % p == 0:
            r.append(p)
            while m % p == 0: m //= p
    if m > 1: r.append(m)          # m > 1 here: either a prime, or a product of primes > 10^5 (counted once)
    return r
def witness(n):
    for k in range(0, 5000):
        f = known_primes(n + k)
        big = [p for p in f if p > k]
        if len(big) >= 3: return k, f
    return None
cnt = int(sys.argv[1]) if len(sys.argv) > 1 else 300
random.seed(int(sys.argv[2]) if len(sys.argv) > 2 else 889)
fixed = [14433527, 10**12, 10**13, 10**13 + 1, 10**14, 10**15 - 1, 10**15]
worst = (0, 0)
for n in fixed + [random.randrange(10**13, 10**15 + 1) for _ in range(cnt)]:
    w = witness(n)
    assert w is not None, n
    if n in fixed: print("n = %d: k = %d, n+k has the primes %s (cofactor counted once)" % (n, w[0], w[1]))
    if w[0] > worst[0]: worst = (w[0], n)
print("%d random n in [10^13, 10^15]: all have a witness; largest least k found: %d (n = %d)" % (cnt, worst[0], worst[1]))
