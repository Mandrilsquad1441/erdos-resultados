import subprocess, sys, os, json
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here)
from scan import gen, lsa
src=sys.argv[1]; log=sys.argv[2]; iters=int(sys.argv[3]); seeds=[int(x) for x in sys.argv[4].split(',')]
lo=int(sys.argv[5]) if len(sys.argv)>5 else 0; hi=int(sys.argv[6]) if len(sys.argv)>6 else 10**9
best={}
for line in open(src):
    r=json.loads(line)
    if r['n'] not in best or r['circles']>best[r['n']]['circles']: best[r['n']]=r
ns=sorted(best)
for n in ns:
    if n<lo or n>hi: continue
    cands=[]
    for m in (n-1,n,n+1):
        if m in best:
            r=tuple(map(int,best[m]['R2'].split('/')))
            if r not in cands: cands.append(r)
    b=(best[n]['circles'],None,None,None)
    for fac in (1.4,2.0):
        amb=gen('eis',int(fac*n))
        for r in cands:
            for sd in seeds:
                sc,p=lsa(n,amb,r[0],r[1],iters,sd)
                if sc>b[0]: b=(sc,r,p,fac)
    if b[1] is not None:
        with open(log,'a') as f: f.write(json.dumps({'n':n,'kind':'eis','gram':'2 1 2','circles':b[0],'R2':'%d/%d'%b[1],'fac':b[3],'pts':b[2]})+'\n')
    print(n,best[n]['circles'],'->',b[0],flush=True)
