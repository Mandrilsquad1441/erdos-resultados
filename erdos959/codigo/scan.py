# scan all graphs (graph6 on stdin) : rigorous prefilter (K4-free, K_{2,3}-free), then forced-equality analysis.
# prints histogram of m(G) = min over valid orientation classes of the largest forced-equal non-edge class,
# and lists graphs with m(G) <= thr
import sys, os, itertools, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from g6 import parse
from forced import analyse
thr=int(sys.argv[1])
hist=collections.Counter(); tot=0
for line in sys.stdin:
    s=line.strip()
    if not s: continue
    tot+=1
    n,E=parse(s)
    adj=[set() for _ in range(n)]
    for a,b in E: adj[a].add(b); adj[b].add(a)
    bad=False
    for a in range(n):
        for b in range(a+1,n):
            c=adj[a]&adj[b]
            if len(c)>=3: bad=True; break
            if len(c)==2 and (b in adj[a]):
                x,y=tuple(c)
                if y in adj[x]: bad=True; break
        if bad: break
    if bad: hist['K4/K23']+=1; continue
    R=[r for r in analyse(n,E) if not r[2]]
    if not R: hist['infeasible']+=1; continue
    m=min(r[0] for r in R)
    hist[m]+=1
    print("F",s,len(E),m,flush=False)
    if m<=thr: print("LOW",s,"e=%d m=%d"%(len(E),m),sorted({(r[0],r[3],r[4]) for r in R}),flush=True)
print("total",tot,"hist",sorted(hist.items(),key=str))
