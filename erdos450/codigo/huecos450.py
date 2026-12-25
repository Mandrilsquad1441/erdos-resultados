#!/usr/bin/env python3
"""huecos450.py (Erdos #450) -- segundo programa, independiente de paseo450.c.
Calcula Y(eps,n), eps=a/b, por el metodo de los huecos (Henriksson, ec. (20)) directamente:
  marcados en un periodo b_1<...<b_H; d_j = min_i (b_{i+j-1}-b_i+1) = menor n.o de casillas con j marcas;
  una longitud entera y es mala  <=>  existe h con  d_h + 1 <= y  y  h > eps*y   (d_{qH+j} = qP + d_j).
  Y = 1 + max{y mala} (0 si no hay).
Uso: python3 huecos450.py n a b [jmax]     (necesita numpy; n <= 10 razonable)
Con el modo 'bruta' (python3 huecos450.py bruta n a b) hace la fuerza bruta literal de la definicion (n <= 6)."""
import sys
from math import gcd
from fractions import Fraction

def periodo(n):
    P = 1
    for d in range(n + 1, 2 * n):
        P = P * d // gcd(P, d)
    return P

def por_huecos(n, a, b, jmax=None):
    import numpy as np
    P = periodo(n)
    m = np.zeros(P, dtype=bool)
    for d in range(n + 1, 2 * n):
        m[::d] = True                      # residuos 0, d, 2d, ...
    pos = np.flatnonzero(m).astype(np.int64)
    H = len(pos)
    eps = Fraction(a, b)
    assert Fraction(H, P) < eps, "eps <= densidad: umbral infinito"
    ext = np.concatenate([pos, pos + P, pos + 2 * P])
    best = 0
    v = eps * P - H                        # > 0
    # basta j <= H (un periodo) con q >= 0; ademas recorremos h = qH + j mediante la formula de q_j.
    if jmax is None:
        jmax = H
    racha = 0
    for j in range(1, jmax + 1):
        dj = int((ext[j - 1: j - 1 + H] - ext[:H]).min()) + 1
        exc = j - eps * (dj + 1)           # > 0  <=>  hay y mala con h = j
        if exc > 0:
            # mayor q con q*v < exc
            q = (exc / v)
            q = int(q) if q.denominator != 1 else int(q) - 1
            h = q * H + j
            y = -((-h * b) // a) - 1       # ceil(h/eps) - 1
            assert q * P + dj + 1 <= y and Fraction(h) > eps * y
            best = max(best, y)
        if b * j <= a * dj:                # g_j = b*j - a*d_j <= 0
            racha += 1
        else:
            racha = 0
        # parada segura: g_j = b*j - a*d_j es subaditiva (d_{j1+j2} >= d_{j1} + d_{j2}), y "j mala" <=> g_j > a.
        # Si g_j <= 0 para todo j en [J, 2J) entonces g_j <= 0 para todo j >= J (cuerpo, lema 2).
        if jmax == H and racha >= 2 and j >= 2 * (j - racha + 1) - 1:
            break
    return (best + 1 if best else 0), j

def bruta(n, a, b):
    P = periodo(n)
    marc = [any(x % d == 0 for d in range(n + 1, 2 * n)) for x in range(4 * P + 5)]
    pre = [0]
    for x in marc:
        pre.append(pre[-1] + x)            # pre[t] = marcados en [0, t)
    last = 0
    for y in range(1, 3 * P + 1):          # y > 2P: imposible ser mala si eps > densidad y ... (solo n pequenos)
        for x in range(0, P):
            cnt = pre[x + y] - pre[x + 1]  # enteros x+1 .. x+y-1
            if cnt * b > a * y:
                last = y
                break
    return last + 1 if last else 0

if __name__ == "__main__":
    if sys.argv[1] == "bruta":
        n, a, b = map(int, sys.argv[2:5]); print("bruta n=%d eps=%d/%d Y=%d" % (n, a, b, bruta(n, a, b)))
    else:
        n, a, b = map(int, sys.argv[1:4])
        Y, j = por_huecos(n, a, b)
        print("huecos n=%d eps=%d/%d Y=%d (j recorridos: %d)" % (n, a, b, Y, j))
