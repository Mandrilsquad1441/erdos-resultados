#!/usr/bin/env python3
"""Cross-check bb688 against plain brute force (every residue combination) on small cases."""
import itertools, subprocess, sys, os

HERE = os.path.dirname(os.path.abspath(__file__))


def primes_between(lo, hi):
    return [m for m in range(max(2, lo), hi + 1) if all(m % d for d in range(2, int(m ** 0.5) + 1))]


def brute(n, q, P):
    ps = primes_between(q, P)
    full = (1 << n) - 1
    masks = []
    for p in ps:
        ms = []
        for a in range(p):
            m = 0
            for x in range(1, n + 1):
                if x % p == a:
                    m |= 1 << (x - 1)
            ms.append(m)
        masks.append(ms)
    for combo in itertools.product(*masks):
        u = 0
        for m in combo:
            u |= m
        if u == full:
            return True
    return False


cases = []
for n in range(6, 21):
    for q in (2, 3, 5):
        for P in primes_between(q, n):
            if len(primes_between(q, P)) <= 7:
                cases.append((n, q, P))
bad = 0
nyes = 0
for (n, q, P) in cases:
    b = brute(n, q, P)
    nyes += b
    cert = os.path.join(HERE, 'certs', 'tb.txt')
    r = subprocess.run([os.path.join(HERE, 'bb688'), str(n), str(q), str(P), cert], capture_output=True, text=True)
    res = 'cover=YES' in r.stdout
    ok = (res == b)
    if not res:
        v = subprocess.run(['python3', '-I', os.path.join(HERE, 'verify688.py'), cert], capture_output=True, text=True)
        ok = ok and v.stdout.startswith('NOCOVER-VERIFIED')
    if not ok:
        bad += 1
        print('MISMATCH', n, q, P, b, res)
print('cases', len(cases), 'with cover', nyes, 'without', len(cases) - nyes, 'mismatches', bad)
