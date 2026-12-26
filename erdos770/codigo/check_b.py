#!/usr/bin/env python3
# Program B (independent of dens_a.py / eq_table.py).  Three parts.
#  part 1: brute-force test of the formula of Lemma 4 on small random instances (literal counting over a full period).
#  part 2: for a certificate file (lines "e q r"), check that e = e_q(p) exactly (own factoring, own criterion),
#          that r=1 => e | L, r>1 => r prime, r does not divide L, e/r | L, and each r occurs once;
#          then recompute T with numpy (float64, log domain) - a non-rigorous cross-check of Program A.
#  part 3: literal test of Lemma 1 / Theorem A for small n (big-integer gcds versus subgroup orders found by brute force).
import sys, random
from math import gcd, log, exp
from fractions import Fraction
SMALLP=[2,3,5,7,11,13]
def factor(n):
    f=[]; d=2
    while d*d<=n:
        if n%d==0:
            f.append(d)
            while n%d==0: n//=d
        d+=1
    if n>1: f.append(n)
    return f
def part1(trials=200):
    random.seed(770)
    for t in range(trials):
        L=random.choice([12,24,36,60,72,120,180,360])
        divs=[d for d in range(1,L+1) if L%d==0]
        F0=random.sample([d for d in divs if d>1],random.randint(0,3))
        rs=random.sample([7,11,13,17,19],random.randint(0,3))
        F1=[(r,random.choice(divs)) for r in rs]
        per=L
        for r in rs: per*=r
        elems=F0+[r*b for r,b in F1]
        cnt=sum(1 for n in range(1,per+1) if all(n%e for e in elems))
        tot=Fraction(0)
        for g in divs:
            if any(g%f==0 for f in F0): continue
            ph=sum(1 for x in range(1,L//g+1) if gcd(x,L//g)==1)
            pr=Fraction(1)
            for r,b in F1:
                if g%b==0: pr*=Fraction(r-1,r)
            tot+=ph*pr
        assert Fraction(cnt,per)==tot/L,(L,F0,F1)
    print("part 1: formula = literal count on %d random instances: OK"%trials)
def part2(fn,exps):
    import numpy as np
    PR=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71][:len(exps)]
    L=1
    for p,a in zip(PR,exps): L*=p**a
    head=open(fn).readline(); p=int(head.split('p=')[1].split()[0])
    gens=[l for l in SMALLP if l<=p]
    shape=[a+1 for a in exps]
    bad=np.zeros(shape,dtype=bool); lw=np.zeros(shape,dtype=np.float64)
    seen=set(); n0=n1=0
    for line in open(fn):
        if line[0]=='#': continue
        e,q,r=map(int,line.split())
        # q prime > p ?
        assert q>p and all(q%d for d in range(2,int(q**0.5)+1)),("q",q)
        # e = order of <gens> mod q ?
        assert all(pow(l,e,q)==1 for l in gens),("pow",e,q)
        for s in factor(e):
            assert any(pow(l,e//s,q)!=1 for l in gens),("min",e,q,s)
        b=e//r; assert b*r==e
        if r>1:
            assert L%r!=0 and all(r%d for d in range(2,int(r**0.5)+1)) and r not in seen
            seen.add(r)
        assert L%b==0
        idx=[]
        for pp in PR:
            k=0
            while b%pp==0: b//=pp; k+=1
            idx.append(k)
        if r==1: bad[tuple(idx)]=True; n0+=1
        else: lw[tuple(idx)]+=log(1-1.0/r); n1+=1
    for ax in range(len(shape)):
        bad=np.logical_or.accumulate(bad,axis=ax)
        lw=np.cumsum(lw,axis=ax)
    ph=np.ones(shape)
    for ax,(pp,a) in enumerate(zip(PR,exps)):
        v=np.array([float(pp**(a-k)-pp**(a-k-1)) if a-k>0 else 1.0 for k in range(a+1)])/float(pp**a)
        sh=[1]*len(shape); sh[ax]=a+1
        ph=ph*v.reshape(sh)
    T=float(np.sum(np.where(bad,0.0,ph*np.exp(lw))))
    print("part 2: %s  p=%d  certificates OK: %d with r=1, %d with r>1;  T (float64) = %.12f"%(fn,p,n0,n1,T))
def part3(N=260,QB=700):
    # subgroup orders by brute force closure
    primes=[q for q in range(2,QB) if all(q%d for d in range(2,int(q**0.5)+1))]
    def e_brut(q,m):
        H={1}; fr=[1]
        gens=[i for i in range(2,m+1)]
        while fr:
            x=fr.pop()
            for g in gens:
                y=x*g%q
                if y not in H: H.add(y); fr.append(y)
        return len(H)
    cache={}
    nchk=0
    for n in range(1,N+1):
        G=0; h=None
        for m in range(2,n+3):
            G=gcd(G,m**n-1)
            for q in primes:
                if q>m:
                    if (q,m) not in cache: cache[(q,m)]=e_brut(q,m)
                    lhs=(G%q==0); rhs=(n%cache[(q,m)]==0)
                else:
                    lhs=(G%q==0); rhs=False
                assert lhs==rhs,(n,m,q)
                nchk+=1
            if G==1:
                if m>2: h=m; break
                # FC convention: h(n) > 2, continue to m=3 (only n=1 has G=1 at m=2)
        assert h is not None and all(h%d for d in range(2,h)),(n,h)
        # h(n)=3 iff gcd(2^n-1,3^n-1)=1 ; h(n) >= P(n)
        P=max(q for q in range(2,n+2) if n%(q-1)==0 and all(q%d for d in range(2,q)))
        assert h>=P or n==1
    print("part 3: Lemma 1 checked literally for n<=%d, all m<=h(n), all primes q<%d (%d triples): OK; h(n) prime, h(n)>=P(n): OK"%(N,QB,nchk))
if __name__=="__main__":
    a=sys.argv[1:]
    if not a or a[0]=='1': part1()
    if not a or a[0]=='3': part3()
    if a and a[0]=='2': part2(a[1],[int(x) for x in a[2].split(',')])
