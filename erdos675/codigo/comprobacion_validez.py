# Validity check for Erdos #675 plateaus, by full factorization (coordinator's own code).
# For a plateau [a,b] with value V: for every j in [1,b], sqf(j) == sqf(j+V), where squarefreeness of
# j+V is decided from its complete factorization (Miller-Rabin, deterministic below 3.3e24, + Pollard-Brent).
import sys, math, random
random.seed(675)
BASES=(2,3,5,7,11,13,17,19,23,29,31,37,41)
def isprime(n):
    if n<2: return False
    for p in BASES:
        if n%p==0: return n==p
    d=n-1; s=0
    while d%2==0: d//=2; s+=1
    for a in BASES:
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def brent(n):
    if n%2==0: return 2
    while True:
        y=random.randrange(1,n); c=random.randrange(1,n); m=128; g=r=q=1
        while g==1:
            x=y
            for _ in range(r): y=(y*y+c)%n
            k=0
            while k<r and g==1:
                ys=y
                for _ in range(min(m,r-k)):
                    y=(y*y+c)%n; q=q*abs(x-y)%n
                g=math.gcd(q,n); k+=m
            r*=2
        if g==n:
            g=1
            while g==1:
                ys=(ys*ys+c)%n; g=math.gcd(abs(x-ys),n)
        if g!=n: return g
SMALL=[p for p in range(2,2000) if all(p%q for q in range(2,int(p**.5)+1))]
def factor(n):
    f={}
    for p in SMALL:
        while n%p==0: f[p]=f.get(p,0)+1; n//=p
    st=[n] if n>1 else []
    while st:
        m=st.pop()
        if m==1: continue
        if isprime(m): f[m]=f.get(m,0)+1; continue
        r=math.isqrt(m)
        if r*r==m: st+= [r,r]; continue
        d=brent(m); st+=[d,m//d]
    return f
def sqf_small(j): return all(j%(d*d) for d in range(2,math.isqrt(j)+1))
def check(a,b,V):
    bad=[]; worst=0
    for j in range(1,b+1):
        f=factor(j+V)
        prod=1
        for p,e in f.items(): prod*=p**e
        assert prod==j+V
        s=all(e==1 for e in f.values())
        if s!=sqf_small(j): bad.append(j)
        if not s:
            worst=max(worst,min(p for p,e in f.items() if e>=2)) if sqf_small(j)==False else worst
    return bad,worst
if __name__=='__main__':
    T={}
    for l in open(sys.argv[1]):
        if l.strip(): n,v=l.split(); T[int(n)]=int(v)
    starts=[n for n in sorted(T) if n==1 or T[n]!=T[n-1]]
    lo=int(sys.argv[2]) if len(sys.argv)>2 else 289
    for i,a in enumerate(starts):
        b=(starts[i+1]-1) if i+1<len(starts) else max(T)
        if a<lo: continue
        V=T[a]
        bad,worst=check(a,b,V)
        print(f"plateau {a}-{b} V={V}: {'VALID' if not bad else 'INVALID at j='+str(bad[:5])} (largest least-square prime needed for a non-squarefree j: {worst})",flush=True)
        # also: V fails on [1,b+1] unless it is the next plateau's value (it should fail: T(b+1)>V)
        if b+1<=max(T)+1:
            j=b+1; fs=factor(j+V); s=all(e==1 for e in fs.values())
            print(f"   j=b+1={j}: sqf(j)={sqf_small(j)} sqf(j+V)={s} -> V {'fails' if s!=sqf_small(j) else 'still works'} at N={j}",flush=True)
