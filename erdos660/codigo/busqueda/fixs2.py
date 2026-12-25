import numpy as np, sys, time
import grid2b as g
from cvx import convex_position
# component spec: 'mir@0.6263944' fixes the shape angle(s); 'gen@a,b'
def make(spec):
    comps=[];fixed=[]
    for c in spec.split('+'):
        if '@' in c:
            nm,vals=c.split('@'); vals=[float(x) for x in vals.split('*')[0].split(',')]
            G,ns,f=g.TYPES[nm]
            key=c
            g.TYPES[key]=g.TYPES[key.split('*')[0]] if False else None
            g.TYPES[key]=(G,0,(lambda f,vals: (lambda t: f(vals)))(f,vals))
            comps.append(key)
        else:
            if '*' in c: g.TYPES[c]=g.TYPES[c.split('*')[0]]
            comps.append(c)
    return g.Config(comps)
def scan1(C,N=3000):
    (a,b),=C.ranges
    ts=np.linspace(a,b,N)
    F=np.array([C.cv(np.array([t])) for t in ts])
    roots=[]
    k=C.k
    for i in range(k):
        D=F[:,i:i+1]-F[:,i+1:]
        s=np.sign(D); idx=np.argwhere(s[:-1]*s[1:]<=0)
        for r,jj in idx:
            j=i+1+jj
            lo,hi=ts[r],ts[r+1]
            flo=F[r,i]-F[r,j]
            for _ in range(55):
                m=(lo+hi)/2; v=C.cv(np.array([m])); fm=v[i]-v[j]
                if np.sign(fm)==np.sign(flo): lo=m; flo=fm
                else: hi=m
            roots.append((lo+hi)/2)
    roots=np.unique(np.round(roots,9))
    res=[]
    for r in roots:
        th=np.array([r])
        if not g.valid(C,th): continue
        res.append((g.count(C.cv(th)),r))
    res.sort()
    out=[]
    for s,r in res:
        if len(out)>=5: break
        if convex_position(C.points(np.array([r])))[0]: out.append((s,r))
    return out
if __name__=='__main__':
    for spec in sys.argv[1:]:
        t0=time.time(); C=make(spec)
        if C.np_==1: r=scan1(C)
        elif C.np_==2: r=g.grid2(C)
        else: r='params=%d'%C.np_
        print(spec,'n=',C.n,'generic',C.k,'best',r,'%.0fs'%(time.time()-t0),flush=True)
