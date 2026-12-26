# Exact search for a largest E (subset of candidate window) such that S' u E has no dissociated (k+1)-subset,
# given: S' (base, known to have dim<=k), X0 = allowed(S') in window, pairwise F(x|S') from files.
# Each node computes F(x | S' u E) with dimA2 fallowed (exact), so the candidate sets are exact.
# Bound: |E| + max clique of the pairwise graph restricted to candidates.
import sys, re, subprocess, os, json, time, itertools
L='<scratch>/lanes/W12-01'
k=int(sys.argv[1]); basef=sys.argv[2]; X0=set(map(int,sys.argv[3].split())); Ffiles=sys.argv[4].split(','); logf=sys.argv[5]
LO=161; AW=1
base=[int(l) for l in open(basef) if l.strip()]
F1={}
for fn in Ffiles:
    for l in open(fn):
        m=re.match(r'x=(\d+) F:([\d ]*)\(',l)
        if m: F1[int(m.group(1))]=set(map(int,m.group(2).split()))
adj={x:set(y for y in X0 if y!=x and y in F1[x] and x in F1[y]) for x in X0}
def maxclique(P):
    best=[0]
    def bk(r,P):
        if not P:
            best[0]=max(best[0],r); return
        if r+len(P)<=best[0]: return
        for v in sorted(P):
            if r+len(P)<=best[0]: return
            bk(r+1,P&adj[v]); P=P-{v}
    bk(0,set(P)); return best[0]
cache={}
log=open(logf,'a')
def F(E,x):
    key=(tuple(sorted(E)),x)
    if key in cache: return cache[key]
    if not E: cache[key]=F1[x]&X0; return cache[key]
    fn=f'{L}/runs/drv_{os.getpid()}.set'
    with open(fn,'w') as f: f.write('\n'.join(map(str,base+sorted(E)))+'\n')
    t=time.time()
    out=subprocess.run(['nice','-n','15',f'{L}/src/dimA2','fallowed',str(k),fn,str(x),str(LO),str(AW)],capture_output=True,text=True).stdout
    m=re.match(r'x=(\d+) F:([\d ]*)\(',out)
    res=set(map(int,m.group(2).split()))&X0
    cache[key]=res
    print(f'F(E={sorted(E)}, x={x}) -> {sorted(res)}  [{time.time()-t:.0f}s]',file=log,flush=True)
    return res
best=[[]]
def node(E,C):
    if len(E)>len(best[0]):
        best[0]=E[:]; print(f'NEW BEST size {len(E)}: E={sorted(E)}  total {len(base)+len(E)}',file=log,flush=True)
    C=set(C)
    while C:
        if len(E)+maxclique(C)<=len(best[0]): return
        x=max(C,key=lambda v:(len(adj[v]&C),-v))
        Fx=F(E,x)
        node(E+[x],C&Fx-{x})
        C.discard(x)
node([],X0)
print('DONE best',sorted(best[0]),'size',len(base)+len(best[0]),file=log,flush=True)
