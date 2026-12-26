# Coordinator's independent check for #770 (written without reading the lane's dens_a.py / check_b.py logic beyond the stated choice "least b per r").
# Computes e_q(p) = order of <primes <= p> in (Z/q)^* as the exponent of the subgroup (not via lcm of orders),
# builds F0 = {e | L}, F1 = {e = r*b, r prime > 53, b | L} (least b per r), and evaluates
# T = sum_{g|L, no f in F0 divides g} phi(L/g)/L * prod_{r: b(r)|g} (1-1/r) with zeta transforms over the divisor lattice (numpy, float64).
import sys, math, numpy as np
from fractions import Fraction
from math import gcd
PL=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53]; EX=[6,4,2,2]+[1]*12
def sieve_spf(n):
    spf=np.zeros(n+1,dtype=np.int32)
    for i in range(2,int(n**0.5)+1):
        if spf[i]==0:
            blk=spf[i*i::i]; m=(blk==0); blk[m]=i; spf[i*i::i]=blk
    idx=np.nonzero(spf==0)[0]; spf[idx]=idx
    return spf.tolist()
def factor(n,spf):
    f=[]
    while n>1:
        s=spf[n]; f.append(s)
        while n%s==0: n//=s
    return f
def e_q(q,gens,spf):
    e=q-1
    for s in factor(q-1,spf):
        while e%s==0 and all(pow(l,e//s,q)==1 for l in gens): e//=s
    return e
def classify(e):
    a=[0]*16; c=e
    for i,p in enumerate(PL):
        while c%p==0 and a[i]<EX[i]: c//=p; a[i]+=1
    return a,c
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
def T_value(F0,best):
    shape=tuple(x+1 for x in EX)
    mark=np.zeros(shape,dtype=np.uint8)
    for a in F0: mark[tuple(a)]=1
    logw=np.zeros(shape,dtype=np.float64)
    for r,(b,a) in best.items(): logw[tuple(a)]+=math.log1p(-1.0/r)
    for ax in range(16):
        mark=np.maximum.accumulate(mark,axis=ax); logw=np.cumsum(logw,axis=ax)
    W=np.ones(shape,dtype=np.float64)
    for ax,(p,E) in enumerate(zip(PL,EX)):
        v=np.array([ (p**(E-a-1)*(p-1) if a<E else 1)/p**E for a in range(E+1)],dtype=np.float64)
        sh=[1]*16; sh[ax]=E+1; W=W*v.reshape(sh)
    return float(np.sum(W*np.exp(logw)*(1-mark)))
def brute_small():
    # Lemma-5 style formula vs literal count over a full period, tiny instances
    import random
    random.seed(7)
    for trial in range(60):
        Ls=[2,3,5]; Le=[random.randint(1,3),random.randint(0,2),random.randint(0,1)]
        L=1
        for p,e in zip(Ls,Le): L*=p**e
        divs=[d for d in range(1,L+1) if L%d==0]
        F0=random.sample(divs,min(len(divs),random.randint(0,3)))
        rs=random.sample([7,11,13,17],random.randint(0,2)); bs={r:random.choice(divs) for r in rs}
        N=L
        for r in rs: N*=r
        F=list(F0)+[r*bs[r] for r in rs]
        lit=Fraction(sum(1 for n in range(N) if not any(n%f==0 for f in F)),N)
        def phi(m):
            return sum(1 for k in range(1,m+1) if gcd(k,m)==1)
        form=Fraction(0)
        for g in divs:
            if any(g%f==0 for f in F0): continue
            t=Fraction(phi(L//g),L)
            for r in rs:
                if g%bs[r]==0: t*=Fraction(r-1,r)
            form+=t
        assert lit==form,(L,F0,rs,bs,lit,form)
    print('formula vs literal period count: 60/60 exact')
def literal_density(nmax):
    c=0
    for n in range(1,nmax+1):
        if gcd(2**n-1,3**n-1)==1: c+=1
    return c
if __name__=='__main__':
    Q=int(sys.argv[1]); plist=[int(x) for x in sys.argv[2].split(',')]
    brute_small()
    spf=sieve_spf(Q)
    primes=[q for q in range(2,Q) if spf[q]==q]
    for p in plist:
        gens=[l for l in primes if l<=p]
        F0=[]; best={}
        for q in primes:
            if q<=p: continue
            e=e_q(q,gens,spf); a,c=classify(e)
            if c==1: F0.append(a)
            elif c>53 and isprime(c):
                b=e//c
                if c not in best or b<best[c][0]: best[c]=(b,a)
        T=T_value(F0,best)
        print('p=%d Q=%d |F0 entries|=%d |F1|=%d  1-d(M(F)) = %.12f'%(p,Q,len(F0),len(best),T)); sys.stdout.flush()
    print('literal: #{n<=4000: gcd(2^n-1,3^n-1)=1} =',literal_density(4000),'/ 4000')
