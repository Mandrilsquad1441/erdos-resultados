# Independent numerical sanity check (not a proof): for each feasible graph "F g6 e m", look for real
# unit-distance embeddings by Gauss-Newton from random starts, keep those whose unit graph is exactly G,
# and compare the observed largest multiplicity s of a non-unit distance with the proven bound m(G): must be s >= m.
import sys, numpy as np, itertools
def dec(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+=[(v>>k)&1 for k in range(5,-1,-1)]
    E=[]; t=0
    for j in range(1,n):
        for i in range(j):
            if bits[t]: E.append((i,j))
            t+=1
    return n,E
rng=np.random.default_rng(12345)
def solve(n,E,tries):
    I=np.array([a for a,b in E]); J=np.array([b for a,b in E]); best=None; found=0
    for _ in range(tries):
        p=rng.normal(size=(n,2))*1.2
        ok=False
        for it in range(200):
            d=p[I]-p[J]; r=(d*d).sum(1)-1
            if np.abs(r).max()<1e-13: ok=True; break
            Jm=np.zeros((len(E),2*n))
            k=np.arange(len(E))
            Jm[k,2*I]=2*d[:,0]; Jm[k,2*I+1]=2*d[:,1]; Jm[k,2*J]=-2*d[:,0]; Jm[k,2*J+1]=-2*d[:,1]
            step=np.linalg.lstsq(Jm,-r,rcond=None)[0]
            nrm=np.abs(step).max()
            if nrm>0.5: step*=0.5/nrm
            p=p+step.reshape(n,2)
        if not ok: continue
        D=np.sqrt(((p[:,None,:]-p[None,:,:])**2).sum(2))
        iu=np.triu_indices(n,1); dv=D[iu]
        if dv.min()<1e-4: continue
        if (np.abs(dv-1)<1e-7).sum()!=len(E): continue     # unit graph must be exactly G
        found+=1
        nu=np.sort(dv[np.abs(dv-1)>=1e-7])
        # multiplicities with tolerance
        s=1; run=1
        for x,y in zip(nu,nu[1:]):
            run=run+1 if y-x<1e-7 else 1
            s=max(s,run)
        if best is None or s<best: best=s
    return found,best
tries=int(sys.argv[1]); emin=int(sys.argv[2]) if len(sys.argv)>2 else 0
tot=real=viol=eq=0
for line in sys.stdin:
    t=line.split()
    if len(t)!=4 or t[0]!="F" or int(t[2])<emin: continue
    n,E=dec(t[1]); m=int(t[3]); tot+=1
    found,s=solve(n,E,tries)
    if found:
        real+=1
        if s<m: viol+=1; print("VIOLATION",t[1],"m",m,"s",s)
        if s==m: eq+=1
print("graphs",tot,"with an exact embedding found",real,"violations s<m:",viol,"cases s==m:",eq)
