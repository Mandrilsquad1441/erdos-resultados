# compare.py: per-residue comparison of the residue certificate (cert338.py, program C)
# with the integer DP (intdp, program D) on the last period of the window.
import sys, subprocess, io, contextlib, os, re
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cert338
def run(m,S,E,N,N0):
    buf=io.StringIO()
    with contextlib.redirect_stdout(buf): cert338.main(m,S,E)
    o={}; rho={}
    for line in buf.getvalue().splitlines()[1:]:
        mm=re.match(r'r=\s*(\d+)\s+ord (\d+) via \S+\s+rord\s+(\d+)',line); r=int(mm.group(1)); o[r]=int(mm.group(2)); rho[r]=int(mm.group(3))
    out=subprocess.run(['./intdp',str(m),','.join(map(str,S)),','.join(map(str,E)),str(N),str(N0),'p'],capture_output=True,text=True).stdout
    ok=True
    for line in out.splitlines():
        if line.startswith('RES'):
            _,r,g,rr=line.split(); r,g,rr=int(r),int(g),int(rr)
            if g!=o[r] or rr!=rho[r]: ok=False; print('MISMATCH',m,r,g,o[r],rr,rho[r])
    print("m=%d S=%s E=%s: per-residue (o,rho) from cert338 == integer DP on last period: %s"%(m,S,E,ok))
for args in [(26,[0,2],[6,9,21,22],10000,2000),(53,[0,1],[3,12,42,51],120000,60000),(64,[0,1],[11,52,62],200000,100000),(64,[0,1],[7,56,62],250000,125000),(10,[0,3],[4,6],4000,1500),(12,[0,1],[3,10],6000,1000),(30,[0,1],[3,10,28],30000,15000)]:
    run(*args)
