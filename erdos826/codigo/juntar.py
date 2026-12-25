# juntar.py -- merges the chunk outputs of tau_census (Program A) for Erdos #826.
# Usage: python3 -I juntar.py OUTDIR A_chunk1.txt A_chunk2.txt ...
# Writes OUTDIR/A3_hasta_1e12.txt and prints N_3 at checkpoints, the j-table (C=3 and C=2,
# per chunk and total), the SHA-256 of the list, the ten largest elements and family counts.
import sys, hashlib
out = sys.argv[1]; files = sys.argv[2:]
chunks = []
for fn in files:
    d = {'sol3': [], 'sol2': []}
    for l in open(fn):
        f = l.split()
        if not f: continue
        if f[0] == 'SOL3': d['sol3'].append(int(f[1]))
        elif f[0] == 'SOL2': d['sol2'].append(int(f[1]))
        elif f[0] == 'RANGE': d['lo'] = int(f[1]); d['hi'] = int(f[2]); d['maxtau'] = f[3]
        elif f[0] == 'SURV3': d['s3'] = [int(x) for x in f[1:]]
        elif f[0] == 'SURV2': d['s2'] = [int(x) for x in f[1:]]
        elif f[0] == 'NSOL3': d['n3'] = int(f[1]); d['n2'] = int(f[3])
    assert len(d['sol3']) == d['n3'] and len(d['sol2']) == d['n2']
    chunks.append(d)
chunks.sort(key=lambda d: d['lo'])
for a, b in zip(chunks, chunks[1:]): assert a['hi'] + 1 == b['lo'], 'gap between chunks'
assert chunks[0]['lo'] == 1
sol3 = sorted(x for d in chunks for x in d['sol3']); sol2 = sorted(x for d in chunks for x in d['sol2'])
assert len(set(sol3)) == len(sol3) and set(sol2) <= set(sol3)
txt = ''.join('%d\n' % x for x in sol3)
open(out + '/A3_hasta_1e12.txt', 'w').write(txt)
print('range 1..%d  |A3|=%d  |A2|=%d  A2=%s' % (chunks[-1]['hi'], len(sol3), len(sol2), sol2))
print('sha256(A3 list file)=%s' % hashlib.sha256(txt.encode()).hexdigest())
pts = [10 ** j for j in range(1, 13)] + [25 * 10 ** 10, 5 * 10 ** 11, 75 * 10 ** 10]
for X in sorted(pts):
    if X <= chunks[-1]['hi']: print('N3(%d)=%d' % (X, sum(1 for x in sol3 if x <= X)))
print('largest', sol3[-1]); print('top10', sol3[-10:])
print('new in (1e11,1e12]:', sum(1 for x in sol3 if x > 10 ** 11))
def isprime(m):
    if m < 2: return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if m % p == 0: return m == p
    d = m - 1; s = 0
    while d % 2 == 0: d //= 2; s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        x = pow(a, d, m)
        if x in (1, m - 1): continue
        for _ in range(s - 1):
            x = x * x % m
            if x == m - 1: break
        else: return False
    return True
from math import isqrt
fam = {'F1': 0, 'F2': 0, 'F3': 0, 'F4': 0, 'small': 0}
for n in sol3:
    if n < 100: fam['small'] += 1; continue
    r = isqrt(n + 1)
    if r * r == n + 1 and isprime(r): fam['F4'] += 1
    elif isprime(n + 1) and (n + 2) % 4 == 2 and isprime((n + 2) // 2): fam['F1'] += 1
    elif isprime(n + 1) and (n + 2) % 8 == 4 and isprime((n + 2) // 4): fam['F2'] += 1
    elif isprime(n + 1) and (n + 2) % 2 == 0 and isqrt((n + 2) // 2) ** 2 == (n + 2) // 2 and isprime(isqrt((n + 2) // 2)): fam['F3'] += 1
    else: raise SystemExit('solution outside the families: %d' % n)
print('families', fam)
for key in ('s3', 's2'):
    tot = [sum(d[key][j] for d in chunks) for j in range(40)]
    print(key, 'total j=1..40', tot)
    for d in chunks: print(key, d['lo'], d['hi'], d[key])
for d in chunks: print('maxtau', d['lo'], d['hi'], d['maxtau'])
