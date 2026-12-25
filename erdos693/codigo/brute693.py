# brute693.py -- literal definition, no sieve: for each integer m in [n, n^k] test by trial division whether it has
# a divisor d with n < d < 2n; then take the largest difference of consecutive such m (first occurrence).
import sys
def a_s(n,k):
    prev=None; best=0; s=-1
    for m in range(n, n**k+1):
        if any(m % d == 0 for d in range(n+1, 2*n)):
            if prev is not None and m-prev > best: best=m-prev; s=prev
            prev=m
    return best,s
if __name__=="__main__":
    k=int(sys.argv[1]); lo=int(sys.argv[2]); hi=int(sys.argv[3])
    for n in range(lo,hi+1):
        a,s=a_s(n,k); print(n,a,s)
