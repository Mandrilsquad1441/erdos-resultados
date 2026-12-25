# For each cluster of uncertified cells (grouped by 1/64-cell), find an explicit
# dyadic pair (alpha0,beta0) inside that 1/64-cell which is provably incomplete:
# all terms from index n0 (resp. m0) on are A*2^j (resp. B*2^j); sums of the tails
# are exactly the multiples A*u + B*v, all divisible by g=gcd(A,B); if the prefix
# subset sums miss a residue class r mod g, every integer = r (mod g) is missing.
import sys
from math import gcd
from fractions import Fraction as F
from collections import defaultdict

def chain(N, D):
    """floors of 2^n * N/2^D; returns (prefix list, tail base A) with a_n = A*2^(n-n0) for n>=n0"""
    n0 = 0
    while ((N << n0) % (1 << D)) != 0:
        n0 += 1
    pre = [(N << n) >> D for n in range(n0)]
    A = (N << n0) >> D
    return pre, A

def residues(pre, g):
    mask = (1 << g) - 1
    R = 1
    for t in pre:
        t %= g
        R = (R | ((R << t) | (R >> (g - t)))) & mask if t else R | R  # t=0: element adds nothing new mod g
    return R

def test(NK, NM, D):
    pa, A = chain(NK, D); pb, B = chain(NM, D)
    g = gcd(A, B)
    if g == 1:
        return None
    R = residues(pa + pb, g)
    if R == (1 << g) - 1:
        return None
    missing = [r for r in range(g) if not (R >> r) & 1]
    return dict(A=A, B=B, g=g, pre=pa + pb, nmissing=len(missing), r0=missing[0])

D0 = int(sys.argv[2])
clusters = defaultdict(list)
for line in open(sys.argv[1]):
    t = line.split()
    if t[0] != 'U': continue
    d, K, M = map(int, t[1:4])
    clusters[(K >> (d - D0), M >> (d - D0))].append((d, K, M))
out = []
for c in sorted(clusters):
    cands = set()
    for (d, K, M) in clusters[c]:
        for dk in (0, 1):
            for dm in (0, 1):
                a = F(K + dk, 1 << d); b = F(M + dm, 1 << d)
                # must lie in the 1/64 cell c
                if (a * (1 << D0)).__floor__() == c[0] and (b * (1 << D0)).__floor__() == c[1]:
                    cands.add((a, b))
    cands = sorted(cands, key=lambda p: (max(p[0].denominator, p[1].denominator), p))
    found = None
    for (a, b) in cands:
        D = max(a.denominator, b.denominator).bit_length() - 1
        NK = a.numerator * ((1 << D) // a.denominator); NM = b.numerator * ((1 << D) // b.denominator)
        r = test(NK, NM, D)
        if r:
            found = (a, b, r); break
    if found:
        a, b, r = found
        print(c, len(clusters[c]), 'BAD', a, b, 'ratio', b / a, 'g', r['g'], 'A', r['A'], 'B', r['B'],
              'missing', r['nmissing'], 'of', r['g'], 'first r', r['r0'], 'prefix', r['pre'])
    else:
        print(c, len(clusters[c]), 'NONE FOUND among', len(cands))
