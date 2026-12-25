#!/usr/bin/env python3
"""Programa 1 (barrido de puntos de corte), aritmetica racional exacta.
mu_t(y) = medida de { s in (0,1] : #{ j>=2 : y < j*s <= 1 } >= t }.
S_T(y) = sum_{t=1}^T mu_t(y)^2 ;  C_T(y) = 4(1-y)/S_T(y).
Uso: python3 constante_barrido.py y_num y_den T
"""
import sys
from fractions import Fraction as F
def ceil_div(a): # ceil of Fraction
    return -((-a.numerator)//a.denominator)
def S_T(y, T):
    # Para s <= s0 := 1/Jmax con s0 <= (1-y)/(T+1): el conteo es >= (1-y)/s - 1 >= T.
    Jmax = ceil_div(F(T+1)/(1-y))
    s0 = F(1, Jmax)
    pts = {F(1), s0}
    for j in range(1, Jmax+1):
        for p in (F(1, j), y/j):
            if s0 <= p <= 1: pts.add(p)
    pts = sorted(pts)
    mu = [F(0)]*(T+1)
    for t in range(1, T+1): mu[t] += s0          # tramo (0, s0]
    for a, b in zip(pts, pts[1:]):
        m = (a+b)/2
        lo = max(2, (y/m).numerator//(y/m).denominator + 1)   # j > y/m
        hi = (1/m).numerator//(1/m).denominator               # j <= 1/m
        c = max(0, hi-lo+1)
        for t in range(1, min(c, T)+1): mu[t] += b-a
    # comprobacion del tramo inicial: conteo en s0 (y por monotonia por debajo) >= T
    return sum(x*x for x in mu[1:]), mu
if __name__ == "__main__":
    y = F(int(sys.argv[1]), int(sys.argv[2])); T = int(sys.argv[3])
    S, mu = S_T(y, T)
    print("y =", y, " T =", T)
    print("mu_1..mu_5 =", [str(x) for x in mu[1:6]])
    print("S_T = %.12f" % float(S))
    print("C_T = 4(1-y)/S_T = %.12f" % float(4*(1-y)/S))
    # cota racional: C_T < q
    print("C_T exacto (num/den digitos):", len(str((4*(1-y)/S).numerator)), len(str((4*(1-y)/S).denominator)))
