# check_windows.py id listfile M W seed : compare the list with an independent pure-Python
# classification (certpy: Lucas certificates / explicit composite witnesses) on the top window
# [M-W+1, M] and on 4 random windows of length W/4.
import sys, os, random
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from certpy import is_prime, composite_witness
id_=int(sys.argv[1]); ms=np.memmap(sys.argv[2],dtype='<u4',mode='r'); M=int(sys.argv[3]); W=int(sys.argv[4])
random.seed(int(sys.argv[5]))
f={1:lambda m:m*m+1,2:lambda m:m*m+m+1,3:lambda m:m*m+2,4:lambda m:m**3+2,5:lambda m:m**4+1}[id_]
wins=[(M-W+1,M)]+[(s,s+W//4-1) for s in (random.randint(2,M-W) for _ in range(4))]
tot=0;bad=0;np_=0
for lo,hi in wins:
    a=int(np.searchsorted(ms,lo,side='left')); b=int(np.searchsorted(ms,hi,side='right'))
    L=set(int(x) for x in ms[a:b])
    for m in range(lo,hi+1):
        N=f(m)
        if m in L:
            ok=is_prime(N); np_+=1
        else:
            ok=composite_witness(N) is not None or not is_prime(N)
        tot+=1
        if not ok: bad+=1; print('MISMATCH m=',m)
    print('window [%d,%d]: %d primes in list, checked'%(lo,hi,len(L)))
print('id=%d checked %d values (%d listed primes re-proved), mismatches=%d'%(id_,tot,np_,bad))
