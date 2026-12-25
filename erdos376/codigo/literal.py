#!/usr/bin/env python3
# Comprobacion literal: para 0<=n<=N calcula C(2n,n) exacto (recurrencia entera) y gcd con 105 (y con 1155);
# compara con el criterio de digitos. Uso: python3 -I literal.py N lista.txt
import sys
from math import gcd
N = int(sys.argv[1])
def ok(n, b):
    m = (b-1)//2
    while n:
        if n % b > m: return False
        n //= b
    return True
c = 1; L105 = []; L1155 = []
for n in range(0, N+1):
    g = gcd(c, 1155)
    a = (g % 3 != 0 and g % 5 != 0 and g % 7 != 0)
    assert a == (ok(n,3) and ok(n,5) and ok(n,7)), n
    if a: L105.append(n)
    if g == 1:
        L1155.append(n); assert ok(n, 11)
    else: assert not (a and ok(n, 11))
    c = c * 2 * (2*n+1) // (n+1)
ref = [int(l) for l in open(sys.argv[2]) if len(l) < 12 and int(l) <= N]
assert ref == L105
print('literal OK hasta', N, '; soluciones 105:', L105, '; 1155:', L1155)
