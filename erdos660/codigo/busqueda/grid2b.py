import numpy as np, sys, time, itertools
from grp import *
from cvx import convex_position
GI=Ih(); GO=Oh()
def ang(t): return [0,np.sin(t),np.cos(t)]
TYPES={
 'ico':(GI,0,lambda t:[0,phi,1]),'dod':(GI,0,lambda t:[1,1,1]),'id':(GI,0,lambda t:[0,0,1]),
 'mir':(GI,1,lambda t:[0,np.sin(t[0]),np.cos(t[0])]),
 'gen':(GI,2,lambda t:[np.sin(t[0])*np.cos(t[1]),np.sin(t[0])*np.sin(t[1]),np.cos(t[0])]),
 'oct':(GO,0,lambda t:[0,0,1]),'cub':(GO,0,lambda t:[1,1,1]),'cuo':(GO,0,lambda t:[0,1,1]),
 'oxx':(GO,1,lambda t:[np.sin(t[0])/2**0.5,np.sin(t[0])/2**0.5,np.cos(t[0])]),
 'o0x':(GO,1,lambda t:[0,np.sin(t[0]),np.cos(t[0])]),
 'ogn':(GO,2,lambda t:[np.sin(t[0])*np.cos(t[1]),np.sin(t[0])*np.sin(t[1]),np.cos(t[0])]),
}
RANGES={'mir':[(0.0,np.pi/2)],'gen':[(0,np.pi/2),(0,np.pi/2)],'oxx':[(0,np.pi)],'o0x':[(0,np.pi/4)],'ogn':[(0,np.pi/2),(0,np.pi/4)]}
def nz(v): v=np.asarray(v,float); return v/np.linalg.norm(v)
class Config:
    def __init__(self,comps,seed=0):
        self.rng=np.random.default_rng(seed)
        self.comps=comps
        self.ranges=[]
        self.fs={}
        for i,c in enumerate(comps):
            if '*' in c: self.fs[i]=float(c.split('*')[1])
        for i,c in enumerate(comps):
            self.ranges+=RANGES.get(c,[])
            if i>0 and i not in self.fs: self.ranges.append((0.25,3.0))
        self.np_=len(self.ranges)
        th=self.rand_theta(); self.idx=[]
        for k,(c,(t,s)) in enumerate(zip(comps,self.split(th))):
            G,_,f=TYPES[c]; P=G@nz(f(t))
            _,ix=np.unique(np.round(P,7),axis=0,return_index=True); self.idx.append(np.sort(ix))
        X=self.points(th); self.n=len(X); self.iu=np.triu_indices(self.n,1)
        va=self.alld(th); vb=self.alld(self.rand_theta())
        _,rep=np.unique(np.round(va,7)+1j*np.round(vb,7),return_index=True)
        self.reps=(self.iu[0][rep],self.iu[1][rep]); self.k=len(rep)
    def rand_theta(self): return np.array([self.rng.uniform(a,b) for a,b in self.ranges])
    def split(self,th):
        out=[];p=0
        for i,c in enumerate(self.comps):
            ns=TYPES[c][1]; t=th[p:p+ns]; p+=ns
            if i in self.fs: s=self.fs[i]
            elif i>0: s=th[p]; p+=1
            else: s=1.0
            out.append((t,s))
        return out
    def points(self,th):
        return np.vstack([s*(TYPES[c][0]@nz(TYPES[c][2](t)))[self.idx[k]] for k,(c,(t,s)) in enumerate(zip(self.comps,self.split(th)))])
    def alld(self,th):
        X=self.points(th); return ((X[:,None,:]-X[None,:,:])**2).sum(-1)[self.iu]
    def cv(self,th):
        X=self.points(th); a,b=self.reps; return ((X[a]-X[b])**2).sum(-1)
def count(v,tol=1e-8):
    v=np.sort(v); return 1+int(np.sum(np.diff(v)>tol*max(1.0,v[-1])))
def newton(C,th,eqs,iters=50):
    for _ in range(iters):
        v=C.cv(th); F=np.array([v[i]-v[j] for i,j in eqs])
        if np.max(np.abs(F))<1e-14: break
        J=np.zeros((len(eqs),len(th))); h=1e-7
        for q in range(len(th)):
            t2=th.copy(); t2[q]+=h; v2=C.cv(t2); J[:,q]=(np.array([v2[i]-v2[j] for i,j in eqs])-F)/h
        dx=np.linalg.lstsq(J,-F,rcond=None)[0]; th=th+dx
        if np.max(np.abs(th))>20: return th,False
    v=C.cv(th); F=np.array([v[i]-v[j] for i,j in eqs])
    return th, np.max(np.abs(F))<1e-11
def valid(C,th):
    for (a,b),x in zip(C.ranges,th):
        if not (a-1e-9<=x<=b+1e-9): return False
    X=C.points(th); d=((X[:,None,:]-X[None,:,:])**2).sum(-1)[C.iu]
    return d.min()>1e-6*d.max()
def grid2(C,N=None,report=8):
    if N is None: N=160 if C.k<45 else 110
    assert C.np_==2
    (a0,b0),(a1,b1)=C.ranges
    g0=np.linspace(a0,b0,N); g1=np.linspace(a1,b1,N)
    V=np.zeros((N,N,C.k))
    for i,x in enumerate(g0):
        for j,y in enumerate(g1):
            V[i,j]=C.cv(np.array([x,y]))
    k=C.k
    from collections import defaultdict
    cellp=defaultdict(list)
    for i in range(k-1):
        D=V[:,:,i:i+1]-V[:,:,i+1:]
        S=np.sign(D).astype(np.int8)
        c00=S[:-1,:-1];c01=S[:-1,1:];c10=S[1:,:-1];c11=S[1:,1:]
        mn=np.minimum(np.minimum(c00,c01),np.minimum(c10,c11)); mx=np.maximum(np.maximum(c00,c01),np.maximum(c10,c11))
        for (a,b,jj) in np.argwhere((mn<0)&(mx>0)):
            cellp[(a,b)].append((i,i+1+jj))
        del D,S
    cells=[c for c,v in cellp.items() if len(v)>=2]
    sols={}
    for (i,j) in cells:
        pl=cellp[(i,j)]
        tried=0
        for u in range(len(pl)):
            for w in range(u+1,len(pl)):
                if tried>12: break
                tried+=1
                th0=np.array([(g0[i]+g0[i+1])/2,(g1[j]+g1[j+1])/2])
                th,ok=newton(C,th0,[pl[u],pl[w]])
                if ok and valid(C,th):
                    key=tuple(np.round(th,7))
                    if key not in sols:
                        sols[key]=count(C.cv(th))
    res=sorted((s,k) for k,s in sols.items())
    out=[]
    for s,th in res:
        if len(out)>=report: break
        X=C.points(np.array(th))
        if convex_position(X)[0]: out.append((s,th))
    return out
if __name__=='__main__':
    for a in sys.argv[1:]:
        t0=time.time()
        C=Config(a.split('+'))
        if C.np_!=2: print(a,'params',C.np_); continue
        r=grid2(C)
        print(a,'n=',C.n,'generic',C.k,'best',r[:5],'%.0fs'%(time.time()-t0),flush=True)
