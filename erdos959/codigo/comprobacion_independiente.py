# coordinator's own check for #959 witnesses (written without reading the lane's verifier).
# points have coordinates a + b*sqrt(3) with rational a, b.  Squared distances are exact elements of Q(sqrt3),
# represented as pairs (u, v) meaning u + v*sqrt3.  Counts multiplicities, and reports f(d1) - f(d2).
import sys, json, itertools
from fractions import Fraction as F
from collections import Counter
claim = {4: 4, 5: 5, 6: 8, 7: 9, 8: 12, 9: 15, 10: 16, 11: 18, 12: 22}
def mul(x, y): return (x[0]*y[0] + 3*x[1]*y[1], x[0]*y[1] + x[1]*y[0])
def sub(x, y): return (x[0]-y[0], x[1]-y[1])
for n in range(4, 13):
    d = json.load(open(f'{sys.argv[1]}/witness_n{n}.json'))
    P = [((F(a), F(b)), (F(c), F(e))) for a, b, c, e in d['points']]
    assert len(P) == n and len(set(P)) == n
    C = Counter()
    for p, q in itertools.combinations(P, 2):
        dx, dy = sub(p[0], q[0]), sub(p[1], q[1])
        s = mul(dx, dx); t = mul(dy, dy); C[(s[0]+t[0], s[1]+t[1])] += 1
    m = sorted(C.values(), reverse=True)
    gap = m[0] - (m[1] if len(m) > 1 else 0)
    print(f'n={n}: distinct distances={len(C)} top multiplicities={m[:3]} gap={gap} claimed M(n)={claim[n]} {"OK" if gap == claim[n] else "MISMATCH"}')
