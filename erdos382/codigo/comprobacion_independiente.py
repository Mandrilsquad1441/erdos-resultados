# coordinator's check for #382: decide badness of T_n, I_n straight from the definition, with my own factoring
import random, math, sys
def isprime(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d=n-1; s=0
    while d%2==0: d//=2; s+=1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37,41):   # deterministic below 3.3e24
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
        y,c,m=random.randrange(1,n),random.randrange(1,n),128; g=r=q=1
        while g==1:
            x=y
            for _ in range(r): y=(y*y+c)%n
            k=0
            while k<r and g==1:
                ys=y
                for _ in range(min(m,r-k)): y=(y*y+c)%n; q=q*abs(x-y)%n
                g=math.gcd(q,n); k+=m
            r*=2
        if g==n:
            g=1
            while g==1: ys=(ys*ys+c)%n; g=math.gcd(abs(x-ys),n)
        if g!=n: return g
def factor(n,out):
    if n==1: return
    for p in range(2,1000):
        while n%p==0: out[p]=out.get(p,0)+1; n//=p
    stack=[n] if n>1 else []
    while stack:
        m=stack.pop()
        if m==1: continue
        if isprime(m): out[m]=out.get(m,0)+1; continue
        d=rho(m); stack+= [d, m//d]
    return out
def bad(u,v):
    f={}
    for m in range(u,v+1): factor(m,f)
    q=max(f); return f[q]>=2, q
P=[0,1]
for i in range(70): P.append(2*P[-1]+P[-2])
x=lambda n: P[n]+P[n-1]
Tb=[];Ib=[]
for n in range(2,31):
    X=x(n)**2; s=(-1)**n
    b,q=bad(X-1,X+1)
    if b: Tb.append(n)
    lo,hi=(X-2,X+1) if s==1 else (X-1,X+2)
    b2,_=bad(lo,hi)
    if b2: Ib.append(n)
print('T bad:',Tb); print('I bad:',Ib)
