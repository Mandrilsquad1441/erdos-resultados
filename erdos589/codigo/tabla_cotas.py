# Lower bounds for g(n): known exact values (site report n<=9; Bitmatico n=10..15,20,21),
# monotonicity, the greedy bound n <= k(k+1)/2, and the new inequality g(2m+1) >= g(m)+2 (m>=2).
known={1:1,2:2,3:2,4:3,5:4,6:4,7:4,8:5,9:5,10:6,11:6,12:6,13:6,14:7,15:7,20:8,21:8}
NMAX=100
def greedy(n):
    k=1
    while k*(k+1)//2<n: k+=1
    return k
# consistency of the inequality with every pair of known values
for m in range(2,NMAX):
    if m in known and 2*m+1 in known:
        assert known[2*m+1]>=known[m]+2, m
        print(f'm={m}: g({2*m+1})={known[2*m+1]} >= g({m})+2={known[m]+2}', 'TIGHT' if known[2*m+1]==known[m]+2 else '')
old=[0]*(NMAX+1); new=[0]*(NMAX+1)
for n in range(1,NMAX+1):
    base=max([known[j] for j in known if j<=n]+[0])     # monotonicity from known exact values
    old[n]=max(base,greedy(n),old[n-1] if n>1 else 0)
    rec=max([new[m]+2 for m in range(2,(n-1)//2+1)]+[0])
    new[n]=max(old[n],rec,new[n-1] if n>1 else 0)
print('n : previous lower bound -> new lower bound (only where it improves)')
for n in range(1,NMAX+1):
    if new[n]>old[n]: print(f'{n}: {old[n]} -> {new[n]}')
