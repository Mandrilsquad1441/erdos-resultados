#!/usr/bin/env python3
"""Derive exact values of L(n) from verified certificates (stdlib only).

usage: table688.py nlo nhi covers.txt cert1 [cert2 ...]
Every certificate and every covering is first checked by verify688.py's functions.
Inference rules (all elementary, see the write-up):
  YES(n,q): a verified covering of [1,n0] by one class mod each prime q0<=p<=P0 with
            q<=q0, P0<=n, n<=n0  (extra primes take any class; [1,n] is part of [1,n0]).
  NO(n,q):  a verified certificate "primes q0..P0 do not cover [1,n0]" with q>=q0,
            P0 = largest prime <= n, and n>=n0 (fewer primes, longer interval).
  L(n)=q exactly iff YES(n,q) and NO(n,q+) where q+ is the prime after q.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import verify688 as V


def isp(m):
    return m > 1 and all(m % d for d in range(2, int(m ** 0.5) + 1))


nlo, nhi = int(sys.argv[1]), int(sys.argv[2])
covers = []
for ln in V.opentext(sys.argv[3]):
    t = ln.split()
    if not t or t[0].startswith('#'):
        continue
    n0, q0, P0 = map(int, t[:3])
    if P0 > n0:
        raise V.Bad("P > n in a covering")
    V.verify_cover(n0, q0, P0, ' '.join(t[3:]))
    covers.append((n0, q0, P0))
nos = []
for c in sys.argv[4:]:
    n0, q0, P0, prefix, st = V.verify_cert(c)
    if prefix is not None:
        raise V.Bad("partial certificate passed")
    nos.append((n0, q0, P0))
print("verified %d coverings and %d non-covering certificates" % (len(covers), len(nos)))
primes = [p for p in range(2, nhi + 2) if isp(p)]


def nextprime(q):
    m = q + 1
    while not isp(m):
        m += 1
    return m


def yes(n, q):
    return any(q <= q0 and P0 <= n <= n0 for (n0, q0, P0) in covers)


def no(n, q):
    Pn = max(p for p in primes if p <= n)
    return any(q >= q0 and P0 == Pn and n >= n0 for (n0, q0, P0) in nos)


rows = []
for n in range(nlo, nhi + 1):
    best = None
    for q in primes:
        if q > n:
            break
        if yes(n, q):
            best = q
    if best is None:
        rows.append((n, None, 'no covering given'))
        continue
    qp = nextprime(best)
    if no(n, qp):
        rows.append((n, best, 'exact'))
    else:
        rows.append((n, best, 'only L(n) >= %d' % best))
# compress
i = 0
while i < len(rows):
    j = i
    while j + 1 < len(rows) and rows[j + 1][1:] == rows[i][1:]:
        j += 1
    n1, n2 = rows[i][0], rows[j][0]
    print("n = %d..%d : L(n) = %s  (%s)" % (n1, n2, rows[i][1], rows[i][2]))
    i = j + 1
