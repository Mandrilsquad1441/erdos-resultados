import sys, random
from fractions import Fraction as F
from math import isqrt
sys.path.insert(0, '.')
from pointsD import G_point, from_rational, from_sqrt
leaves = {}
for l in open(sys.argv[1]):
    t = l.split()
    leaves[tuple(map(int, t[1:4]))] = (t[0], int(t[4]))
rng = random.Random(354)
nok = nbad = 0
# one non-dyadic rational point in every certified leaf
for (d, K, M), (typ, g) in leaves.items():
    if typ != 'L': continue
    q1 = 3 ** rng.randint(1, 12) * 5 ** rng.randint(0, 6); p1 = rng.randint(1, q1 - 1)
    q2 = 3 ** rng.randint(0, 12) * 7 ** rng.randint(1, 6); p2 = rng.randint(1, q2 - 1)
    al = (K + F(p1, q1)) / (1 << d); be = (M + F(p2, q2)) / (1 << d)
    assert al <= be <= 2 * al
    gp, n = G_point(from_rational(al, be))
    if gp == g: nok += 1
    else: nbad += 1; print('MISMATCH', d, K, M, g, gp, al, be)
print('random rational points: agree', nok, 'disagree', nbad)
# the family (sqrt a, sqrt b), 197<=a<=224, 290<=b<=323
rows = []
for a in range(197, 225):
    for b in range(290, 324):
        gp, n = G_point(from_sqrt(a, b))
        leaf = None
        for d in range(6, 41):
            key = (d, isqrt(a << (2 * d)), isqrt(b << (2 * d)))
            if key in leaves: leaf = (key, leaves[key]); break
        rows.append((a, b, gp, n, leaf))
agree = sum(1 for r in rows if r[4] and r[4][1][0] == 'L' and r[4][1][1] == r[2])
inU = sum(1 for r in rows if r[4] and r[4][1][0] == 'U')
print('sqrt family: pairs', len(rows), 'agree with cell table', agree, 'in uncertified cells', inU,
      'not certified by point method', sum(1 for r in rows if r[2] is None))
with open('sqrt_family.txt', 'w') as f:
    for a, b, gp, n, leaf in rows:
        f.write(f"{a} {b} {gp} {n} {leaf[0] if leaf else None} {leaf[1] if leaf else None}\n")
