# coordinator's own check for #161: (1) every witness line "t n m a masks" gives every m-subset of [n] at least a red and a blue t-subset;
# (2) the second-moment identity sum_X S(X)^2 = sum_i C(n-2t, m-2t+i) sum_{|J|=i} x(J)^2 on random colourings; (3) Theorem 1 values in the witness file
import sys, itertools, random
from math import comb
def subsets(n,k): return [sum(1<<i for i in c) for c in itertools.combinations(range(n),k)]
bad=0; lines=0; best={}
for l in open(sys.argv[1]):
    p=l.split()
    if len(p)<4 or not p[0].isdigit(): continue
    t,n,m,a=map(int,p[:4]); red=set(map(int,p[4:])); lines+=1
    allT=set(subsets(n,t)); assert red<=allT, (t,n,m)
    tot=comb(m,t); worst=tot
    for X in subsets(n,m):
        r=sum(1 for T in red if T&~X==0); worst=min(worst,r,tot-r)
    if worst<a: bad+=1; print('FAIL',t,n,m,a,worst)
    best[(t,n,m)]=max(best.get((t,n,m),0),a)
print('witness lines',lines,'failures',bad)
f=lambda t:(t+1)//2-(1 if t%4==1 else 0)
print('Theorem 1 cells in file (t, n=t+3, m=t+1): ',[(t,best.get((t,t+3,t+1)),f(t)) for t in range(4,9)])
random.seed(1)
for (t,n,m) in [(4,9,5),(4,10,6),(4,12,8),(3,8,6),(5,11,7)]:
    for trial in range(2):
        T=subsets(n,t); x={s:random.choice((1,-1)) for s in T}
        lhs=sum(sum(x[s] for s in T if s&~X==0)**2 for X in subsets(n,m))
        rhs=0
        for i in range(t+1):
            c=comb(n-2*t,m-2*t+i) if 0<=m-2*t+i<=n-2*t else 0
            if c: rhs+=c*sum(sum(x[s] for s in T if J&~s==0)**2 for J in subsets(n,i))
        print('identity',(t,n,m),lhs==rhs,lhs,rhs)
