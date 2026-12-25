#!/usr/bin/env python3
# Programa 1. Aritmetica exacta en Z[zeta_12] = Z[x]/(x^4 - x^2 + 1).
# |z|^2 = z * conj(z) se calcula como vector entero en la base 1, zeta, zeta^2, zeta^3
# (conj(zeta^j) = zeta^(12-j)).  Dos distancias son iguales  <=>  los vectores son iguales,
# porque 1, zeta, zeta^2, zeta^3 son linealmente independientes sobre Q.
import sys
def red(k):                      # zeta^k (0 <= k < 12) en la base 1..zeta^3, usando zeta^4 = zeta^2 - 1
    v = [0]*(k+1); v[k] = 1
    while len(v) > 4:
        c = v.pop()              # c*zeta^t, t = len(v)  ->  c*zeta^(t-2) - c*zeta^(t-4)
        t = len(v)
        v[t-2] += c; v[t-4] -= c
    return v + [0]*(4-len(v))
RED = [red(k) for k in range(12)]
def norm(d):
    v = [0, 0, 0, 0]
    for i in range(4):
        for j in range(4):
            c = d[i]*d[j]
            if c:
                r = RED[(i-j) % 12]
                for t in range(4): v[t] += c*r[t]
    return tuple(v)
def lee(f):
    return [tuple(int(t) for t in l.split()) for l in open(f) if l.strip() and not l.startswith('#')]
def R(P):
    out = []
    for a in P:
        s = set()
        for b in P:
            if b is a: continue
            nv = norm([x-y for x, y in zip(a, b)])
            assert nv != (0, 0, 0, 0)
            s.add(nv)
        out.append(len(s))
    return out
if __name__ == '__main__':
    P = lee(sys.argv[1]); n = len(P)
    assert len(set(P)) == n
    r = R(P)
    print("n =", n); print("R =", r)
    print("espectro =", sorted(set(r)), " numero de valores =", len(set(r)))
    if '-v' in sys.argv:
        for a in P:
            cl = {}
            for b in P:
                if b is not a: cl.setdefault(norm([x-y for x, y in zip(a, b)]), []).append(P.index(b)+1)
            # norma como u + v*sqrt3: zeta+zeta^11 = sqrt3; vector (v0,v1,v2,v3) real => v3 = 0, v1 = -... se imprime tal cual
            print(P.index(a)+1, a, "R=%d" % len(cl), sorted(cl.values()))
