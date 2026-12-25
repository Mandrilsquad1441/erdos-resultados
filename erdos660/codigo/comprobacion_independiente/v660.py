# Coordinator's own check of the #660 constructions (written without reading verify_exact.py or chk.c).
# Exact arithmetic in Q(sqrt5) (class Q5) and in Q(sqrt5)(sqrt r) as pairs A + B sqrt r.  The icosahedral group is
# generated from: cyclic coordinate shift, x -> -x, central inversion and MY OWN 72-degree rotation about the 5-fold
# axis (0, phi, 1), built with Rodrigues' formula (cos72 = (phi-1)/2, sin72/|axis| = 1/2).
from fractions import Fraction as F
from decimal import Decimal, getcontext
import itertools, sys
getcontext().prec=60
S5=Decimal(5).sqrt()
class Q5:
    __slots__=('a','b')
    def __init__(s,a=0,b=0): s.a=F(a); s.b=F(b)
    def __add__(s,o): o=q(o); return Q5(s.a+o.a,s.b+o.b)
    __radd__=__add__
    def __sub__(s,o): o=q(o); return Q5(s.a-o.a,s.b-o.b)
    def __rsub__(s,o): return q(o)-s
    def __neg__(s): return Q5(-s.a,-s.b)
    def __mul__(s,o): o=q(o); return Q5(s.a*o.a+5*s.b*o.b, s.a*o.b+s.b*o.a)
    __rmul__=__mul__
    def inv(s): d=s.a*s.a-5*s.b*s.b; return Q5(s.a/d,-s.b/d)
    def __truediv__(s,o): return s*q(o).inv()
    def __eq__(s,o): o=q(o); return s.a==o.a and s.b==o.b
    def __hash__(s): return hash((s.a,s.b))
    def dec(s): return Decimal(s.a.numerator)/Decimal(s.a.denominator)+Decimal(s.b.numerator)/Decimal(s.b.denominator)*S5
    def __repr__(s): return f"{s.a}+{s.b}r5"
def q(x): return x if isinstance(x,Q5) else Q5(x)
phi=Q5(F(1,2),F(1,2))
def mat(m): return tuple(tuple(q(x) for x in r) for r in m)
def mm(A,B): return tuple(tuple(sum((A[i][k]*B[k][j] for k in range(3)),Q5()) for j in range(3)) for i in range(3))
def mv(A,v): return tuple(sum((A[i][k]*v[k] for k in range(3)),Q5()) for i in range(3))
def dot(u,v): return sum((u[i]*v[i] for i in range(3)),Q5())
I3=mat([[1,0,0],[0,1,0],[0,0,1]])
P=mat([[0,1,0],[0,0,1],[1,0,0]]); Sx=mat([[-1,0,0],[0,1,0],[0,0,1]]); Inv=mat([[-1,0,0],[0,-1,0],[0,0,-1]])
a=(Q5(0),phi,Q5(1)); a2=dot(a,a)                     # |a|^2 = phi+2
c=(phi-1)/2; sk=Q5(F(1,2)); omc=(1-c)/a2             # cos, sin/|a|, (1-cos)/|a|^2
R=tuple(tuple((c if i==j else Q5(0)) + omc*a[i]*a[j] + sk*([[0,-a[2],a[1]],[a[2],0,-a[0]],[-a[1],a[0],0]][i][j]) for j in range(3)) for i in range(3))
assert mm(mm(mm(mm(R,R),R),R),R)==I3 and R!=I3
G={I3}; frontier=[I3]
while frontier:
    nf=[]
    for g in frontier:
        for h in (P,Sx,Inv,R):
            x=mm(h,g)
            if x not in G: G.add(x); nf.append(x)
    frontier=nf
G=list(G); assert all(mm(g,tuple(zip(*g)))==I3 for g in G)
print("group order",len(G))
def orbit(v): v=tuple(q(x) for x in v); return sorted({mv(g,v) for g in G},key=lambda p:[x.dec() for x in p])
Ico=orbit((0,phi,1)); Dod=orbit((1,1,1)); ID=orbit((0,0,1)); RID=orbit((0,1,3-phi)); RIDp=orbit((0,2+phi,1)); X=orbit((1,1,3))
icoset=set(Ico); assert all(set(mv(g,p) for p in Ico)==icoset for g in G)
print("orbit sizes",len(Ico),len(Dod),len(ID),len(RID),len(RIDp),len(X))
# a point set = list of (k_c, e, v): point = k_c * sqrt(r)^e * v
def count(pts,r):
    rr=q(r); d=set(); rad=set()
    for (c1,e1,v1),(c2,e2,v2) in itertools.combinations(pts,2):
        s1=c1*c1*(rr if e1 else 1)*dot(v1,v1); s2=c2*c2*(rr if e2 else 1)*dot(v2,v2); cr=c1*c2*dot(v1,v2)
        A=s1+s2; B=Q5()
        if e1+e2==2: A=A-2*cr*rr
        elif e1+e2==1: B=-2*cr
        else: A=A-2*cr
        assert not (A==Q5() and B==Q5()), "repeated point"
        d.add((A,B))
    return len(d)
def fl(c,e,v,r):
    k=c.dec()*(q(r).dec().sqrt() if e else 1); return [k*x.dec() for x in v]
def convex(pts,r):
    P=[fl(c,e,v,r) for c,e,v in pts]; worst=None
    for i,p in enumerate(P):
        pp=sum(x*x for x in p); m=max(sum(p[t]*Q_[t] for t in range(3)) for j,Q_ in enumerate(P) if j!=i)
        marg=(pp-m)/pp; worst=marg if worst is None or marg<worst else worst
    return worst
def rank3(pts,r):
    P=[fl(c,e,v,r) for c,e,v in pts]; p0=P[0]
    for a_,b_,c_ in itertools.combinations(P[1:12],3):
        u=[a_[t]-p0[t] for t in range(3)]; v=[b_[t]-p0[t] for t in range(3)]; w=[c_[t]-p0[t] for t in range(3)]
        det=u[0]*(v[1]*w[2]-v[2]*w[1])-u[1]*(v[0]*w[2]-v[2]*w[0])+u[2]*(v[0]*w[1]-v[1]*w[0])
        if abs(det)>Decimal('1e-20'): return True
    return False
O=lambda L,c=1,e=0:[(q(c),e,v) for v in L]
one=Q5(1)
print("controls (Ico,Dod,ID,RID):",count(O(Ico),1),count(O(Dod),1),count(O(ID),1),count(O(RID),1))
sets={
 'X92':(O(RID)+O(Dod)+O(Ico,Q5(F(-5,2),F(3,2))),1),
 'X102':(O(RID)+O(Ico,Q5(F(-1,2),F(1,2)),1)+O(ID,Q5(-1,1),1),2),
 'X120':(O(X),1),
 'X132':(O(X)+O(Ico,1,1),3),
 'X140':(O(X)+O(Dod,1,1),phi+2),
 'X150':(O(X)+O(ID,2,1),3),
 'X180':(O(X)+O(RIDp,Q5(F(-1,2),F(1,2)),1),2),
}
for name,(pts,r) in sets.items():
    print(f"{name}: points={len(pts)} distances={count(pts,r)} min_convex_margin(c=p)={float(convex(pts,r)):.3e} rank3={rank3(pts,r)}")
