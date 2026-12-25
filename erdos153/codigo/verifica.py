# verifica.py -- independent checks for the Erdos #153 write-up (pure Python 3, no imports
# beyond the standard library).  usage: python3 -I verifica.py [logdir]
import sys, os, re
from fractions import Fraction

def sums_sorted(A):
    return sorted(A[i] + A[j] for i in range(len(A)) for j in range(i, len(A)))

def S_of(A):
    s = sums_sorted(A)
    assert len(set(s)) == len(s), "not Sidon"
    return sum((s[i + 1] - s[i]) ** 2 for i in range(len(s) - 1))

def is_sidon_diff(A):
    d = [b - a for i, a in enumerate(A) for b in A[i + 1:]]
    return len(set(d)) == len(d)

def L(m, s):            # balanced split
    q, r = divmod(s, m)
    return (m - r) * q * q + r * (q + 1) ** 2

def L_max(m, s):        # identity L(m,s) = max_k (2k+1)s - k(k+1)m
    return max((2 * k + 1) * s - k * (k + 1) * m for k in range(0, s + 1))

def L_dp(smax):         # true minimum of sum of squares of m positive integers with sum s
    INF = 10 ** 18
    best = [[INF] * (smax + 1) for _ in range(smax + 1)]  # best[m][s]
    best[0][0] = 0
    for m in range(1, smax + 1):
        for s in range(m, smax + 1):
            best[m][s] = min(best[m - 1][s - g] + g * g for g in range(1, s - m + 2))
    return best

# 1. the balanced-split formula, the max-of-lines identity, convexity and monotonicity
B = L_dp(70)
for m in range(1, 71):
    for s in range(m, 71):
        assert B[m][s] == L(m, s), (m, s)
for s in range(1, 601):
    for m in range(1, s + 1):
        assert L(m, s) == L_max(m, s), (m, s)
    for m in range(2, s):
        assert L(m - 1, s) - L(m, s) >= L(m, s) - L(m + 1, s), (m, s)   # convex in m
for m in range(1, 200):
    for s in range(m, 600):
        assert L(m, s + 1) - L(m, s) == 2 * (s // m) + 1                # increasing in s
print("check 1: L formula = DP minimum (s<=70); L = max of lines, convex in m, increasing in s (s<=600): OK")

# 2. the minimisers (n <= 13 from the earlier submissions and our runs; n = 14 new)
TABLE = {  # n: (S_min, one minimiser)
    2: (2, [0, 1]), 3: (8, [0, 1, 3]), 4: (18, [0, 1, 4, 6]), 5: (42, [0, 1, 4, 9, 11]),
    6: (74, [0, 1, 4, 10, 15, 17]), 7: (126, [0, 1, 4, 10, 18, 23, 25]),
    8: (198, [0, 2, 5, 16, 22, 23, 31, 35]), 9: (254, [0, 1, 5, 12, 25, 27, 35, 41, 44]),
    10: (376, [0, 1, 9, 14, 24, 35, 41, 53, 57, 60]),
    11: (476, [0, 3, 7, 21, 23, 33, 48, 57, 65, 70, 76]),
    12: (642, [0, 2, 6, 11, 27, 42, 50, 64, 76, 83, 93, 96]),
    13: (794, [0, 2, 9, 12, 32, 47, 48, 72, 76, 90, 98, 103, 109]),
    14: (1014, [0, 1, 6, 17, 25, 43, 46, 58, 93, 97, 107, 120, 127, 129]),
}
OGR = {2: 1, 3: 3, 4: 6, 5: 11, 6: 17, 7: 25, 8: 34, 9: 44, 10: 55, 11: 72, 12: 85, 13: 106, 14: 127}
for n, (Smin, A) in sorted(TABLE.items()):
    t = n * (n + 1) // 2
    assert len(A) == n and A == sorted(A) and A[0] == 0
    assert is_sidon_diff(A) and len(set(sums_sorted(A))) == t
    assert S_of(A) == Smin
    D = A[-1]
    Dmax = max(d for d in range(1, 300) if L(t - 1, 2 * d) <= Smin)
    print(f"n={n:2d} t={t:3d} S={Smin:5d} f={str(Fraction(Smin, t)):>7s} ~ {Smin / t:.4f} "
          f"D*={D:3d} OGR={OGR[n]:3d} Dmax(S)={Dmax}")
print("check 2: minimisers are Sidon, have t distinct sums and the stated S: OK")

# 3. coverage of the n = 14 searches and the mode-1 listings (if the log directory is given)
LINE = re.compile(r"D=(\d+) (?:done )?nodes=(\d+) .*U=(\d+)")
def scan(d, pat):
    cov, found, nodes = {}, [], 0
    for fn in sorted(os.listdir(d)):
        if not re.match(pat, fn):
            continue
        for line in open(os.path.join(d, fn)):
            m = LINE.match(line)
            if m:
                D, nd, U = int(m.group(1)), int(m.group(2)), int(m.group(3))
                cov[D] = max(cov.get(D, 0), U)
                nodes += nd
            m = re.match(r"(?:new best|set) S=(\d+) D=(\d+) A=(.*)", line)
            if m:
                A = [int(x) for x in m.group(3).split()]
                assert S_of(A) == int(m.group(1)) and A[-1] == int(m.group(2)) and is_sidon_diff(A)
                found.append((int(m.group(1)), tuple(A)))
    return cov, found, nodes

if len(sys.argv) > 1:
    d = sys.argv[1]
    Dmax = max(x for x in range(1, 300) if L(104, 2 * x) <= 1014)
    for prog, pat in (("P1 (modo 0)", r"^n14v3_.*\.log$"), ("P2", r"^p2_n14_.*\.log$"), ("P1 (modo 1)", r"^m1_n14\.log$")):
        cov, found, nodes = scan(d, pat)
        missing = [D for D in range(127, Dmax + 1) if cov.get(D, 0) < 1014]
        print(f"n=14 {prog}: D in 127..{Dmax} without a complete pass with U >= 1014: {missing}; "
              f"sets printed: {sorted(set(found))}; nodes in all passes: {nodes}")
    for n, Dlo, Dhi in ((11, 72, 86), (12, 85, 110), (13, 106, 133)):
        f = os.path.join(d, f"m1_n{n}.log")
        if os.path.exists(f):
            cov, found, nodes = scan(d, rf"^m1_n{n}\.log$")
            missing = [D for D in range(Dlo, Dhi + 1) if D not in cov]
            print(f"n={n} P1 (modo 1, S <= {TABLE[n][0]}): missing D: {missing}; sets: {sorted(set(found))}")
