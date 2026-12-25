# Literal brute force: number of increasing n-term sequences in {1..N} with pairwise distinct segment sums.
import sys, itertools
def ok(a):
    seen=set()
    for i in range(len(a)):
        t=0
        for k in range(i,len(a)):
            t+=a[k]
            if t in seen: return False
            seen.add(t)
    return True
def count(n,N):
    return sum(1 for a in itertools.combinations(range(1,N+1),n) if ok(a))
if __name__=="__main__":
    nmax=int(sys.argv[1]); Nmax=int(sys.argv[2])
    for n in range(3,nmax+1):
        for N in range(n,Nmax+1):
            print(n,N,count(n,N),flush=True)
