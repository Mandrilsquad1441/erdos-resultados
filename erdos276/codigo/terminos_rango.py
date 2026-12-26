# usage: python3 terminos_rango.py Y {A|B|C} n1 n2 ...   (n odd, any sign)
# For each odd index n, x_n = u_k v_k (k=(n-1)/2); prints gcd(F_S(w,Y), w) for w=|u_k|,|v_k|
# using program A (Python, progA.py), B (lucasv.c via runB.py) or C (fibpair64.c via runC.py).
import sys, subprocess, time
sys.path.insert(0,'.')
from terms import uv
import progA
Y=int(sys.argv[1]); prog=sys.argv[2]; ns=[int(a) for a in sys.argv[3:]]
for n in ns:
    u,v=uv(n)
    for name,w in (('u',abs(u)),('v',abs(v))):
        t=time.time()
        if prog=='A': out="gcd=%d"%progA.test(w,Y)
        elif prog=='B': out=subprocess.run(['python3','-I','runB.py',str(Y),str(w)],capture_output=True,text=True).stdout.strip()
        else: out=subprocess.run(['python3','-I','runC.py',str(Y),str(w)],capture_output=True,text=True).stdout.strip()
        print(prog,"Y=%d"%Y,"n=%d"%n,name,"digits=%d"%len(str(w)),out,"t=%.1fs"%(time.time()-t),flush=True)
