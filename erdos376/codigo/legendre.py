#!/usr/bin/env python3
# Comprobacion por Legendre (sin usar Kummer): v_p(C(2n,n)) = v_p((2n)!) - 2 v_p(n!) = 0 para p en PRIMOS,
# para cada entero de los ficheros dados (un entero por linea; con 'cada=K' se toma 1 de cada K lineas).
# Uso: python3 -I legendre.py 3,5,7 [cada=K] fichero...
import sys
def vfact(m, p):
    s = 0
    while m:
        m //= p; s += m
    return s
primes = [int(t) for t in sys.argv[1].split(',')]
args = sys.argv[2:]; step = 1
if args[0].startswith('cada='): step = int(args[0][5:]); args = args[1:]
tot = 0
for f in args:
    for i, line in enumerate(open(f)):
        if i % step: continue
        n = int(line)
        for p in primes:
            assert vfact(2*n, p) - 2*vfact(n, p) == 0, (f, i, p)
        tot += 1
print('Legendre OK:', tot, 'enteros, primos', primes)
