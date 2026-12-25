# Own evaluation of the Lemma 5 tail: phi(L) and the monotonicity constant sum a_i(d_i+c), c=1.2762, with exact
# fractions for a_i and 50-digit decimals.  Also a direct check of the sufficient inequality
#   (y/L)(1+1/L) - sum_i (a_i y/ln(a_i y))(1 + c/ln(a_i y)) - 2 >= 0   at y = 10^9, 10^10, ..., 10^30.
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
getcontext().prec=50
c=D('1.2762')
for (u,v,K) in [(5,9,6),(12,13,48)]:
    a=[F(u,v),F(v,u*K)]; ad=[D(x.numerator)/D(x.denominator) for x in a]; d=[-x.ln() for x in ad]
    mono=sum(ad[i]*(d[i]+c) for i in range(2))
    def phi(L): return 1-ad[0]-ad[1]+1/L-sum(ad[i]*(d[i]+c)/(L-d[i])+ad[i]*d[i]*c/(L-d[i])**2 for i in range(2))-2*L*(-L).exp()
    L0=(D(10)**9).ln()
    direct=[]
    for e in range(9,31,3):
        y=D(10)**e; L=y.ln()
        s=(y/L)*(1+1/L)-sum((ad[i]*y/(ad[i]*y).ln())*(1+c/(ad[i]*y).ln()) for i in range(2))-2
        direct.append((e, float(s/(y/L))))
    print(f"(u,v,K)=({u},{v},{K}): a=({a[0]},{a[1]}), max d={float(max(d)):.3f}, sum a(d+c)={float(mono):.4f} (>=1 needed), "
          f"phi(ln 1e9)={float(phi(L0)):.4f}, min a*1e9={float(min(ad))*1e9:.4g}; direct margin/(y/L) at 10^e: "+", ".join(f"{e}:{m:.3f}" for e,m in direct))
