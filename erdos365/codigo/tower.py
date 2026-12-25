# Third check, by a different criterion ("tower" lemma, elementary):
# if eps = p1 + q1*sqrt(y) is the least solution of p^2 - y q^2 = -1, every solution is eps^k (k odd) and
# q_k = k * p1^(k-1) * q1 (mod y), gcd(p1,y)=1, so  y | q_k  <=>  y/gcd(y,q1) | k.
# Hence the least m with m^2+1 = x^2 y^3 is the p-part of eps^(k0), k0 = y/gcd(y,q1), and the next ones are eps^(3k0), eps^(5k0),...
# For every odd y <= YMAX this script computes eps exactly, then lists all m <= M obtained this way.
import sys
from math import isqrt, gcd
M=int(float(sys.argv[1])); YMAX=int(float(sys.argv[2]))
def fund(y):
    a0=isqrt(y)
    if a0*a0==y: return None
    m,d,a=0,1,a0; p0,p1=1,a0; q0,q1=0,1; j=0
    while True:
        j+=1; m=d*a-m; d=(y-m*m)//d; a=(a0+m)//d
        if d==1: return (p1,q1) if j%2==1 else None
        if p1>2*M: return 0          # fundamental solution, if any, already exceeds M
        p0,p1=p1,a*p1+p0; q0,q1=q1,a*q1+q0
out=[]
for y in range(3,YMAX+1,2):
    if y%4==3: continue
    f=fund(y)
    if not f: continue
    p1,q1=f; k0=y//gcd(y,q1)
    # eps^k0 by repeated multiplication with early abort
    P,Q=1,0; ok=True
    for _ in range(k0):
        P,Q=P*p1+Q*q1*y, P*q1+Q*p1
        if P>M: ok=False; break
    if not ok: continue
    step=(P*P+Q*Q*y, 2*P*Q)      # eps^(2 k0)
    while P<=M:
        assert P*P-y*Q*Q==-1 and Q%y==0
        out.append((P,y,Q//y)); P,Q=P*step[0]+Q*step[1]*y, P*step[1]+Q*step[0]
print("M=%d, all odd y<=%d"%(M,YMAX))
for P,y,x in sorted(out): print("FOUND m=%d y=%d x=%d"%(P,y,x))
