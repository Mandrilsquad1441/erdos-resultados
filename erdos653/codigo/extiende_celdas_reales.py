import sys, math, itertools, re
sys.path.insert(0,'.')
import cmath
m=12
def coords(v):
    return sum(v[i]*cmath.exp(1j*math.pi*i/6) for i in range(4))
def Rvals(Z):
    out=[]
    for i,z in enumerate(Z):
        d=sorted(abs(z-w)**2 for j,w in enumerate(Z) if j!=i)
        out.append(1+sum(1 for a,b in zip(d,d[1:]) if b-a>1e-7))
    return out
def cells(Z):
    p=Z[0]; q=Z[1]; d=abs(q-p); e=(q-p)/d
    rp=[]; rq=[]
    for z in Z[2:]:
        a=abs(z-p)**2; b=abs(z-q)**2
        if not any(abs(a-x)<1e-7 for x in rp): rp.append(a)
        if not any(abs(b-x)<1e-7 for x in rq): rq.append(b)
    if not any(abs(d*d-x)<1e-7 for x in rp): rp.append(d*d)
    if not any(abs(d*d-x)<1e-7 for x in rq): rq.append(d*d)
    out=[]
    for a in rp:
        for b in rq:
            t=(a-b+d*d)/(2*d); h2=a-t*t
            if h2<-1e-9: continue
            h=math.sqrt(max(h2,0))
            for s in ([1,-1] if h>1e-6 else [1]):
                z=p+e*(t+1j*s*h)
                if all(abs(z-w)>1e-6 for w in Z) and all(abs(z-w)>1e-6 for w in out): out.append(z)
    return out,len(rp),len(rq)
target=int(sys.argv[2]); add=int(sys.argv[3]); best=0; seen=0
for line in open(sys.argv[1]):
    P=[tuple(int(x) for x in g.split(',')) for g in re.findall(r'\[([-\d,]+)\]',line)]
    if not P: continue
    Z=[coords(v) for v in P]; C,a,b=cells(Z); seen+=1
    for S in itertools.combinations(range(len(C)),add):
        Z2=Z+[C[i] for i in S]; r=Rvals(Z2); D=len(set(r))
        if D>best: best=D; print("best",D,len(Z2),a,b,sorted(r),flush=True)
        if D>=target: print("FOUND",line.strip(),[complex(C[i]) for i in S],r,flush=True)
print("sets",seen,"best",best)
