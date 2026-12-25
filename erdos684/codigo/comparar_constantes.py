#!/usr/bin/env python3
"""Compara con aritmetica racional exacta S_T(y) de los dos programas y certifica C_T(3/4) < 3.6952."""
import sys
from fractions import Fraction as F
sys.argv=['x']
g1={}; exec(open('constante_barrido.py').read().split('if __name__')[0], g1)
g2={}; exec(open('constante_union.py').read().split('if __name__')[0], g2)
for y,T in ((F(0),4000),(F(3,4),4000)):
    S1,_=g1['S_T'](y,T)
    S2=sum(g2['mu_t'](y,t)**2 for t in range(1,T+1))
    C=4*(1-y)/S2
    print("y=%s T=%d  S_T iguales exactamente: %s   C_T=%.10f"%(y,T,S1==S2,float(C)))
    if y==F(3,4): print("  C_T(3/4) < 36952/10000:", C<F(36952,10000))
    if y==0:
        # control: S_T(0) = sum_{t=1}^T 1/(t+1)^2 exactamente
        print("  control y=0: S_T == sum 1/(t+1)^2:", S2==sum(F(1,(t+1)**2) for t in range(1,T+1)))
