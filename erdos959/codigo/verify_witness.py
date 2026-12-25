# Independent check of a witness file (exact coordinates in Q(sqrt3)); does not import the other programs.
# usage: verify_witness.py file.json ...
import sys, json, math
from fractions import Fraction
from collections import Counter
def sq(p,q):
    # p,q = (ax,bx,ay,by): x = ax+bx*sqrt3 ; returns (A,B) with |p-q|^2 = A + B*sqrt3
    dax=p[0]-q[0]; dbx=p[1]-q[1]; day=p[2]-q[2]; dby=p[3]-q[3]
    return (dax*dax+3*dbx*dbx+day*day+3*dby*dby, 2*dax*dbx+2*day*dby)
for fn in sys.argv[1:]:
    d=json.load(open(fn)); pts=[tuple(Fraction(t) for t in p) for p in d["points"]]; n=len(pts)
    cnt=Counter(); fl=[]
    for i in range(n):
        for j in range(i+1,n):
            k=sq(pts[i],pts[j]); cnt[k]+=1
            fl.append(math.sqrt(float(k[0])+float(k[1])*math.sqrt(3)))
    assert (0,0) not in cnt, "coincident points"
    assert len(cnt)>=2
    prof=sorted(cnt.values(),reverse=True)
    top=[k for k,v in cnt.items() if v==prof[0]]
    # float cross-check: cluster rounded distances
    fc=Counter(round(x,9) for x in fl); fprof=sorted(fc.values(),reverse=True)
    one=cnt.get((Fraction(1),Fraction(0)),0)
    print("%s: n=%d pairs=%d distinct=%d  f(d1)=%d (d1^2=%s+%s*sqrt3, unit pairs=%d)  f(d2)=%d  gap=%d  float-profile-agrees=%s"%(
        fn.split('/')[-1],n,len(fl),len(cnt),prof[0],top[0][0],top[0][1],one,prof[1],prof[0]-prof[1],fprof==prof))
