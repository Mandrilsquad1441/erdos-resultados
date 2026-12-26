# Independent spot check (numpy) of the per-n counts c(n) and primitive counts p(n)
# written by progA/progB.  sigma is computed here by its own numpy divisor sieve.
# usage: python3 -I sample_check.py X c.bin p.bin NSAMPLES SEED
import sys, numpy as np
X=int(sys.argv[1]); N=int(sys.argv[4]); seed=int(sys.argv[5])
c=np.fromfile(sys.argv[2],dtype=np.uint32); p=np.fromfile(sys.argv[3],dtype=np.uint32)
assert len(c)==X+1 and len(p)==X+1
s=np.zeros(X+1,dtype=np.int64)
for d in range(1,X+1):
    s[d::d]+=d
rng=np.random.RandomState(seed)
ns=sorted(set(rng.randint(3,X+1,size=N).tolist())|{X,X-1,X-2,X-3})
bad=0
for n in ns:
    h=(n-1)//2
    a=np.arange(1,h+1)
    hit=a[(s[1:h+1]+s[n-1:n-h-1:-1])==s[n]]
    cn=len(hit); pn=int(np.count_nonzero(np.gcd(hit,n)==1))
    if cn!=c[n] or pn!=p[n]:
        bad+=1; print("MISMATCH n=%d: here c=%d p=%d, file c=%d p=%d"%(n,cn,pn,c[n],p[n]))
print("checked %d values of n (seed %d), mismatches: %d"%(len(ns),seed,bad))
