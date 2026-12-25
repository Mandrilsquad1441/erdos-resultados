# Explicit lower bound for R(H) from Lemma A (Cauchy-Schwarz / Fejer kernel), exact rationals.
# m = H, T = primes in [ceil(H/2), H-1], s = |T|, U = floor(H/2), pi0 = pi(floor(H/2)).
# For Q = primorial (all prime factors < ceil(H/2)) and integer L with Q < L <= H+1:
#   max_{1<=d<L, Q|d} #{t in T: t+d in T} >= ceil( (L^2 s^2/(phi(Q)(U+L-1)) - L s) / (2*sum_{k>=1,kQ<L}(L-kQ)) )
# and N(H,d) >= that count, n = H+d <= 2H, so R(H) >= ceil(...)/pi0.
# input lines: H s pi0   (exact prime counts computed elsewhere)
import sys
from fractions import Fraction
SMALLP = [2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97]
def bound(H, s, pi0):
    U = H // 2; best = (Fraction(0), None, None, 0)
    Q = 1; phi = 1
    for p in SMALLP:
        if p >= (H + 1) // 2: break
        Q *= p; phi *= p - 1
        if Q >= H: break
        # f(L) is unimodal in practice; scan a geometric grid, then refine around the best
        def val(L):
            K = (L - 1) // Q
            if K < 1: return Fraction(-1)
            W = 2 * (K * L - Q * K * (K + 1) // 2)
            num = Fraction(L * L * s * s, phi * (U + L - 1)) - L * s
            if num <= 0: return Fraction(0)
            c = -((-num) // W)          # ceil(num/W), integer
            return Fraction(c, pi0)
        grid = sorted(set(int(Q * 1.05 ** i) + 1 for i in range(0, 2000) if Q * 1.05 ** i + 1 <= H + 1))
        bl = max(grid, key=val)
        lo, hi = max(Q + 1, int(bl / 1.1)), min(H + 1, int(bl * 1.1) + 2)
        # integer ternary-ish refinement (val is integer-ceil so plateaus; do a local scan with step)
        step = max(1, (hi - lo) // 2000)
        cand = range(lo, hi + 1, step)
        bl = max(cand, key=val)
        for L in range(max(Q + 1, bl - step), min(H + 1, bl + step) + 1):
            v = val(L)
            if v > best[0]: best = (v, Q, L, v * pi0)
    return best
for line in sys.stdin:
    if not line.strip(): continue
    H, s, pi0 = map(int, line.split()[:3])
    v, Q, L, cnt = bound(H, s, pi0)
    print("H=%d s=%d pi0=%d  lower bound R(H) >= %d/%d = %.6f  (Q=%d, L=%d)" % (H, s, pi0, cnt, pi0, float(v), Q, L))
