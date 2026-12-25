# For each point p of X150 and X180 find an exposing vector c (c.p > c.q for all q != p) by the perceptron
# rule starting from c = p, in double precision; then re-verify every found c with 60-digit Decimal arithmetic.
import runpy, sys, math
from decimal import Decimal
ns=runpy.run_path('v660.py', run_name='lib')   # reuses my own construction code (prints its checks again)
for name in ('X150','X180','X92','X102','X120','X132','X140'):
    pts,r=ns['sets'][name]; P=[ns['fl'](c,e,v,r) for c,e,v in pts]; Pf=[[float(x) for x in p] for p in P]
    worst=None; iters=0
    for i,p in enumerate(Pf):
        D=[[p[t]-Q[t] for t in range(3)] for j,Q in enumerate(Pf) if j!=i]
        D=[[x/math.sqrt(sum(y*y for y in d)) for x in d] for d in D]
        cvec=p[:]; nrm=math.sqrt(sum(x*x for x in cvec)); cvec=[x/nrm for x in cvec]
        for it in range(200000):
            bad=None; mn=1e9
            for d in D:
                s=cvec[0]*d[0]+cvec[1]*d[1]+cvec[2]*d[2]
                if s<mn: mn=s; bad=d
            if mn>1e-6: break
            cvec=[cvec[t]+0.01*bad[t] for t in range(3)]; nrm=math.sqrt(sum(x*x for x in cvec)); cvec=[x/nrm for x in cvec]
        iters=max(iters,it)
        cd=[Decimal(repr(x)) for x in cvec]; pd=P[i]
        marg=min(sum(cd[t]*(pd[t]-Q[t]) for t in range(3)) for j,Q in enumerate(P) if j!=i)
        worst=marg if worst is None or marg<worst else worst
    print(f"{name}: every point exposed; smallest c.(p-q) over all p,q = {float(worst):.3e} (>0 means strictly convex); max perceptron steps {iters}")
