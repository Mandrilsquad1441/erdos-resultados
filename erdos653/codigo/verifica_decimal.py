#!/usr/bin/env python3
# Programa 3: control numerico con 60 cifras (modulo decimal), sin usar la estructura algebraica.
import sys
from decimal import Decimal, getcontext
getcontext().prec = 60
s3 = Decimal(3).sqrt()
P = [tuple(int(t) for t in l.split()) for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
XY = [(a + b*s3/2 + Decimal(c)/2, Decimal(b)/2 + c*s3/2 + d) for a, b, c, d in P]
R = []; mingap = None; maxeq = Decimal(0)
for i, (x, y) in enumerate(XY):
    ds = sorted((x-u)**2 + (y-v)**2 for j, (u, v) in enumerate(XY) if j != i)
    k = 1
    for s, t in zip(ds, ds[1:]):
        g = t - s
        if g < Decimal(10)**-40: maxeq = max(maxeq, g)
        else:
            k += 1; mingap = g if mingap is None else min(mingap, g)
    R.append(k)
print("R =", R); print("espectro =", sorted(set(R)), " numero de valores =", len(set(R)))
print("mayor diferencia entre distancias^2 contadas como iguales: %.3E" % maxeq)
print("menor diferencia entre distancias^2 contadas como distintas: %.6f" % mingap)
