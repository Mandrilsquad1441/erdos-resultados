import subprocess, sys, os, json
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here)
from scan import tops, gen, lsa
BASE=[(182,3),(182,1),(266,1),(98,1),(3458,121),(3458,363),(1274,121),(1274,1),(3458,1),(2366,1),(1274,3),(434,1)]
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); iters=int(sys.argv[3]); log=sys.argv[4]; step=int(sys.argv[5]) if len(sys.argv)>5 else 1
    for n in range(lo,hi+1,step):
        cands=list(BASE)
        for r in tops(gen('eis',n),6):
            if r not in cands: cands.append(r)
        best=(-1,None,None,None)
        for fac in (1.4,2.0):
            amb=gen('eis',int(fac*n))
            for r in cands:
                sc,p=lsa(n,amb,r[0],r[1],iters,1)
                if sc>best[0]: best=(sc,r,p,fac)
        with open(log,'a') as f: f.write(json.dumps({'n':n,'kind':'eis','gram':'2 1 2','circles':best[0],'R2':'%d/%d'%best[1],'fac':best[3],'pts':best[2]})+'\n')
        print(n,best[0],best[1],best[3],flush=True)
