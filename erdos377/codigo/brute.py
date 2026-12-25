# brute.py -- literal brute force for Erdos #377 on small n.
# For every n <= M: compute C(2n,n) exactly (math.comb), test every prime
# p <= n for divisibility, and form
#   f(n) = sum 1/p (exact Fraction) and W(n) = sum floor(2^60/p).
# Prints the same word-wise FNV hash of the W stream as recA/intB at
# n = 10, 100, 1000, ..., the record list, and the exact maximiser.
import sys, math
from fractions import Fraction

M = int(sys.argv[1]) if len(sys.argv) > 1 else 10000
S = 1 << 60
MASK = (1 << 64) - 1
# primes by trial division (independent of any sieve code)
primes = [p for p in range(2, M + 1) if all(p % d for d in range(2, int(p ** 0.5) + 1))]
h = 1469598103934665603
best = None
rec = -1
recs = []
checks = {}
Wdump = {}
for n in range(1, M + 1):
    B = math.comb(2 * n, n)
    W = 0
    f = Fraction(0)
    for p in primes:
        if p > n:
            break
        if B % p != 0:
            W += S // p
            f += Fraction(1, p)
    h = ((h ^ W) * 0x100000001b3) & MASK
    if W > rec:
        rec = W
        recs.append(n)
    if best is None or f > best[1]:
        best = (n, f, W)
    if n in (10, 100, 1000, 10000, 100000):
        checks[n] = h
    if n <= 50 or n in (756, 3160, 3250):
        Wdump[n] = (W, f)
print("M", M)
print("hash checkpoints", checks)
print("W-record positions", recs)
n, f, W = best
print("exact maximiser n =", n, "W =", W)
print("f =", f.numerator, "/", f.denominator)
# 40 decimal digits of f
q = f.numerator * 10 ** 40 // f.denominator
s = str(q)
print("f ~", s[:-40] + "." + s[-40:])
print("check f(7) = 12/35:", Wdump[7][1] == Fraction(12, 35), " f(10) = 71/105:", Wdump[10][1] == Fraction(71, 105))
