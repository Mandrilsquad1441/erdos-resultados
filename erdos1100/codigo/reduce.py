import subprocess,random,sys
random.seed(1)
for l in open(sys.argv[1]):
    h,ws=l.split(':'); k,v=map(int,h.split()); w=[int(x) for x in ws.split()]
    best=None; hist={}
    for bits in (10,12,14,16,18,20):
        mx=0
        for t in range(int(sys.argv[2])):
            M=random.uniform(2**bits,2**(bits+1)); f=M/max(w)
            w2=[max(1,round(x*f)) for x in w]
            open('shr.txt','w').write(' '.join(map(str,w2)))
            o=subprocess.run(['./busca_sa',str(k),'shr.txt','1','0','1','1','1','/dev/null'],capture_output=True,text=True).stderr.split('\n')[0]
            s=int(o.split()[-1]); mx=max(mx,s)
            if s>=v and (best is None or max(w2)<max(best)): best=w2
        hist[bits]=mx
        if best: break
    print(k,v,hist,best)
