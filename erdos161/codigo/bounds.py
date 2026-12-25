# Upper bounds B(t,n,m) for a_t(n,m): the largest a such that some 2-colouring of the t-subsets
# of [n] gives every m-set at least a t-subsets of each colour.
from math import comb, isqrt
def C(a,b): return comb(a,b) if 0<=b<=a else 0
def trivial(t,n,m): return C(m,t)//2
def second_moment(t,n,m):
    # jartox11 Thm 3 (needs n>=2t): average of S(X)^2 over m-sets >= Q/C(n,m)
    if n<2*t: return None
    I=[i for i in range(t+1) if C(n-i,t-i)%2==1]
    num=sum(C(n,i)*C(n-2*t,m-2*t+i) for i in I); den=C(n,m)
    # least s >= 0 with s^2*den >= num and s = C(m,t) mod 2
    s=0
    while s*s*den<num or (s-C(m,t))%2: s+=1
    return (C(m,t)-s)//2
def parity_lemma(t,n,m):
    # S=0 on all m-sets forces x(J)=0 for |J|<=n-m; impossible if some such x(J) is a sum of an odd number of signs
    if C(m,t)%2: return None
    for i in range(0,min(n-m,t)+1):
        if C(n-i,t-i)%2==1: return C(m,t)//2-1
    return None
def thm2(t,n,m):
    if m!=n-1: return None
    E=C(n,t)//2; return E-(-(-t*E//n))
def B(t,n,m,memo={}):
    key=(t,n,m)
    if key in memo: return memo[key]
    cands=[trivial(t,n,m)]
    for f in (second_moment,parity_lemma,thm2):
        v=f(t,n,m)
        if v is not None: cands.append(v)
    if (t,n,m)==(4,9,5): cands.append(1)   # new lemma: no halving into two 3-(9,4,3) designs
    if n-1>=m and n-1>=t+1: cands.append(B(t,n-1,m))
    memo[key]=min(cands); return memo[key]
if __name__=='__main__':
    for t in range(4,9):
        for n in range(t+3,12):
            print(t,n,[(m,B(t,n,m)) for m in range(t+1,n+1)])
