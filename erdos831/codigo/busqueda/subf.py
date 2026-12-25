import sys, json
from decimal import Decimal as Dm, getcontext
from lll2 import lll
getcontext().prec=820
u=[Dm(s) for s in json.load(open('c10_hp.json'))['u']]
def R4(a,b,c): return (u[a]*u[b]+1)*(u[a]*u[c]+1)*(u[b]*u[c]+1)/(u[a]*u[b]*u[c])
cands={'u0^2':u[0]**2,'u3+u4':u[3]+u[4],'u1*u2':u[1]*u[2],'u1+u2':u[1]+u[2],'R001':R4(0,0,1),'R003':R4(0,0,3),'R002':R4(0,0,2),'R023':R4(0,2,3),'R013':R4(0,1,3),
 'u0+1/u0':u[0]+1/u[0],'u1':u[1],'u2':u[2],'u3':u[3],'u4':u[4]}
digits=200; C=Dm(10)**digits
for name,alpha in cands.items():
    hit=None
    for d in range(1,9):
        getcontext().prec=820
        pw=[Dm(1)]
        for i in range(d): pw.append(pw[-1]*alpha)
        B=[[1 if j==i else 0 for j in range(d+1)]+[int((C*pw[i]).to_integral_value())] for i in range(d+1)]
        R=lll(B,prec=digits+80); getcontext().prec=820
        v=R[0][:d+1]; val=sum(Dm(c)*p for c,p in zip(v,pw)); mx=max(abs(c) for c in v)
        if mx<10**(digits//(2*(d+1))) and (val==0 or val.adjusted()<-digits//2): hit=(d,v); break
    print(name, hit, flush=True)
