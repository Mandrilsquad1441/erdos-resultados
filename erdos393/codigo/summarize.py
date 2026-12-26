#!/usr/bin/env python3
# Builds datos/ tables from program A outputs and prints summary lines for the write-up.
import sys, math
srcs = sys.argv[1:-1]; outdir = sys.argv[-1]
rows = {}
lines = {}
for f in srcs:
    for l in open(f):
        if not l.startswith('n='): continue
        p = l.split(); n = int(p[0][2:]); fv = int(p[1][2:])
        rows[n] = fv; lines[n] = l.strip()
ns = sorted(n for n in rows if 601 <= n <= 1000)
assert ns == list(range(601, 1001)), (ns[0], ns[-1], len(ns))
with open(outdir + '/f_601_1000.txt', 'w') as fo:
    fo.write('# n f(n)  (Erdos #393, OEIS A388302), n = 601..1000\n')
    for n in ns: fo.write(f'{n} {rows[n]}\n')
with open(outdir + '/certificados_601_1000.txt', 'w') as fo:
    fo.write('# salida del programa A: n, f(n), estadisticas de la busqueda y cert = factores a_1<...<a_t con producto n!\n')
    for n in ns: fo.write(lines[n] + '\n')
print('first', [(n, rows[n]) for n in ns[:12]])
print('last', [(n, rows[n]) for n in ns[-10:]])
print('every50', [(n, rows[n]) for n in ns if n % 50 == 0])
gaps = [(n - rows[n], n) for n in ns]
print('max gap', max(gaps), 'all n with max gap', [n for g, n in gaps if g == max(gaps)[0]])
print('min gap', min(gaps), [n for g, n in gaps if g == min(gaps)[0]])
from collections import Counter
print('gap histogram', sorted(Counter(g for g, n in gaps).items()))
# record highs within range relative to all previous
rec = []; cur = max(rows[n] for n in rows if n <= 600) if any(n <= 600 for n in rows) else 0
for n in ns:
    if rows[n] > cur: rec.append(n); cur = rows[n]
print('record highs in range', len(rec))
nonmono = [n for n in ns if rows[n] < rows[n - 1]] if 600 in rows else None
print('n with f(n) < f(n-1):', nonmono)
print('t (number of factors) at n=1000:', len(lines[1000].split('cert=')[1].split(',')) if 'cert=' in lines[1000] else 'trivial')
