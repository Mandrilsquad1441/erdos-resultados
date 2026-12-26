import subprocess, sys, os, json
here=os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0,here)
from scan import tops, gen, lsa
if __name__=='__main__':
    kind=sys.argv[1]; ns=[int(x) for x in sys.argv[2].split(',')]; iters=int(sys.argv[3]); nseed=int(sys.argv[4]); log=sys.argv[5]
    facs=[float(x) for x in sys.argv[6].split(',')] if len(sys.argv)>6 else [1.4,2.0]
    for n in ns:
        cands=[]
        for fw in [1.0,1.3,1.7,2.3]:
            for r in tops(gen(kind,int(fw*n)),10):
                if r not in cands: cands.append(r)
        base=list(cands[:6])
        for (a,b) in base:
            for m in ([3,4] if kind=='eis' else [2,4]):
                from math import gcd
                g=gcd(a*m,b); r=(a*m//g,b//g)
                if r not in cands: cands.append(r)
        best=(-1,None,None,None)
        for fac in facs:
            amb=gen(kind,int(fac*n))
            for r in cands:
                for sd in range(1,nseed+1):
                    sc,p=lsa(n,amb,r[0],r[1],iters,sd)
                    if sc>best[0]: best=(sc,r,p,fac)
        g='2 1 2' if kind=='eis' else '1 0 1'
        with open(log,'a') as f: f.write(json.dumps({'n':n,'kind':kind,'gram':g,'circles':best[0],'R2':'%d/%d'%best[1],'fac':best[3],'pts':best[2]})+'\n')
        print(n,best[0],best[1],best[3],len(cands),flush=True)
