import subprocess, sys, os, json
here=os.path.dirname(os.path.abspath(__file__))
def tops(f,k=12):
    out=subprocess.run(['nice','-n','15',os.path.join(here,'tri')],stdin=open(f),capture_output=True,text=True).stdout
    r=[]
    for l in out.split('\n')[:k]:
        if 'R2=' in l: r.append(tuple(map(int,l.split('R2=')[1].split()[0].split('/'))))
    return r
def gen(kind,N,cx=0.0,cy=0.0):
    f=os.path.join(here,'amb_%s_%d_%g_%g.txt'%(kind,N,cx,cy))
    if not os.path.exists(f): subprocess.run(['python3','-I',os.path.join(here,'gen.py'),kind,str(N),f,str(cx),str(cy)])
    return f
def lsa(n,amb,rn,rd,iters,seed,T0=0.6):
    out=subprocess.run(['nice','-n','15',os.path.join(here,'lsa'),str(rn),str(rd),str(n),str(iters),str(seed),str(T0)],stdin=open(amb),capture_output=True,text=True).stdout
    l=out.split('\n'); return int(l[0].split()[1]), l[1]
if __name__=='__main__':
    kind=sys.argv[1]; ns=[int(x) for x in sys.argv[2].split(',')]; fac=float(sys.argv[3]); iters=int(sys.argv[4]); nseed=int(sys.argv[5]); log=sys.argv[6]
    for n in ns:
        amb=gen(kind,int(fac*n)); win=gen(kind,n)
        cands=[]
        for r in tops(win)+tops(amb):
            if r not in cands: cands.append(r)
        best=(-1,None,None)
        for r in cands:
            for sd in range(1,nseed+1):
                sc,p=lsa(n,amb,r[0],r[1],iters,sd)
                if sc>best[0]: best=(sc,r,p)
        g='2 1 2' if kind=='eis' else '1 0 1'
        with open(log,'a') as f: f.write(json.dumps({'n':n,'kind':kind,'gram':g,'circles':best[0],'R2':'%d/%d'%best[1],'pts':best[2]})+'\n')
        print(n,best[0],best[1],flush=True)
