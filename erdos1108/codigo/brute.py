# Independent brute force (Python, exact integers) for Erdős #1108 part (ii).
# (1) N <= 12: full factorization by trial division, powerful test straight from the definition.
# (2) N <= 20: same sieve statistic as the C engines (survivors = sums with no prime p <= B of exponent exactly 1,
#     B least with B^5 > Smax) and the powerful list via the cofactor lemma, computed per subset.
import sys, math
from math import factorial, isqrt
def primes_upto(n):
    s=bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,isqrt(n)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(n+1) if s[i]]
def powerful_def(S):
    m=S; d=2
    while d*d<=m:
        if m%d==0:
            e=0
            while m%d==0: m//=d; e+=1
            if e==1: return False
        d+=1 if d==2 else 2
    return m==1
def icbrt(x):
    r=round(x**(1/3)) if x<2**1000 else 0
    while r**3>x: r-=1
    while (r+1)**3<=x: r+=1
    return r
mode=sys.argv[1]; N=int(sys.argv[2])
F=[factorial(n) for n in range(N+1)]
if mode=='def':
    hits=[]
    for mask in range(1,1<<N):
        S=sum(F[n] for n in range(1,N+1) if mask>>(n-1)&1)
        if powerful_def(S): hits.append(S)
    print('def N=%d powerful=%d'%(N,len(hits))); print(sorted(hits))
else:
    Smax=sum(F[1:]); B=1
    while B**5<=Smax: B+=1
    P=primes_upto(B); surv=0; hits=[]
    for mask in range(1,1<<N):
        S=sum(F[n] for n in range(1,N+1) if mask>>(n-1)&1)
        R=S; ok=True
        for p in P:
            if R%p==0:
                e=0
                while R%p==0: R//=p; e+=1
                if e==1: ok=False; break
        if not ok: continue
        surv+=1
        r=isqrt(R); c=icbrt(R)
        if R==1 or r*r==R or c**3==R: hits.append(S)
    print('lemma N=%d B=%d survivors=%d powerful=%d'%(N,B,surv,len(hits))); print(sorted(hits))
