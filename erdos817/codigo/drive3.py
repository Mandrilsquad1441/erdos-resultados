# usage: drive3.py k nmax per_N_timeout   -> logs every N tried (A, mode 2: largest element exactly N)
import subprocess,sys,time
k=int(sys.argv[1]); nmax=int(sys.argv[2]); tlim=float(sys.argv[3])
g=0
for n in range(1,nmax+1):
    N=g+1; t0=time.time()
    while True:
        try: out=subprocess.run(['nice','-n','15','./gkA2',str(k),str(n),str(N),'2'],capture_output=True,text=True,timeout=tlim).stdout
        except subprocess.TimeoutExpired: print('k',k,'n',n,'TIMEOUT at N',N,'(all N<%d excluded)'%N,flush=True); sys.exit()
        if 'witness' in out: break
        N+=1
    g=N; print('k',k,'n',n,'g=',g,'witness',out.split('witness:')[1].strip(),'t=%.1f'%(time.time()-t0),flush=True)
