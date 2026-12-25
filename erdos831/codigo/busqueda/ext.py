# Extend a hyperbola configuration x (log u) by one new parameter y chosen to create a coincidence.
import sys, math, itertools
import numpy as np
x=[float(v) for v in sys.argv[2:]]; m=len(x); M=m+1
mode=sys.argv[1]
def phi(z): return np.logaddexp(z/2,-z/2)
types=[t for t in itertools.combinations_with_replacement(range(M),3) if max(t.count(i) for i in t)<=2]
def V(xx,t): a,b,c=t; return phi(xx[a]+xx[b])+phi(xx[a]+xx[c])+phi(xx[b]+xx[c])
ys=np.linspace(-6,6,24001)
XX=[np.full_like(ys,v) for v in x]+[ys]
vals={t:V(XX,t) for t in types}
new=[t for t in types if m in t]
quads=[q for q in itertools.combinations_with_replacement(range(M),4) if max(q.count(i) for i in q)<=2]
def classes(xx,mult):
    vv=sorted(float(V(xx,t)) for t in types if all(t.count(i)<=mult[i] for i in t))
    n=1
    for i in range(1,len(vv)):
        if vv[i]-vv[i-1]>1e-9: n+=1
    return n
def admissible(xx):
    if min(abs(xx[i]-xx[j]) for i in range(M) for j in range(i+1,M))<1e-3: return False
    return min(abs(sum(xx[i] for i in q)) for q in quads)>1e-3
res=[]
seen=set()
for t1 in new:
    for t2 in types:
        if t2==t1 or (t2 in new and t2<t1): continue
        g=vals[t1]-vals[t2]
        idx=np.where(np.sign(g[:-1])*np.sign(g[1:])<0)[0]
        for i in idx:
            lo,hi=ys[i],ys[i+1]
            f=lambda y: float(V(x+[y],t1)-V(x+[y],t2))
            flo=f(lo)
            for _ in range(80):
                mid=(lo+hi)/2; fm=f(mid)
                if (fm<0)==(flo<0): lo,flo=mid,fm
                else: hi=mid
            y=(lo+hi)/2; xx=x+[y]
            key=round(y,9)
            if key in seen or not admissible(xx): continue
            seen.add(key)
            full=classes(xx,[2]*M)
            dels=[classes(xx,[2]*k+[1]+[2]*(M-k-1)) for k in range(M)]
            mg=min(min(abs(xx[i]-xx[j]) for i in range(M) for j in range(i+1,M)), min(abs(sum(xx[i] for i in q)) for q in quads))
            vv=sorted(float(V(xx,t)) for t in types); gaps=[vv[i]-vv[i-1] for i in range(1,len(vv)) if vv[i]-vv[i-1]>1e-9]
            mg=min(mg,min(gaps))
            res.append((full,min(dels),-mg,y,t1,t2,dels))
YM=float(__import__("os").environ.get("YMAX","9")); res=[r for r in res if abs(r[2])<=YM]; res.sort()
for r in res[:6]: print("n=%d: %d   n=%d (delete one point): %d  margin=%.4f  y=%.15f  eq %s~%s  dels=%s"%(2*M,r[0],2*M-1,r[1],-r[2],r[3],r[4],r[5],r[6]))
