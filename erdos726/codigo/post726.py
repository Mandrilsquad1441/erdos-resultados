# post726.py -- combine outputs of Programs A (fl(1/p) model) and B (floor(2^100/p) model)
# and the direct checker W; print rigorous enclosures of the extremes per decade.
import sys, re
from fractions import Fraction as F
u = F(1, 2**53); s92 = 2**92; Q = 2**100
def readX(fn, kind):
    X = {}; P = {}; head = None
    for line in open(fn):
        if line.startswith('#'): head = line.strip()
        if line.startswith('X '):
            t = line.split(); d = int(t[1]); nm = t[2]; n = int(t[3].split('=')[1])
            kv = dict(x.split('=') for x in t[4:] if '=' in x)
            X[(d, nm)] = (n, kv)
        if line.startswith('P '):
            t = line.split(); P[int(t[1])] = [int(x) for x in t[2:]]
    return head, X, P
hA, XA, PA = readX(sys.argv[1], 'A'); hB, XB, PB = readX(sys.argv[2], 'B')
print("A:", hA); print("B:", hB)
assert hA.split('sumC=')[1] == hB.split('sumC=')[1], "checksums differ"
print("checksums (sum of C(n), hash of C(n)) identical")
def encA(S, H):   # Program A enclosure of R=2S/H from exact sums of fl(1/p)
    r = F(2*S, H); return r*(1-u)/(1+u), r*(1+u)/(1-u)
def encB(A, B, C, pi):
    return F(2*A, B + pi - 1), F(2*(A + C), B)
def encDB(A, B, C, pi):   # D = S - H/2
    lo = F(A, Q) - F(B + pi - 1, 2*Q); hi = F(A + C, Q) - F(B, 2*Q); return lo, hi
rows = []
for (d, nm) in sorted(XA):
    nA, kA = XA[(d, nm)]; nB, kB = XB[(d if d < 15 else 16, nm)]
    assert nA == nB, (d, nm, nA, nB)
    A_, B_, C_, pi_ = int(kB['A']), int(kB['B']), int(kB['C']), int(kB['pi'])
    if nm.startswith('R'):
        lo1, hi1 = encA(int(kA['S']), int(kA['H'])); lo2, hi2 = encB(A_, B_, C_, pi_)
    else:
        S, H = int(kA['S']), int(kA['H'])
        lo1 = F(S, s92)/(1+u) - F(H, 2*s92)/(1-u); hi1 = F(S, s92)/(1-u) - F(H, 2*s92)/(1+u)
        lo2, hi2 = encDB(A_, B_, C_, pi_)
    assert max(lo1, lo2) <= min(hi1, hi2), "enclosures disjoint"
    best = float(kA['val']); second = float(kA['second'])
    gap = abs(second - best) / abs(best) if second not in (float('inf'), float('-inf')) else float('inf')
    rows.append((d, nm, nA, lo2, hi2, gap, C_, pi_))
    print("%2d %s n=%d  B-enclosure [%.15f, %.15f]  width %.1e  A-enclosure [%.15f, %.15f]  rel.gap to 2nd %.2e" % (d, nm, nA, float(lo2), float(hi2), float(hi2-lo2), float(lo1), float(hi1), gap))
# sample points: A's (S_fl,H_fl,C) vs B's (A,B,C,pi)
ok = 0
for n in PA:
    S, H, C = PA[n]; A_, B_, C2, pi_ = PB[n]
    assert C == C2
    l1, h1 = F(S, s92)/(1+u), F(S, s92)/(1-u); l2, h2 = F(A_, Q), F(A_ + C2, Q)
    assert max(l1, l2) <= min(h1, h2)
    ok += 1
print("sample points consistent:", ok)
if len(sys.argv) > 3:
    W = {}
    for line in open(sys.argv[3]):
        t = line.split(); W[int(t[1])] = [int(x) for x in t[2:]]
    nchk = 0
    for (d, nm) in XB:
        n, kv = XB[(d, nm)]
        if n in W:
            assert W[n] == [int(kv['A']), int(kv['B']), int(kv['C']), int(kv['pi'])], n; nchk += 1
    for n in W:
        if n in PB: assert W[n] == PB[n], n; nchk += 1
    print("direct recomputation W agrees exactly with B at", nchk, "points")
