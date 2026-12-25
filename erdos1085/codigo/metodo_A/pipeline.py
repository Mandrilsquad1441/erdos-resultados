# Pipeline: f_3(n) for n=5..NMAX, from f_3(4)=6 only.
# For each n: B = floor(n*f(n-1)/(n-2)); for E=B,B-1,...: every n-vertex graph with E edges
# (nauty geng, all isomorphism classes) is filtered (hereditary bounds f(k), k<n, and K_{3,3});
# survivors must be excluded (exact propagation / exact extension / interval one-parameter
# certification) or realized exactly (rational coordinates, frame |x-y|^2=2 <=> unit).
import sys, subprocess, itertools
import filt, exact, extend, param3
from filt import g6dec
import os
GENG=os.environ.get('GENG','geng')   # nauty 2.8.9 geng
NMAX=int(sys.argv[1]) if len(sys.argv)>1 else 10
F={4:6}
def survivors(n,E):
    out=subprocess.run(['nice','-n','15',GENG,'-q',str(n),'%d:%d'%(E,E)],capture_output=True,text=True).stdout.split()
    filt.F=dict(F)
    S=[g for g in out if filt.ok(*g6dec(g)) is None]
    return len(out),S
def decide(g):
    n,adj=g6dec(g)
    for name,pl in exact.start_configs(adj,n):
        exact.log.clear(); r=exact.solve(pl,adj,n)
        if r is not None:
            return ('REALIZED',r[0],'exact propagation from %s'%name) if r else ('EXCLUDED',None,'exact propagation from %s'%name)
    e=extend.extend_check(g)
    if e.startswith('EXCLUDED'): return ('EXCLUDED',None,e)
    k=0
    while True:
        c=param3.certify(g,skip=k) or 'no parametrisation (exhausted)'
        if c.startswith('CERTIFIED-EXCLUDED'): return ('EXCLUDED',None,'interval certification: '+c[:160])
        if c.startswith('no parametrisation') or c.startswith('decided') : return ('UNDECIDED',None,c[:200])
        k+=1
        if k>12: return ('UNDECIDED',None,'interval certification failed for 13 parametrisations')
for n in range(5,NMAX+1):
    B=(n*F[n-1])//(n-2)
    E=B
    while True:
        tot,S=survivors(n,E)
        # cheap pass first: exact propagation; if some graph is realized exactly, E is attained
        quick=[]
        for g in S:
            nn,adj=g6dec(g)
            for name,pl in exact.start_configs(adj,nn):
                exact.log.clear(); r=exact.solve(pl,adj,nn)
                if r is not None:
                    if r: quick.append((g,'REALIZED',r[0],'exact propagation from %s'%name))
                    break
            if quick: break
        res=quick if quick else [(g,)+decide(g) for g in S]
        real=[r for r in res if r[1]=='REALIZED']; und=[r for r in res if r[1]=='UNDECIDED']
        print('n=%d E=%d: %d graphs, %d survive filters, %d excluded, %d realized, %d undecided'%(n,E,tot,len(S),sum(1 for r in res if r[1]=='EXCLUDED'),len(real),len(und)),flush=True)
        for r in res:
            if r[1]=='EXCLUDED': print('   ',r[0],'excluded by',r[3][:120])
        for r in und: print('   UNDECIDED',r[0],r[3])
        if und and not real:
            print('STOP: undecided graphs at n=%d E=%d'%(n,E)); sys.exit(1)
        if real:
            g,_,sol,how=real[0]
            print('   realized',g,'coords (frame U=2):',[tuple(str(x) for x in sol[i]) for i in range(n)])
            F[n]=E; print('==> f_3(%d) = %d'%(n,E),flush=True); break
        E-=1
print('FINAL',F)
