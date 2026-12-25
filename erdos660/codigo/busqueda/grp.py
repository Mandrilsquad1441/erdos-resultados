import numpy as np, itertools
phi=(1+5**0.5)/2
def close_group(gens):
    G=[np.eye(3)]
    keys={tuple(np.round(np.eye(3),8).ravel())}
    frontier=[np.eye(3)]
    while frontier:
        nf=[]
        for A in frontier:
            for g in gens:
                B=g@A
                k=tuple(np.round(B,8).ravel())
                if k not in keys:
                    keys.add(k); G.append(B); nf.append(B)
        frontier=nf
    return np.array(G)
def Ih():
    P=np.array([[0,1,0],[0,0,1],[1,0,0]],float)
    S=np.diag([-1,1,1]).astype(float)
    h=0.5*np.array([[1,-phi,1/phi],[phi,1/phi,-1],[1/phi,1,phi]])
    return close_group([P,S,h])
def Oh():
    gens=[np.array([[0,1,0],[0,0,1],[1,0,0]],float),np.diag([-1,1,1]).astype(float),np.array([[0,1,0],[1,0,0],[0,0,1]],float)]
    return close_group(gens)
def orbit(G,p):
    pts=G@np.asarray(p,float)
    out=[];keys=set()
    for q in pts:
        k=tuple(np.round(q,7))
        if k not in keys: keys.add(k); out.append(q)
    return np.array(out)
def ndist(X,tol=1e-7):
    d=((X[:,None,:]-X[None,:,:])**2).sum(-1)
    iu=np.triu_indices(len(X),1)
    v=np.sort(d[iu])
    c=1+np.sum(np.diff(v)>tol*max(1,v[-1]))
    return c
def convex_ok(X,tol=1e-9):
    # sufficient check: each p exposed by direction p - centroid? use LP-free check: try direction p (centered)
    c=X.mean(0); Y=X-c
    for i,p in enumerate(Y):
        s=Y@p
        s[i]=-np.inf
        if not (p@p > s.max()+tol): return False
    return True
