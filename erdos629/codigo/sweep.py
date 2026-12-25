#!/usr/bin/env python3
# sweep.py a b q Mlo Mhi steps tag : for each M, shrink N starting below the closure front value
import sys, json, subprocess, glob, re, os
a,b,q,Mlo,Mhi,steps,tag = int(sys.argv[1]),int(sys.argv[2]),int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]),int(sys.argv[6]),sys.argv[7]
front = json.load(open('fronts_10.json'))['%d,%d'%(a,b)]
best = {}
for M in range(Mlo,Mhi+1):
    N0 = min([n for m,n in front if m<=M], default=None)
    if N0 is None: continue
    # also use results found so far (monotone in M)
    prev = min([n for m,n in best.items() if m<=M], default=10**9)
    start = min(N0, prev) - 1
    if start < 1: continue
    pre = '../out/sw%s'%tag
    out = subprocess.run(['./ls2',str(q),str(a),str(b),str(M),str(start),str(1000+M),str(steps),'1',pre],capture_output=True,text=True).stdout
    found = [int(x) for x in re.findall(r'type \(%d,(\d+)\) sum'%M, out)]
    if found:
        best[M] = min(found)
        print('(%d,%d) q=%d M=%d: closure N=%d, found N=%d  sum %d'%(a,b,q,M,N0,best[M],M+best[M]),flush=True)
    else:
        print('(%d,%d) q=%d M=%d: closure N=%d, nothing below %d'%(a,b,q,M,N0,start+1),flush=True)
