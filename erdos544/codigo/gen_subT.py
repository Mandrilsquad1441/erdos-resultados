#!/usr/bin/env python3
"""CNF: non-additive replacement gadget X -> Y where Y = B - D is an induced subgraph of a fixed
triangle-free base graph B (circulant), with |D| <= dmax (D is a variable set).
Same conditions as gen_gadget.py (T1),(T2),(A); (A) is encoded by hitting all independent
(beta+1)-sets of B with D u Phi(F).  Phi(S) subset of B - D.
usage: gen_sub.py r 'u-v,...' t circ:n:d1,d2,.. dmax [fix0]"""
import sys, itertools, json
r=int(sys.argv[1]); X=[tuple(map(int,e.split('-'))) for e in sys.argv[2].split(',') if e]
t=int(sys.argv[3]); spec=sys.argv[4]; dmax=int(sys.argv[5]); fix0="fix0" in sys.argv[6:]
_,nn,ds=spec.split(":"); n=int(nn); Ds=[int(z) for z in ds.split(",")]
adj=[0]*n
for i in range(n):
    for d in Ds: adj[i]|=1<<((i+d)%n); adj[i]|=1<<((i-d)%n)
xadj=[0]*r
for u,v in X: xadj[u]|=1<<v; xadj[v]|=1<<u
def indep_x(s): return all(not(s>>v&1) or not(xadj[v]&s) for v in range(r))
traces=[s for s in range(1,1<<r) if indep_x(s)]
TR=[a for a in sys.argv[6:] if a.startswith("traces=")]
if TR:
    allowed=[int(z) for z in TR[0][7:].split(",")]
    assert all(z in traces for z in allowed)
    traces=allowed
def alphaX(mask):
    if mask==0: return 0
    v=(mask&-mask).bit_length()-1; rr=mask&~(1<<v)
    return max(alphaX(rr),1+alphaX(rr&~xadj[v]))
FX=(1<<r)-1
fams=[((),alphaX(FX)+t)]
for U in range(1,1<<r):
    ts=[i for i,s in enumerate(traces) if s&~U==0]
    covers=set()
    def rec(k,chosen,cov):
        if cov==U: covers.add(tuple(chosen)); return
        if k==len(ts): return
        rec(k+1,chosen,cov)
        s=traces[ts[k]]
        if s&~cov: rec(k+1,chosen+[ts[k]],cov|s)
    rec(0,[],0)
    covers=list(covers)
    mins=[c for c in covers if not any(set(d)<set(c) for d in covers)]
    for c in mins: fams.append((c,alphaX(FX&~U)+t))
need=sorted(set(b+1 for _,b in fams))
ind={k:[] for k in need}
mx=max(need)
def rec2(cand,cur,sz):
    if sz in ind: ind[sz].append(cur)
    if sz==mx: return
    while cand:
        v=(cand&-cand).bit_length()-1; cand&=cand-1
        rec2(cand&~adj[v],cur|(1<<v),sz+1)
rec2((1<<n)-1,0,0)
nv=0
def newv():
    global nv; nv+=1; return nv
Dv=[newv() for v in range(n)]
Xv=[[newv() for v in range(n)] for S in traces]
cl=[]
if fix0: cl.append([Dv[0]])
for i in range(len(traces)):
    for v in range(n):
        cl.append([-Xv[i][v],-Dv[v]])
        for u in range(v+1,n):
            if adj[v]>>u&1: cl.append([-Xv[i][v],-Xv[i][u]])
for i,j in itertools.combinations(range(len(traces)),2):
    if traces[i]&traces[j]==0:
        for v in range(n): cl.append([-Xv[i][v],-Xv[j][v]])
# at most dmax of Dv true: sequential counter
s=[[newv() for j in range(dmax)] for i in range(n)]
for i in range(n):
    cl.append([-Dv[i],s[i][0]])
    if i>0:
        for j in range(dmax): cl.append([-s[i-1][j],s[i][j]])
        for j in range(1,dmax): cl.append([-Dv[i],-s[i-1][j-1],s[i][j]])
        cl.append([-Dv[i],-s[i-1][dmax-1]])
for j in range(1,dmax): cl.append([-s[0][j]])
cnt=0
for fam,b in fams:
    for I in ind.get(b+1,[]):
        vs=[v for v in range(n) if I>>v&1]
        cl.append([Dv[v] for v in vs]+[Xv[i][v] for v in vs for i in fam]); cnt+=1
print("p cnf %d %d"%(nv,len(cl)))
for c in cl: print(" ".join(map(str,c))+" 0")
sys.stderr.write("traces=%d families=%d need=%s indcounts=%s alpha-clauses=%d total=%d\n"%(len(traces),len(fams),need,[len(ind[k]) for k in need],cnt,len(cl)))
json.dump({"r":r,"X":X,"t":t,"n":n,"Ds":Ds,"traces":traces,"Dv":Dv,"Xv":Xv},open("sub_map.json","w"))
