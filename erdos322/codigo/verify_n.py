# verify_n.py n1 n2 ... : exact recomputation, in pure Python integers, of
# u(n) (unordered reps a<=b<=c<=d) and r(n) (ordered reps) for each given n,
# plus the list of representations.  Independent of the C programs:
# uses a dictionary  {c^4+d^4 : [(c,d), ...]}  and a scan over (a,b).
import sys
from itertools import permutations

ns = [int(t) for t in sys.argv[1:]]
N = max(ns)
m = 1
while (m + 1) ** 4 <= N:
    m += 1
p4 = [i ** 4 for i in range(m + 1)]
pairs = {}
for c in range(1, m + 1):
    for d in range(c, m + 1):
        s = p4[c] + p4[d]
        if s > N:
            break
        pairs.setdefault(s, []).append((c, d))

for n in ns:
    reps = []
    for a in range(1, m + 1):
        if 4 * p4[a] > n:
            break
        for b in range(a, m + 1):
            rest = n - p4[a] - p4[b]
            if rest < 2 * p4[b]:
                break
            for (c, d) in pairs.get(rest, ()):
                if c >= b:
                    reps.append((a, b, c, d))
    for q in reps:
        assert sum(x ** 4 for x in q) == n and q[0] <= q[1] <= q[2] <= q[3] and q[0] >= 1
    r = sum(len(set(permutations(q))) for q in reps)
    print("n=%d u=%d r=%d reps=%s" % (n, len(reps), r, ";".join("%d,%d,%d,%d" % q for q in reps)))
