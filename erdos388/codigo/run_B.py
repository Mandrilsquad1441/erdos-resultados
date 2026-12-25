#!/usr/bin/env python3
"""Driver for sieveB (Erdos #388), written separately from run_A.py.
usage: run_B.py EHI [ELO|- [K1MIN K1MAX]]   -> all blocks of length k1>=5 with 10^ELO < product <= 10^EHI
(all products <= 10^EHI if ELO is omitted), against every k2 with 4 <= k2 < k1."""
import sys, os, subprocess, time
from math import prod
D=os.path.dirname(os.path.abspath(__file__))
F=lambda x,k: prod(range(x,x+k))
def last_start(k,N):
    """largest x>=1 with F(x,k)<=N, or 0.  Since x^k <= F(x,k) < (x+k)^k, the answer
    lies in (iroot(N,k)-k, iroot(N,k)]; scan down from the integer k-th root."""
    if F(1,k)>N: return 0
    x=iroot(N,k)
    while F(x,k)>N: x-=1
    assert x>=1 and F(x,k)<=N<F(x+1,k)
    return x
def iroot(n,k):
    if n<2: return n
    x=1<<((n.bit_length()+k-1)//k)
    while True:
        y=((k-1)*x+n//x**(k-1))//k
        if y>=x: return x
        x=y
def partner(v,k):
    """y with F(y,k)==v or None: y lies within k of the integer k-th root of v"""
    c=iroot(v,k)
    for y in range(max(1,c-k-1),c+2):
        if F(y,k)==v: return y
    return None
def small_primes(n):
    return [p for p in range(5,n) if all(p%d for d in range(2,int(p**.5)+1))]
SP=small_primes(5000)
def info(k1,k2):
    for q in SP:
        vals={F(y,k2)%q for y in range(q)}
        c=sum(1 for x in range(q) if F(x,k1)%q in vals)
        if c<q: yield q,c/q
def main():
    EH=int(sys.argv[1]); EL=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2]!='-' else None
    ka=int(sys.argv[3]) if len(sys.argv)>3 else 5; kb=int(sys.argv[4]) if len(sys.argv)>4 else 10**9
    hi=10**EH; lo=10**EL if EL is not None else None
    tag='' if len(sys.argv)<=3 else '_k%d-%d'%(ka,kb)
    out=open(os.path.join(D,'..','datos_B_%s_%s%s.log'%(EL,EH,tag)),'w'); t0=time.time(); found=[]; nblocks=0
    k1=5
    while F(1,k1)<=hi:
        b=last_start(k1,hi); a=(last_start(k1,lo)+1) if lo else 1
        if a<=b and ka<=k1<=kb:
            n=b-a+1; nblocks+=n
            for k2 in range(4,k1):
                g=info(k1,k2); W=0; M=1; dens=1.0; S=0
                pend=None
                while True:
                    q,d=next(g)
                    if M*q*800<=n: M*=q; W+=1; dens*=d
                    else: pend=(q,d); break
                S=1; dens*=pend[1]; ds=[pend[1]]
                while dens*n>1e-5 or S<30:
                    q,d=next(g); dens*=d; S+=1; ds.append(d)
                front=8; fd=prod(ds[:8])        # more word-wise primes when the per-prime density is high
                while front<16 and fd>0.002: fd*=ds[front]; front+=1
                res=subprocess.run([os.path.join(D,'sieveB'),str(k1),str(k2),str(a),str(b),str(W),str(S),str(front)],capture_output=True,text=True,check=True).stdout.splitlines()
                fin=[l for l in res if l.startswith('FIN')]; assert len(fin)==1
                cands=[int(l[2:]) for l in res if l.startswith('C ')]
                h=0
                for x in cands:
                    y=partner(F(x,k1),k2)
                    if y is not None: found.append((F(x,k1),x,k1,y,k2)); h+=1
                out.write('%s exact=%d t=%.0fs\n'%(fin[0],h,time.time()-t0)); out.flush()
        k1+=1
    out.write('KMAX=%d total_blocks=%d\n'%(k1-1,nblocks))
    for v,x,k1,y,k2 in sorted(found):
        out.write('HIT [%d..%d] = [%d..%d]  k1=%d k2=%d product=%d %s\n'%(x,x+k1-1,y,y+k2-1,k1,k2,v,'DISJOINT' if x+k1-1<y else 'overlap'))
    out.write('DONE %.0fs\n'%(time.time()-t0)); out.close()
main()
