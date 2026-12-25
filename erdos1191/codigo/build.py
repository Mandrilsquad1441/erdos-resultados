#!/usr/bin/env python3
# build.py -- collect ladder logs into datos/tabla.txt (lines "n num/den b_0..b_n") and a Markdown table
import re, sys
from fractions import Fraction as F
rows = []
for fn in sys.argv[1:]:
    L = open(fn).read().split('\n')
    for i, l in enumerate(L):
        m = re.match(r'n=(\d+) rho=(\S+) bb_nodes=(\d+) (\S+) .*cert: UNSAT .*nodes=(\d+)', l)
        if m:
            n = int(m.group(1)); v = F(m.group(2)); wit = L[i + 1].split()[1:]
            rows.append((n, v, int(m.group(3)), m.group(4), int(m.group(5)), wit))
with open('tabla.txt', 'w') as f:
    f.write('# n rho_n b_0 ... b_n   (testigo: regla de Golomb con max b_k/k^2 = rho_n)\n')
    for n, v, bb, how, cn, wit in rows:
        f.write(f"{n} {v} {' '.join(wit)}\n")
for n, v, bb, how, cn, wit in rows:
    b = list(map(int, wit))
    ks = [k for k in range(1, n + 1) if F(b[k], k * k) == v]
    pred = max(F(-((-v.numerator * k * k) // v.denominator) - 1, k * k) for k in range(1, n + 1))
    print(f"| {n} | ${v.numerator}/{v.denominator}$ | {float(v):.6f} | {','.join(map(str,ks))} | ${pred.numerator}/{pred.denominator}$ | {cn:,} | {bb:,} |".replace(',', ' ').replace('  ', ' '))
