#!/usr/bin/env python3
"""Programa A (Python, aritmetica exacta con Fraction).

Para cada dimension d en [lo, hi] decide que dice la combinacion
  Larman-Rogers-Seidel + cota relativa (Yi, Lema 8.4 / Bu et al. Prop. 4.1)
  + Bu et al. (razon 1:sqrt2, d>=9) + Lee-Yu (Teorema 1.2, d impar)
  + Lopez (d = 1 mod 4, d >= 5) + Yi (Corolario 1.5) + Glazyrin-Yu (M(d)).
Usa la tabla c_d de Lee-Yu tal como esta en su enunciado.
"""
from fractions import Fraction
import sys

def B(d):
    return d * (d + 1) // 2

def exceptional(n):
    # n = (2k+1)^2 - 3 para algun k >= 1  (Glazyrin-Yu excluyen estos n)
    k = 1
    while (2 * k + 1) ** 2 - 3 <= n:
        if (2 * k + 1) ** 2 - 3 == n:
            return True
        k += 1
    return False

def lrs_kmax(d):
    # mayor k con k <= (1+sqrt(2d))/2, es decir (2k-1)^2 <= 2d
    k = 1
    while (2 * (k + 1) - 1) ** 2 <= 2 * d:
        k += 1
    return k

def ks_allowed(d, N):
    """k >= 2 que sobreviven a LRS y a la cota relativa para N puntos en R^d."""
    assert N > 2 * d + 3
    out = []
    for k in range(2, lrs_kmax(d) + 1):
        gamma2 = Fraction((2 * k - 1) ** 2)
        if gamma2 * (N - 1 - d) <= (d + 1) * (N - 1):
            out.append(k)
    return out

def bound_two_distance(d, k):
    """Mejor cota publicada para conjuntos con cuadrados de distancias (k-1):k en R^d.
    Devuelve (cota, fuente) o (None, motivo)."""
    if k == 2 and d >= 9:
        return B(d), "Bu et al.: razon 1:sqrt2, a lo sumo B_d"
    if k in (2, 3) and d % 2 == 1 and d >= 3:
        # (a,b) = (1,2) o (2,3): ab = 2 o 6, ambos = 2 mod 4
        if d % 4 == 1 and d >= 5:
            return B(d) + 1, "Lopez: d=1 mod 4"
        cd = {1: 3, 3: 2, 5: 2, 7: 1}[d % 8]
        return B(d) + cd, "Lee-Yu Teorema 1.2, c_d=%d" % cd
    return None, "sin cota aritmetica (k=%d, d=%d)" % (k, d)

def main(lo, hi):
    for d in range(lo, hi + 1):
        if exceptional(d) or exceptional(d - 1):
            print(d, "EXCLUIDA (d o d-1 de la forma (2k+1)^2-3)")
            continue
        Bd = B(d)
        low = max(Bd + 1, B(d - 1) + 3)  # Yi Cor. 1.5 con M = B (Glazyrin-Yu)
        # buscamos la menor cota superior U >= low tal que ningun conjunto de
        # dos distancias tiene U+1 puntos
        U = None
        for cand in range(low, low + 5):
            N = cand + 1
            ks = ks_allowed(d, N)
            ok = True
            for k in ks:
                bnd, _ = bound_two_distance(d, k)
                if bnd is None or bnd >= N:
                    ok = False
                    break
            if ok:
                U = cand
                break
        if U is None:
            ks = ks_allowed(d, Bd + 2)
            why = [bound_two_distance(d, k)[1] for k in ks]
            print(d, "B_d=%d" % Bd, "iso >= %d" % low, "abierto; k posibles con B_d+2 puntos:", ks, "|", "; ".join(why))
        elif U == low:
            print(d, "B_d=%d" % Bd, "iso = %d" % low)
        else:
            print(d, "B_d=%d" % Bd, "%d <= iso <= %d" % (low, U))

if __name__ == "__main__":
    lo = int(sys.argv[1]) if len(sys.argv) > 1 else 24
    hi = int(sys.argv[2]) if len(sys.argv) > 2 else 45
    main(lo, hi)
