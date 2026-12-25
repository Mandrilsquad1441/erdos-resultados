# Coordinator's own relation-freeness check for #301 witnesses (written without reading the lane's rel.c / verify_witness.py).
# A relation: 1/a = sum_{b in S} 1/b, S subset of A\{a}, |S|>=2. For N<=100 every b has at most one prime factor p>=11
# (11*11>100... and p*q>=11*13>100), and then b=p*m with m<=9<p. Grouping the b's by that prime, the p-adic valuation forces
# (sum of 1/m over the chosen group, minus 1/m_a if p|a) == 0 mod p. All remaining terms have 7-smooth denominators dividing
# L0 = 2^6*3^4*5^2*7^2, so the question becomes an exact integer subset-sum, decided with big-integer bitsets.
import sys,re
from fractions import Fraction
from itertools import combinations
L0=2**6*3**4*5**2*7**2
def P(n):
    q=1;d=2
    while d*d<=n:
        while n%d==0: q=max(q,d); n//=d
        d+=1
    return max(q,n) if n>1 else q
def has_relation(A,a):
    rest=[b for b in A if b!=a]
    smooth=[b for b in rest if P(b)<=7]
    groups={}
    for b in rest:
        p=P(b)
        if p>=11: groups.setdefault(p,[]).append(b//p)
    pa=P(a)
    if pa>=11: groups.setdefault(pa,[])
    OFF=L0
    R=1<<OFF
    for p,ms in groups.items():
        ma = a//p if pa==p else None
        opts=set()
        for r in range(len(ms)+1):
            for M in combinations(ms,r):
                F=sum((Fraction(1,m) for m in M),Fraction(0))-(Fraction(1,ma) if ma else 0)
                if F.numerator%p: continue
                c=F/p*L0
                assert c.denominator==1
                opts.add(int(c))
        if not opts: return False          # no admissible choice for this prime: no relation
        NR=0
        for c in opts: NR |= (R<<c) if c>=0 else (R>>(-c))
        R=NR
    for b in smooth: R |= R<<(L0//b)
    target = L0//a if pa<=7 else 0
    return (R>>(target+OFF))&1==1
def main():
    out=[]
    for f in sys.argv[1:]:
        t=open(f).read()
        m=re.search(r'WITNESS N=(\d+) K=(\d+) size=(\d+): ([\d ]+)',t)
        N,K,sz=int(m.group(1)),int(m.group(2)),int(m.group(3)); A=sorted(map(int,m.group(4).split()))
        assert len(A)==sz==K and len(set(A))==len(A) and all(1<=x<=N for x in A)
        bad=[a for a in A if has_relation(A,a)]
        print(f"N={N} K={K}: |A|={len(A)}, elements with a relation: {bad if bad else 'none'} -> {'RELATION-FREE' if not bad else 'NOT FREE'}",flush=True)
if __name__=="__main__": main()
