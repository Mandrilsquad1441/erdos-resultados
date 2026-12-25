"""Independent treatment of the one 2-torus that program B (moment leaves, KMAX 9) cannot close:
V rows (1,0),(0,1),(1,1),(1,-1),(2,1),(1,2)  (the G2 family a(p,q) = (p,q,p+q,p-q,2p+q,p+2q), up to signs).
Step 1 (exact): S_k = mean over T^2 of F(Vt)^k = sum of squares of the coefficients of P^k, P = prod (1 - x^{a_i} y^{b_i}),
        with Python integers; find the least k with S_{k+1} > r S_k (r = rn/rd).
Step 2 (exact): by Lemma 2 every line u with M(Vu)^2 <= r is orthogonal to some w = mV, m in [-(k+1),k+1]^6, w != 0;
        all such w lie in the box |w_1|,|w_2| <= 6(k+1). Each primitive direction gives one line u = (-w_2, w_1).
Step 3 (double precision, as in the main programs): for each line, look for a point with F > r(1+1e-9)
        (rational probes j/q, q <= 60, then a grid of 256*max|a_i|+1024 points with integer reduction, then local refinement).
Usage: python3 g2check.py rn rd   e.g. 57515 1000
"""
import sys, math
import numpy as np
V = [(1, 0), (0, 1), (1, 1), (1, -1), (2, 1), (1, 2)]
rn, rd = int(sys.argv[1]), int(sys.argv[2]); r = rn / rd; thr = r * (1 + 1e-9)

# ---- step 1: exact moments via 2D Laurent polynomial with object (Python int) coefficients
off = 0  # exponents of y can be negative because of (1,-1); keep an offset per power
P_terms = {(0, 0): 1}
for (a, b) in V:
    new = {}
    for (e1, e2), c in P_terms.items():
        new[(e1, e2)] = new.get((e1, e2), 0) + c
        new[(e1 + a, e2 + b)] = new.get((e1 + a, e2 + b), 0) - c
    P_terms = {k: v for k, v in new.items() if v}
minx = min(k[0] for k in P_terms); maxx = max(k[0] for k in P_terms)
miny = min(k[1] for k in P_terms); maxy = max(k[1] for k in P_terms)
KMAX = 80
def S_seq():
    cur = np.zeros((1, 1), dtype=object); cur[0, 0] = 1; ox, oy = 0, 0   # cur[i,j] = coeff of x^(i+ox) y^(j+oy)
    yield 1
    for k in range(1, KMAX + 2):
        H, Wd = cur.shape
        nxt = np.zeros((H + (maxx - minx), Wd + (maxy - miny)), dtype=object)
        nxt[:, :] = 0
        for (e1, e2), c in P_terms.items():
            i0 = e1 - minx; j0 = e2 - miny
            nxt[i0:i0 + H, j0:j0 + Wd] += c * cur
        cur = nxt
        yield int(sum(int(v) * int(v) for v in cur.flat))
Ss = []
kfound = None
for k, s in enumerate(S_seq()):
    Ss.append(s)
    if k >= 1 and rd * Ss[k] > rn * Ss[k - 1]:
        kfound = k - 1; break
    if k % 10 == 0:
        print("k", k, "ratio", (Ss[k] / Ss[k - 1]) if k else None, flush=True)
if kfound is None:
    print("NO k <= KMAX found"); sys.exit(1)
print("least k with S_{k+1} > r S_k:", kfound, " ratio =", Ss[kfound + 1] / Ss[kfound], flush=True)

# ---- step 2: directions
K1 = kfound + 1; B = 6 * K1
lines = []
for w1 in range(-B, B + 1):
    for w2 in range(-B, B + 1):
        if (w1, w2) == (0, 0): continue
        if math.gcd(w1, w2) != 1: continue
        if w1 < 0 or (w1 == 0 and w2 < 0): continue
        p, q = -w2, w1
        a = [abs(x * p + y * q) for (x, y) in V]
        if 0 in a: continue
        lines.append(a)
print("lines to check:", len(lines), flush=True)

# ---- step 3: floating check
qs = [(j, q) for q in range(2, 61) for j in range(1, q // 2 + 1) if math.gcd(j, q) == 1]
def F_rat(a, j, q):  # exact reduction of a_i * j mod q
    v = 1.0
    for ai in a:
        s = math.sin(math.pi * ((ai % q) * j % q) / q); v *= 4 * s * s
    return v
A = np.array(lines, dtype=np.int64)
PJ = np.array([j for j, q in qs], dtype=np.int64); PQ = np.array([q for j, q in qs], dtype=np.int64)
ok = np.zeros(len(lines), dtype=bool)
for s in range(0, len(lines), 2000):
    blk = A[s:s + 2000]
    v = np.ones((blk.shape[0], len(qs)))
    for i in range(6):
        k = (blk[:, i:i + 1] % PQ[None, :]) * PJ[None, :] % PQ[None, :]
        v *= 4 * np.sin(np.pi * k / PQ[None, :]) ** 2
    ok[s:s + 2000] = (v > thr).any(axis=1)
rest = [i for i in range(len(lines)) if not ok[i]]
print("lines not settled by probes q<=60:", len(rest), flush=True)
bad = []
for i in rest:
    a = A[i]; N = 256 * int(a.max()) + 1024
    j = np.arange(1, N // 2 + 1, dtype=np.int64)
    v = np.ones(len(j))
    for ai in a:
        v *= 4 * np.sin(np.pi * ((int(ai) % N) * j % N) / N) ** 2
    if v.max() > thr: continue
    # local refinement around the best grid point
    t0 = j[int(v.argmax())] / N; lo, hi = t0 - 1.0 / N, t0 + 1.0 / N
    f = lambda t: float(np.prod(4 * np.sin(np.pi * a * t) ** 2))
    for _ in range(100):
        m1, m2 = lo + (hi - lo) / 3, hi - (hi - lo) / 3
        if f(m1) < f(m2): lo = m1
        else: hi = m2
    if f((lo + hi) / 2) > thr: continue
    bad.append(sorted(int(x) for x in a))
from collections import Counter
print("BAD lines (sorted tuples):", Counter(tuple(b) for b in bad))
