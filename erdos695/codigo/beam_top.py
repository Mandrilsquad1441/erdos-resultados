#!/usr/bin/env python3
"""beam_top.py -- continue the 695 beam search above 2^63 with Python integers (heuristic).

usage: python3 -I beam_top.py DUMP L0 H W K
  DUMP: file written by beam695d ("level p parent" lines); the primes of level L0 are read
        (each has Pratt height >= L0 by construction).
  For L = L0+1 .. H: candidates p = m*q + 1 (q in level L-1, m even, 2 <= m <= 2K) that pass a
  small-prime sieve and a strong-probable-prime test to 12 bases; level L keeps the W smallest.
  For the best element of each level the script prints a full chain: the beam parents down to
  level L0, then a longest chain below that element, found by computing exact Pratt heights
  with Pollard-rho factorisation (H(2) = 1, H(p) = 1 + max H(r) over primes r | p-1).
  The chains are certificates to be re-checked by verify695.py; the search proves no minimality.
"""
import sys
from math import gcd
import random

SMALL = [p for p in range(3, 400) if all(p % d for d in range(2, int(p ** .5) + 1))]
BASES = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]


def sprp(n, a):
    d = n - 1; s = 0
    while d % 2 == 0:
        d //= 2; s += 1
    x = pow(a, d, n)
    if x == 1 or x == n - 1:
        return True
    for _ in range(s - 1):
        x = x * x % n
        if x == n - 1:
            return True
    return False


def is_prime(n):
    if n < 2:
        return False
    for p in [2] + SMALL:
        if n % p == 0:
            return n == p
    return all(sprp(n, a) for a in BASES)


def rho(n):
    if n % 2 == 0:
        return 2
    rng = random.Random(n)
    while True:
        y, c, m = rng.randrange(1, n), rng.randrange(1, n), 128
        g = r = q = 1
        while g == 1:
            x = y
            for _ in range(r):
                y = (y * y + c) % n
            k = 0
            while k < r and g == 1:
                ys = y
                for _ in range(min(m, r - k)):
                    y = (y * y + c) % n
                    q = q * abs(x - y) % n
                g = gcd(q, n); k += m
            r *= 2
        if g == n:
            g = 1
            while g == 1:
                ys = (ys * ys + c) % n
                g = gcd(abs(x - ys), n)
        if g != n:
            return g


def factor(n, out):
    if n == 1:
        return
    for p in [2] + SMALL:
        while n % p == 0:
            out.add(p); n //= p
    if n == 1:
        return
    if is_prime(n):
        out.add(n); return
    d = rho(n)
    factor(d, out); factor(n // d, out)


HMEMO = {2: (1, None)}


def height(p):
    """exact Pratt height of the prime p and the prime factor of p-1 realising it."""
    if p in HMEMO:
        return HMEMO[p][0]
    fs = set(); factor(p - 1, fs)
    best, arg = 0, None
    for r in fs:
        h = height(r)
        if h > best:
            best, arg = h, r
    HMEMO[p] = (best + 1, arg)
    return best + 1


def longest_chain(p):
    height(p)
    ch = [p]
    while HMEMO[ch[-1]][1] is not None:
        ch.append(HMEMO[ch[-1]][1])
    return ch[::-1]


def main():
    dump, L0, H, W, K = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5])
    cur = sorted(set(int(l.split()[1]) for l in open(dump) if l.split()[0] == str(L0)))[:W]
    par = {}
    print("level %d: %d primes read, best %d" % (L0, len(cur), cur[0]), flush=True)
    for L in range(L0 + 1, H + 1):
        cand = {}
        for q in cur:
            qr = [(t, q % t) for t in SMALL]
            for m in range(2, 2 * K + 1, 2):
                if any((m * r + 1) % t == 0 for t, r in qr):
                    continue
                p = m * q + 1
                if p in cand:
                    continue
                if sprp(p, 2) and is_prime(p):
                    cand[p] = q
        cur = sorted(cand)[:W]
        for p in cur:
            par[p] = cand[p]
        best = cur[0]
        up = [best]
        while up[-1] in par:
            up.append(par[up[-1]])
        chain = longest_chain(up[-1]) + up[-2::-1]
        print("level %d best %d size %d chain_len %d : %s" % (L, best, len(cur), len(chain), " ".join(map(str, chain))), flush=True)


if __name__ == "__main__":
    main()
