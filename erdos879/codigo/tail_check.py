#!/usr/bin/env python3
# Analytic tail of the Supply inequalities (write-up, Lemma 5), for real y >= Y0 = 10^9.
# Dusart (1999):  pi(x) >= x/ln x (1 + 1/ln x)  (x >= 599),   pi(x) <= x/ln x (1 + c/ln x), c = 1.2762  (x > 1).
# For coefficients a1 = u/v, a2 = v/(u K), d_i = -ln a_i, L = ln y, the inequality pi(a1 y) + 1 + pi(a2 y) <= pi(y) follows from
#   phi(L) = 1 - a1 - a2 + 1/L - a1 (d1+c)/(L-d1) - a2 (d2+c)/(L-d2) - a1 d1 c/(L-d1)^2 - a2 d2 c/(L-d2)^2 - 2 L e^{-L} > 0   (the 2 covers the "+1" and pi(y-1) >= pi(y)-1),
# and phi is increasing for L > max(d1, d2, 1) as soon as a1 (d1+c) + a2 (d2+c) >= 1.
from fractions import Fraction as F
from math import log, exp
c = 1.2762
def phi(a1, a2, L):
    d1, d2 = -log(a1), -log(a2)
    return 1 - a1 - a2 + 1 / L - a1 * (d1 + c) / (L - d1) - a2 * (d2 + c) / (L - d2) - a1 * d1 * c / (L - d1) ** 2 - a2 * d2 * c / (L - d2) ** 2 - 2 * L * exp(-L)
L0 = log(1e9)
for name, a1, a2 in (("Supply(5,9,6)", 5 / 9, 3 / 10), ("Supply(12,13,48)", 12 / 13, 13 / 576)):
    d1, d2 = -log(a1), -log(a2)
    mono = a1 * (d1 + c) + a2 * (d2 + c)
    vals = [phi(a1, a2, L0 + k) for k in range(0, 200)]
    print("%s: a1=%.6f a2=%.6f  a1(d1+c)+a2(d2+c)=%.4f (>=1: %s)  phi(ln 1e9)=%.5f  min phi on sampled L=ln(1e9)+k, k<200: %.5f  limit=%.5f"
          % (name, a1, a2, mono, mono >= 1, phi(a1, a2, L0), min(vals), 1 - a1 - a2))
    assert mono >= 1 and phi(a1, a2, L0) > 0.03 and all(vals[i] <= vals[i + 1] + 1e-15 for i in range(len(vals) - 1))
print("OK")
