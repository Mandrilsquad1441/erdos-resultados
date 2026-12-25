# usage: python3 lowcheck.py lowb.txt
# Direct check of Lemma A at the (Q, L) chosen by lowb.py: computes max_{d=kQ<L} N_T(d) exactly
# (pairs t, t+d both primes in [ceil(H/2), H-1]) and max N(H,H+d) (t+d any prime), and compares
# with the guaranteed count.
import re, sys
import numpy as np
rows = [tuple(map(int, re.search(r"H=(\d+) s=(\d+) pi0=(\d+)  lower bound R\(H\) >= (\d+)/\d+ = \S+  \(Q=(\d+), L=(\d+)\)", l).groups()))
        for l in open(sys.argv[1] if len(sys.argv) > 1 else 'lowb.txt') if l.startswith('H=')]
X = 2 * 10**7 + 10
s = np.ones(X + 1, dtype=bool); s[:2] = False
for i in range(2, int(X ** 0.5) + 1):
    if s[i]: s[i * i::i] = False
for H, sT, pi0, cnt, Q, L in rows:
    if H > 10**7: continue
    lo, hi = (H + 1) // 2, H - 1
    inT = np.zeros(H + 1, dtype=bool); inT[lo:hi + 1] = s[lo:hi + 1]
    assert inT.sum() == sT and s[:H // 2 + 1].sum() == pi0
    best_T = 0; best_N = 0
    T = np.nonzero(inT)[0]
    for d in range(Q, L, Q):
        nT = int(np.count_nonzero(inT[T[T + d <= H]] & inT[(T + d)[T + d <= H]])) if True else 0
        nN = int(np.count_nonzero(s[T + d]))
        best_T = max(best_T, nT); best_N = max(best_N, nN)
    print("H=%d Q=%d L=%d guaranteed %d : max N_T(kQ)=%d  max N(H,H+kQ)=%d  %s" % (H, Q, L, cnt, best_T, best_N, "OK" if best_T >= cnt else "FAIL"))
