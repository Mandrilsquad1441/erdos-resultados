#!/usr/bin/env python3
"""Decide L(n) blockwise (general version). In a block p_k <= n < p_{k+1} the prime set is fixed,
so for each q the n with a covering form an initial segment [p_k, t_q] of the block, and
t_5 >= t_7 >= t_11 >= ... . usage: drive2.py nmin nmax tlim logfile"""
import subprocess, sys, os, json
HERE = os.path.dirname(os.path.abspath(__file__))
nmin, nmax, tlim, logf = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3], sys.argv[4]


def isp(m):
    return m > 1 and all(m % d for d in range(2, int(m ** 0.5) + 1))


def nextprime(q):
    m = q + 1
    while not isp(m):
        m += 1
    return m


def run(n, q, P):
    cert = os.path.join(HERE, 'certs', 'n%d_q%d_P%d.txt' % (n, q, P))
    env = dict(os.environ, TLIM=tlim)
    r = subprocess.run(['nice', '-n', '10', os.path.join(HERE, 'bb688'), str(n), str(q), str(P), cert],
                       capture_output=True, text=True, env=env)
    out = r.stdout
    res = 'TIMEOUT' if 'TIMEOUT' in out else ('YES' if 'cover=YES' in out else ('NO' if 'cover=NO' in out else 'ERR'))
    cov = [l for l in out.splitlines() if l.startswith('COVER found')]
    summ = [l for l in out.splitlines() if l.startswith('RESULT') or l.startswith('TIMEOUT')]
    rec = {'n': n, 'q': q, 'P': P, 'res': res, 'cover': cov[0] if cov else None,
           'summary': summ[0] if summ else out[-300:], 'cert': cert if res == 'NO' else None}
    with open(logf, 'a') as f:
        f.write(json.dumps(rec) + '\n')
    if res != 'NO' and os.path.exists(cert):
        os.remove(cert)
    return res


def threshold(q, P, lo, top):
    """largest t in [lo-1, top] with a covering for all n in [lo, t]; decided flag"""
    if q == 5:
        r = run(top, q, P)
        if r == 'YES':
            return top, True
        first = lo
    else:
        r0 = run(lo, q, P)
        if r0 != 'YES':
            return lo - 1, r0 == 'NO'
        if top == lo:
            return lo, True
        r = run(top, q, P)
        if r == 'YES':
            return top, True
        first = lo + 1
    t = first - 1
    for n in range(first, top):
        r2 = run(n, q, P)
        if r2 == 'YES':
            t = n
        else:
            return t, r2 == 'NO'
    return t, r == 'NO'


ps = [p for p in range(2, nmax + 200) if isp(p)]
for i, P in enumerate(ps):
    if P > nmax:
        break
    lo, hi = max(P, nmin), min(ps[i + 1] - 1, nmax)
    if hi < lo:
        continue
    q, top = 5, hi
    while True:
        t, decided = threshold(q, P, lo, top)
        if not decided or t < lo:
            break
        q, top = nextprime(q), t
