# generate universe in Z[zeta_m]: usage gen.py m B Rmax out
import sys, itertools, math, cmath
m=int(sys.argv[1]); B=int(sys.argv[2]); Rmax=float(sys.argv[3]); out=sys.argv[4]
def cyclo(n):
    # integer polynomial Phi_n, low->high
    def pdiv(a,b):
        a=a[:]; q=[0]*(len(a)-len(b)+1)
        for i in range(len(a)-len(b),-1,-1):
            q[i]=a[i+len(b)-1]//b[-1]
            for j in range(len(b)): a[i+j]-=q[i]*b[j]
        return q
    p=[-1]+[0]*(n-1)+[1]
    for d in range(1,n):
        if n%d==0: p=pdiv(p,cyclo(d))
    return p
phi=cyclo(m); f=len(phi)-1
red=[]
for k in range(m):
    v=[0]*(k+1); v[k]=1
    while len(v)>f:
        c=v[-1]
        if c:
            for j in range(f+1): v[len(v)-1-f+j]-=c*phi[j]
        v.pop()
    v+= [0]*(f-len(v)); red.append(v)
z=cmath.exp(2j*math.pi/m)
pts=[]
for a in itertools.product(range(-B,B+1),repeat=f):
    w=sum(a[i]*z**i for i in range(f))
    if abs(w)<=Rmax: pts.append((a,w))
with open(out,'w') as o:
    o.write("%d %d %d\n"%(m,f,len(pts)))
    for k in range(m): o.write(" ".join(map(str,red[k]))+"\n")
    for a,w in pts: o.write(" ".join(map(str,a))+" %.9f %.9f\n"%(w.real,w.imag))
print(m,f,len(pts))
