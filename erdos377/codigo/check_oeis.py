# check_oeis.py -- compare the literal f(n) (math.comb + trial-division primes, exact
# fractions) with OEIS A334074/A334075 (numerator/denominator of f(n)), n <= 3844.
import sys, math
from fractions import Fraction
num = dict(map(int, l.split()) for l in open(sys.argv[1]) if l.strip() and not l.startswith('#'))
den = dict(map(int, l.split()) for l in open(sys.argv[2]) if l.strip() and not l.startswith('#'))
M = max(num)
primes = [p for p in range(2, M + 1) if all(p % d for d in range(2, int(p ** 0.5) + 1))]
bad = 0
for n in range(1, M + 1):
    B = math.comb(2 * n, n)
    f = sum((Fraction(1, p) for p in primes if p <= n and B % p), Fraction(0))
    if Fraction(num[n], den[n]) != f:
        bad += 1
        print("mismatch", n)
print("compared n = 1 ..", M, "mismatches:", bad)
