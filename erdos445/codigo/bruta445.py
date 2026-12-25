#!/usr/bin/env python3
"""bruta445.py (Erdos #445): m(p) por fuerza bruta literal de la definicion, para primos impares p <= tope.
m(p) = menor L tal que todo bloque de L enteros consecutivos contiene a, b (a = b permitido) con ab = 1 (mod p).
Salida: "p m" por linea.  Uso: python3 -I bruta445.py tope"""
import sys
tope = int(sys.argv[1])
def primo(p): return p > 1 and all(p % i for i in range(2, int(p ** 0.5) + 1))
for p in range(3, tope + 1):
    if not primo(p): continue
    def tiene_par(n, L):            # bloque n+1 .. n+L
        bl = range(n + 1, n + L + 1)
        res = set(x % p for x in bl)
        return any((a * b) % p == 1 for a in res for b in res if a <= b)
    L = 1
    while not all(tiene_par(n, L) for n in range(p)):   # por periodicidad basta n = 0..p-1
        L += 1
    print(p, L)
