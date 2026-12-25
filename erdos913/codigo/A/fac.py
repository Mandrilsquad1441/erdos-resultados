# independent factorization check of named solutions: python3 -I fac.py n1 n2 ...
import sys, math, random
def ip(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37,41):
        if n%p==0: return n==p
    d=n-1; s=0
    while d%2==0: d//=2; s+=1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37,41):
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def rho(n):
    if n%2==0: return 2
    while True:
        c=random.randrange(1,n); f=lambda x:(x*x+c)%n
        x=y=random.randrange(2,n); d=1
        while d==1:
            x=f(x); y=f(f(y)); d=math.gcd(abs(x-y),n)
        if d!=n: return d
def fac(n,out):
    if n==1: return
    if ip(n): out[n]=out.get(n,0)+1; return
    for p in range(2,1000):
        if n%p==0:
            while n%p==0: out[p]=out.get(p,0)+1; n//=p
            fac(n,out); return
    d=rho(n); fac(d,out); fac(n//d,out)
for a in sys.argv[1:]:
    n=int(a); F={}; fac(n,F); G={}; fac(n+1,G)
    assert not set(F)&set(G)
    ex=list(F.values())+list(G.values())
    ok=len(ex)==len(set(ex))
    fs=lambda D:' * '.join(f'{p}^{e}' if e>1 else str(p) for p,e in sorted(D.items()))
    print(f'{n}: n = {fs(F)} ; n+1 = {fs(G)} ; omega={len(ex)} distinct={ok}')
