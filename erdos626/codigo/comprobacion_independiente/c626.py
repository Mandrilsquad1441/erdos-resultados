# Coordinator's independent check of the #626 constants (exact fractions for the densities, double precision for the logarithms)
from fractions import Fraction as Fr
from math import log
def phi(x): return x*log(x-1)
def F(mu):            # piecewise-linear interpolation of phi at integers, divided by mu
    j=int(mu); t=float(mu-j)
    return ((1-t)*phi(j)+t*phi(j+1))/float(mu)
def const_from_density(k, edges_slope):   # 2|E| >= 2*slope*|V| - O(1)  ->  limsup <= 2/F(2*slope)
    mu=2*edges_slope; return 2/F(mu), mu
def lam_3fxueb(k):
    a=Fr(2*(k-1),(k+1)*(k-2)); return 2/(float(a)*log(k-2)+float(1-a)*log(k-1))
# Densities read from the sources: Postle: 4|E| >= (9+1/21)|V| - ...; Gao-Postle: 10|E| >= (28+1/105)|V| - ...;
# GLP: 2(k-1)|E| >= ((k-2)(k+1)+eps)|V| - ..., eps=4/(k^3-2k^2+3k);  KY: |E| >= (k/2 - 1/(k-1))|V| - ...
for k,slope in [(5,Fr(9,4)+Fr(1,84)),(6,(28+Fr(1,105))/10)]:
    c,mu=const_from_density(k,slope); print(k,'mu=',mu,'new=',repr(c),'3fxueb=',repr(lam_3fxueb(k)),'KY check=',repr(const_from_density(k,Fr(k,2)-Fr(1,k-1))[0]))
print('closed forms:',38/(8*log(3)+22*log(2)), 5882/(2090*log(2)+1896*log(5)))
worst=None
for k in range(33,301):
    eps=Fr(4,k**3-2*k**2+3*k); slope=((k-2)*(k+1)+eps)/(2*(k-1))
    c,_=const_from_density(k,slope); o=lam_3fxueb(k); d=o-c
    assert d>0,(k,d)
    if k in (33,50,100): print(k,'gain',d)
print('k=33..300: new constant strictly below 3fxueb (double precision)')
