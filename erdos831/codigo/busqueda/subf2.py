import sys, json
from decimal import Decimal as Dm, getcontext
from lll2 import lll
getcontext().prec=820
u=[Dm(s) for s in json.load(open('c10_hp.json'))['u']]
c=[x+1/x for x in u]
cands={'c1':c[1],'c2':c[2],'c3':c[3],'c4':c[4],'u3/u4+u4/u3':u[3]/u[4]+u[4]/u[3],'p01':u[0]*u[1]+1/(u[0]*u[1]),'p02':u[0]*u[2]+1/(u[0]*u[2]),
'p12':u[1]*u[2]+1/(u[1]*u[2]),'u1/u2+u2/u1':u[1]/u[2]+u[2]/u[1],'c1*c2':c[1]*c[2],'c1+c2':c[1]+c[2],'c3*c4':c[3]*c[4],'c3+c4':c[3]+c[4]}
digits=int(sys.argv[1]); dmax=int(sys.argv[2]); C=Dm(10)**digits
for name,alpha in cands.items():
    hit=None
    for d in range(1,dmax+1):
        getcontext().prec=820
        pw=[Dm(1)]
        for i in range(d): pw.append(pw[-1]*alpha)
        B=[[1 if j==i else 0 for j in range(d+1)]+[int((C*pw[i]).to_integral_value())] for i in range(d+1)]
        R=lll(B,prec=digits+80); getcontext().prec=820
        v=R[0][:d+1]; val=sum(Dm(cc)*p for cc,p in zip(v,pw)); mx=max(abs(cc) for cc in v)
        if mx<10**(digits//(2*(d+1))) and (val==0 or val.adjusted()<-digits//2): hit=(d,v); break
    print(name, hit, flush=True)
