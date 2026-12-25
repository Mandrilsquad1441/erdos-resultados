import numpy as np, sys
from grp import *
G=Ih(); O=Oh()
def classes(X):
    n=len(X); iu=np.triu_indices(n,1)
    return iu
def dvec(X,iu):
    d=((X[:,None,:]-X[None,:,:])**2).sum(-1)
    return d[iu]
def count(v,tol=1e-8):
    v=np.sort(v); return 1+int(np.sum(np.diff(v)>tol*max(1.0,v[-1])))
def scan(fam, t0, t1, N=4000, label=''):
    # fam(t) -> X with consistent ordering
    ts=np.linspace(t0,t1,N)
    X=fam(ts[N//3]+1e-3); iu=np.triu_indices(len(X),1)
    # generic classes: group pair indices by value at two random t
    ta=t0+(t1-t0)*0.3141; tb=t0+(t1-t0)*0.7182
    va=dvec(fam(ta),iu); vb=dvec(fam(tb),iu)
    key=np.round(va,6)*1e3+np.round(vb,6)
    _,rep,inv=np.unique(np.round(va,6)+1j*np.round(vb,6),return_index=True,return_inverse=True)
    reps=rep  # representative pair index per class
    k=len(reps)
    F=np.array([dvec(fam(t),iu)[reps] for t in ts])  # N x k
    roots=[]
    for i in range(k):
        for j in range(i+1,k):
            g=F[:,i]-F[:,j]
            sc=np.where(np.sign(g[:-1])*np.sign(g[1:])<=0)[0]
            for s in sc:
                a,b=ts[s],ts[s+1]
                ga=g[s]
                for _ in range(60):
                    m=(a+b)/2; vm=dvec(fam(m),iu)[reps]; gm=vm[i]-vm[j]
                    if np.sign(gm)==np.sign(ga): a=m; ga=gm
                    else: b=m
                roots.append((a+b)/2)
    roots=np.unique(np.round(roots,10))
    res=[]
    for r in roots:
        X=fam(r)
        # check distinct points
        v=dvec(X,iu)
        if v.min()<1e-6: continue
        c=count(v)
        res.append((c,r,convex_ok(X)))
    res.sort()
    print(label,'n=',len(X),'generic classes',k,'best:',res[:6])
    return res
if __name__=='__main__':
    # I_h mirror orbit
    def fam(t): 
        P=G@np.array([0.0,t,1.0]); return P
    # ordering consistent: G fixed order, but orbit duplicates -> use stabilizer-free dedupe by fixed index set
    X=fam(0.37); _,idx=np.unique(np.round(X,7),axis=0,return_index=True); idx=np.sort(idx)
    scan(lambda t: (G@np.array([0.0,t,1.0]))[idx], -4,4,label='Ih mirror (0,t,1)')
    X=O@np.array([0.37,0.37,1.0]); _,idx2=np.unique(np.round(X,7),axis=0,return_index=True); idx2=np.sort(idx2)
    scan(lambda t: (O@np.array([t,t,1.0]))[idx2], -3,3,label='Oh (t,t,1)')
    X=O@np.array([0.0,0.37,1.0]); _,idx3=np.unique(np.round(X,7),axis=0,return_index=True); idx3=np.sort(idx3)
    scan(lambda t: (O@np.array([0,t,1.0]))[idx3], -3,3,label='Oh (0,t,1)')
