# Compare, for n = 10..nmax and all N <= Nmax(n), the number of valid sequences with last term exactly N
# given by pure.c (no pruning) with engine Q restricted (segQ2L, rules R1-R3 + last term = N), engine B
# (segBL, rules 3) and with engine Q unrestricted (segQ2: cumulative counts).
import subprocess, sys
A=[0,1,2,4,5,7,10,12,13,15,18,21,24,25,29,30,33,36,38,41,47,50,52]
nmax=int(sys.argv[1]); extra=int(sys.argv[2])
bad=0; tot=0
for n in range(10,nmax+1):
    Nmax=A[n]+extra
    out=subprocess.run(['./pure',str(n),str(Nmax)],capture_output=True,text=True).stdout.split('\n')
    cum=0
    for l in out:
        if not l: continue
        _,N,c=map(int,l.split()); cum+=c
        if N<=n: continue
        def sols(cmd):
            o=subprocess.run(cmd,capture_output=True,text=True).stdout.strip().split('\n')[-1]
            return int(o.split('sols=')[1].split()[0])
        q=sols(['./segQ2L',str(n),str(N),'2','count','1']); b=sols(['./segBL',str(n),str(N),'3','count']); u=sols(['./segQ2',str(n),str(N),'2','count','1'])
        tot+=1
        if not (q==c and b==c and u==cum): bad+=1; print('MISMATCH',n,N,c,q,b,cum,u)
    print('n',n,'N<=',Nmax,'total solutions',cum,flush=True)
print('cases',tot,'bad',bad)
