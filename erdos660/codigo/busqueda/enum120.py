import numpy as np, itertools, time, sys
from grp import *
G=Ih()
phi=(1+5**.5)/2
K=int(sys.argv[1]) if len(sys.argv)>1 else 2
vals=sorted(set([a+b*phi for a in range(-K,K+1) for b in range(-K,K+1)]))
vals=[v for v in vals if v>=0]
best={}
seen=set()
t0=time.time()
cnt=0
for x in vals:
  for y in vals:
    for z in vals:
      p=np.array([x,y,z])
      if p@p<1e-9: continue
      P=G@(p/np.linalg.norm(p))
      # canonical key of orbit: sorted rounded
      _,ix=np.unique(np.round(P,6),axis=0,return_index=True); U=P[np.sort(ix)]
      n=len(U)
      R=np.round(U,6); kk=tuple(R[np.lexsort(R.T)][-1])
      if (n,kk) in seen: continue
      seen.add((n,kk)); cnt+=1
      d=((U[:,None,:]-U[None,:,:])**2).sum(-1)[np.triu_indices(n,1)]
      d=np.sort(d); s=1+int(np.sum(np.diff(d)>1e-9))
      if s< best.get(n,(10**9,))[0]: best[n]=(s,(x,y,z))
      elif s==best[n][0] and len(best[n])<8: best[n]=best[n]+((x,y,z),)
print('orbits',cnt,'time',time.time()-t0)
for n in sorted(best): print(n,best[n][0],[tuple(round(c,6) for c in q) for q in best[n][1:]])
