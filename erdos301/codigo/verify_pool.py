"""verify_pool.py -- check that every line of a pool file is a genuine relation:
the set R = {a < b_1 < ... < b_k} (k >= 2) satisfies 1/a = 1/b_1 + ... + 1/b_k
exactly (fractions.Fraction).  Also checks that all elements are <= N.
usage: python3 -I verify_pool.py N pool.txt
"""
import sys
from fractions import Fraction

N = int(sys.argv[1])
ok = bad = 0
seen = set()
for line in open(sys.argv[2]):
    xs = [int(x) for x in line.split()]
    if not xs:
        continue
    R = sorted(set(xs))
    assert len(R) == len(xs), "repeated element"
    assert R[-1] <= N and R[0] >= 1, "element out of range"
    a, B = R[0], R[1:]
    if len(B) >= 2 and Fraction(1, a) == sum(Fraction(1, b) for b in B):
        ok += 1
    else:
        bad += 1
        print("NOT A RELATION:", R)
    seen.add(tuple(R))
print("N=%d pool lines ok=%d bad=%d distinct=%d" % (N, ok, bad, len(seen)))
