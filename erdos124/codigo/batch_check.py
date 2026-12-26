#!/usr/bin/env python3
# Batch version of tail_check.py (same logic, one process) + call of program B (./full) for each set.
# usage: python3 -I batch_check.py k solveA_output > table
# For each line "D=... T=..." of program A: M=T+1;
#   * m* = least m with a_{m+1} >= M and Graham's step a_{r+1} <= S_r-2M+1 for all r >= m, examined up to
#     XA=(C_k+2M-1)/(sigma-1) (sigma>1) or 10^300 (sigma=1);
#   * Python big-integer subset sums of a_1..a_m for m=m*,m*+1,... until [M,S_m-M] has no gap; M-1 not a sum;
#   * ./full k M m D  (program B, C, no symmetry) must print verdict=OK;
#   * program A's prefix length must be >= m*.
# If S_m exceeds MAXBITS (environment, default 6e8) the Python bitset is skipped and only program B is used.
import sys,re,subprocess,os
from fractions import Fraction as F
MAXBITS=int(os.environ.get('MAXBITS','600000000'))
k=int(sys.argv[1]); here=os.path.dirname(os.path.abspath(__file__))
bad=0;n=0
for line in open(sys.argv[2]):
    D=[int(x) for x in re.search(r'D=([\d,]+)',line).group(1).split(',')]
    T=int(re.search(r' T=(\d+)',line).group(1)); mA=int(re.search(r' m=(\d+)',line).group(1)); M=T+1
    sigma=sum(F(1,d-1) for d in D); Ck=sum(F(d**k,d-1) for d in D); Q=Ck+2*M-1
    XA = 10**300 if sigma==1 else int(Q/(sigma-1))+1
    cur=[d**k for d in D]; els=[]
    while True:
        i=min(range(len(D)),key=lambda j:cur[j]); a=cur[i]; cur[i]*=D[i]; els.append(a)
        if a>XA: break
    S=[0]
    for a in els: S.append(S[-1]+a)
    mstar=0; ok=True
    for r in range(1,len(els)):
        x=els[r]
        if not S[r] >= sigma*x-Ck: ok=False
        if not (x>=M and x<=S[r]-2*M+1): mstar=r+1
    if mstar>=len(els)-1: ok=False
    m=mstar; non=-1; pybits=True
    while ok:
        if S[m]>MAXBITS: pybits=False; break      # too large for Python big integers: program B only
        bits=1
        for a in els[:m]: bits|=bits<<a
        S2=S[m]
        if (bits>>(M-1))&1: ok=False; break
        lo=M; hi=S2-M
        if hi>=lo and ((bits>>lo)&((1<<(hi-lo+1))-1))==(1<<(hi-lo+1))-1: 
            non=M-bin(bits&((1<<M)-1)).count("1"); break
        m+=1
        if m>=len(els)-1: ok=False
    resB="-"
    while ok:
        o=subprocess.run([os.path.join(here,"full"),str(k),str(M),str(m)]+[str(d) for d in D],capture_output=True,text=True).stdout
        mB=re.search(r'nonsums_below_M=(\d+) verdict=OK',o)
        if mB and (not pybits or int(mB.group(1))==non):
            non=int(mB.group(1)); resB="B:OK"+("" if pybits else "(sin_bitset_Python)"); break
        if pybits or m>=len(els)-2 or m>mstar+8: ok=False; break
        m+=1                                       # B-only search of a gap-free prefix
    if mA<mstar: ok=False
    n+=1; bad+= (not ok)
    print("D=%s k=%d sigma=%s T=%d mstar=%d m=%d S_m=%d nonsums=%d steps=%d upto=%s %s A:m=%d %s"%(",".join(map(str,D)),k,sigma,T,mstar,m,S[m],non,len(els)-mstar,("1e300" if sigma==1 else str(XA)),resB,mA,"ALLOK" if ok else "FAIL"))
print("sets=%d failures=%d"%(n,bad),file=sys.stderr)
