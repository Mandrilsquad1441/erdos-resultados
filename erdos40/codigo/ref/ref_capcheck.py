#!/usr/bin/env python3
"""Independent exact re-check of the capped certificate (difference-count caps only), plus sanity tests.
usage: ref_capcheck.py m u lamfile      (lamfile: Lam_y = 2*lam_y, one integer per y in Y)"""
import sys, random
from fractions import Fraction as Fr
sys.path.insert(0, __file__.rsplit('/', 1)[0])
from ref_exact import c_direct, UB
from ref_tests import window_energy, random_bounded_set


def fub(n):
    k = 1
    while (k + 1) * k // 2 - (k - 1) <= n - 1:
        k += 1
    return k


def caps(m, u):
    L, R = -u + 1, m * m
    return [fub(min(y + u - 1, R) - max(y, 0) + 1) for y in range(L, R + 1)]


def capped_LB(m, u, lam, c, U):
    # Abel form: 2[lam_R u m + sum_{y=L+1}^R (lam_{y-1}-lam_y) c(y)] + sum_y min_{0<=w<=U_y} (w^2 - 2 lam_y w)
    nY = len(lam)
    assert all(lam[j] <= lam[j - 1] for j in range(1, nY))
    S = lam[-1] * (u * m) + sum((lam[j - 1] - lam[j]) * c[j] for j in range(1, nY))
    tot = 2 * S
    for l, Uy in zip(lam, U):
        tot += min(w * w - 2 * l * w for w in range(0, Uy + 1))
    return tot


def windows(A, u, m):
    L, R = -u + 1, m * m
    S = set(A)
    w, out = sum(1 for a in A if L <= a <= L + u - 1), []
    for y in range(L, R + 1):
        out.append(w)
        if y in S: w -= 1
        if y + u in S: w += 1
    return out


if __name__ == "__main__":
    m, u, fn = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3]
    lam = [Fr(int(x), 2) for x in open(fn)]
    c = c_direct(m, u)
    U = caps(m, u)
    assert len(lam) == len(U) == len(c) - 1
    lb = capped_LB(m, u, lam, c, U)
    ub = UB(m, u)
    print(f"[exact] m={m} u={u}: capped LB = {lb} , UB = {ub}, LB-UB = {lb-ub}, certified={lb>ub}")
    # sanity: the lemma Fub vs brute force max weak Sidon size in n consecutive integers, small n
    def maxws(n):
        best = 0
        def rec(start, cur, sums):
            nonlocal best
            best = max(best, len(cur))
            for x in range(start, n):
                new = [a + x for a in cur]
                if any(s in sums for s in new) or len(set(new)) < len(new):
                    continue
                rec(x + 1, cur + [x], sums | set(new))
        rec(0, [], set())
        return best
    print("[lemma] n, brute max weak Sidon in [0,n-1], Fub(n):", [(n, maxws(n), fub(n)) for n in range(1, 23)])
    assert all(maxws(n) <= fub(n) for n in range(1, 23))
    # sanity (3): sets with a_k<=k^2 whose windows respect the caps: capped LB(lam) <= sum w^2
    rng = random.Random(7)
    tested = skipped = 0
    worst = None
    cands = [[k * k for k in range(1, m + 1)], [k * k - 1 for k in range(1, m + 1)]]
    for t in range(300):
        # random perturbations of the squares, kept increasing, >=0, a_k<=k^2
        A = []
        for k in range(1, m + 1):
            lo = (A[-1] + 1) if A else 0
            hi = k * k
            A.append(rng.randint(max(lo, hi - rng.choice([0, 3, 10, 40, 200])), hi))
        cands.append(A)
    for t in range(50):
        cands.append(random_bounded_set(m, rng))
    for A in cands:
        assert A[0] >= 0 and all(A[i] < A[i + 1] for i in range(m - 1)) and all(A[k - 1] <= k * k for k in range(1, m + 1))
        w = windows(A, u, m)
        if any(wy > Uy for wy, Uy in zip(w, U)):
            skipped += 1
            continue
        E = sum(x * x for x in w)
        assert E == window_energy(A, u)
        gap = E - lb
        worst = gap if worst is None or gap < worst else worst
        assert gap >= 0, ("capped LB exceeds actual energy!", A)
        tested += 1
    print(f"[sanity m={m},u={u}] sets respecting caps tested={tested} (skipped {skipped} violating caps); min (sum w^2 - capped LB) = {worst}")
