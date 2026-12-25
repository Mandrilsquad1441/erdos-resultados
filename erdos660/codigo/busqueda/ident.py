import numpy as np, sys
from fractions import Fraction as Fr
import fixs, grid2 as g
def refine(C,th):
    th=np.array(th,float)
    v=C.cv(th); o=np.argsort(v); vs=v[o]
    eqs=[(o[i],o[i+1]) for i in range(len(vs)-1) if abs(vs[i+1]-vs[i])<1e-6*vs[-1]]
    for _ in range(30):
        v=C.cv(th); F=np.array([v[i]-v[j] for i,j in eqs])
        J=np.zeros((len(eqs),len(th))); h=1e-8
        for q in range(len(th)):
            t2=th.copy(); t2[q]+=h; v2=C.cv(t2); J[:,q]=(np.array([v2[i]-v2[j] for i,j in eqs])-F)/h
        dx=np.linalg.lstsq(J,-F,rcond=None)[0]; th=th+dx
        if np.max(np.abs(dx))<1e-16: break
    return th, len(eqs)
def q5ident(x,maxden=60):
    s5=5**.5; best=None
    for den in range(1,maxden+1):
        for b in range(-40*den,40*den+1):
            a=round((x-b*s5/den)*den)
            err=abs(a/den+b*s5/den-x)
            if err<1e-11 and (best is None or err<best[0]): best=(err,Fr(a,den),Fr(b,den))
        if best: return best
    return best
if __name__=='__main__':
    spec=sys.argv[1]; th=[float(t) for t in sys.argv[2].split(',')]
    C=fixs.make(spec)
    th,ne=refine(C,th)
    print('refined',th.tolist(),'eqs',ne,'count',g.count(C.cv(th)))
    # report squared radius of each component relative to comp0 radius 1
    for i,(c,(t,s)) in enumerate(zip(C.comps,C.split(th))):
        print(i,c,'s=',repr(s),'s^2=',repr(s*s),'Q5 ident of s^2:',q5ident(s*s))
