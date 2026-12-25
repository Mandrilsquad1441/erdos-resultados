# Erdos #428, M4: exact R(H) of the site's report (eq. 4.1).  usage: python3 quick.py 100 1000 10000
# N(m,n) = #{primes p in [ceil(m/2), m-1] with p+d prime}, d = n-m.  For fixed d the ratio N/pi(floor(m/2))
# does not increase between arrivals of pairs (p,p+d), so only m = H and m = p+1 (p >= H a pair) are tested.
# Ties: largest ratio, then smallest m, then smallest n.
import sys
import numpy as np
from fractions import Fraction
def R(H):
    X = 2 * H + 1
    s = np.ones(X + 1, dtype=bool); s[:2] = False
    for i in range(2, int(X ** 0.5) + 1):
        if s[i]: s[i * i::i] = False
    pi = np.cumsum(s); best = (Fraction(-1), 0, 0, 0, 0)
    for d in range(2, H + 1, 2):        # odd d give N = 0 for H >= 10
        pair = np.zeros(X + 1, dtype=np.int64)
        pair[:X + 1 - d] = s[:X + 1 - d] & s[d:]
        F = np.cumsum(pair)              # F[x] = #pairs (p, p+d) with p <= x
        ps = np.nonzero(pair[H:2 * H - d])[0] + H
        ms = np.concatenate(([H], ps + 1))   # candidates m
        num = F[ms - 1] - F[(ms + 1) // 2 - 1]; den = pi[ms // 2]
        k = int(np.argmax(num / den))
        while True:                      # exact maximum
            diff = num * den[k] - num[k] * den
            if diff.max() > 0: k = int(np.argmax(diff))
            else: break
        k = int(np.nonzero(diff == 0)[0][0])  # smallest m among ties
        r = Fraction(int(num[k]), int(den[k]))
        if (r, -int(ms[k]), -int(ms[k] + d)) > (best[0], -best[1], -best[2]):
            best = (r, int(ms[k]), int(ms[k] + d), int(num[k]), int(den[k]))
    return best
for H in map(int, sys.argv[1:]):
    r, m, n, a, b = R(H)
    print("H=%d R=%d/%d=%.9f m=%d n=%d d=%d" % (H, a, b, a / b, m, n, n - m))
