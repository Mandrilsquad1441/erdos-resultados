#!/usr/bin/env python3
"""Driver for sieveA (Erdos #388).  usage: run_A.py EXP_HI [EXP_LO|- [K1MIN K1MAX]] 
Searches all (k1,k2), k1>k2>=4, all starts x>=1 with 10^EXP_LO < P_k1(x) <= 10^EXP_HI
(EXP_LO omitted: all products <= 10^EXP_HI).  Survivors of the modular sieve are
tested exactly with Python integers."""
import sys, subprocess, time, os
HERE=os.path.dirname(os.path.abspath(__file__))
def P(x,k):
    r=1
    for i in range(k): r*=x+i
    return r
def xmax(k,N):
    """largest x>=0 with P(x,k)<=N (0 if none with x>=1)"""
    if P(1,k)>N: return 0
    lo,hi=1,2
    while P(hi,k)<=N: hi*=2
    while hi-lo>1:
        m=(lo+hi)//2
        if P(m,k)<=N: lo=m
        else: hi=m
    return lo
def primes(n):
    s=bytearray([1])*(n+1); out=[]
    for i in range(2,n+1):
        if s[i]:
            out.append(i)
            for j in range(i*i,n+1,i): s[j]=0
    return out
PR=[q for q in primes(4000) if q>=5]
def dens_iter(k1,k2):
    """yields (q, density) for the informative primes q>=5 (same order as sieveA)"""
    for q in PR:
        img=set()
        for s in range(q):
            r=1
            for i in range(k2): r=r*((s+i)%q)%q
            img.add(r)
        c=0
        for x in range(q):
            r=1
            for i in range(k1): r=r*((x+i)%q)%q
            if r in img: c+=1
        if c<q: yield (q,c/q)
def solve_y(Pv,k2):
    """return y>=1 with P(y,k2)==Pv, or None (exact, bisection)"""
    lo,hi=1,2
    while P(hi,k2)<Pv: hi*=2
    while lo<hi:
        m=(lo+hi)//2
        if P(m,k2)<Pv: lo=m+1
        else: hi=m
    return lo if P(lo,k2)==Pv else None
def main():
    EH=int(sys.argv[1]); EL=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2]!='-' else None
    KA=int(sys.argv[3]) if len(sys.argv)>3 else 5; KB=int(sys.argv[4]) if len(sys.argv)>4 else 10**9
    NH=10**EH; NL=10**EL if EL is not None else 0
    tag='' if len(sys.argv)<=3 else '_k%d-%d'%(KA,KB)
    log=open(os.path.join(HERE,'..','datos_A_%s_%s%s.log'%(EL,EH,tag)),'w')
    hits=[]; t0=time.time(); k1=5; totx=0
    while P(1,k1)<=NH:
        Xhi=xmax(k1,NH); Xlo=xmax(k1,NL)+1 if NL else 1
        if Xlo>Xhi or k1<KA or k1>KB: k1+=1; continue
        span=Xhi-Xlo+1; totx+=span
        for k2 in range(4,k1):
            it=dens_iter(k1,k2); dl=[]
            nwheel=0; M1=1; d=1.0
            while True:
                q,dd=next(it); dl.append((q,dd))
                if M1*q*800<=span: M1*=q; nwheel+=1; d*=dd
                else: break
            ns=1; d*=dl[-1][1]
            while d*span>1e-4 or ns<24:
                q,dd=next(it); dl.append((q,dd)); d*=dd; ns+=1
            fp=[q for q,_ in dl[nwheel:nwheel+12]]
            if fp[8]*fp[7]*fp[6]<=600000: GS,G=3,3
            elif fp[-1]*fp[-2]<=400000: GS,G=2,6
            else: GS,G=1,8
            cmd=[os.path.join(HERE,'sieveA'),str(k1),str(k2),str(Xlo),str(Xhi),str(nwheel),str(ns),str(G),str(GS)]
            out=subprocess.run(cmd,capture_output=True,text=True,check=True).stdout.split('\n')
            end=[l for l in out if l.startswith('END')]; assert len(end)==1
            surv=[int(l.split()[1]) for l in out if l.startswith('S ')]
            nh=0
            for x in surv:
                assert Xlo<=x<=Xhi
                y=solve_y(P(x,k1),k2)
                if y is not None:
                    disj = (x+k1-1 < y)
                    hits.append((x,k1,y,k2,disj)); nh+=1
            log.write('%s survivors=%d exact_hits=%d t=%.0fs\n'%(end[0],len(surv),nh,time.time()-t0)); log.flush()
        k1+=1
    log.write('KMAX=%d total_blocks=%d\n'%(k1-1,totx))
    for h in sorted(hits,key=lambda h:P(h[0],h[1])):
        x,k1_,y,k2,disj=h
        log.write('HIT [%d..%d] = [%d..%d]  k1=%d k2=%d product=%d %s\n'%(x,x+k1_-1,y,y+k2-1,k1_,k2,P(x,k1_),'DISJOINT' if disj else 'overlap'))
    log.write('DONE %.0fs\n'%(time.time()-t0)); log.close()
main()
