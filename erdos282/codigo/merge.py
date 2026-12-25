# merge.py -- combine chunk outputs of ptrack (Impl 1) and cshrink+cert_big (Impl 2)
# Usage: python3 -I merge.py SCANDIR A
import sys, glob, re, os
from math import gcd

scan, A = sys.argv[1], int(sys.argv[2])

MASK = (1 << 64) - 1
def hseq(b, s):  # same per-b hash as hseq() in ptrack.c / cshrink.c
    h = (b * 0x9E3779B97F4A7C15) & MASK
    for x in s:
        h = ((h ^ x) * 0x100000001B3) & MASK
        h ^= h >> 29
    return h

CKS = {}  # file -> checksum (None if the file has no CHECKSUM line)
def parse_c(fn):
    hist, first, maxnum, summ = {}, {}, (0, 0), {}
    CKS[fn] = None
    for line in open(fn):
        if line.startswith('CHECKSUM'):
            CKS[fn] = int(line.split()[1])
        if line.startswith('HIST'):
            for tok in line.split()[1:]:
                t, n = tok.split(':'); hist[int(t)] = hist.get(int(t), 0) + int(n)
        elif line.startswith('FIRST'):
            _, t, b = line.split(); first[int(t)] = int(b)
        elif line.startswith('MAXNUM'):
            _, m, b = line.split(); maxnum = (int(m), int(b))
        elif line.startswith('SUMMARY'):
            for kv in line.split()[1:]:
                k, v = kv.split('='); summ[k] = int(v)
    assert summ, fn
    return hist, first, maxnum, summ

def combine(parts):
    H, F, MX, cnt, rng = {}, {}, (0, 0), 0, []
    for hist, first, maxnum, summ in parts:
        for t, n in hist.items(): H[t] = H.get(t, 0) + n
        for t, b in first.items():
            if t not in F or b < F[t]: F[t] = b
        if maxnum[0] > MX[0] or (maxnum[0] == MX[0] and maxnum[1] < MX[1]): MX = maxnum
        cnt += summ['count']; rng.append((summ['blo'], summ['bhi']))
    return H, F, MX, cnt, sorted(rng)

def records(F):
    rec = []
    for t in sorted(F):
        if all(F[t] < F[u] for u in F if u > t):
            rec.append((F[t], t))
    return sorted(rec)

# ---- Impl 1
pt = []
hard1 = 0
for fn in sorted(glob.glob(os.path.join(scan, 'pt_A%d_c*.out' % A))):
    p = parse_c(fn); pt.append(p); hard1 += p[3]['hard']
ck1 = [CKS[fn] for fn in CKS]
K1 = None if None in ck1 else sum(ck1) & MASK
H1, F1, M1, C1, R1 = combine(pt)
# ---- Impl 2 = cshrink + cert_big on its hard list
cs = []
hard2 = 0; cbcount = 0; K2 = 0
for fn in sorted(glob.glob(os.path.join(scan, 'cs_A%d_c*.out' % A))):
    hist, first, maxnum, summ = parse_c(fn)
    K2 = None if (K2 is None or CKS[fn] is None) else (K2 + CKS[fn]) & MASK
    tag = os.path.basename(fn)[3:-4]
    hb = [int(l) for l in open(os.path.join(scan, 'cs_%s.hard' % tag)) if l.strip()]
    assert len(hb) == summ['hard'], fn
    cb = os.path.join(scan, 'cb_%s.out' % tag)
    lines = open(cb).read().split('\n')
    assert 'DONE' in lines, cb
    got = []
    for line in lines:
        if not line or line == 'DONE': continue
        b, t, nums = line.split()[:3]
        b, t = int(b), int(t); nums = [int(x) for x in nums.split(',')]
        got.append(b)
        if K2 is not None: K2 = (K2 + hseq(b, nums)) & MASK
        hist[t] = hist.get(t, 0) + 1
        if t not in first or b < first[t]: first[t] = b
        m = max(nums)
        if m > maxnum[0] or (m == maxnum[0] and b < maxnum[1]): maxnum = (m, b)
    assert got == hb, cb
    cbcount += len(got)
    cs.append((hist, first, maxnum, summ))
H2, F2, M2, C2, R2 = combine(cs)

def expected_count(lo, hi):
    return sum(1 for b in range(lo, hi + 1) if b % 2 and gcd(A, b) == 1) if hi - lo < 10**6 else None

print("A=%d  Impl1 chunks=%d range=%s..%s count=%d hard(unresolved)=%d" % (A, len(pt), R1[0][0], R1[-1][1], C1, hard1))
print("      Impl2 chunks=%d range=%s..%s count=%d (C tiers) + %d via cert_big" % (len(cs), R2[0][0], R2[-1][1], C2, cbcount))
# contiguity of chunks
for R in (R1, R2):
    for (l1, h1), (l2, h2) in zip(R, R[1:]):
        assert l2 == h1 + 1 or l2 == h1 + 2, (h1, l2)
# expected count of odd b coprime to A in [lo, hi]
lo, hi = R1[0][0], R1[-1][1]
def cnt_upto(N):  # odd b <= N with gcd(A,b)=1
    # inclusion-exclusion over odd prime divisors of A
    ps = [p for p in range(3, A + 1, 2) if A % p == 0 and all(p % q for q in range(3, p, 2))]
    from itertools import combinations
    tot = 0
    for k in range(len(ps) + 1):
        for S in combinations(ps, k):
            m = 1
            for p in S: m *= p
            tot += (-1) ** k * ((N // m + 1) // 2)  # odd multiples of m up to N
    return tot
exp = cnt_upto(hi) - cnt_upto(lo - 1)
print("expected count", exp, "Impl1 ok" if exp == C1 else "Impl1 MISMATCH", "Impl2 ok" if exp == sum(H2.values()) else "Impl2 MISMATCH")
print("hist equal:", H1 == H2, " first-b equal:", F1 == F2, " maxnum equal:", M1 == M2)
print("total in hist:", sum(H1.values()), sum(H2.values()))
print("HIST", " ".join("%d:%d" % (t, H1[t]) for t in sorted(H1)))
print("MAXNUM", M1, M2)
print("RECORDS (b, terms):")
for b, t in records(F1):
    print("  ", b, t)
print("records equal:", records(F1) == records(F2))
if K1 is not None and K2 is not None:
    print("checksum of all (b, numerator sequence) pairs: Impl1 %d  Impl2 %d  equal: %s" % (K1, K2, K1 == K2))
else:
    print("checksum: not available for these chunks")
