# candido.py verify_output : for each n (output lines of verify_n.py) group the
# representations of the form {x, y, x+y, w} (Candido: x^4+y^4+(x+y)^4 = 2(x^2+xy+y^2)^2)
# by w, check 2*s^2 + w^4 == n exactly, and factor s.
import sys
from collections import defaultdict
def fac(n):
    f = {}; d = 2
    while d * d <= n:
        while n % d == 0: f[d] = f.get(d, 0) + 1; n //= d
        d += 1
    if n > 1: f[n] = f.get(n, 0) + 1
    return '*'.join('%d^%d' % (p, e) if e > 1 else str(p) for p, e in sorted(f.items()))
for line in open(sys.argv[1]):
    t = line.split()
    n = int(t[0][2:]); u = int(t[1][2:])
    reps = [tuple(map(int, q.split(','))) for q in t[3][5:].split(';')]
    byw = defaultdict(set); other = []
    for q in reps:
        hit = False
        for i in range(4):
            x, y, z = sorted(q[j] for j in range(4) if j != i)
            if x + y == z:
                s = x * x + x * y + y * y
                assert x**4 + y**4 + z**4 == 2 * s * s and 2 * s * s + q[i]**4 == n
                byw[(q[i], s)].add(q); hit = True
        if not hit: other.append(q)
    ncand = len(set().union(*byw.values())) if byw else 0
    print('n=%d u=%d candido=%d' % (n, u, ncand))
    for (w, s), qs in sorted(byw.items()):
        print('   n = 2*%d^2 + %d^4, s = %s : %d reps' % (s, w, fac(s), len(qs)))
    print('   not of the form {x,y,x+y,w}:', other)
