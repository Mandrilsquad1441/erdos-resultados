#!/usr/bin/env python3
"""Programa 2 (union de intervalos), independiente del barrido.
s tiene al menos t multiplos j*s (j>=2) en (y,1]  <=>  existe j>=2 con
y/j < s <= 1/(j+t-1)  (los j admisibles forman un bloque de enteros consecutivos).
Para j >= J0 = max(2, ceil(y t/(1-y))) los intervalos consecutivos se solapan y
su union es (0, 1/(J0+t-1)].  mu_t = medida de la union.
Uso: python3 constante_union.py y_num y_den T
"""
import sys
from fractions import Fraction as F
def mu_t(y, t):
    J0 = max(2, -((-(y*t/(1-y)).numerator)//(y*t/(1-y)).denominator))
    ivs = [(F(0), F(1, J0+t-1))]
    for j in range(2, J0):
        a, b = y/j, F(1, j+t-1)
        if a < b: ivs.append((a, b))
    ivs.sort()
    tot = F(0); cur_a, cur_b = ivs[0]
    for a, b in ivs[1:]:
        if a <= cur_b: cur_b = max(cur_b, b)
        else: tot += cur_b-cur_a; cur_a, cur_b = a, b
    tot += cur_b-cur_a
    return tot
if __name__ == "__main__":
    y = F(int(sys.argv[1]), int(sys.argv[2])); T = int(sys.argv[3])
    mus = [mu_t(y, t) for t in range(1, T+1)]
    S = sum(m*m for m in mus)
    print("y =", y, " T =", T)
    print("mu_1..mu_5 =", [str(x) for x in mus[:5]])
    print("S_T = %.12f" % float(S))
    print("C_T = 4(1-y)/S_T = %.12f" % float(4*(1-y)/S))
