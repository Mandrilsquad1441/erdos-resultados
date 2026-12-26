# Erdos 536. Independent check (written separately from tabla_c.c): build the sets U(N) themselves
# (memoised recursion), verify by brute force that they contain no lcm-triangle, and print their sizes.
# U(M) = {1..M} for M<=5; U(M) = union over primes P with P*P>M, P<=M of P*U(floor(M/P)) for M>=6.
import sys
from math import gcd, isqrt
from functools import lru_cache
def primes_upto(n):
    s=bytearray([1])*(n+1); s[0:2]=b'\0\0'
    for i in range(2,isqrt(n)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(n+1) if s[i]]
PR=primes_upto(1000000)
@lru_cache(None)
def U(M):
    if M<=5: return tuple(range(1,M+1))
    out=[]
    for P in PR:
        if P>M: break
        if P*P>M: out.extend(P*u for u in U(M//P))
    assert len(set(out))==len(out)
    return tuple(sorted(out))
def lcm(a,b): return a//gcd(a,b)*b
def triangle_free(A):
    # group pairs by lcm; triangle = three elements pairwise same lcm
    from collections import defaultdict
    adj=defaultdict(lambda: defaultdict(set))
    A=list(A)
    for i,a in enumerate(A):
        for b in A[i+1:]:
            L=lcm(a,b)
            adj[L][a].add(b); adj[L][b].add(a)
    for L,g in adj.items():
        for a,nb in g.items():
            for b in nb:
                if b>a and (nb & g[b]): return False,(a,b,L)
    return True,None
def naive_triangle_free(A):
    # second detector, plain triple loop straight from the definition
    A=sorted(A); n=len(A)
    for i in range(n):
        for j in range(i+1,n):
            L=lcm(A[i],A[j])
            for k in range(j+1,n):
                if lcm(A[i],A[k])==L and lcm(A[j],A[k])==L: return False
    return True
# controls: the detectors must find known triangles and accept triangle-free sets
assert triangle_free([6,10,15,7])[0] is False and naive_triangle_free([6,10,15,7]) is False
assert triangle_free([2,3,6])[0] is False and naive_triangle_free([2,3,6]) is False
assert triangle_free([870,899,930])[0] is False and naive_triangle_free([870,899,930]) is False
assert triangle_free([1,2,3,4,5])[0] is True and naive_triangle_free([1,2,3,4,5]) is True
# control: without the "exactly one prime > sqrt(N)" rule the union is NOT triangle-free in general
assert triangle_free(range(1,31))[0] is False
checked=0
for N in list(range(1,400))+[656,1000,2000,3000]:
    A=U(N); ok,w=triangle_free(A)
    if not ok: print("TRIANGLE",N,w); sys.exit(1)
    if N<=150: assert naive_triangle_free(A)
    assert all(1<=a<=N for a in A)
    checked+=1
    if N in (6,10,100,656,1000,2000,3000): print("N=%d E=%d triangle-free"%(N,len(A)))
print("brute force: U(N) has no lcm-triangle for %d values of N (all N<=399 and 656,1000,2000,3000); naive triple loop also for N<=150"%checked)
for N in (10**4,10**5,10**6): print("N=%d E=%d (size only)"%(N,len(U(N))))
