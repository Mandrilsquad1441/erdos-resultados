import sys,subprocess
sys.path.insert(0,".")
from gen import reg,empty
best=None; seen=0; hist={}
for line in open(sys.argv[1]):
    t=line.split(); cost=int(t[1]); h=int(t[2]); e=t.index('E')
    pd=list(map(int,t[3:e])); parts=[(pd[2*i],pd[2*i+1]) for i in range(h)]
    ed=list(map(int,t[e+1:])); edges=[(ed[2*i],ed[2*i+1]) for i in range(len(ed)//2)]
    Ps=[reg(n,d) for n,d in parts]; off=[0]
    for P in Ps: off.append(off[-1]+len(P))
    N=off[-1]; M=empty(N)
    for k,P in enumerate(Ps):
        for i in range(len(P)):
            for j in range(len(P)): M[off[k]+i][off[k]+j]=P[i][j]
    for (k,l) in edges:
        for i in range(len(Ps[k])):
            for j in range(len(Ps[l])): M[off[k]+i][off[l]+j]=M[off[l]+j][off[k]+i]=1
    inp="%d\n%s\n"%(N," ".join("%x"%sum(M[i][j]<<j for j in range(N)) for i in range(N)))
    out=subprocess.run(["./prune","6"],input=inp,capture_output=True,text=True).stdout
    f=dict(x.split('=') for x in out.split() if '=' in x)
    mono=int(f['mono']); unc=int(f['uncovered5sets(inducedC5)']); pr=int(f['best_pruned'])
    seen+=1; key=(mono,pr,unc>0); hist[key]=hist.get(key,0)+1
    if unc==0 and (best is None or pr<best[0]):
        best=(pr,mono,line.strip()); print("BEST",pr,"mono",mono,line.strip(),flush=True); open("best_graph.txt","w").write(inp)
print("seen",seen,"hist (mono,pruned,hasC5):",sorted(hist.items()))
