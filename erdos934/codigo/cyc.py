# cycle surgery: find a 2m-cycle C (m points, m lines) whose vertex set induces exactly those 2m edges; delete them, add 2 new vertices adjacent to all 2m.
import sys, random
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from surg import *
n,E=load(sys.argv[1]); D=int(sys.argv[2]); t=int(sys.argv[3]); m=int(sys.argv[4]); seed=int(sys.argv[5]); out=sys.argv[6]; tries=int(sys.argv[7])
random.seed(seed); n0=n
adj=[set() for _ in range(n)]
for a,b in E: adj[a].add(b); adj[b].add(a)
def randcycle():
    for _ in range(100000):
        p=[random.randrange(n0)]
        ok=True
        for i in range(2*m-1):
            c=[x for x in adj[p[-1]] if x not in p and x<n0]
            if not c: ok=False;break
            p.append(random.choice(c))
        if ok and p[0] in adj[p[-1]]:
            S=set(p)
            if sum(1 for a,b in E if a in S and b in S)==2*m: return p
    return None
log=[]
for tr in range(tries):
    cyc=randcycle()
    if cyc is None: break
    S=set(cyc); E2=[e for e in E if not (e[0] in S and e[1] in S)]
    E3=E2+[(n,v) for v in cyc]+[(n+1,v) for v in cyc]
    if nbad(n+2,E3,t)==0:
        E=E3; n+=2; log.append(cyc); print("cycle surgery ->",n,len(E),flush=True)
        adj=[set() for _ in range(n)]
        for a,b in E: adj[a].add(b); adj[b].add(a)
save(out,n,E,"cycle surgeries (2 new vertices each): "+repr(log)); print("final",n,len(E))
