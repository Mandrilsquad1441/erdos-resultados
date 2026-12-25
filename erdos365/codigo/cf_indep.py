# Independent re-implementation (Python, no shared code with hyb.c) of the continued-fraction side:
# for every odd y >= 3 with y^3 <= M^2+1 (no other filter except y not a square), expand sqrt(y) with exact integers,
# and test every convergent p/q with p <= M directly:  p*p - y*q*q == -1 and q % y == 0.
import sys
from math import isqrt
M=int(float(sys.argv[1])); Y=1
while (Y+1)**3<=M*M+1: Y+=1
found=[]; runs=0
for y in range(3,Y+1,2):
    a0=isqrt(y)
    if a0*a0==y: continue
    if y%4==3 or y%3==0 or y%7==0 or y%11==0: continue   # a prime factor = 3 mod 4 forbids p^2 = -1 mod y
    runs+=1
    m,d,a=0,1,a0; p0,p1=1,a0; q0,q1=0,1
    while p1<=M:
        if p1*p1-y*q1*q1==-1 and q1%y==0: found.append((p1,y,q1//y))
        m=d*a-m; d=(y-m*m)//d; a=(a0+m)//d
        p0,p1=p1,a*p1+p0; q0,q1=q1,a*q1+q0
print("M=%d  y<=%d  runs=%d"%(M,Y,runs))
for p,y,x in sorted(found): print("FOUND m=%d y=%d x=%d  check %s"%(p,y,x,p*p+1==x*x*y**3))
