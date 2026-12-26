#!/usr/bin/env python3
# Program A.  Rigorous upper bound for T_p = 1 - d(M(F)), F a finite subset of E(p),
# where E(p) = { e_q(p) : q prime, q > p },  e_q(p) = |<2,3,...,p>| in (Z/q)^*.
#   F = F0 u F1,  F0 = { e in table : e | L },
#                 F1 = { e = r*b in table : r prime not dividing L, b | L }  (one b per r: the least one)
# Exact formula (see write-up, Lemma 4):
#   T = (1/L) * sum_{g | L, no f in F0 divides g}  phi(L/g) * prod_{r : b(r) | g} (1 - 1/r).
# Fixed-point arithmetic with 2^-PREC resolution, every product rounded UP, so the printed
# value is >= the true T (hence 1 - value <= d(M(F)) <= logarithmic density of {n : h(n) > p}).
# Usage: dens_a.py eq_table.txt EXPS [nolarge]
import sys
from fractions import Fraction
PRIMES=[2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71]
EXPS=[int(x) for x in sys.argv[2].split(',')]; PRIMES=PRIMES[:len(EXPS)]
NOLARGE = 'nolarge' in sys.argv[3:]
CERT=None
for a in sys.argv[3:]:
    if a.startswith('cert='): CERT=a[5:]
PREC=160; ONE=1<<PREC
L=1
for p,a in zip(PRIMES,EXPS): L*=p**a
rows=[list(map(int,l.split())) for l in open(sys.argv[1])]
radix=[a+1 for a in EXPS]
ND=1
for r in radix: ND*=r
strides=[]; s=1
for r in radix: strides.append(s); s*=r
def split(d):
    """return (idx, cofactor) with idx the divisor index of the L-part, or (None,_) if exponent overflow"""
    idx=0
    for p,a,st in zip(PRIMES,EXPS,strides):
        k=0
        while d%p==0: d//=p; k+=1
        if k>a: return None,d
        idx+=k*st
    return idx,d
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
phis=[[ (p**(a-k)-p**(a-k-1)) if a-k>0 else 1 for k in range(a+1)] for p,a in zip(PRIMES,EXPS)]
def run(col,pname):
    F={}
    for r in rows:
        if r[col] and r[col] not in F: F[r[col]]=r[0]      # element -> least witness prime q
    bad=bytearray(ND); n0=0
    best={}   # r -> (b value, idx)
    for e in F:
        i,c=split(e)
        if i is None: continue
        if c==1: bad[i]=1; n0+=1
        elif not NOLARGE and isprime(c):
            b=e//c
            if c not in best or b<best[c][0]: best[c]=(b,i)
    for st,r in zip(strides,radix):
        for idx in range(ND):
            if (idx//st)%r>0 and bad[idx-st]: bad[idx]=1
    W=[ONE]*ND
    for r,(b,i) in best.items():
        W[i]=-((-W[i]*(r-1))//r)          # multiply by (1-1/r), round up
    for st,rd in zip(strides,radix):
        for idx in range(ND):
            if (idx//st)%rd>0:
                W[idx]=-((-W[idx]*W[idx-st])>>PREC)   # prefix product along this axis, round up
    tot=0
    for idx in range(ND):
        if not bad[idx]:
            v=1; x=idx
            for j,rd in enumerate(radix):
                v*=phis[j][x%rd]; x//=rd
            tot+=v*W[idx]
    if CERT:
        with open("%s_p%s.txt"%(CERT,pname),"w") as fh:
            fh.write("# p=%s  L-exponents=%s  lines: e q r   (r=1: e | L;  r>1: e=r*b, r prime, b | L)\n"%(pname,sys.argv[2]))
            for e in sorted(F):
                i,c=split(e)
                if i is None: continue
                if c==1: fh.write("%d %d 1\n"%(e,F[e]))
                elif c in best and best[c][0]*c==e: fh.write("%d %d %d\n"%(e,F[e],c))
    up=-((-tot*10**12)//(L<<PREC))        # ceil(T*1e12)
    print("p=%-2s |F0|=%d |F1|=%d  T_upper=0.%012d  (so d(M(F)) >= %.9f)"%(pname,n0,len(best),up,1-up/1e12))
    return up,sorted(best.items()),n0
print("L =",L,"=",' * '.join("%d^%d"%(p,a) for p,a in zip(PRIMES,EXPS)),"divisors:",ND, "large primes:", not NOLARGE)
for col,pn in zip(range(1,6),[3,5,7,11,13]): run(col,pn)
