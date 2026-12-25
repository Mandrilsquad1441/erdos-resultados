#!/usr/bin/env python3
# Control del lema de transferencia (pesos enteros -> primos via Bertrand) en casos pequenos.
# Para cada vector de pesos enteros positivos con sumas de subconjuntos distintas (k<=5, pesos pequenos)
# toma p_i = menor primo > 2^{(k+1) w_i} (comprueba p_i < 2^{(k+1) w_i + 1}), forma n = prod p_i,
# ordena los 2^k divisores verdaderos y cuenta los pares consecutivos con mcd 1. Debe coincidir con
# el conteo de pares consecutivos de sumas con soportes disjuntos.
import itertools
from math import gcd
def es_primo(n):  # Miller-Rabin determinista para n < 3.3e24 (bases = 13 primeros primos)
    if n < 2: return False
    B = (2,3,5,7,11,13,17,19,23,29,31,37,41)
    for p in B:
        if n % p == 0: return n == p
    assert n < 3317044064679887385961981
    d, s = n-1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in B:
        x = pow(a, d, n)
        if x in (1, n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True
def cuenta_pesos(w):
    k = len(w); L = sorted((sum(w[i] for i in range(k) if m>>i&1), m) for m in range(1<<k))
    if any(L[i][0] == L[i+1][0] for i in range(len(L)-1)): return None
    return sum(1 for i in range(len(L)-1) if L[i][1] & L[i+1][1] == 0)
def cuenta_primos(ps):
    divs = [1]
    for p in ps: divs += [d*p for d in divs]
    divs.sort()
    return sum(1 for i in range(len(divs)-1) if gcd(divs[i], divs[i+1]) == 1)
tot = 0; mx = {}
for k, W in ((2, 12), (3, 12), (4, 10), (5, 13)):
    for w in itertools.combinations(range(1, W+1), k):
        c = cuenta_pesos(list(w))
        if c is None: continue
        ps = []
        for x in w:
            p = 2**((k+1)*x) + 1
            while not es_primo(p): p += 1
            assert p < 2**((k+1)*x + 1)
            ps.append(p)
        assert cuenta_primos(ps) == c, (w, ps)
        tot += 1; mx[k] = max(mx.get(k, 0), c)
print("vectores comprobados:", tot, "maximos por k:", mx, "PASS")
