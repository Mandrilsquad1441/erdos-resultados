# Like param.py but with several alternative construction plans; an s-interval is certified
# if for SOME plan every sign choice yields a required unit edge whose residual interval excludes 0.
import sys, itertools, random
from fractions import Fraction as Fr
from ivl import I, sq
import exact, param
from param import iv, vadd, vmul, run, residuals
from filt import g6dec
U=Fr(2)
def options(adj,n,placed):
    opts=[]
    for v in range(n):
        if v in placed: continue
        P=[w for w in placed if adj[v][w]]
        for a,b,c in itertools.combinations(P,3):
            if adj[a][b] and adj[a][c] and adj[b][c]: opts.append(('apex',v,(a,b,c)))
            for q in placed:
                if q not in (a,b,c) and adj[q][a] and adj[q][b] and adj[q][c]: opts.append(('refl',v,(a,b,c),q))
    return opts
def plans(adj,n,placed,limit=40,seed=0):
    rng=random.Random(seed); out=[]; seen=set()
    for t in range(limit*5):
        pl=set(placed); steps=[]
        while len(pl)<n:
            o=options(adj,n,pl)
            if not o: break
            st=o[0] if t==0 else rng.choice(o)
            steps.append(st); pl.add(st[1])
        if len(pl)==n:
            k=tuple(steps)
            if k not in seen: seen.add(k); out.append(steps)
        if len(out)>=limit: break
    return out
def certify(line,maxdepth=26,nplans=40,skip=0):
    n,adj=g6dec(line)
    tried=0
    for name,pl in exact.start_configs(adj,n):
        stuck=[]
        def rec2(pl):
            if exact.consistent(pl,adj): return
            steps,placed=param.make_plan(adj,n,pl)
            if not steps: stuck.append(dict(pl)); return
            st=steps[0]
            if st[0]=='apex':
                _,v,(a,b,c3)=st
                for p in exact.apexes(pl[a],pl[b],pl[c3]): q=dict(pl); q[v]=p; rec2(q)
            else:
                _,v,(a,b,c3),qq=st; q=dict(pl); q[v]=exact.refl(pl[qq],pl[a],pl[b],pl[c3]); rec2(q)
        rec2(pl)
        if not stuck: return 'decided exactly'
        report=[]; allok=True
        for base in stuck:
            done=False
            for w in range(n):
                if w in base or done: continue
                P=[x for x in base if adj[w][x]]
                for a,b in itertools.combinations(P,2):
                    if exact.d2(base[a],base[b])>=4*U: continue
                    PL=plans(adj,n,set(base)|{w},nplans)
                    if not PL: continue
                    tried+=1
                    if tried<=skip: continue
                    A,B=base[a],base[b]; d=exact.sub(B,A)
                    cen=tuple((x+y)/2 for x,y in zip(A,B)); rho2=U-exact.dot(d,d)/4
                    e=(Fr(1),Fr(0),Fr(0)) if d[0]==0 else (Fr(0),Fr(1),Fr(0))
                    u0=exact.cross(d,e); v0=exact.cross(d,u0)
                    rho=I(rho2).sqrt(); uu=vmul(rho/I(exact.dot(u0,u0)).sqrt(),iv(u0)); vv=vmul(rho/I(exact.dot(v0,v0)).sqrt(),iv(v0))
                    basei={k:iv(p) for k,p in base.items()}
                    bad=[]; cnt=0; used={}
                    for chart in (1,-1):
                        stack=[(Fr(-1),Fr(1),0)]
                        while stack:
                            lo,hi,dep=stack.pop(); cnt+=1
                            s=I(I(lo).lo,I(hi).hi); den=I(1)+sq(s)
                            cs=(I(1)-sq(s))/den; sn=(I(2)*s)/den
                            W=vadd(iv(cen),vadd(vmul(I(chart)*cs,uu),vmul(I(chart)*sn,vv)))
                            cert=False
                            for pi,steps in enumerate(PL):
                                napex=sum(1 for st in steps if st[0]=='apex'); okp=True
                                for signs in itertools.product((1,-1),repeat=napex):
                                    pts=dict(basei); pts[w]=W
                                    try:
                                        pts=run(steps,pts,signs)
                                        if all(r.contains0() for e2,r in residuals(adj,n,pts)): okp=False; break
                                    except ZeroDivisionError: okp=False; break
                                if okp: cert=True; used[pi]=used.get(pi,0)+1; break
                            if not cert:
                                if dep>=maxdepth: bad.append((chart,float(lo),float(hi))); continue
                                m=(lo+hi)/2; stack.append((lo,m,dep+1)); stack.append((m,hi,dep+1))
                    report.append(dict(base=sorted(base),w=w,circle=(a,b),nplans=len(PL),boxes=cnt,uncertified=len(bad),sample=bad[:3],plans_used=used))
                    if bad: allok=False
                    done=True; break
            if not done: return 'no parametrisation found'
        return ('CERTIFIED-EXCLUDED' if allok else 'NOT CERTIFIED')+' start %s %s'%(name,report)
if __name__=='__main__':
    for line in open(sys.argv[1]):
        print(line.strip(), certify(line.strip()), flush=True)
