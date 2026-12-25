import sys, json
from decimal import Decimal as Dm, getcontext
from fractions import Fraction as Fr
from lll2 import lll
getcontext().prec=820
u=[Dm(s) for s in json.load(open(sys.argv[1]))['u']]
c=[x+1/x for x in u]; d=[x-1/x for x in u]
z=c[0]**2
digits=400; C=Dm(10)**digits
def express(alpha):
    getcontext().prec=820
    vec=[Dm(1),z,z*z,alpha]
    B=[[1 if j==i else 0 for j in range(4)]+[int((C*vec[i]).to_integral_value())] for i in range(4)]
    R=lll(B,prec=digits+80); getcontext().prec=820
    for r in R:
        v=r[:4]
        if v[3]!=0:
            val=sum(Dm(cc)*p for cc,p in zip(v,vec))
            if val==0 or val.adjusted()< -digits//2:
                return [Fr(-v[0],v[3]),Fr(-v[1],v[3]),Fr(-v[2],v[3])]
    return None
out={}
for i in range(len(u)):
    f=express(c[i]/c[0]); g=express(d[i]/d[0])
    print(i,'f=',f,'g=',g); out[i]=(f,g)
json.dump({str(k):[[str(x) for x in v[0]],[str(x) for x in v[1]]] for k,v in out.items()},open(sys.argv[2],'w'))
