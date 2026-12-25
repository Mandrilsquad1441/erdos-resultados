# readcert.py -- re-reads a certificate file (does not search for factors) and checks:
# rows cover exactly the odd k with 3<=k and k^4<n+k; m=n+k; killer d satisfies 1<d<=k^2 and d|m;
# rows marked P pass a strong-probable-prime test to bases 2..41 (primes).
import sys
def sprp(n,a):
    d=n-1;s=0
    while d%2==0: d//=2;s+=1
    x=pow(a,d,n)
    if x in (1,n-1): return True
    for _ in range(s-1):
        x=x*x%n
        if x==n-1: return True
    return False
for fn in sys.argv[1:]:
    L=open(fn).read().split('\n'); p=int(L[0].split('p=')[1].split()[0]); n=p-1
    rows=[l.split() for l in L if l and not l.startswith('#')]
    ks=[int(r[0]) for r in rows]
    exp=[]; k=3
    while k**4<n+k: exp.append(k); k+=2
    ok = ks==exp and n%2==0
    for r in rows:
        k,m=int(r[0]),int(r[1]); ok &= (m==n+k)
        if r[2]=='P': ok &= all(sprp(m,a) for a in (2,3,5,7,11,13,17,19,23,29,31,37,41))
        else: d=int(r[2]); ok &= (1<d<=k*k and m%d==0)
    ok &= all(sprp(p,a) for a in (2,3,5,7,11,13,17,19,23,29,31,37,41))
    print(fn, 'OK' if ok else 'FAIL', len(rows))
