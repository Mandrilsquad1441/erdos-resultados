# Generate the Erdos-Renyi orthogonal-polarity graph ER_q on the points of PG(2,q).
# x ~ y iff x . y = 0 (x != y); loops (absolute points) dropped.
# usage: python3 -I er.py q out.txt   (q prime or prime power 4,8,9,16,25,27,32)
import sys, itertools
def irreducible(p,k):
    # find monic irreducible poly of degree k over GF(p) (coeff list low..high)
    for coeffs in itertools.product(range(p), repeat=k):
        f=list(coeffs)+[1]
        if f[0]==0: continue
        # check no roots / factors: brute force via checking it has no factor of degree<=k//2
        ok=True
        for d in range(1,k//2+1):
            for g in itertools.product(range(p), repeat=d):
                gg=list(g)+[1]
                # polynomial remainder f mod gg
                r=f[:]
                for i in range(len(r)-1,d-1,-1):
                    c=r[i]
                    if c:
                        for j in range(d+1):
                            r[i-d+j]=(r[i-d+j]-c*gg[j])%p
                if all(x==0 for x in r[:d]): ok=False;break
            if not ok: break
        if ok: return f
def field(q):
    for p in range(2,q+1):
        k=0;t=1
        while t<q: t*=p;k+=1
        if t==q and all(p%d for d in range(2,p)): break
    if k==1:
        add=[[ (a+b)%p for b in range(q)] for a in range(q)]
        mul=[[ (a*b)%p for b in range(q)] for a in range(q)]
        return add,mul
    f=irreducible(p,k)
    def tov(a): return [(a//p**i)%p for i in range(k)]
    def toi(v): return sum(c*p**i for i,c in enumerate(v))
    def pm(a,b):
        A,B=tov(a),tov(b); r=[0]*(2*k-1)
        for i in range(k):
            for j in range(k): r[i+j]=(r[i+j]+A[i]*B[j])%p
        for i in range(2*k-2,k-1,-1):
            c=r[i]
            if c:
                for j in range(k+1): r[i-k+j]=(r[i-k+j]-c*f[j])%p
        return toi(r[:k])
    add=[[toi([(x+y)%p for x,y in zip(tov(a),tov(b))]) for b in range(q)] for a in range(q)]
    mul=[[pm(a,b) for b in range(q)] for a in range(q)]
    return add,mul
q=int(sys.argv[1]); add,mul=field(q)
pts=[]
for x in range(q):
    for y in range(q): pts.append((1,x,y))
for y in range(q): pts.append((0,1,y))
pts.append((0,0,1))
n=len(pts); assert n==q*q+q+1
def dot(a,b):
    s=0
    for i in range(3): s=add[s][mul[a[i]][b[i]]]
    return s
E=[(i,j) for i in range(n) for j in range(i+1,n) if dot(pts[i],pts[j])==0]
absol=[i for i in range(n) if dot(pts[i],pts[i])==0]
with open(sys.argv[2],'w') as f:
    f.write(f"{n} {len(E)}\n")
    for i,j in E: f.write(f"{i} {j}\n")
print("q",q,"n",n,"edges",len(E),"absolute",len(absol), absol)
