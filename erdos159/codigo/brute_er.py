# Literal brute force: independence number and C4-freeness of ER_q for q=2,3,4 (all vertex subsets).
import itertools,sys
for q in (2,3,4):
    f=open(f'er{q}.txt'); n,m=map(int,f.readline().split()); adj=[0]*n
    for l in f:
        a,b=map(int,l.split()); adj[a]|=1<<b; adj[b]|=1<<a
    c4=any(bin(adj[u]&adj[v]).count('1')>=2 for u in range(n) for v in range(u+1,n))
    al=0
    for mask in range(1<<n):
        k=bin(mask).count('1')
        if k<=al: continue
        x=mask; ok=True
        while x:
            v=(x&-x).bit_length()-1; x&=x-1
            if adj[v]&mask: ok=False; break
        if ok: al=k
    print(f'ER_{q}: n={n} edges={m} C4={c4} alpha={al}')
