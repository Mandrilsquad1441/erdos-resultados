#!/usr/bin/env python3
# Control (third implementation, pure Python, exhaustive): for every nonempty connection set S of Z_n, n<=NMAX,
# compute chi of EVERY induced subgraph by subset dynamic programming, omega by brute force, and decide by
# scanning all 2^n vertex subsets A whether each pair (a,b), a+b=chi+1, a,b>=2, splits. Asserts that the
# Erdos-Lovasz Tihany statement holds, and that the certificate lines of elt1 (k, omega, sets A) agree.
# Usage: control_small.py NMAX certfile...
import sys
from math import gcd
def canon(n,S):
    h=n//2; best=S
    for u in range(1,n):
        if gcd(u,n)==1:
            T=0
            for d in range(1,h+1):
                if (S>>(d-1))&1:
                    x=d*u%n; x=min(x,n-x); T|=1<<(x-1)
            best=min(best,T)
    return best
NMAX=int(sys.argv[1]); cert={}
for fn in sys.argv[2:]:
    for line in open(fn):
        w=line.split(); cert[(int(w[0]),int(w[1]))]=(int(w[2]),int(w[3]),{int(x.split(':')[0]):int(x.split(':')[1],16) for x in w[4:]})
tot=0; nonvac=0; pairs=0
for n in range(3,NMAX+1):
    full=(1<<n)-1
    for S in range(1,1<<(n//2)):
        adj=[0]*n
        for i in range(n):
            for j in range(n):
                if i!=j:
                    d=min((i-j)%n,(j-i)%n)
                    if (S>>(d-1))&1: adj[i]|=1<<j
        ind=bytearray(1<<n); clq=bytearray(1<<n); ind[0]=clq[0]=1
        for m in range(1,1<<n):
            v=(m&-m).bit_length()-1; r=m&(m-1)
            ind[m]=ind[r] and not (adj[v]&r)
            clq[m]=clq[r] and (adj[v]&r)==r
        omega=max(bin(m).count('1') for m in range(1<<n) if clq[m])
        chi=bytearray(1<<n)
        for m in range(1,1<<n):
            low=m&-m; rest=m^low; best=99; s=rest
            while True:
                I=s|low
                if ind[I]:
                    c=chi[m^I]+1
                    if c<best: best=c
                if s==0: break
                s=(s-1)&rest
            chi[m]=best
        k=chi[full]; tot+=1
        cS=canon(n,S)
        assert (n,cS) in cert, ("no certificate",n,S)
        ck,cw,cA=cert[(n,cS)]
        assert ck==k and cw==omega, ("chi/omega mismatch",n,S,k,omega,ck,cw)
        if omega<k and k>=3:
            nonvac+=1
            for a in range(2,(k+1)//2+1):
                b=k+1-a
                ok=any(chi[A]>=a and chi[full^A]>=b for A in range(1,full))
                assert ok, ("COUNTEREXAMPLE to Erdos-Lovasz Tihany",n,S,k,a,b)
                pairs+=1
                if S==cS:
                    A=cA[a]; assert chi[A]>=a and chi[full^A]>=b, ("bad certificate",n,S,a)
print("control OK: n<=%d: %d connection sets, %d with omega<chi (chi>=3), %d pairs (a,b) all split; chi, omega and certificates agree"%(NMAX,tot,nonvac,pairs))
