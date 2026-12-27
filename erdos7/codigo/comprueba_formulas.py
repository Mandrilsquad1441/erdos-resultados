#!/usr/bin/env python3
"""Checks computed values of u(M) (lines "M u ...") against closed formulas, for odd M in [lo, hi]:
prime p: p-1; prime power p^a: p^a - (p^a-1)/(p-1)  (OEIS A399152);  pq: phi(pq)-1 (OEIS);
pqr: phi-p-q-r+2 (Balsa, submission sbyabr);  p^a q, a>=2: phi(M) - sum over composite d of phi(M)/phi(d)
(special case of the exclusive-range formula, Fang, Hexagon 2611.01337, Theorem 2);
3^a q r, a>=2: Fang (Hexagon 2611.01337, Theorem 1);  3qrs: Bendkule (aiXiv:2612.03873).
Prints the count per type and the list of disagreements (empty if all agree).
Usage: python3 -I comprueba_formulas.py output.txt lo hi"""
import sys
from collections import Counter
def load(fn):
    d={}
    for line in open(fn):
        p=line.split()
        if len(p)<2 or p[1]=='CAP': continue
        d[int(p[0])]=int(p[1])
    return d
def fac(n):
    f={};p=2
    while p*p<=n:
        while n%p==0: f[p]=f.get(p,0)+1; n//=p
        p+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
def phi(n):
    r=n
    for p in fac(n): r=r//p*(p-1)
    return r
A=load(sys.argv[1]); lo,hi=int(sys.argv[2]),int(sys.argv[3])
cnt=Counter(); bad=[]
for M in range(lo|1,hi+1,2):
    u=A[M]; f=fac(M); ps=sorted(f); ex=[f[p] for p in ps]; ph=phi(M)
    comp=[d for d in range(2,M+1) if M%d==0 and len(fac(d))+sum(fac(d).values())>2]
    if len(ps)==1 and ex[0]==1: t='prime'; F=M-1
    elif len(ps)==1: p=ps[0];a=ex[0]; t='prime power'; F=p**a-(p**a-1)//(p-1)
    elif len(ps)==2 and max(ex)==1: t='pq'; F=ph-1
    elif len(ps)==3 and max(ex)==1: p,q,r=ps; t='pqr'; F=ph-p-q-r+2
    elif len(ps)==2 and min(ex)==1:
        t='p^a q (a>=2)'
        p=[x for x in ps if f[x]>1][0]; q=[x for x in ps if f[x]==1][0]; a=f[p]
        F=p**(a-1)*(p-1)*(q-1)-(q-1)*(p**(a-1)-1)//(p-1)-(p**a-1)//(p-1)
    elif len(ps)==3 and 3 in f and f[3]>=2 and sorted(ex)[:2]==[1,1] and f[3]==max(ex):
        a=f[3]; q,r=[x for x in ps if x!=3]
        D=3 if a==2 else 4*3**(a-2)
        t='3^a q r (Fang)'; F=((3**a+1)//2)*q*r-3**a*(q+r)+(3**a-1)//2+D
    elif len(ps)==4 and max(ex)==1 and ps[0]==3:
        q,r,s=ps[1:]; t='3qrs (Bendkule)'; F=2*q*r*s-3*(q*r+q*s+r*s)+2*q+r+s+3
    else:
        t='other'; F=None
    cnt[t]+=1
    if F is not None and F!=u: bad.append((M,t,u,F))
for k,v in cnt.most_common(): print(f"{k:20s} {v}")
print('total',sum(cnt.values()),'formula mismatches',bad[:10])
