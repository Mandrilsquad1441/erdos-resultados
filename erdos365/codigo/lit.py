# Independent literal check of the A-side: all Gaussian A=a+bi (a>=1,b>=0,N(A)<=X0), all B=c+di with
# N(A)^2 N(B)^3 <= M^2+1 and Im(A^2 B^3) == t.  Pure enumeration over d, no root finding.
import sys
from math import isqrt
M=int(float(sys.argv[1])); t=int(sys.argv[2]); X0=int(sys.argv[3])
M2=M*M+1
def icbrt(n):
    r=int(round(n**(1/3)))
    while r**3>n: r-=1
    while (r+1)**3<=n: r+=1
    return r
hits=[]
a=1
while a*a<=X0:
    b=0
    while a*a+b*b<=X0:
        x=a*a+b*b; U=a*a-b*b; V=2*a*b
        Ymax=icbrt(M2//(x*x)); C=isqrt(Ymax)
        for c in range(-C,C+1):
            D=isqrt(Ymax-c*c)
            for d in range(-D,D+1):
                if U*(3*c*c*d-d*d*d)+V*(c*c*c-3*c*d*d)==t: hits.append((a,b,c,d))
        b+=1
    a+=1
for h in sorted(hits): print("HIT %d %d %d %d"%h)
