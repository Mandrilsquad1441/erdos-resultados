# compare.py A_out B_out WC_out : cross-checks of the 10^12 runs
import sys
def rows(fn, tag):
    d = {}
    for l in open(fn):
        p = l.split()
        if p and p[0] == tag: d[int(p[1])] = int(p[2])
    return d
A = rows(sys.argv[1], 'N'); B = rows(sys.argv[2], 'N')
X1 = 10**11
def sel(D, lo_thr, hi_thr):
    return {n: f for n, f in D.items() if (n <= X1 and f >= lo_thr) or (n > X1 and f >= hi_thr)}
for (lt, ht) in ((20, 22), (20, 21)):
    a = sel(A, lt, ht); b = sel(B, lt, ht)
    print("thr(<=1e11:%d, >1e11:%d): |A|=%d |B|=%d equal=%s" % (lt, ht, len(a), len(b), a == b))
    if a != b:
        print("  only A:", sorted(set(a) - set(b))[:10], " only B:", sorted(set(b) - set(a))[:10])
        print("  diff f:", [(n, a[n], b[n]) for n in set(a) & set(b) if a[n] != b[n]][:10])
nd3 = [n for n, f in B.items() if n % 3 and f >= 21]
print("B: n with 3 !| n and f>=21:", len(nd3))
from collections import Counter
print("B counts n<=1e12 by f (f>=21):", sorted(Counter(f for n, f in B.items() if f >= 21).items()))
print("B counts n<=1e11 by f (f>=20):", sorted(Counter(f for n, f in B.items() if n <= X1 and f >= 20).items()))
if len(sys.argv) > 3:
    WB = rows(sys.argv[2], 'W'); WC = rows(sys.argv[3], 'W')
    print("windows: |B|=%d |C|=%d equal=%s" % (len(WB), len(WC), WB == WC))
    if len(sys.argv) > 4:
        WA = rows(sys.argv[4], 'W'); WC3 = {n: f for n, f in WC.items() if n % 3 == 0}
        print("windows A vs C(3|n): |A|=%d |C3|=%d equal=%s" % (len(WA), len(WC3), WA == WC3))
