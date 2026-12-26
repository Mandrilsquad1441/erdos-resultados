#!/usr/bin/env python3
# Separation of powers of 3 and 5 (used only for D = {3,5,7,13}, sigma = 1).
# Claim (Lemma 5): if x,y >= 1 and max(3^x,5^y) >= 10^300 then |3^x - 5^y| > 10^200.
# Ingredients checked here with 150-digit decimal arithmetic:
#  (i)  continued fraction of theta = ln5/ln3; first convergent denominator q_N > Y1 := 10^20;
#       eta := |q_{N-1} theta - p_{N-1}|  (best approximation: |y theta - x| >= eta for 1 <= y < q_N);
#  (ii) [y >= q_N] Baker-Wustholz (1993) for Lambda = x ln3 - y ln5:  ln|Lambda| > -C(2,1) ln3 ln5 ln(max(x,y)),
#       C(n,d) = 18 (n+1)! n^(n+1) (32d)^(n+2) ln(2nd); numerical check of the final inequality.
from decimal import Decimal as Dc, getcontext
import math
getcontext().prec=150
l3=Dc(3).ln(); l5=Dc(5).ln(); theta=l5/l3
# continued fraction
a=[]; t=theta; p0,q0,p1,q1=0,1,1,0
conv=[]
for i in range(200):
    ai=int(t); a.append(ai)
    p0,q0,p1,q1=p1,q1,ai*p1+p0,ai*q1+q0
    conv.append((p1,q1))
    frac=t-ai
    if frac==0: break
    t=1/frac
    if q1>10**20: break
N=len(conv)-1
pN,qN=conv[N]; pm,qm=conv[N-1]
assert qN>10**20 and qm<=10**20
eta=abs(qm*theta-pm)
# all earlier convergents have larger |q theta - p| (monotone), check numerically
errs=[abs(q*theta-p) for p,q in conv[:N]]
assert all(errs[i]>errs[i+1] for i in range(len(errs)-1)) and errs[-1]==eta
print("partial quotients:",a)
print("q_{N-1} =",qm," q_N =",qN," eta = %.6e"%eta)
# case y < q_N : |3^x-5^y| >= 10^300 * eta*ln3/2
lb1=Dc(10)**300*eta*l3/2
assert lb1>Dc(10)**200; print("case y<q_N: lower bound 10^%.1f"%float(lb1.log10()))
# case y >= q_N : |3^x-5^y| > exp(y ln5 - C' ln(2y) - ln2), increasing in y for y > C'/ln5
C=18*math.factorial(3)*2**3*32**4*Dc(4).ln()
Cp=C*l3*l5
print("C(2,1) = %.6e   C' = C ln3 ln5 = %.6e   C'/ln5 = %.4e"%(C,Cp,Cp/l5))
y=Dc(qN)
f=y*l5-Cp*(2*y).ln()-Dc(2).ln()
assert Cp/l5<y and f>200*Dc(10).ln()
print("case y>=q_N: exponent f(q_N)/ln10 = %.4e  (> 200)"%(f/Dc(10).ln()))
# robustness: the same conclusion holds for any constant C' up to 10^18 (instead of 2.22e9)
Cbig=Dc(10)**18
assert Cbig/l5<y and y*l5-Cbig*(2*y).ln()-Dc(2).ln()>200*Dc(10).ln()
print("robustness: conclusion unchanged for every C' <= 10^18")
print("LEMMA 5 CHECKS PASSED")
