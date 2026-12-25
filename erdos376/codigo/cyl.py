#!/usr/bin/env python3
# Busqueda general por cilindros (Erdos #376 y variantes).
# Uso: python3 -I cyl.py PRIMOS LO HI [max]
#   PRIMOS: p.ej. 3,5,7   LO, HI: enteros o de la forma 10^k   max: parar tras 'max' soluciones (0 = todas)
# (search(..., desc=True) recorre en orden decreciente: con mx=1 da la mayor solucion <= HI.)
# Imprime en orden creciente todos los n en [LO,HI] cuyos digitos en base p son <= (p-1)/2 para cada p.
import sys
def val(s):
    return 10**int(s[3:]) if s.startswith('10^') else int(s)
def search(primes, LO, HI, mx=0, desc=False):
    P = []
    for b in primes:
        t = [1]
        while t[-1] <= HI: t.append(t[-1]*b)
        P.append(t)
    m = len(primes); D = [(b-1)//2 for b in primes]
    res = []; nodes = 0
    stack = [(tuple(0 for _ in primes), tuple(len(t)-1 for t in P))]
    while stack:
        lows, ks = stack.pop(); nodes += 1
        best = -1; bs = 0
        for i in range(m):
            s = P[i][ks[i]]
            if s > bs: bs = s; best = i
        if bs == 1:
            assert all(l == lows[0] for l in lows) and LO <= lows[0] <= HI
            res.append(lows[0])
            if mx and len(res) >= mx: break
            continue
        i = best; q = P[i][ks[i]-1]
        lo = LO; hi = HI + 1            # [lo, hi)
        for j in range(m):
            if j != i:
                if lows[j] > lo: lo = lows[j]
                h = lows[j] + P[j][ks[j]]
                if h < hi: hi = h
        for d in (range(0, D[i]+1) if desc else range(D[i], -1, -1)):
            a = lows[i] + d*q
            if a < hi and a + q > lo:
                stack.append((lows[:i] + (a,) + lows[i+1:], ks[:i] + (ks[i]-1,) + ks[i+1:]))
    return res, nodes
if __name__ == '__main__':
    primes = [int(t) for t in sys.argv[1].split(',')]
    LO = val(sys.argv[2]); HI = val(sys.argv[3]); mx = int(sys.argv[4]) if len(sys.argv) > 4 else 0
    res, nodes = search(primes, LO, HI, mx)
    for x in res: print(x)
    sys.stderr.write('primos=%s soluciones=%d nodos=%d\n' % (primes, len(res), nodes))
