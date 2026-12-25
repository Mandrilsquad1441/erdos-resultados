# reps.py: list all representations of v as sum of j k-th powers of primes
# (nondecreasing), by independent method: recursion over largest prime first,
# exact integer k-th root for the last term.
import sys
def iroot(n,k):
    if n<0: return None
    x=int(round(n**(1.0/k))) if n<10**300 else 1
    while x**k>n: x-=1
    while (x+1)**k<=n: x+=1
    return x
def isprime(n):
    if n<2: return False
    i=2
    while i*i<=n:
        if n%i==0: return False
        i+=1
    return True
def reps(v,j,k,maxp=None):
    out=[]
    if j==1:
        r=iroot(v,k)
        if r is not None and r**k==v and isprime(r) and (maxp is None or r<=maxp): out.append([r])
        return out
    # largest prime p: p^k <= v, and j*p^k >= v
    top=iroot(v,k)
    if maxp is not None: top=min(top,maxp)
    p=top
    while p>=2 and j*p**k>=v:
        if isprime(p):
            for r in reps(v-p**k,j-1,k,p): out.append(r+[p])
        p-=1
    return out
if __name__=="__main__":
    j=int(sys.argv[1]);k=int(sys.argv[2])
    for s in sys.argv[3:]:
        v=int(s); R=reps(v,j,k)
        print(v,len(R),R)
