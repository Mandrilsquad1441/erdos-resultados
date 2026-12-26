#!/usr/bin/env python3
# For every set with sigma = 1 in the given batch tables, choose the pair of bases used in Lemma 4 and
# check the numerical inequality  LB > (max(d1,d2)-1) * Q,  Q = C_k + 2M - 1,  where LB is a lower bound
# for |d1^x - d2^y| valid whenever both powers are >= 10^300:
#   type L (Ellison 1971):   d1 = 3, d2 = 2^j;   |3^x - 2^a| > 2^a e^(-a/10) >= 10^256   (a >= 997)
#   type E (elementary):     d1, d2 multiplicatively independent with a common prime p;
#                            |d1^x - d2^y| >= p^min(x,y)
#   type B (Baker-Wustholz): d1 = 3, d2 = 5;  |3^x - 5^y| > 10^200  (sep35.py)
# usage: python3 -I sep_class.py table1 [table2 ...]     (tables written by batch_check.py)
import sys,re,itertools
from fractions import Fraction as F
from math import gcd
def root(n):
    for e in range(40,0,-1):
        r=round(n**(1.0/e))
        for c in (r-1,r,r+1):
            if c>=2 and c**e==n: return c
    return n
def minexp(d):
    e=1
    while d**e<10**300: e+=1
    return e
tot=0;cnt={'L':0,'E':0,'B':0}
for f in sys.argv[1:]:
    for l in open(f):
        if ' sigma=1 ' not in l: continue
        D=[int(x) for x in re.search(r'D=([\d,]+)',l).group(1).split(',')]; k=int(re.search(r' k=(\d+)',l).group(1)); T=int(re.search(r' T=(\d+)',l).group(1))
        assert sum(F(1,d-1) for d in D)==1
        Q=sum(F(d**k,d-1) for d in D)+2*(T+1)-1
        typ=None
        p2=[d for d in D if root(d)==2]
        if 3 in D and p2: typ='L'; pair=(3,p2[0]); LB=10**256
        else:
            for a,b in itertools.combinations(D,2):
                g=gcd(a,b)
                if root(a)!=root(b) and g>1:
                    p=min(q for q in range(2,g+1) if g%q==0); typ='E'; pair=(a,b); LB=p**min(minexp(a),minexp(b)); break
        if typ is None:
            assert 3 in D and 5 in D; typ='B'; pair=(3,5); LB=10**200
        assert LB>(max(pair)-1)*Q
        cnt[typ]+=1; tot+=1
        print("D=%s k=%d T=%d type=%s pair=%s Q=%s ok"%(",".join(map(str,D)),k,T,typ,pair,Q))
print("sigma=1 cases:",tot,cnt,file=sys.stderr)
