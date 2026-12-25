import sys, numpy as np, itertools
from filt import g6dec
seed=int(sys.argv[3]) if len(sys.argv)>3 else 1
rng=np.random.default_rng(seed)
C=0.04
def resid(P,I,J,NI,NJ):
    D=P[I]-P[J]; r=(D*D).sum(1)-1
    DN=P[NI]-P[NJ]; dn=(DN*DN).sum(1); s=np.where(dn<C, C-dn, 0.0)
    return D,r,DN,s
def try_realize(n,E,dim=3,tries=200,iters=400):
    m=len(E)
    I=np.array([a for a,b in E]); J=np.array([b for a,b in E])
    NE=[(a,b) for a,b in itertools.combinations(range(n),2) if (a,b) not in set(E)]
    NI=np.array([a for a,b in NE],dtype=int); NJ=np.array([b for a,b in NE],dtype=int)
    best=1e9
    for t in range(tries):
        P=rng.normal(size=(n,dim))*0.7
        lam=1e-2
        for it in range(iters):
            D,r,DN,s=resid(P,I,J,NI,NJ)
            f=(r*r).sum()+(s*s).sum()
            if f<1e-26: break
            Jm=np.zeros((m+len(NE),n*dim))
            for k in range(m):
                Jm[k,I[k]*dim:(I[k]+1)*dim]=2*D[k]; Jm[k,J[k]*dim:(J[k]+1)*dim]=-2*D[k]
            for k in range(len(NE)):
                if s[k]>0:
                    Jm[m+k,NI[k]*dim:(NI[k]+1)*dim]=-2*DN[k]; Jm[m+k,NJ[k]*dim:(NJ[k]+1)*dim]=2*DN[k]
            R=np.concatenate([r,s])
            A=Jm.T@Jm+lam*np.eye(n*dim); g=Jm.T@R
            try: step=np.linalg.solve(A,g)
            except np.linalg.LinAlgError: lam*=10; continue
            Pn=P-step.reshape(n,dim)
            _,rn,_,sn=resid(Pn,I,J,NI,NJ)
            if (rn*rn).sum()+(sn*sn).sum()<f: P=Pn; lam=max(lam*0.3,1e-12)
            else: lam=min(lam*10,1e8)
        D,r,DN,s=resid(P,I,J,NI,NJ)
        f=np.sqrt((r*r).sum()+(s*s).sum())
        if f<1e-11: return f,P
        best=min(best,f)
    return best,None
if __name__=='__main__':
    fn=sys.argv[1]; tries=int(sys.argv[2])
    for line in open(fn):
        n,adj=g6dec(line)
        E=[(a,b) for a,b in itertools.combinations(range(n),2) if adj[a][b]]
        f,P=try_realize(n,E,tries=tries)
        if P is not None:
            md=min(np.linalg.norm(P[a]-P[b]) for a,b in itertools.combinations(range(n),2))
            print(line.strip(),'REAL','%.2e'%f,'mind %.3f'%md,flush=True)
        else: print(line.strip(),'fail','%.2e'%f,flush=True)
