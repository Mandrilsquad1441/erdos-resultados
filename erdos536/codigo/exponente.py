# Erdos 536: the critical exponent c*.
# I(c) = int_{1/2}^{1} (1-t)^(-c) dt/t = sum_{k>=0} 2^-(k+1-c) / (k+1-c)   (substitute s=1-t, expand 1/(1-s)).
# c* is the unique c in (0,1) with I(c) = 1.  Exact rational arithmetic is not possible (2^c), so we use
# 60-digit decimals and bound the tail of the series by a geometric series.
from decimal import Decimal, getcontext
getcontext().prec = 60
def I_bounds(c, K=200):
    c = Decimal(c); two = Decimal(2)
    s = Decimal(0)
    for k in range(K):
        e = Decimal(k + 1) - c
        s += two ** (-e) / e
    # tail: sum_{k>=K} 2^-(k+1-c)/(k+1-c) <= 2^-(K-c) / (K+1-c)
    tail = two ** (-(Decimal(K) - c)) / (Decimal(K + 1) - c)
    return s, s + tail
for c in ("0", "0.2228", "0.22282", "0.22283", "0.2229", "0.5"):
    lo, hi = I_bounds(c)
    print("c=%s  I(c) in [%.15f, %.15f]" % (c, lo, hi))
lo, hi = Decimal("0.2"), Decimal("0.3")
for _ in range(120):
    mid = (lo + hi) / 2
    if I_bounds(mid)[0] > 1: hi = mid
    else: lo = mid
print("c* = %.12f (bisection on the truncated series)" % lo)
