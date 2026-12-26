# Literal brute force for Erdos #1061, pure Python, no sieve shared with the C programs.
# sigma by trial division; counts ordered pairs (a,b), a+b<=x, sigma(a)+sigma(b)=sigma(a+b),
# and the ordered pairs with gcd(a,b)=1.  usage: python3 -I brute_small.py X [c.bin p.bin]
import sys, struct
from math import gcd
X=int(sys.argv[1])
def sigma(n):
    s=0; d=1
    while d*d<=n:
        if n%d==0:
            s+=d
            if d*d!=n: s+=n//d
        d+=1
    return s
sg=[0]+[sigma(n) for n in range(1,X+1)]
c=[0]*(X+1); p=[0]*(X+1)
for a in range(1,X+1):
    for b in range(1,X+1-a):
        if sg[a]+sg[b]==sg[a+b]:
            c[a+b]+=1
            if gcd(a,b)==1: p[a+b]+=1
S=0;P=0
for x in range(1,X+1):
    S+=c[x]; P+=p[x]
    if x in (10,100,1000,5000,10000) or x==X: print("x=%d S=%d P=%d"%(x,S,P))
if len(sys.argv)>3:
    cb=open(sys.argv[2],'rb').read(); pb=open(sys.argv[3],'rb').read()
    ok=True
    for n in range(1,X+1):
        cc=struct.unpack_from('<I',cb,4*n)[0]; pp=struct.unpack_from('<I',pb,4*n)[0]
        if 2*cc!=c[n] or 2*pp!=p[n]: ok=False; print("MISMATCH",n,cc,c[n],pp,p[n]); break
    print("per-n comparison with C output (c and p, n<=%d):"%X, "OK" if ok else "FAIL")
