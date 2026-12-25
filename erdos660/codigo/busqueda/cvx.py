import numpy as np
def min_norm_point(P, tol=1e-12, maxit=500):
    # Wolfe's algorithm: min-norm point of conv(rows of P)
    n=len(P)
    i0=int(np.argmin((P*P).sum(1)))
    S=[i0]; lam=np.array([1.0]); x=P[i0].copy()
    for it in range(maxit):
        # major cycle
        g=P@x
        j=int(np.argmin(g))
        if x@x - g[j] <= tol*max(1.0,np.max((P*P).sum(1))) or j in S:
            return x
        S.append(j); lam=np.append(lam,0.0)
        while True:
            # minor cycle: affine min-norm point of S
            Q=P[S]; m=len(S)
            A=np.zeros((m+1,m+1)); A[:m,:m]=Q@Q.T; A[:m,m]=1; A[m,:m]=1
            b=np.zeros(m+1); b[m]=1
            try: sol=np.linalg.solve(A,b)
            except np.linalg.LinAlgError:
                sol=np.linalg.lstsq(A,b,rcond=None)[0]
            mu=sol[:m]
            if np.all(mu>1e-14):
                lam=mu; x=mu@Q; break
            # line search
            mask=mu<=1e-14
            th=np.min([lam[k]/(lam[k]-mu[k]) for k in range(m) if mu[k]<=1e-14 and lam[k]-mu[k]>0] or [0.0])
            lam=lam+th*(mu-lam)
            keep=lam>1e-14
            S=[S[k] for k in range(m) if keep[k]]; lam=lam[keep]; lam=lam/lam.sum()
            x=lam@P[S]
    return x
def is_vertex(X,i):
    p=X[i]; U=np.delete(X,i,axis=0)-p
    U=U/np.linalg.norm(U,axis=1)[:,None]
    m=min_norm_point(U)
    c=-m
    if np.linalg.norm(m)<1e-9: return False,None
    marg=np.max(U@c)
    return marg< -1e-10, c
def convex_position(X):
    cs=[]
    for i in range(len(X)):
        ok,c=is_vertex(X,i)
        if not ok: return False,None
        cs.append(c)
    return True,np.array(cs)
if __name__=='__main__':
    rng=np.random.default_rng(0)
    X=rng.normal(size=(30,3)); X/=np.linalg.norm(X,axis=1)[:,None]
    print(convex_position(X)[0])
    Y=np.vstack([X,[[0,0,0]]]); print(convex_position(Y)[0])
    Z=np.vstack([X,0.99*X[:1]]); print(convex_position(Z)[0])
    W=np.vstack([X,1.01*X[:1]]); print(convex_position(W)[0])
