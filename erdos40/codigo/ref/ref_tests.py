#!/usr/bin/env python3
"""Sanity tests for the window-energy certificate (referee lane).
(i)  sets with a_k <= k^2: sum w^2 >= LB and >= LB_int (exact)
(ii) weak Sidon sets: sum w^2 <= UB; nu(d) <= 2; nu(d)=2 only via 3-APs; |D3| <= m-2
(iii) the m=28 example: weak Sidon, a_k <= k^2, LB <= sum w^2 <= UB for many u
"""
import random
import sys
from fractions import Fraction as F
from collections import Counter

sys.path.insert(0, __file__.rsplit('/', 1)[0])
from ref_exact import c_direct, hull_lambda_fast, LB, UB, distZ2


def window_energy(A, u):
    # direct sliding windows over all y where a window can be nonempty
    S = set(A)
    lo, hi = min(A) - u + 1, max(A)
    w = sum(1 for a in A if lo <= a <= lo + u - 1)
    tot = 0
    y = lo
    while y <= hi:
        tot += w * w
        # move window [y, y+u-1] -> [y+1, y+u]
        if y in S:
            w -= 1
        if (y + u) in S:
            w += 1
        y += 1
    return tot


def pair_formula(A, u):
    m = len(A)
    nu = Counter(b - a for i, a in enumerate(A) for b in A[i + 1:])
    return u * m + 2 * sum(v * (u - d) for d, v in nu.items() if d < u), nu


def is_weak_sidon(A):
    seen = set()
    for i in range(len(A)):
        for j in range(i + 1, len(A)):
            s = A[i] + A[j]
            if s in seen:
                return False
            seen.add(s)
    return True


def max_ordered_r(A):
    r = Counter()
    for a in A:
        for b in A:
            r[a + b] += 1
    return max(r.values())


def check_nu(A, nu):
    S = set(A)
    D3 = [d for d, v in nu.items() if v >= 2]
    assert max(nu.values()) <= 2
    for d in D3:
        pairs = [(a, a + d) for a in A if a + d in S]
        assert len(pairs) == 2
        (p, q), (r, s) = sorted(pairs)
        assert q == r, ("nu=2 not from a 3-AP", d, pairs)
    assert len(D3) <= len(A) - 2
    return len(D3)


def random_bounded_set(m, rng):
    # random strictly increasing a_1<...<a_m, 0<=a_1, a_k<=k^2 (sample backwards)
    A = [0] * m
    hi = m * m
    for k in range(m, 0, -1):
        hi = min(hi, k * k)
        lo = k - 1
        A[k - 1] = rng.randint(lo, hi)
        hi = A[k - 1] - 1
    assert all(A[i] < A[i + 1] for i in range(m - 1)) and A[0] >= 0
    assert all(A[k - 1] <= k * k for k in range(1, m + 1))
    return A


def random_weak_sidon(m, N, rng, tries=10**6):
    A, sums = [], set()
    cand = list(range(N + 1))
    rng.shuffle(cand)
    for x in cand:
        new = [a + x for a in A]
        if any(s in sums for s in new):
            continue
        A.append(x)
        sums.update(new)
        if len(A) == m:
            return sorted(A)
    return None


def greedy_weak_sidon(m):
    A, sums = [], set()
    x = 0
    while len(A) < m:
        new = [a + x for a in A]
        if not any(s in sums for s in new):
            A.append(x)
            sums.update(new)
        x += 1
    return A


def erdos_turan(p):
    return sorted(2 * p * k + (k * k) % p for k in range(p))


def main():
    rng = random.Random(12345)
    m = 130
    us = [1488, 1449, 700, 3000]
    lbs = {}
    for u in us:
        c = c_direct(m, u)
        lam, h = hull_lambda_fast(c)
        lb = LB(m, u, c, lam)
        lbi = lb + sum(distZ2(l) for l in lam)
        lbs[u] = (lb, lbi, UB(m, u))
        print(f"[setup] m={m} u={u}: LB={float(lb):.3f} LBint={float(lbi):.3f} UB={UB(m,u)}")

    print("\n(i) bounded sets, need sum w^2 >= LBint >= LB")
    sets = {"a_k=k^2": [k * k for k in range(1, m + 1)],
            "a_k=k^2-1": [k * k - 1 for k in range(1, m + 1)],
            "a_k=k-1": list(range(m)),
            "a_k=floor(k^2/2)": [k * k // 2 for k in range(1, m + 1)]}
    for t in range(8):
        sets[f"random#{t}"] = random_bounded_set(m, rng)
    worst = None
    for name, A in sets.items():
        assert all(A[k - 1] <= (k) ** 2 for k in range(1, m + 1)) and A[0] >= 0
        for u in us:
            E = window_energy(A, u)
            E2, _ = pair_formula(A, u)
            assert E == E2, "window identity (2) failed"
            lb, lbi, ub = lbs[u]
            ok = E >= lbi >= lb
            gap = E - lbi
            worst = gap if worst is None or gap < worst else worst
            print(f"  {name:18s} u={u:5d} sumw2={E:9d} LBint={float(lbi):12.2f} gap={float(gap):10.2f} ok={ok}")
            assert ok
    print(f"  min gap (sum w^2 - LBint) over tests: {float(worst):.3f}")

    print("\n(ii) weak Sidon sets of size 130, need sum w^2 <= UB, nu checks")
    ws = {"greedy(r<=3)": greedy_weak_sidon(m),
          "ErdosTuran p=131 (first 130)": erdos_turan(131)[:m]}
    for t, N in enumerate([12000, 20000, 40000, 100000]):
        A = random_weak_sidon(m, N, rng)
        if A:
            ws[f"random N={N}"] = A
    # weak Sidon set with many 3-APs: greedy but prefer x making 3-AP? take greedy set itself (has 3-APs) and report T
    for name, A in ws.items():
        assert is_weak_sidon(A) and max_ordered_r(A) <= 3
        for u in [2, 10, 100, 500, 1449, 1488, 3000, 10000]:
            E = window_energy(A, u)
            E2, nu = pair_formula(A, u)
            assert E == E2
            ub = UB(m, u)
            T = check_nu(A, nu)
            print(f"  {name:30s} max={max(A):6d} T=|D3|={T:3d} u={u:5d} sumw2={E:9d} UB={ub:9d} slack={ub-E:9d} ok={E<=ub}")
            assert E <= ub

    print("\n(iii) m=28 example")
    A28 = [0, 2, 3, 4, 8, 13, 22, 34, 46, 79, 107, 124, 160, 175, 224, 240, 247, 307, 355, 390, 417, 444, 503, 572,
           609, 667, 706, 758]
    assert len(A28) == 28
    print("  weak Sidon:", is_weak_sidon(A28), " max ordered r:", max_ordered_r(A28),
          " a_k<=k^2:", all(A28[k - 1] <= k * k for k in range(1, 29)), " a_1>=0:", A28[0] >= 0)
    _, nu = pair_formula(A28, 1)
    print("  |D3| =", check_nu(A28, nu))
    bad = 0
    for u in list(range(1, 60)) + [80, 100, 150, 200, 300, 400, 500, 784, 1000, 2000]:
        c = c_direct(28, u)
        lam, h = hull_lambda_fast(c)
        lb = LB(28, u, c, lam)
        lbi = lb + sum(distZ2(l) for l in lam)
        E = window_energy(A28, u)
        ub = UB(28, u)
        if not (lb <= lbi <= E <= ub):
            bad += 1
            print("  VIOLATION at u", u, float(lb), float(lbi), E, ub)
    print(f"  checked LB <= LBint <= sum w^2 <= UB for 69 values of u: violations={bad}")


if __name__ == "__main__":
    main()
