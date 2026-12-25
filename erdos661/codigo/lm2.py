import numpy as np, sys, warnings
warnings.simplefilter("ignore")
n=int(sys.argv[1]); fn=sys.argv[2]; R=int(sys.argv[3]); k=int(sys.argv[4]) if len(sys.argv)>4 else 2
rng=np.random.default_rng(1)
mats=[]
for line in open(fn):
    w=line.split()
    if len(w)==n and all(len(x)==n for x in w): mats.append(np.array([[int(ch) for ch in x] for x in w]))
def solve(M):
    best=(1e9,None,None)
    for t in range(R):
        X=rng.normal(size=(2*n,2))*1.5; c=np.sort(rng.uniform(0.3,6,size=k)); c[-1]=1.0  # last fixed? no: fix c index 0 free..; fix c[k-1]=1
        lam=1e-2
        for it in range(200):
            diff=X[:n,None,:]-X[None,n:,:]; d2=(diff**2).sum(-1)
            res=(d2-c[M]).ravel(); loss=(res**2).sum()
            if loss<1e-26: break
            J=np.zeros((n*n,4*n+k-1))
            for i in range(n):
                for j in range(n):
                    row=i*n+j
                    J[row,2*i:2*i+2]=2*diff[i,j]; J[row,2*(n+j):2*(n+j)+2]=-2*diff[i,j]
                    if M[i,j]<k-1: J[row,4*n+M[i,j]]=-1
            H=J.T@J; g=J.T@res; ok=False
            while lam<1e9:
                step=np.linalg.solve(H+lam*np.eye(4*n+k-1),-g)
                Xn=X+step[:4*n].reshape(2*n,2); cn=c.copy(); cn[:k-1]+=step[4*n:]
                d2n=((Xn[:n,None,:]-Xn[None,n:,:])**2).sum(-1); ln=((d2n-cn[M])**2).sum()
                if ln<loss: X=Xn;c=cn;lam=max(lam/3,1e-12);ok=True;break
                lam*=4
            if not ok: break
        d2=((X[:n,None,:]-X[None,n:,:])**2).sum(-1); loss=((d2-c[M])**2).sum()
        if loss<best[0]: best=(loss,X.copy(),c.copy())
        if loss<1e-20:
            D=np.sqrt(((X[:,None,:]-X[None,:,:])**2).sum(-1))+np.eye(2*n)*9
            if D.min()>1e-3 and c.min()>1e-6 and len(set(np.round(c,6)))==k: return ("SOLVED",loss,X,c,D.min())
    return ("none",best[0],best[1],best[2],0)
for M in mats:
    st,loss,X,c,md=solve(M)
    print(' '.join(''.join(map(str,r)) for r in M), st, "loss=%.3e"%loss, "c=",np.round(c,6).tolist(), "mind=%.3g"%md)
    if st=="SOLVED": print("   A=",np.round(X[:n]-X[0],6).tolist()); print("   B=",np.round(X[n:]-X[0],6).tolist())
