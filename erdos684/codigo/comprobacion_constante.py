# Coordinator's own check of the #684 constant (written without reading the lane's programs).
# mu_t(y) = |union_{j>=2} (y/j, 1/(j+t-1)]|.  For j >= J0 = max(2, ceil(y t/(1-y))) consecutive intervals overlap
# (1/(j+t) >= y/j), so their union is (0, 1/(J0+t-1)].  The finitely many j < J0 are added one by one and the
# union measure is computed exactly with Fractions.  S_T is bounded below rigorously: each mu_t^2 is rounded DOWN
# to a multiple of 10^-40 and the integers are summed exactly.  Then C_T = 4(1-y)/S_T <= 4(1-y)/S_lower.
import sys
from fractions import Fraction as F
from math import ceil
def mu(t,y):
    J0=max(2, -(-(y.numerator*t*y.denominator) // (y.denominator*(y.denominator-y.numerator))) if y else 2)
    # J0 = ceil(y t/(1-y)) with y = a/b: y t/(1-y) = a t/(b-a)
    if y: J0=max(2, -(-(y.numerator*t)//(y.denominator-y.numerator)))
    iv=[(F(0),F(1,J0+t-1))]
    for j in range(2,J0):
        a,b=y/j,F(1,j+t-1)
        if a<b: iv.append((a,b))
    iv.sort(); tot=F(0); ca,cb=iv[0]
    for a,b in iv[1:]:
        if a<=cb: cb=max(cb,b)
        else: tot+=cb-ca; ca,cb=a,b
    return tot+cb-ca
def brute_mu(t,y,grid=20000):  # literal: s in U_t iff #{j>=2: y < j s <= 1} >= t (midpoints of a fine grid)
    c=0
    for g in range(grid):
        s=(g+0.5)/grid; m=sum(1 for j in range(2,int(1/s)+2) if y<j*s<=1); c+= m>=t
    return c/grid
y=F(int(sys.argv[1]),int(sys.argv[2])); T=int(sys.argv[3])
print("mu_1..3 =",[str(mu(t,y)) for t in (1,2,3)])
print("grid check mu_1..4:",[(round(float(mu(t,y)),4),round(brute_mu(t,y),4)) for t in (1,2,3,4)])
SC=10**40; Slow=0
for t in range(1,T+1):
    m=mu(t,y); Slow+= (m.numerator**2*SC)//(m.denominator**2)
Slow=F(Slow,SC); C=4*(1-y)/Slow
print(f"y={y} T={T}: S_T >= {float(Slow):.12f}, C_T <= {float(C):.12f}; C_T < 3.6952: {C < F(36952,10000)}")
if y==0: print("control y=0: S_T vs sum 1/(t+1)^2 =", float(sum(F(1,(t+1)**2) for t in range(1,T+1))))
