#!/usr/bin/env python3
"""Erdos #626, upper constants for k = 5, k = 6 and k >= 33 (program 1 of 2).

Standard library only.  Run:  python3 -I constantes_626.py

1. Exact rational algebra (fractions.Fraction): turns the potential
   theorems of Postle (k = 5), Gao--Postle (k = 6) and
   Gould--Larsen--Postle (k >= 33) into lower bounds for the number of
   edges of triangle-free 5-critical, K4-free 6-critical and
   K_{k-2}-free k-critical graphs.
2. The two-point degree mixture that minimises
       sum_v d_v log(d_v - 1) / sum_v d_v
   for integer degrees >= k-1 with a given mean (convexity), and the
   resulting upper constants 2/log(Lambda), in floating point.
3. Comparison with the constants 2/log(Lambda_k) of the verified
   submission 3fxueb (jartox11), recomputed from its closed formula.
"""
from fractions import Fraction as Fr
import math


def edge_bound_from_potential(a, b, c, eps, P):
    """Potential p(G) = (a+eps)|V| - b|E| - delta*T(G).  For a k-critical
    graph that is not k-Ore and has T(G) = 0 the theorems give
    p(G) <= c - P, i.e.  |E| >= ((a+eps)|V| - c + P)/b.
    Returns (slope, intercept) of this affine bound in |V|.
    Postle (k=5) uses (a,b,c) = (9,4,5); Gao--Postle (k=6) use the
    Kostochka--Yancey normalisation (a,b,c) = ((k-2)(k+1), 2(k-1), k(k-3))
    = (28,10,18)."""
    slope = (Fr(a) + eps) / b
    intercept = (-Fr(c) + P) / b
    return slope, intercept


def ky_bound(k):
    """Kostochka--Yancey: |E| >= (k/2 - 1/(k-1))|V| - k(k-3)/(2(k-1))."""
    return Fr(k, 2) - Fr(1, k - 1), -Fr(k * (k - 3), 2 * (k - 1))


def mixture(k, mean):
    """Two consecutive integer degrees j, j+1 (j >= k-1) with the given
    mean; returns (j, weight of j, weight of j+1)."""
    j = max(k - 1, math.floor(mean))
    w1 = mean - j          # weight of degree j+1
    w0 = 1 - w1            # weight of degree j
    assert 0 <= w0 <= 1 and 0 <= w1 <= 1
    return j, w0, w1


def log_lambda(k, mean):
    """log Lambda = sum f_d d log(d-1) / sum f_d d at the mixture."""
    j, w0, w1 = mixture(k, mean)
    num = float(w0) * j * math.log(j - 1) + float(w1) * (j + 1) * math.log(j)
    return num / float(mean)


def jartox_constant(k):
    """Closed formula of submission 3fxueb: a = 2(k-1)/((k+1)(k-2)),
    Lambda_k = (k-2)^a (k-1)^(1-a); upper constant 2/log Lambda_k."""
    a = 2 * (k - 1) / ((k + 1) * (k - 2))
    return 2 / (a * math.log(k - 2) + (1 - a) * math.log(k - 1))


def main():
    print("== 1. Edge bounds (exact) ==")
    # Postle, Eur. J. Combin. 66 (2017), Theorem 'Main' (arXiv 1602.03098v2):
    # epsilon = 1/21, delta = 8*epsilon, P = 6*delta = 48*epsilon, k = 5.
    e5, P5 = Fr(1, 21), Fr(48, 21)
    s5, c5 = edge_bound_from_potential(9, 4, 5, e5, P5)
    # Gao--Postle, arXiv 1811.02940, Theorem 'MAINTHM':
    # epsilon = 1/105, delta = 10/105, P = 20/21, k = 6.
    e6, P6 = Fr(1, 105), Fr(20, 21)
    s6, c6 = edge_bound_from_potential(28, 10, 18, e6, P6)
    for k, (s, c) in ((5, (s5, c5)), (6, (s6, c6))):
        ks, kc = ky_bound(k)
        print(f"k={k}: KY      |E| >= {ks}|V| + ({kc})")
        print(f"k={k}: new     |E| >= {s}|V| + ({c})   slope gain = {s - ks}")
    assert s5 == Fr(9, 4) + Fr(1, 84) and c5 == Fr(-5, 4) + Fr(4, 7)
    assert s6 == Fr(14, 5) + Fr(1, 1050) and c6 == Fr(-9, 5) + Fr(2, 21)
    # 5-Ore / 6-Ore graphs other than K_k have T >= 2 + (|V|-1)/(k-1) > 0
    # (Postle, Lemma '5OrePot'; Gao--Postle, Lemma at line 228 of the
    # source), and K_5, K_6 contain triangles, so a triangle-free
    # 5-critical (K4-free 6-critical) graph is not Ore and has T = 0.

    print("\n== 2. Asymptotic average degree and Lambda ==")
    rows = []
    for k, slope in ((4, None), (5, s5), (6, s6)):
        ky_mean = 2 * ky_bound(k)[0]
        new_mean = 2 * slope if slope is not None else ky_mean
        for label, mean in (("KY", ky_mean), ("new", new_mean)):
            j, w0, w1 = mixture(k, mean)
            L = log_lambda(k, mean)
            const = 2 / L
            rows.append((k, label, mean, j, w0, w1, math.exp(L), const))
            print(f"k={k} {label:3s} mean={mean} = {float(mean):.6f}  "
                  f"degrees {j}:{w0}, {j+1}:{w1}  Lambda={math.exp(L):.6f}  "
                  f"2/log Lambda={const:.6f}")
        print(f"k={k} jartox11 closed formula 2/log Lambda_k = {jartox_constant(k):.6f}")

    print("\n== 3. Closed forms ==")
    c5_closed = 38 / (8 * math.log(3) + 22 * math.log(2))
    c6_closed = 5882 / (2090 * math.log(2) + 1896 * math.log(5))
    print(f"k=5: 38/(8 log 3 + 22 log 2)          = {c5_closed:.10f}")
    print(f"k=6: 5882/(2090 log 2 + 1896 log 5)   = {c6_closed:.10f}")
    new5 = [r for r in rows if r[0] == 5 and r[1] == "new"][0][7]
    new6 = [r for r in rows if r[0] == 6 and r[1] == "new"][0][7]
    assert abs(new5 - c5_closed) < 1e-12 and abs(new6 - c6_closed) < 1e-12
    assert c5_closed < jartox_constant(5) and c6_closed < jartox_constant(6)
    print(f"k=5: improvement {jartox_constant(5) - c5_closed:.6f}")
    print(f"k=6: improvement {jartox_constant(6) - c6_closed:.6f}")

    print("\n== 3b. k >= 33 (Gould--Larsen--Postle, explicit epsilon) ==")
    # JCTB 156 (2022), arXiv 2107.00976v1, Definition 'potential' and
    # Theorem 'Main1': eps = 4/(k^3-2k^2+3k), delta = (k-1) eps, and every
    # k-critical graph that is not k-Ore satisfies
    # rho(G) <= k(k-3) - 2(k-1) for k >= 33.  K_{k-2}-free => T = 0 and
    # not k-Ore.
    def unified(k, eta):
        """2/log Lambda for mean k - (2-eta)/(k-1): closed form
        2(k^2-k-2+eta) / ((2-eta)(k-1)log(k-2) + (k-3+eta) k log(k-1))."""
        return 2 * (k * k - k - 2 + eta) / (
            (2 - eta) * (k - 1) * math.log(k - 2)
            + (k - 3 + eta) * k * math.log(k - 1))
    assert abs(unified(5, 2 / 21) - c5_closed) < 1e-12
    assert abs(unified(6, 1 / 105) - c6_closed) < 1e-12
    for k in range(4, 40):
        assert abs(unified(k, 0.0) - jartox_constant(k)) < 1e-12
    worst = None
    for k in range(33, 301):   # float check; Decimal check in program 2
        eps = Fr(4, k ** 3 - 2 * k ** 2 + 3 * k)
        s, c = edge_bound_from_potential((k - 2) * (k + 1), 2 * (k - 1),
                                         k * (k - 3), eps, Fr(2 * (k - 1)))
        ks, kc = ky_bound(k)
        assert s - ks == eps / (2 * (k - 1))
        mean = 2 * s
        assert mean == k - Fr(2, k - 1) + eps / (k - 1)
        new = 2 / log_lambda(k, mean)
        assert abs(new - unified(k, float(eps))) < 1e-12
        old = jartox_constant(k)
        assert new < old, k
        if k in (33, 34, 40, 50, 100, 200, 300):
            print(f"k={k}: eps={eps}  mean gain={float(eps/(k-1)):.3e}  "
                  f"3fxueb {old:.12f}  new {new:.12f}  diff {old-new:.3e}")
    print("k = 33..300: new constant < 3fxueb constant for every k")

    print("\n== 4. Monotonicity used in the proof ==")
    # On [j, j+1] the derivative of phi_hat(x)/x has the sign of
    # j*(phi(j+1)-phi(j)) - phi(j) = j(j+1) log(j/(j-1)) > 0.
    for j in range(2, 60):
        phi = lambda x: x * math.log(x - 1)
        lhs = j * (phi(j + 1) - phi(j)) - phi(j)
        rhs = j * (j + 1) * math.log(j / (j - 1))
        assert abs(lhs - rhs) < 1e-9 * max(1.0, abs(rhs)) and rhs > 0
    print("checked j = 2..59: j*(phi(j+1)-phi(j)) - phi(j) = j(j+1)log(j/(j-1)) > 0")
    print("ALL CHECKS PASSED")


if __name__ == "__main__":
    main()
