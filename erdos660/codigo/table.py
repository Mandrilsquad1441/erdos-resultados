import sys
def public(n):
    b=[]
    tab=[(4,1),(6,2),(12,3),(20,5),(24,7),(30,8),(32,10),(42,13),(60,17),(72,25),(80,28),(90,33)]
    for N,s in tab:
        if n<=N: b.append(s)
    b.append((n-1)//2)
    for m in range(10,2000,10):
        if 2*m+2>=n:
            c=m-1
            if m%30==0: c=m-3
            if m%60==0: c=m-5
            b.append(c)
    return min(b)
ours=[(92,38),(102,46),(120,47),(132,59),(140,63),(150,68),(180,85)]
extra=[tuple(map(int,a.split(':'))) for a in sys.argv[1:]]
ours+=extra
def mine(n):
    v=[s for N,s in ours if N>=n]
    return min(v) if v else None
rows=[]
for n in range(85,260):
    p=public(n); o=mine(n)
    if o is not None and o<p: rows.append((n,p,o))
print('n public ours gain')
for n,p,o in rows: print(n,p,o,p-o)
