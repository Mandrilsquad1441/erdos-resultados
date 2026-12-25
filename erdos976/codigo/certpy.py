# certpy.py - independent pure-Python primality certificates (no Miller-Rabin):
#   prime(N): Lucas certificate with N-1 fully factored (factors proven recursively;
#             q < 10^12 proven by trial division);
#   composite(N): explicit factor (trial division / Pollard rho) or Fermat witness.
import math, random
_SM=[p for p in range(2,1000) if all(p%q for q in range(2,int(p**.5)+1))]
def td_isprime(n):
    if n<2: return False
    for p in _SM:
        if p*p>n: return True
        if n%p==0: return n==p
    r=math.isqrt(n); k=1001
    while k<=r:
        if n%k==0: return False
        k+=2
    return True
def rho(n):
    if n%2==0: return 2
    for c in range(1,200):
        x=y=2; g=1
        f=lambda v:(v*v+c)%n
        while g==1:
            x=f(x); y=f(f(y)); g=math.gcd(abs(x-y),n)
        if g!=n: return g
    raise RuntimeError('rho failed')
def factor(n,out=None):
    """distinct prime factors of n, each proven prime"""
    if out is None: out=set()
    for p in _SM:
        if n%p==0:
            out.add(p)
            while n%p==0: n//=p
    if n==1: return out
    if is_prime(n): out.add(n); return out
    d=rho(n); factor(d,out); factor(n//d,out); return out
def lucas(N,qs):
    """True if a Lucas certificate exists with prime bases <1000 (requires qs = all primes of N-1)."""
    for q in qs:
        ok=False
        for a in _SM:
            if pow(a,N-1,N)!=1: return False
            if pow(a,(N-1)//q,N)!=1: ok=True; break
        if not ok: raise RuntimeError('no base found')
    return True
def is_prime(N):
    if N<10**12: return td_isprime(N)
    for p in _SM:
        if N%p==0: return False
    if pow(2,N-1,N)!=1: return False
    qs=factor(N-1)
    r=N-1
    for q in qs:
        while r%q==0: r//=q
    assert r==1
    return lucas(N,qs)
def composite_witness(N):
    for p in _SM:
        if N%p==0 and N!=p: return ('factor',p)
    if N<10**12:
        r=math.isqrt(N); k=1001
        while k<=r:
            if N%k==0: return ('factor',k)
            k+=2
        return None
    if pow(2,N-1,N)!=1: return ('fermat',2)
    return None
