import subprocess, sys, os, json
here=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,here)
from scan import tops, gen, lsa
n=int(sys.argv[1]); iters=int(sys.argv[2]); log=sys.argv[3]
cands=[]
for w in range(max(10,n-10), 2*n+20, 7):
    for r in tops(gen('eis',w),25):
        if r not in cands: cands.append(r)
print('cands',len(cands),flush=True)
best=(-1,)
for fac in (1.5,2.5):
    amb=gen('eis',int(fac*n))
    for r in cands:
        sc,p=lsa(n,amb,r[0],r[1],iters,1)
        if sc>best[0]: best=(sc,r,p,fac); print(n,sc,r,fac,flush=True)
with open(log,'a') as f: f.write(json.dumps({'n':n,'kind':'eis','gram':'2 1 2','circles':best[0],'R2':'%d/%d'%best[1],'fac':best[3],'pts':best[2]})+'\n')
