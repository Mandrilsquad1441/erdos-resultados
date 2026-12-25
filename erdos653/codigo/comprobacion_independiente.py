import sys
from fractions import Fraction
from decimal import Decimal, getcontext
getcontext().prec=80
S3=Decimal(3).sqrt()
def load(f):
    P=[]
    for line in open(f):
        line=line.split('#')[0].strip()
        if not line: continue
        P.append(tuple(int(t) for t in line.split()))
    return P
def coords(p):
    a,b,c,d=p
    # zeta=e^{i pi/6}: zeta=(s3/2, 1/2), zeta^2=(1/2, s3/2), zeta^3=(0,1)
    # x = a + b*s3/2 + c/2 ; y = b/2 + c*s3/2 + d ; store as (rational, coeff of s3)
    x=(Fraction(a)+Fraction(c,2), Fraction(b,2))
    y=(Fraction(b,2)+Fraction(d), Fraction(c,2))
    return x,y
def sq(u):  # (r + s*s3)^2
    r,s=u; return (r*r+3*s*s, 2*r*s)
def d2(p,q):
    (x1,y1),(x2,y2)=coords(p),coords(q)
    dx=(x1[0]-x2[0],x1[1]-x2[1]); dy=(y1[0]-y2[0],y1[1]-y2[1])
    A=sq(dx);B=sq(dy); return (A[0]+B[0],A[1]+B[1])
def num(v): return Decimal(v[0].numerator)/Decimal(v[0].denominator)+Decimal(v[1].numerator)/Decimal(v[1].denominator)*S3
for f in sys.argv[1:]:
    P=load(f); n=len(P)
    assert len(set(P))==n
    C=[coords(p) for p in P]
    assert len(set(C))==n, 'coincident points'
    R=[]; mingap=None
    for i in range(n):
        ds=set(d2(P[i],P[j]) for j in range(n) if j!=i)
        assert all(num(v)>0 for v in ds)
        vals=sorted(num(v) for v in ds)
        for a,b in zip(vals,vals[1:]):
            g=b-a; mingap=g if mingap is None or g<mingap else mingap
        R.append(len(ds))
    print(f.split('/')[-1], 'n=',n,'R=',R,'distinct=',len(set(R)),'spectrum=',sorted(set(R)),'min gap between distinct d^2 at a point=%.3f'%mingap)
