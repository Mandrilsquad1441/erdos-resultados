import itertools,sys
h=int(sys.argv[1]); N=27; D=13
def parts(k,left,mx):
    if k==0:
        if left==0: yield ()
        return
    for v in range(min(left,mx),0,-1):
        for r in parts(k-1,left-v,v): yield (v,)+r
pairs=[(i,j) for i in range(h) for j in range(i+1,h)]
cs={}
cnt={12:0,14:0}; cnt_tf={12:0,14:0}
for n in parts(h,N,N):
    for bits in range(1<<len(pairs)):
        adj=[[0]*h for _ in range(h)]
        for b,(i,j) in enumerate(pairs):
            if bits>>b&1: adj[i][j]=adj[j][i]=1
        s=[sum(n[j] for j in range(h) if adj[i][j]) for i in range(h)]
        d=[D-x for x in s]
        spec=[];ok=True;sign=None
        for i in range(h):
            if 0<=d[i]<=n[i]-1 and (n[i]*d[i])%2==0: continue
            if n[i]==1 and d[i] in (-1,1): spec.append(i); continue
            if n[i]>=3 and n[i]%2==1 and d[i]%2==1 and 1<=d[i]<=n[i]-1: spec.append(i); continue
            ok=False;break
        if not ok or len(spec)!=1: continue
        if any(n[i]==n[i+1] and s[i]<s[i+1] for i in range(h-1)): continue
        i=spec[0]
        signs=[12] if (n[i]==1 and d[i]==1) else [14] if (n[i]==1) else [12,14]
        tw=any(all(adj[i][k]==adj[j][k] for k in range(h) if k not in (i,j)) for i,j in pairs)
        cs["sys"]=cs.get("sys",0)+1; cs["sys_tf"]=cs.get("sys_tf",0)+(0 if tw else 1); cs["single12"]=cs.get("single12",0)+(1 if signs==[12] else 0); cs["single12_tf"]=cs.get("single12_tf",0)+(1 if signs==[12] and not tw else 0)
        for sg in signs:
            cnt[sg]+=1
            if not tw: cnt_tf[sg]+=1
print(h,cnt,cnt_tf,cs)
