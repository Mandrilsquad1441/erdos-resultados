#!/usr/bin/env python3
"""testigos450.py (Erdos #450): comprueba en segundos las ventanas testigo (cotas inferiores de Y).
Lee lineas de salida de paseo450 (n=.. eps=a/b ... testigo: x=.. y=.. marcados=..) y, para cada una,
cuenta directamente los enteros m con x < m < x+y que tienen un divisor d, n < d < 2n, y comprueba
  (i) el recuento coincide con el impreso;  (ii) recuento > eps*y  (y es mala, luego Y >= y+1);  (iii) Y impreso = y+1.
Uso: python3 -I testigos450.py salida_paseo.txt [...]"""
import re, sys
from fractions import Fraction
ok = 0
for f in sys.argv[1:]:
    for l in open(f):
        m = re.search(r"n=(\d+) eps=(\d+)/(\d+) .* Lmax=(\d+) Y=(\d+)\s+testigo: x=(\d+) y=(\d+) marcados=(\d+)", l)
        if not m: continue
        n, a, b, L, Y, x, y, k = map(int, m.groups())
        if Y == 0: continue
        cnt = sum(1 for t in range(x + 1, x + y) if any(t % d == 0 for d in range(n + 1, 2 * n)))
        assert cnt == k and Fraction(cnt) > Fraction(a, b) * y and Y == y + 1, l
        ok += 1
print("ventanas testigo correctas:", ok)
