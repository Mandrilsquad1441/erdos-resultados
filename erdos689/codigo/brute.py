# Erdos 689 -- literal brute force used to validate bbB (and, for M=n, r=2, bbA) on small instances.
# P(n,M,r): is there one class a_p mod p for every prime p<=M such that every x in [1,n] lies in >= r classes?
# Enumerates every tuple of residues, no pruning. Then calls ./bbB for the same instance and compares verdicts.
import itertools, subprocess, sys
def primes_upto(M): return [p for p in range(2,M+1) if all(p%d for d in range(2,int(p**.5)+1))]
def brute(n,M,r):
    ps=primes_upto(M)
    for tup in itertools.product(*[range(p) for p in ps]):
        ok=True
        for x in range(1,n+1):
            h=0
            for p,a in zip(ps,tup):
                if x%p==a: h+=1
            if h<r: ok=False; break
        if ok: return True
    return False
bad=0; tot=0; feas=0; feas2=0
for M in (2,3,5,7,11,13):
    for r in (1,2,3):
        for n in range(2,27):
            if M==13 and n>22 and r>1: continue
            b=brute(n,M,r)
            out=subprocess.run(["./bbB",str(M),str(M),"0",str(M-n),str(r)],capture_output=True,text=True).stdout.split()
            v=out[2]
            tot+=1; feas+=b; feas2+=(b and r>=2)
            if (v=="FEASIBLE")!=b: bad+=1; print("MISMATCH",n,M,r,b,out)
print("bbB vs brute: instances",tot,"feasible",feas,"(of them with r>=2:",feas2,") mismatches",bad)
# bbA (r=2 only) against brute force on P(n,m,2) for m<=13 and 1<=n<=m+11 (includes feasible instances with n<<m)
bad2=0; tot2=0; f2=0
for m in (2,3,5,7,11,13):
    for n in range(1,min(m+12,23)):
        b=brute(n,m,2)
        v=subprocess.run(["./bbA",str(m),str(m),"0",str(m-n)],capture_output=True,text=True).stdout.split()[2]
        tot2+=1; f2+=b
        if (v=="FEASIBLE")!=b: bad2+=1; print("MISMATCH A",n,m,b,v)
print("bbA vs brute: instances",tot2,"feasible",f2,"mismatches",bad2)
