"""Tight exact enclosure of f(n)^2 = max g on [-1,1] for a given tuple: bisection on g' in exact rationals, then Sturm for the upper bound."""
import sys
from fractions import Fraction as Fr
import os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sturm_bound import g_poly, ev, deriv, sturm_count
a=[int(t) for t in sys.argv[1].split(',')]; x_lo=Fr(sys.argv[2]); x_hi=Fr(sys.argv[3]); eps=Fr(1,10**int(sys.argv[4]))
g=g_poly(a); dg=deriv(g)
s_lo=ev(dg,x_lo); s_hi=ev(dg,x_hi); assert s_lo>0>s_hi, (float(s_lo),float(s_hi))
lo,hi=x_lo,x_hi
for _ in range(140):
    m=(lo+hi)/2
    if ev(dg,m)>0: lo=m
    else: hi=m
x0=lo; v=ev(g,x0)
# decimal lower bound (truncate) and upper bound candidate
D=10**int(sys.argv[4]); low=Fr(int(v*D),D); up=low+Fr(2,D)
p=[-c for c in g]; p[0]+=up
nroots,_=sturm_count(p,Fr(-1),Fr(1))
print("x0 ~",float(x0)," g(x0) >= ",low)
print("Sturm roots of (up - g) in (-1,1]:",nroots," up - g(-1) =",float(ev(p,Fr(-1))))
dd=int(sys.argv[4]); print("ENCLOSURE  %s <= f^2 < %s  %s"%( format_decimal(low,dd) if False else str(low.numerator*10**0//1)+'/'+str(low.denominator), str(up.numerator)+'/'+str(up.denominator), "CERT_OK" if nroots==0 and ev(p,Fr(-1))>0 and ev(p,Fr(0))>0 else "CERT_FAIL"))
import decimal; decimal.getcontext().prec=60
print("low =",decimal.Decimal(low.numerator)/decimal.Decimal(low.denominator))
print("up  =",decimal.Decimal(up.numerator)/decimal.Decimal(up.denominator))
print("sqrt(low) =",(decimal.Decimal(low.numerator)/decimal.Decimal(low.denominator)).sqrt())
