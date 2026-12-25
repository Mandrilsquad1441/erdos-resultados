# High-precision Newton refinement of a hyperbola configuration (variables u_i = s_i^2).
# 4R^2(a,b,c) = (u_a u_b+1)(u_a u_c+1)(u_b u_c+1)/(u_a u_b u_c).  Equations: N1*D2 - N2*D1 = 0.
import sys, json
from decimal import Decimal as Dm, getcontext
getcontext().prec = int(sys.argv[2]) if len(sys.argv)>2 else 400
cfg=json.load(open(sys.argv[1]))
u=[Dm(repr(__import__('math').exp(v))) for v in cfg['x']]
eqs=[(tuple(a),tuple(b)) for a,b in cfg['eqs']]
use=cfg['use']  # indices of equations used for Newton (square system)
m=len(u)
def ND(u,t):
    a,b,c=t
    return (u[a]*u[b]+1)*(u[a]*u[c]+1)*(u[b]*u[c]+1), u[a]*u[b]*u[c]
def F(u,ids):
    out=[]
    for k in ids:
        n1,d1=ND(u,eqs[k][0]); n2,d2=ND(u,eqs[k][1]); out.append(n1*d2-n2*d1)
    return out
def solve(A,b):
    n=len(b); M=[row[:]+[b[i]] for i,row in enumerate(A)]
    for i in range(n):
        p=max(range(i,n),key=lambda k:abs(M[k][i])); M[i],M[p]=M[p],M[i]
        for k in range(n):
            if k!=i:
                f=M[k][i]/M[i][i]
                for j in range(i,n+1): M[k][j]-=f*M[i][j]
    return [M[i][n]/M[i][i] for i in range(n)]
h=Dm(10)**(-(getcontext().prec//2))
for it in range(30):
    f=F(u,use)
    nr=max(abs(v) for v in f)
    if nr < Dm(10)**(-(getcontext().prec-20)): break
    J=[[None]*m for _ in use]
    for j in range(m):
        up=u[:]; up[j]+=h; dn=u[:]; dn[j]-=h
        fp=F(up,use); fd=F(dn,use)
        for i in range(len(use)): J[i][j]=(fp[i]-fd[i])/(2*h)
    d=solve(J,f)
    u=[u[i]-d[i] for i in range(m)]
print("iterations",it)
res=F(u,range(len(eqs)))
for k,r in enumerate(res): print(k, eqs[k], abs(r).adjusted() if r!=0 else "exact0")
json.dump({'u':[str(v) for v in u]}, open(sys.argv[1].replace('.json','_hp.json'),'w'))
print([str(v)[:30] for v in u])
