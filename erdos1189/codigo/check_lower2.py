# check_lower2.py -- second, separately written checker of the lower bounds (lane W12-03).
# Different implementation: candidates are enumerated by the set of EXCLUDED elements of the
# pool, sets are bitmasks, and the pool is computed by a fixed-point over prime powers.
# Usage: python3 -I check_lower2.py covers.txt k:X [k:X ...]
import sys
from itertools import combinations
def primepowers_dividing(n):
    out=[]; m=n; p=2
    while m>1:
        if m%p==0:
            e=0
            while m%p==0: m//=p; e+=1
            out.append((p,p**e))
        p+=1
    return out
def lcm_list(v):
    from math import gcd
    L=1
    for a in v: L=L//gcd(L,a)*a
    return L
def pool(y):
    s=set(range(2,y+1))
    changed=True
    while changed:
        changed=False
        for p,q in primepowers_dividing(lcm_list(sorted(s))):
            mult=[d for d in s if d%q==0]
            if len(mult)<p:
                s-=set(mult); changed=True; break
    return sorted(s)
def covers(pairs):
    L=lcm_list([m for m,_ in pairs]); hit=[False]*L
    for m,a in pairs:
        for x in range(a%m,L,m): hit[x]=True
    return all(hit)
cov_sets=[]
for line in open(sys.argv[1]):
    t=line.split()
    if not t: continue
    pairs=[(int(u.split(':')[0]),int(u.split(':')[1])) for u in t]
    if not covers(pairs): sys.exit('not a covering: '+line)
    cov_sets.append([m for m,_ in pairs])
for arg in sys.argv[2:]:
    k,X=map(int,arg.split(':'))
    total=0; bad=[]
    for y in range(2,X):
        P=pool(y)
        if y not in P or len(P)<k: continue
        idx={d:i for i,d in enumerate(P)}
        # covering sets that fit inside the pool, as bitmasks
        masks=[sum(1<<idx[d] for d in c) for c in cov_sets if all(d in idx for d in c)]
        full=(1<<len(P))-1; ybit=1<<idx[y]
        others=[d for d in P if d!=y]
        for ex in combinations(others,len(P)-k):
            M=full
            for d in ex: M&=~(1<<idx[d])
            total+=1
            elems=[d for d in P if M>>idx[d]&1]
            ok_T=True
            for p,q in primepowers_dividing(lcm_list(elems)):
                if sum(1 for d in elems if d%q==0)<p: ok_T=False; break
            if not ok_T: continue
            if any((b&M)==b and b!=M for b in masks): continue
            bad.append(elems)
    print('k=%d X=%d: %d candidate sets, %d not excluded'%(k,X,total,len(bad)))
    for b in bad[:5]: print('   ',b)
