# literal brute force (standard library only):
# M_n = min_{1<=i<n} (p_{n+i}+p_{n-i}-2p_n), p_1=2, for 2<=n<=NMAX ; prints strict prefix records
import sys, math
NMAX=int(sys.argv[1])
L=2*NMAX+10
lim=int(L*(math.log(L)+math.log(math.log(L))))+100
s=bytearray([1])*(lim+1); s[0]=s[1]=0
for q in range(2,math.isqrt(lim)+1):
    if s[q]: s[q*q::q]=bytearray(len(range(q*q,lim+1,q)))
p=[0]+[i for i in range(lim+1) if s[i]]
assert len(p)>2*NMAX
H=None
for n in range(2,NMAX+1):
    pn2=2*p[n]
    best=None; arg=None
    for i in range(1,n):
        v=p[n+i]+p[n-i]-pn2
        if best is None or v<best: best=v; arg=i
    if H is None or best>H:
        H=best; print(n,p[n],best,arg)
