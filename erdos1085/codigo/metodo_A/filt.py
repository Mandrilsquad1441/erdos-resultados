import sys, itertools
def g6dec(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63
        for k in range(5,-1,-1): bits.append((v>>k)&1)
    adj=[[0]*n for _ in range(n)]; idx=0
    for j in range(1,n):
        for i in range(j):
            if bits[idx]: adj[i][j]=adj[j][i]=1
            idx+=1
    return n,adj
F={4:6,5:9,6:12,7:15,8:18}  # known f_3 values (8: this work)
def ok(n,adj):
    for m,cap in F.items():
        if m>=n: continue
        for S in itertools.combinations(range(n),m):
            e=sum(adj[a][b] for a,b in itertools.combinations(S,2))
            if e>cap: return 'sub%d'%m
    # K33 subgraph
    for A in itertools.combinations(range(n),3):
        common=[v for v in range(n) if v not in A and all(adj[a][v] for a in A)]
        if len(common)>=3: return 'K33'
    return None
if __name__=='__main__':
  fn=sys.argv[1]
  cnt={}
  surv=[]
  for line in open(fn):
    n,adj=g6dec(line)
    r=ok(n,adj)
    cnt[r]=cnt.get(r,0)+1
    if r is None: surv.append(line.strip())
  print(fn,cnt)
  open(fn+'.surv','w').write('\n'.join(surv)+('\n' if surv else ''))
