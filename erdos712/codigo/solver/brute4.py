import sys
h=int(sys.argv[1]); N=27; D=13
def parts(k,left,mx):
    if k==0:
        if left==0: yield ()
        return
    for v in range(min(left,mx),0,-1):
        for r in parts(k-1,left-v,v): yield (v,)+r
pairs=[(i,j) for i in range(h) for j in range(i+1,h)]
tot=0; tf=0
for n in parts(h,N,N):
    for bits in range(1<<len(pairs)):
        adj=[[0]*h for _ in range(h)]
        for b,(i,j) in enumerate(pairs):
            if bits>>b&1: adj[i][j]=adj[j][i]=1
        s=[sum(n[j] for j in range(h) if adj[i][j]) for i in range(h)]
        nsp=0; ok=True
        for i in range(h):
            d=D-s[i]
            if 0<=d<=n[i]-1 and (n[i]*d)%2==0: continue
            if (n[i]==1 and d in (-1,1)) or (n[i]%2==1 and d%2==1 and 0<=d<=n[i]-1): nsp+=1; continue
            ok=False; break
        if not ok or nsp!=1: continue
        if any(n[x]==n[x-1] and adj[x-1][:x-1]<adj[x][:x-1] for x in range(1,h)): continue
        tot+=1
        if not any(all(adj[i][k]==adj[j][k] for k in range(h) if k not in (i,j)) for i,j in pairs): tf+=1
print(h,tot,tf)
