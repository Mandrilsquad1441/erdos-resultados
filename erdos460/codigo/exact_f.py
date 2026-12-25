# Programa F (Python, escrito por separado de D): totalSum, properSum y roughSum de Erdos #460
# para los n dados, en las dos convenciones, con suma correctamente redondeada (math.fsum).
# Regla de Formal Conjectures: a=1 se inserta siempre; a>1 entra si mcd(n-a, n-b)=1 para todo b ya
# seleccionado (incluido b=0 si includeZero). Se implementa guardando el conjunto de primos ya usados.
# Uso: python3 exact_f.py n1 n2 ...
import sys, math
ns = [int(x) for x in sys.argv[1:]]
M = max(ns)
# criba de menor factor primo (lista de Python)
lp = list(range(M + 1))
i = 2
while i * i <= M:
    if lp[i] == i:
        for j in range(i * i, M + 1, i):
            if lp[j] == j: lp[j] = i
    i += 1
def primes_of(m):
    s = set()
    while m > 1:
        p = lp[m]; s.add(p)
        while m % p == 0: m //= p
    return s
for n in ns:
    out = []
    for include_zero in (True, False):
        used = primes_of(n) if include_zero else set()
        tot, prop, rough = [], [], []
        for a in range(1, n):
            m = n - a
            ps = primes_of(m)
            if a != 1 and not used.isdisjoint(ps):
                continue
            used |= ps
            tot.append(1.0 / a)
            # propio: existe primo p <= a que divide a n-a
            if m >= 2 and min(ps) <= a: prop.append(1.0 / a)
            else: rough.append(1.0 / a)
        out.append((math.fsum(tot), math.fsum(prop), math.fsum(rough)))
    (tB, pB, rB), (tA, pA, rA) = out
    print("n=%d totalB=%.12f properB=%.12f roughB=%.12f totalA=%.12f properA=%.12f roughA=%.12f" % (n, tB, pB, rB, tA, pA, rA))
