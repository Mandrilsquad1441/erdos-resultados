# verify_records.py -- standard library only.  Third, independent check of record rows.
# For each row (n, p_n, M_n, argmin i) given in a CSV file:
#  (1) p_n is prime (deterministic Miller-Rabin, valid for all n < 3.3e24);
#  (2) walking outward from p_n with that test, list W consecutive primes on each side
#      (every integer in between is tested, so they ARE consecutive primes);
#  (3) S(i) = p_{n+i} + p_{n-i} - 2 p_n for 1 <= i <= W: report min over i<=W;
#      if argmin <= W check S(argmin) == M_n and S(i) >= M_n for all i <= W;
#      if argmin > W check S(i) > M_n for all i <= W (the claimed minimum lies further out).
# The index n itself (pi(p_n) = n) is checked separately with pi_lucy.
import sys
B=(2,3,5,7,11,13,17,19,23,29,31,37,41)
def isprime(m):
    if m<2: return False
    for q in B:
        if m%q==0: return m==q
    d=m-1; s=0
    while d%2==0: d//=2; s+=1
    for a in B:
        x=pow(a,d,m)
        if x==1 or x==m-1: continue
        for _ in range(s-1):
            x=x*x%m
            if x==m-1: break
        else: return False
    return True
def nextp(m):
    m+=1
    while not isprime(m): m+=1
    return m
def prevp(m):
    m-=1
    while not isprime(m): m-=1
    return m
W=int(sys.argv[2]) if len(sys.argv)>2 else 600
bad=0
for line in open(sys.argv[1]):
    line=line.strip()
    if not line or line[0] not in '0123456789': continue
    n,pn,M,a=map(int,line.split(',')[:4])
    if not isprime(pn): print('NOT PRIME',pn); bad+=1; continue
    w=min(W,n-1)
    up=[pn]; dn=[pn]
    for _ in range(w): up.append(nextp(up[-1]))
    for _ in range(w):
        if dn[-1]==2: break
        dn.append(prevp(dn[-1]))
    w=min(w,len(dn)-1)
    S=[up[i]+dn[i]-2*pn for i in range(1,w+1)]
    mn=min(S); am=S.index(mn)+1
    if a<=w: ok = (S[a-1]==M and mn==M)
    else:    ok = (mn>M)
    print(f'n={n} p_n={pn} claimed M={M} at i={a}; checked i<={w}: min={mn} at i={am} -> {"OK" if ok else "MISMATCH"}')
    if not ok: bad+=1
print('ALL OK' if bad==0 else f'{bad} PROBLEMS')
