# Numerical check, on random colourings, of the two identities used for the upper bounds:
#  (I1) sum_{|X|=m} S(X)^2 = sum_i C(n-2t, m-2t+i) * sum_{|J|=i} x(J)^2      (n >= 2t)
#  (I2) sum_{J' > J, |J'|=|J|+1} x(J') = (t-|J|) x(J)
# where x(T)=+-1 on t-sets, S(X)=sum_{T in X} x(T), x(J)=sum_{T >= J} x(T).
import random
from itertools import combinations
from math import comb
def C(a,b): return comb(a,b) if 0<=b<=a else 0
random.seed(161)
ok=True
for (t,n) in [(4,8),(4,9),(4,10),(4,12),(5,10),(5,11),(3,7),(3,11)]:
    for trial in range(3):
        x={T:random.choice((-1,1)) for T in combinations(range(n),t)}
        xs={}
        for i in range(t+1):
            for J in combinations(range(n),i):
                sJ=set(J); xs[J]=sum(v for T,v in x.items() if sJ<=set(T))
        for m in range(t,n+1):
            lhs=sum(sum(x[T] for T in combinations(X,t))**2 for X in combinations(range(n),m))
            rhs=sum(C(n-2*t,m-2*t+i)*sum(xs[J]**2 for J in combinations(range(n),i)) for i in range(t+1))
            if lhs!=rhs: ok=False; print('I1 FAIL',t,n,m)
        for i in range(t):
            for J in combinations(range(n),i):
                s=sum(xs[tuple(sorted(J+(v,)))] for v in range(n) if v not in J)
                if s!=(t-i)*xs[J]: ok=False; print('I2 FAIL',t,n,J)
    print('t=%d n=%d checked'%(t,n),flush=True)
print('IDENTITIES OK' if ok else 'IDENTITY FAILURE')
