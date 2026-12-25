# For each (k,n,g): run A (mode 0) and B at N=g-1 and N=g; the count vectors must agree; last entry 0 at g-1, >0 at g.
# usage: crosscheck.py table.txt [tmax_seconds_per_run]
import sys,subprocess,time
tmax=float(sys.argv[2]) if len(sys.argv)>2 else 600
def run(cmd):
    t=time.time()
    try: out=subprocess.run(['nice','-n','15']+cmd,capture_output=True,text=True,timeout=tmax).stdout
    except subprocess.TimeoutExpired: return None,time.time()-t
    return out,time.time()-t
def vec(out,tag): return [int(x) for x in out.split(tag)[1].split('nodes')[0].split('witness')[0].split('none')[0].split()]
allok=True
for line in open(sys.argv[1]):
    p=line.split()
    if not p or p[0].startswith('#'): continue
    k,n,g=map(int,p[:3])
    for N in (g-1,g):
        if N==0: continue
        a,ta=run(['./gkA',str(k),str(n),str(N),'0']); b,tb=run(['./gkB',str(k),str(n),str(N)])
        if a is None or b is None: print('k=%d n=%d N=%d TIMEOUT (A %s, B %s)'%(k,n,N,a is not None,b is not None),flush=True); allok=False; continue
        va=vec(a,'V:'); vb=vec(b,'U:')
        ok=(va==vb) and ((va[-1]==0) if N==g-1 else (va[-1]>0))
        allok&=ok
        print('k=%d n=%d N=%d A=%s B=%s %s  [A %.1fs, B %.1fs]'%(k,n,N,va,vb,'AGREE'+(' none' if N==g-1 else ' extremal=%d'%va[-1]) if ok else 'MISMATCH',ta,tb),flush=True)
print('ALL AGREE' if allok else 'NOT ALL')
