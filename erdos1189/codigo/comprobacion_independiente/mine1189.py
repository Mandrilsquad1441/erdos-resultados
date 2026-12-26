# Independent check of the #1189 lower bounds (Claude Opus 5.5, my own code; not derived from check_lower*.py).
# 1) every listed system really covers Z (checked on a full period, residues reduced, moduli distinct);
# 2) W(y): start from {2..y}, repeatedly drop the multiples of the top power p^e of p in lcm(current set)
#    whenever there are fewer than p of them;
# 3) for each claimed (k,L): every k-set S with S <= W(y), max S = y, y < L, either has a prime p | lcm(S)
#    with fewer than p elements divisible by the top power of p, or strictly contains the modulus set of a
#    verified covering.  Prints counts per k.
import sys, math, itertools
from functools import reduce
def lcm(a,b): return a*b//math.gcd(a,b)
def factor(n):
    f={};p=2
    while p*p<=n:
        while n%p==0: f[p]=f.get(p,0)+1; n//=p
        p+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
def toppowers(S):
    L=reduce(lcm,S,1); return {p:p**e for p,e in factor(L).items()}
def lemma1_fails(S):
    for p,q in toppowers(S).items():
        if sum(1 for n in S if n%q==0) < p: return True
    return False
def W(y):
    T=set(range(2,y+1))
    while True:
        drop=None
        for p,q in sorted(toppowers(T).items()):
            mult={n for n in T if n%q==0}
            if len(mult)<p: drop=mult; break
        if drop is None: return T
        T-=drop
def covers(sys_):
    mods=[m for m,_ in sys_]
    assert len(set(mods))==len(mods), 'repeated modulus'
    L=reduce(lcm,mods,1)
    hit=bytearray(L)
    for m,a in sys_:
        a%=m
        hit[a::m]=b'\x01'*len(range(a,L,m))
    return L, hit.count(0)==0
systems=[]
for line in open(sys.argv[1]):
    line=line.split('#')[0].strip()
    if not line: continue
    s=[tuple(map(int,t.split(':'))) for t in line.split()]
    L,ok=covers(s)
    if not ok: print('NOT A COVERING:',line); sys.exit(1)
    systems.append(frozenset(m for m,_ in s))
print('systems verified:',len(systems),' max period:',max(reduce(lcm,s,1) for s in systems))
Wc={}
def getW(y):
    if y not in Wc: Wc[y]=W(y)
    return Wc[y]
def ck(k):
    y=2
    while True:
        w=getW(y)
        if y in w and len(w)>=k: return y
        y+=1
for arg in sys.argv[2:]:
    k,Lk=map(int,arg.split(':'))
    cand=l1=cv=0; bad=[]
    for y in range(2,Lk):
        w=getW(y)
        if y not in w or len(w)<k: continue
        rest=sorted(w-{y})
        for comb in itertools.combinations(rest,k-1):
            S=frozenset(comb)|{y}; cand+=1
            if lemma1_fails(S): l1+=1; continue
            if any(c<S for c in systems): cv+=1; continue
            bad.append(sorted(S))
    print(f'k={k} L={Lk} c(k)={ck(k)} candidates={cand} lemma1={l1} covered={cv} unexcluded={len(bad)}', bad[:3])
