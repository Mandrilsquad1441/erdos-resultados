# Aggregate statistics of f(p) from "p f" files (sorted by p).  Usage: analyze1072.py file1 file2 ...
import sys, hashlib, math
C = 1 + 9 * math.log(2)
cuts = [10**5, 5*10**5, 10**6, 2*10**6, 5*10**6, 10**7, 15*10**6, 2*10**7, 25*10**6, 3*10**7]
hcuts = {10**5, 5*10**5, 10**6, 10**7, 2*10**7, 3*10**7}
rows = []
h = hashlib.sha256(); hnew = hashlib.sha256()
n = mx = mx1 = mx3 = e8 = e4 = e2 = e34 = lai = 0; n1 = n3 = 0
ci = 0; lastp = 0
gap_min = None; small_f = []; minratio = None
new_lo = 10**7
for fn in sys.argv[1:]:
    for line in open(fn):
        p, f = map(int, line.split())
        assert p > lastp; lastp = p
        while ci < len(cuts) and p > cuts[ci]:
            rows.append((cuts[ci], n, mx, mx1, n1, mx3, n3, e8, e4, e2, e34, lai)); 
            if cuts[ci] in hcuts: rows[-1] += (h.copy().hexdigest(),)
            ci += 1
        s = f"{p},{f}\n".encode(); h.update(s)
        if p > new_lo: hnew.update(s)
        n += 1
        if p % 4 == 1: n1 += 1
        elif p % 4 == 3: n3 += 1
        if f == p - 1:
            mx += 1
            if p % 4 == 1: mx1 += 1
            elif p % 4 == 3: mx3 += 1
        else:
            if p > new_lo and (gap_min is None or p - f < gap_min[0]): gap_min = (p - f, p, f)
        e8 += 8 * f <= p; e4 += 4 * f <= p; e2 += 2 * f <= p; e34 += 4 * f <= 3 * p; lai += f * C < p
        if p > new_lo and (minratio is None or f * minratio[1] < minratio[0] * p): minratio = (f, p)
while ci < len(cuts) and lastp <= cuts[ci]:
    rows.append((cuts[ci], n, mx, mx1, n1, mx3, n3, e8, e4, e2, e34, lai))
    if cuts[ci] in hcuts: rows[-1] += (h.copy().hexdigest(),)
    ci += 1
print("X | pi | f=p-1 (%) | p=1(4): f=p-1/count | p=3(4): f=p-1/count | f<=p/8 | f<=p/4 | f<=p/2 | f<=3p/4 | f<p/(1+9log2)")
for r in rows:
    X, n_, mx_, m1, c1, m3, c3, a, b, c, d, l = r[:12]
    print(f"{X} | {n_} | {mx_} ({100*mx_/n_:.3f}%) | {m1}/{c1} ({m1/c1:.4f}) | {m3}/{c3} ({m3/c3:.4f}) | {a} | {b} | {c} | {d} | {l}")
    if len(r) > 12: print(f"   sha256(p,f table, p<={X}) = {r[12]}")
print("primes in (1e7, last]:", "sha256 =", hnew.hexdigest())
print("min p-f(p) among non-maximal p > 1e7:", gap_min)
print("min f(p)/p for p > 1e7:", minratio)
print("heuristic 3/4 e^{-3/4} =", 0.75*math.exp(-0.75), " e^{-3/4} =", math.exp(-0.75), " e^{-3/4}/2 =", math.exp(-0.75)/2)
