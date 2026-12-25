# One-parameter certified exclusion: exact rigid start, one vertex on a circle (rational
# parametrisation, two charts), interval propagation, residuals of required unit edges.
import sys, itertools
from fractions import Fraction as Fr
from ivl import I, sq
import exact
from filt import g6dec
U=Fr(2)
def iv(p): return tuple(I(x) for x in p)
def vsub(a,b): return tuple(x-y for x,y in zip(a,b))
def vadd(a,b): return tuple(x+y for x,y in zip(a,b))
def vmul(t,a): return tuple(t*x for x in a)
def vdot(a,b): return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]
def vcross(a,b): return (a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0])
def make_plan(adj,n,placed):
    placed=set(placed); steps=[]
    while len(placed)<n:
        st=None
        for v in range(n):
            if v in placed: continue
            P=[w for w in placed if adj[v][w]]
            for a,b,c in itertools.combinations(P,3):
                if adj[a][b] and adj[a][c] and adj[b][c]: st=('apex',v,(a,b,c)); break
            if st: break
            for a,b,c in itertools.combinations(P,3):
                for q in placed:
                    if q not in (a,b,c) and adj[q][a] and adj[q][b] and adj[q][c]: st=('refl',v,(a,b,c),q); break
                if st: break
            if st: break
        if not st: return steps,placed
        steps.append(st); placed.add(st[1])
    return steps,placed
def run(steps,pts,signs):
    pts=dict(pts); k=0
    for st in steps:
        if st[0]=='apex':
            _,v,(a,b,c)=st; A,B,C=pts[a],pts[b],pts[c]
            g=vmul(I(Fr(1,3)),vadd(vadd(A,B),C)); nn=vcross(vsub(B,A),vsub(C,A))
            sg=signs[k]; k+=1
            pts[v]=vadd(g,vmul(I(Fr(2,3)*sg),nn))
        else:
            _,v,(a,b,c),q=st; A,B,C,Q=pts[a],pts[b],pts[c],pts[q]
            nn=vcross(vsub(B,A),vsub(C,A)); den=vdot(nn,nn)
            t=(I(2)*vdot(vsub(Q,A),nn))/den
            pts[v]=vsub(Q,vmul(t,nn))
    return pts
def residuals(adj,n,pts):
    out=[]
    for a,b in itertools.combinations(range(n),2):
        if adj[a][b]:
            d=vsub(pts[a],pts[b]); out.append(((a,b),vdot(d,d)-I(U)))
    return out
def certify(line, maxdepth=22):
    n,adj=g6dec(line)
    for name,pl in exact.start_configs(adj,n):
        exact.log.clear()
        # exact propagation first: collect stuck branches
        branches=[]
        def rec(pl):
            c=exact.consistent(pl,adj)
            if c: return
            steps,placed=make_plan(adj,n,pl)
            # use exact solver for one step at a time is complex; instead use exact.solve-like recursion
            return
        r=exact.solve(pl,adj,n)
        if r is not None:
            return 'decided exactly: %d realizations'%len(r)
        # find stuck partial placements from log is messy: recompute by own exact recursion
        stuck=[]
        def rec2(pl):
            c=exact.consistent(pl,adj)
            if c: return
            steps,placed=make_plan(adj,n,pl)
            if not steps:
                stuck.append(dict(pl)); return
            st=steps[0]
            if st[0]=='apex':
                _,v,(a,b,c3)=st
                for p in exact.apexes(pl[a],pl[b],pl[c3]):
                    q=dict(pl); q[v]=p; rec2(q)
            else:
                _,v,(a,b,c3),qq=st
                q=dict(pl); q[v]=exact.refl(pl[qq],pl[a],pl[b],pl[c3]); rec2(q)
        rec2(pl)
        results=[]
        allok=True
        for base in stuck:
            # choose parametrised vertex w with two placed nbrs a,b, such that the plan completes
            choice=None
            for w in range(n):
                if w in base: continue
                P=[x for x in base if adj[w][x]]
                for a,b in itertools.combinations(P,2):
                    steps,placed=make_plan(adj,n,set(base)|{w})
                    if len(placed)==n and exact.d2(base[a],base[b])<4*U: choice=(w,a,b,steps); break
                if choice: break
            if not choice: return 'stuck even with one parameter (start %s)'%name
            w,a,b,steps=choice
            A,B=base[a],base[b]; d=exact.sub(B,A)
            cen=tuple((x+y)/2 for x,y in zip(A,B)); rho2=U-exact.dot(d,d)/4
            e=(Fr(1),Fr(0),Fr(0)) if d[0]==0 else (Fr(0),Fr(1),Fr(0))
            u0=exact.cross(d,e)
            if exact.dot(u0,u0)==0: u0=exact.cross(d,(Fr(0),Fr(0),Fr(1)))
            v0=exact.cross(d,u0)
            rho=I(rho2).sqrt(); uu=vmul(rho/I(exact.dot(u0,u0)).sqrt(),iv(u0)); vv=vmul(rho/I(exact.dot(v0,v0)).sqrt(),iv(v0))
            napex=sum(1 for st in steps if st[0]=='apex')
            basei={k:iv(p) for k,p in base.items()}
            bad=[]; cnt=0
            for chart in (1,-1):
                stack=[(Fr(-1),Fr(1),0)]
                while stack:
                    lo,hi,dep=stack.pop()
                    s=I(lo,hi) if False else I(float(lo),float(hi))
                    s=I(I(lo).lo,I(hi).hi)
                    den=I(1)+sq(s)
                    cs=(I(1)-sq(s))/den; sn=(I(2)*s)/den
                    W=vadd(iv(cen),vadd(vmul(I(chart)*cs,uu),vmul(I(chart)*sn,vv)))
                    ok=True
                    for signs in itertools.product((1,-1),repeat=napex):
                        pts=dict(basei); pts[w]=W
                        try:
                            pts=run(steps,pts,signs)
                            res=residuals(adj,n,pts)
                            if all(r.contains0() for e2,r in res): ok=False; break
                        except ZeroDivisionError:
                            ok=False; break
                    cnt+=1
                    if not ok:
                        if dep>=maxdepth: bad.append((chart,float(lo),float(hi))); continue
                        m=(lo+hi)/2; stack.append((lo,m,dep+1)); stack.append((m,hi,dep+1))
            results.append((sorted(base),w,(a,b),len(steps),napex,cnt,bad[:5],len(bad)))
            if bad: allok=False
        return ('CERTIFIED-EXCLUDED' if allok else 'NOT CERTIFIED')+' start %s; branches %s'%(name,results)
    return 'no start'
if __name__=='__main__':
    for line in open(sys.argv[1]):
        print(line.strip(), certify(line.strip(), int(sys.argv[2]) if len(sys.argv)>2 else 22), flush=True)
