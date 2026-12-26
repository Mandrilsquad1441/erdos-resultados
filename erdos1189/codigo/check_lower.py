# check_lower.py -- independent checker of the lower bound m(k) >= X (lane W12-03).
# Usage: python3 -I check_lower.py k X covers.txt [noncover.txt]
#  covers.txt  : covering systems "m:a m:a ..." (each verified here on a full period)
#  noncover.txt: k-sets claimed NOT coverable (proved separately by coverA and coverB)
# Every irreducible covering set M with largest element y satisfies
#  (U) M is inside W(y) = {2..y} after repeatedly deleting the multiples of a top prime
#      power p^e of the current lcm that has fewer than p multiples in the set, and
#  (T) for each prime p | lcm(M), at least p elements of M are divisible by the top power,
#  (B) M contains no covering set as a proper subset.
# For every y < X the script lists all k-subsets M of W(y) with max M = y and checks that
# each one violates (T), or contains a listed covering set properly, or is listed as non-coverable.
import sys
from itertools import combinations
def gcd(a,b):
    while b: a,b=b,a%b
    return a
def lcmall(xs):
    L=1
    for v in xs: L=L*v//gcd(L,v)
    return L
def pfac(n):
    f={};p=2
    while p*p<=n:
        while n%p==0: f[p]=f.get(p,0)+1; n//=p
        p+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
def W(y):
    s=list(range(2,y+1))
    while True:
        L=lcmall(s); hit=None
        for p,e in pfac(L).items():
            q=p**e
            if sum(1 for d in s if d%q==0)<p: hit=q; break
        if hit is None: return s
        s=[d for d in s if d%hit]
def T(M):
    for p,e in pfac(lcmall(M)).items():
        if sum(1 for d in M if d%(p**e)==0)<p: return False
    return True
def is_cover(pairs):
    L=lcmall([m for m,a in pairs]); seen=bytearray(L)
    for m,a in pairs:
        for x in range(a%m,L,m): seen[x]=1
    return all(seen)
k=int(sys.argv[1]); X=int(sys.argv[2])
cov=[]
for line in open(sys.argv[3]):
    if not line.strip(): continue
    pairs=[tuple(int(u) for u in t.split(':')) for t in line.split()]
    assert is_cover(pairs), line
    cov.append(frozenset(m for m,a in pairs))
nonc=set()
if len(sys.argv)>4:
    for line in open(sys.argv[4]):
        if line.strip(): nonc.add(frozenset(int(u) for u in line.split()))
used_nonc=set(); tot=nT=nB=nN=0
for y in range(2,X):
    w=W(y)
    if y not in w or len(w)<k: continue
    rest=[d for d in w if d!=y]; cy=0
    for c in combinations(rest,k-1):
        M=frozenset(c)|{y}; tot+=1; cy+=1
        if not T(M): nT+=1; continue
        if any(b<M for b in cov): nB+=1; continue
        if M in nonc: nN+=1; used_nonc.add(M); continue
        print('UNRESOLVED',sorted(M)); sys.exit(1)
    print('y=%d |W|=%d subsets=%d'%(y,len(w),cy))
print('k=%d: all %d candidate sets with max < %d excluded: %d by (T), %d by a covering subset, %d non-coverable'%(k,tot,X,nT,nB,nN))
