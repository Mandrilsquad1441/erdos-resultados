import subprocess, sys, time, os
# usage: drive2.py r n0 F(n0-1) N  -> logs every run in ../logs/r{r}/n{n}.txt
r=int(sys.argv[1]); n0=int(sys.argv[2]); F=int(sys.argv[3]); N=int(sys.argv[4])
prog='./cfirst'
d='../logs/r%d'%r; os.makedirs(d,exist_ok=True)
def isprime(p): return p>1 and all(p%q for q in range(2,int(p**0.5)+1))
for n in range(n0,N+1):
    t=time.time()
    if isprime(n):
        F+=1; print(n,F,'prime',flush=True); continue
    out=subprocess.run([prog,str(n),str(r),str(F+1),'1'],capture_output=True,text=True).stdout
    open('%s/n%d_FT%d_forced.txt'%(d,n,F+1),'w').write(out)
    st=[l for l in out.splitlines() if l.startswith('stats')]
    if 'FOUND' in out:
        assert 'defcheck=OK' in out, out
        F+=1; res='jump'
    else:
        assert 'NONE' in out, out
        res='flat'
    print(n,F,res,'%.1fs'%(time.time()-t),st[0] if st else '',flush=True)
