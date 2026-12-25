# Program D (Python, exact integers): G(alpha,beta) for individual points, computed from
# the point's OWN floor values (not from cell formulas), with Python-int bitsets and the
# propagation lemma applied with the point's actual next terms.
#   floors(n) must return (a_n, b_n) exactly.
import sys
from math import isqrt
from fractions import Fraction as F

def G_point(floors, dmin=6, dmax=40):
    P = 1; S = 0; terms = []
    for n in range(dmax + 1):
        a, b = floors(n)
        terms += [a, b]
        P |= P << a; P |= P << b; S += a + b
        if n < dmin: continue
        an, bn = floors(n + 1)
        # largest m <= S//2 missing
        h = S // 2
        low = P & ((1 << (h + 1)) - 1)
        comp = ~low & ((1 << (h + 1)) - 1)
        comp &= ~1  # ignore m=0
        g = comp.bit_length() - 1 if comp else 0
        W = S - 2 * g - 2
        # lemma: a_N <= W+1, b_N <= W+a_N+1, plus alpha<=beta<=2alpha checked by caller
        if an <= W + 1 and bn <= W + an + 1 and g < min(an, bn):
            return g, n
    return None, dmax

def from_rational(alpha, beta):
    def fl(n):
        return ((alpha.numerator << n) // alpha.denominator, (beta.numerator << n) // beta.denominator)
    return fl

def from_sqrt(A, B):
    def fl(n):
        return (isqrt(A << (2 * n)), isqrt(B << (2 * n)))
    return fl

if __name__ == '__main__':
    g, n = G_point(from_sqrt(200, 300))
    print('(10*sqrt2, 10*sqrt3): G =', g, 'certified at depth', n)
