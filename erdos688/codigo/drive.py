#!/usr/bin/env python3
"""Decide L(n) blockwise. Within a block p_k <= n < p_{k+1} the prime set {q<=p<=n} is fixed,
so 'cover of [1,n]' is monotone decreasing in n. Usage: drive.py nmin nmax tlim logfile"""
import subprocess, sys, os, json
HERE = os.path.dirname(os.path.abspath(__file__))
nmin, nmax, tlim, logf = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3], sys.argv[4]


def isp(m):
    return m > 1 and all(m % d for d in range(2, int(m ** 0.5) + 1))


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


ps = [p for p in range(2, nmax + 200) if isp(p)]
blocks = []
for i, p in enumerate(ps):
    if p > nmax:
        break
    hi = ps[i + 1] - 1
    if hi < nmin:
        continue
    blocks.append((p, max(p, nmin), min(hi, nmax)))
for (P, lo, hi) in blocks:
    # q = 5: top of block first
    r = run(hi, 5, P)
    if r != 'YES':
        for n in range(lo, hi):
            r2 = run(n, 5, P)
            if r2 != 'YES':
                break
    # q = 7 at the bottom of the block (a NO there gives NO on the whole block)
    r7 = run(lo, 7, P)
    if r7 == 'YES':
        run(hi, 7, P)
        run(lo, 11, P)
