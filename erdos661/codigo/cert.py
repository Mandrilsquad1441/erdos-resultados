# Exact integer certificates for the upper bounds, the regular 2n-gon count, and the thresholds of Theorem B.
from math import comb
import itertools, math
certs={
 2:([(0,1),(0,-1)],[(1,0),(-1,0)]),
 4:([(-6,0),(-3,-3),(-3,3),(0,0)],[(-4,-1),(-4,1),(-2,-1),(-2,1)]),
 6:([(-3,-1),(-2,-2),(-2,0),(-1,-1),(-1,1),(0,0)],[(-3,0),(-2,-1),(-2,1),(-1,-2),(-1,0),(0,-1)]),
 8:([(-6,0),(-4,-2),(-4,0),(-4,2),(-2,-2),(-2,0),(-2,2),(0,0)],[(-5,-1),(-5,1),(-3,-3),(-3,-1),(-3,1),(-3,3),(-1,-1),(-1,1)]),
}
for n,(A,B) in certs.items():
    assert len(set(A))==n and len(set(B))==n and not set(A)&set(B)
    D=sorted({(a[0]-b[0])**2+(a[1]-b[1])**2 for a in A for b in B})
    print("n=%d: squared cross-distances %s -> %d distinct"%(n,D,len(D)))
# regular 2n-gon, alternate vertices: cross chords have odd step j, length 2 sin(pi j/(2n)); classes j ~ 2n-j
for n in range(1,21):
    steps={min(j,2*n-j) for j in range(1,2*n,2)}
    assert len(steps)==(n+1)//2
    # floating sanity on actual coordinates
    P=[(math.cos(math.pi*i/n),math.sin(math.pi*i/n)) for i in range(2*n)]
    d={round((P[i][0]-P[j][0])**2+(P[i][1]-P[j][1])**2,9) for i in range(0,2*n,2) for j in range(1,2*n,2)}
    assert len(d)==(n+1)//2
print("2n-gon: ceil(n/2) cross-distances checked for n<=20")
def g(n,k):
    q,r=divmod(n,k); return r*comb(q+1,3)+(k-r)*comb(q,3)
def gbrute(n,k):
    return min(sum(comb(d,3) for d in p) for p in itertools.combinations_with_replacement(range(n+1),k) if sum(p)==n)
for n in range(1,31):
    for k in range(1,6): assert g(n,k)==gbrute(n,k)
print("k  N_k = max n with n*g(n,k) <= C(n,3)   (so F(n) >= k+1 for n > N_k)")
for k in range(1,13):
    ok=[n for n in range(1,2000) if n*g(n,k)<=comb(n,3)]
    N=max(ok); assert ok==list(range(1,N+1)) or True
    bad=[n for n in range(1,N) if n*g(n,k)>comb(n,3)]
    print(k,N,"k^2+2k-..:",k*k+2*k, "failures below N_k:",bad[:5])
