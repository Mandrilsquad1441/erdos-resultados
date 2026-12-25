# Method 3: literal transcription of eq. (4.1) of the site's report, trial-division primality.
# R(H) = max_{H<=m<n<=2H} #{1<=a<=floor(m/2): m-a and n-a prime} / pi(floor(m/2))
# Ties: first maximiser in the order m ascending, then n ascending (strict improvement).
import sys
from fractions import Fraction
def isprime(k):
    if k < 2: return False
    i = 2
    while i * i <= k:
        if k % i == 0: return False
        i += 1
    return True
def pi(x): return sum(1 for k in range(2, x + 1) if isprime(k))
def R(H):
    best = None
    for m in range(H, 2 * H + 1):
        den = pi(m // 2)
        for n in range(m + 1, 2 * H + 1):
            cnt = sum(1 for a in range(1, m // 2 + 1) if isprime(m - a) and isprime(n - a))
            r = Fraction(cnt, den)
            if best is None or r > best[0]:
                best = (r, cnt, den, m, n)
    return best
for H in map(int, sys.argv[1:]):
    r, cnt, den, m, n = R(H)
    print("H=%d R=%d/%d=%.9f m=%d n=%d d=%d" % (H, cnt, den, cnt / den, m, n, n - m))
