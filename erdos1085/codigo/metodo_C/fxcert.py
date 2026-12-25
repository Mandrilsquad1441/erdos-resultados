# Second, independently written exclusion prover (shares no code with work/).
# Unit distance <=> squared distance U=2.  Stage 1 exact (Fractions): regular tetrahedron on a K4,
# then forced points: (i) reflection rule: v,q both adjacent to non-collinear a,b,c, q placed
# => v = reflection of q in plane abc (v != q); (ii) general trilateration of v from 3 placed
# neighbours, used in stage 1 only when both solutions are rational.
# Stage 2: one stuck vertex w on the circle of two placed neighbours, rational chart parameter s;
# fixed-point interval arithmetic (integers scaled by 2^P, outward rounding by floor/ceil);
# general trilateration (two branches) or reflection, chosen adaptively per box.
# A box is certified when every branch dies (some required edge with residual interval not
# containing 0, or h^2 < 0, i.e. three spheres with no common point).
import sys, itertools
from fractions import Fraction as Q
from math import isqrt
U=Q(2); P=100; S=1<<P
def g6(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        x=ord(ch)-63; bits+= [(x>>(5-k))&1 for k in range(6)]
    A=[set() for _ in range(n)]; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: A[i].add(j); A[j].add(i)
            k+=1
    return n,A
# exact vectors
def vs(a,b): return tuple(x-y for x,y in zip(a,b))
def va(a,b): return tuple(x+y for x,y in zip(a,b))
def vm(k,a): return tuple(k*x for x in a)
def dot(a,b): return sum(x*y for x,y in zip(a,b))
def cr(a,b): return (a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0])
def qsqrt(f):
    if f<0: return None
    n,d=f.numerator,f.denominator; rn,rd=isqrt(n),isqrt(d)
    return Q(rn,rd) if rn*rn==n and rd*rd==d else None
# fixed-point intervals: pair (lo,hi) of ints, value in [lo/S, hi/S]
def F(f): f=Q(f); return ((f.numerator*S)//f.denominator, -((-f.numerator*S)//f.denominator))
def add(x,y): return (x[0]+y[0],x[1]+y[1])
def sub(x,y): return (x[0]-y[1],x[1]-y[0])
def neg(x): return (-x[1],-x[0])
def mul(x,y):
    p=(x[0]*y[0],x[0]*y[1],x[1]*y[0],x[1]*y[1]); return (min(p)//S, -((-max(p))//S))
def inv(y):
    if y[0]<=0<=y[1]: return None
    return ((S*S)//y[1], -((-S*S)//y[0]))
def sqr(x):
    if x[0]>=0: return mul(x,x)
    if x[1]<=0: return mul(neg(x),neg(x))
    m=max(-x[0],x[1]); return (0, -((-m*m)//S))
def isq(x):  # sqrt, None if certainly negative
    if x[1]<0: return None
    lo=max(x[0],0); a=isqrt(lo*S); b=isqrt(x[1]*S)
    if b*b<x[1]*S: b+=1
    return (a,b)
def Iv(p): return tuple(F(c) for c in p)
def iadd(a,b): return tuple(add(x,y) for x,y in zip(a,b))
def isub(a,b): return tuple(sub(x,y) for x,y in zip(a,b))
def ism(k,a): return tuple(mul(k,x) for x in a)
def idot(a,b):
    t=(0,0)
    for x,y in zip(a,b): t=add(t,mul(x,y))
    return t
def icr(a,b): return (sub(mul(a[1],b[2]),mul(a[2],b[1])), sub(mul(a[2],b[0]),mul(a[0],b[2])), sub(mul(a[0],b[1]),mul(a[1],b[0])))
def isd(a,b):
    t=(0,0)
    for x,y in zip(a,b): t=add(t,sqr(sub(x,y)))
    return t
UI=F(U)
# ---------- stage 1 (exact) ----------
def exact_ok(pl,A):
    ks=list(pl)
    for i,j in itertools.combinations(ks,2):
        if pl[i]==pl[j]: return False
        if j in A[i] and dot(vs(pl[i],pl[j]),vs(pl[i],pl[j]))!=U: return False
    return True
def stage1(pl,A,n,out):
    if not exact_ok(pl,A): return
    if len(pl)==n: out.append(('REAL',dict(pl))); return
    for v in range(n):
        if v in pl: continue
        N=[x for x in A[v] if x in pl]
        for a,b,c in itertools.combinations(N,3):
            nrm=cr(vs(pl[b],pl[a]),vs(pl[c],pl[a]))
            if nrm==(0,0,0): continue
            for q in pl:
                if q not in (a,b,c) and a in A[q] and b in A[q] and c in A[q]:
                    t=Q(2)*dot(vs(pl[q],pl[a]),nrm)/dot(nrm,nrm)
                    pl2=dict(pl); pl2[v]=vs(pl[q],vm(t,nrm)); stage1(pl2,A,n,out); return
        for a,b,c in itertools.combinations(N,3):
            e1=vs(pl[b],pl[a]); e2=vs(pl[c],pl[a]); nrm=cr(e1,e2); nn=dot(nrm,nrm)
            if nn==0: continue
            x=vm(1/(2*nn), va(vm(dot(e1,e1),cr(e2,nrm)), vm(dot(e2,e2),cr(nrm,e1))))
            h2=U-dot(x,x)
            if h2<0: return            # no common point: branch dead
            r=qsqrt(h2/nn)
            if r is None: continue
            base=va(pl[a],x)
            for sg in ((1,-1) if r else (1,)):
                pl2=dict(pl); pl2[v]=va(base,vm(sg*r,nrm)); stage1(pl2,A,n,out)
            return
    out.append(('STUCK',dict(pl)))
# ---------- stage 2 (intervals) ----------
def residual_ok(pts,A):
    ks=list(pts)
    for i,j in itertools.combinations(ks,2):
        if j in A[i]:
            r=sub(isd(pts[i],pts[j]),UI)
            if not (r[0]<=0<=r[1]): return False
    return True
def candidates(pts,A,n):
    best=None
    for v in range(n):
        if v in pts: continue
        N=[x for x in A[v] if x in pts]
        for a,b,c in itertools.combinations(N,3):
            e1=isub(pts[b],pts[a]); e2=isub(pts[c],pts[a]); nrm=icr(e1,e2); nn=idot(nrm,nrm)
            if nn[0]<=0: continue
            den=mul(isd(pts[a],pts[b]),isd(pts[a],pts[c]))
            score=nn[0]/max(den[1],1)
            qs=[q for q in pts if q not in (a,b,c) and a in A[q] and b in A[q] and c in A[q]]
            if qs: score*=4
            if best is None or score>best[0]: best=(score,v,a,b,c,qs[0] if qs else None)
    return best
def dfs(pts,A,n):
    """True if some branch survives (box not certified)."""
    if not residual_ok(pts,A): return False
    if len(pts)==n: return True
    cnd=candidates(pts,A,n)
    if cnd is None: return True          # cannot propagate: give up on this box
    _,v,a,b,c,q=cnd
    e1=isub(pts[b],pts[a]); e2=isub(pts[c],pts[a]); nrm=icr(e1,e2); nn=idot(nrm,nrm); inn=inv(nn)
    if q is not None:
        t=mul(mul(F(2),idot(isub(pts[q],pts[a]),nrm)),inn)
        p2=dict(pts); p2[v]=isub(pts[q],ism(t,nrm)); return dfs(p2,A,n)
    x=ism(mul(F(Q(1,2)),inn), iadd(ism(idot(e1,e1),icr(e2,nrm)), ism(idot(e2,e2),icr(nrm,e1))))
    h2=sub(UI,idot(x,x)); k=isq(mul(h2,inn))
    if k is None: return False
    base=iadd(pts[a],x)
    for sg in (1,-1):
        p2=dict(pts); p2[v]=iadd(base, ism(k if sg==1 else neg(k),nrm))
        if dfs(p2,A,n): return True
    return False
def circle_pt(m,uu,vv,s0,s1,chart):
    s=(F(s0)[0],F(s1)[1]); s2=sqr(s); den=inv(add(F(1),s2))
    cs=mul(sub(F(1),s2),den); sn=mul(mul(F(2),s),den)
    if chart<0: cs,sn=neg(cs),neg(sn)
    return iadd(m, iadd(ism(cs,uu),ism(sn,vv)))
def certify_state(base,A,n,maxdepth,maxbox):
    for w in range(n):
        if w in base: continue
        N=[x for x in A[w] if x in base]
        for a,b in itertools.combinations(N,2):
            d=vs(base[b],base[a]); dd=dot(d,d)
            if not (0<dd<4*U): continue
            m=vm(Q(1,2),va(base[a],base[b])); r2=U-dd/4
            e=(1,0,0) if (d[1],d[2])!=(0,0) else (0,1,0)
            u0=cr(d,e); v0=cr(d,u0)
            uu=ism(isq(F(r2/dot(u0,u0))),Iv(u0)); vv=ism(isq(F(r2/dot(v0,v0))),Iv(v0))
            pts0={k:Iv(p) for k,p in base.items()}; mI=Iv(m)
            ok=True; boxes=0
            for chart in (1,-1):
                st=[(Q(-1),Q(1),0)]
                while st and ok:
                    s0,s1,dep=st.pop(); boxes+=1
                    if boxes>maxbox: ok=False; break
                    p=dict(pts0); p[w]=circle_pt(mI,uu,vv,s0,s1,chart)
                    if dfs(p,A,n):
                        if dep>=maxdepth: ok=False; break
                        h=(s0+s1)/2; st+=[(s0,h,dep+1),(h,s1,dep+1)]
                if not ok: break
            if ok: return 'w=%d on circle(%d,%d), %d boxes'%(w,a,b,boxes)
    return None
def run(g,maxdepth=26,maxbox=20000):
    n,A=g6(g)
    K4=[c for c in itertools.combinations(range(n),4) if all(y in A[x] for x,y in itertools.combinations(c,2))]
    if not K4: return 'no K4'
    T=[(Q(1),Q(0),Q(0)),(Q(0),Q(1),Q(0)),(Q(0),Q(0),Q(1)),(Q(1),Q(1),Q(1))]
    out=[]; stage1(dict(zip(K4[0],T)),A,n,out)
    if any(o[0]=='REAL' for o in out): return 'REALIZED exactly'
    stuck=[o[1] for o in out if o[0]=='STUCK']
    if not stuck: return 'EXCLUDED (exact stage, K4 %s)'%(K4[0],)
    msgs=[]
    for bs in stuck:
        r=certify_state(bs,A,n,maxdepth,maxbox)
        if r is None: return 'UNDECIDED (stuck state with %d points)'%len(bs)
        msgs.append(r)
    return 'EXCLUDED (K4 %s; %d stuck states certified: %s)'%(K4[0],len(stuck),'; '.join(msgs))
if __name__=='__main__':
    for line in open(sys.argv[1]):
        g=line.strip()
        if g: print(g,run(g),flush=True)
