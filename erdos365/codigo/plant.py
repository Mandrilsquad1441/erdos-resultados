# Planted-root test of the A-side root finder: random A0,B0 -> t=Im(A0^2 B0^3); the C scan (hyb_t) must report (A0,B0).
import random, subprocess, sys
from math import isqrt
random.seed(365)
def icbrt(n):
    r=int(round(n**(1/3)))
    while r**3>n: r-=1
    while (r+1)**3<=n: r+=1
    return r
ok=0; tot=0
for M,X0,reps in ((10**9,50,150),(10**15,50,25),(10**18,30,4)):
    for _ in range(reps):
        while True:
            a=random.randint(1,isqrt(X0)); b=random.randint(0,isqrt(X0))
            if a*a+b*b<=X0 and a!=b: break
        x=a*a+b*b; Ymax=icbrt((M*M+1)//(x*x)); C=isqrt(Ymax)
        while True:
            c=random.randint(-C,C); d=random.randint(-C,C)
            if c*c+d*d<=Ymax: break
        U=a*a-b*b; V=2*a*b; t=U*(3*c*c*d-d**3)+V*(c**3-3*c*d*d)
        if t==0 or abs(t)>=2**62: continue
        out=subprocess.run(["nice","-n","10","./hyb_t",str(M),str(M),str(t),str(X0)],capture_output=True,text=True).stdout
        tot+=1
        if "HIT %d %d %d %d\n"%(a,b,c,d) in out: ok+=1
        else: print("MISS",M,a,b,c,d,t)
print("planted roots recovered: %d / %d"%(ok,tot))
