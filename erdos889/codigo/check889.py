#!/usr/bin/env python3
# Erdos #889: independent small-range checks (Python standard library only).
#  (1) definition word for word for n <= 1500;
#  (2) all n <= 2*10^7 with v0(n) <= 2, by a sieve of the three largest prime factors;
#  (3) each listed exception re-checked by trial division for every k with (k+1)(k+2)(k+3) <= n+k.
# usage: python3 -I check889.py [E3_list.txt]
import sys, hashlib
from array import array

SMALL = [p for p in range(2, 4500) if all(p % d for d in range(2, int(p ** 0.5) + 1))]
def prime_factors(m):            # distinct primes of m, for m < 4500^2
    r = []
    for p in SMALL:
        if p * p > m: break
        if m % p == 0:
            r.append(p)
            while m % p == 0: m //= p
    if m > 1: r.append(m)
    return r

# (1) literal definition: primes of n+k that divide none of n, ..., n+k-1
def v_literal(n, k):
    return sum(1 for p in prime_factors(n + k) if all((n + i) % p for i in range(k)))
lit = [n for n in range(1, 1501) if max(v_literal(n, k) for k in range(0, 40)) <= 2]

# (2) sieve.  If v(n,k) >= 3 then (k+1)(k+2)(k+3) <= n+k, so k < 272 for n <= 2*10^7.
N = 20_000_000
T = N + 400
P1 = array('I', bytes(4 * (T + 1))); P2 = array('I', bytes(4 * (T + 1))); P3 = array('I', bytes(4 * (T + 1)))
L = T // 6                       # a prime p > T/6 dividing m <= T leaves m/p <= 5: m has at most two primes, P3(m) = 0
sv = bytearray([1]) * (L + 1); sv[0] = sv[1] = 0
for p in range(2, L + 1):
    if sv[p]:
        sv[p * p::p] = bytes(len(range(p * p, L + 1, p)))
        P3[p::p] = P2[p::p]; P2[p::p] = P1[p::p]; P1[p::p] = array('I', [p]) * (T // p)
exc = []; best = T + 1           # best = min over m' >= m of m' - P3(m'), over m' with P3(m') > 0
for m in range(T, 0, -1):
    q = P3[m]
    if q and m - q < best: best = m - q
    if m <= N and best >= m: exc.append(m)     # no m' >= m with m' - P3(m') < m
exc.reverse()
s = ",".join(map(str, exc)).encode()
print("exceptions n <= %d with v0(n) <= 2: %d, last %d" % (N, len(exc), exc[-1]))
print("sha256 of the comma-separated list:", hashlib.sha256(s).hexdigest())
assert lit == [n for n in exc if n <= 1500], "definition and sieve differ"
print("definition (n <= 1500) agrees with the sieve: %d values" % len(lit))

# (3) trial division on every exception
for n in exc:
    k = 0
    while (k + 1) * (k + 2) * (k + 3) <= n + k:
        assert sum(1 for p in prime_factors(n + k) if p > k) <= 2, (n, k)
        k += 1
print("trial division: v(n,k) <= 2 for every listed n and every admissible k")
if len(sys.argv) > 1:
    other = [int(x) for x in open(sys.argv[1]).read().split()]
    print("file agrees with the sieve" if other == exc else "FILE DIFFERS")
