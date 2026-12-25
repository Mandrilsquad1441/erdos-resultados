# Soundness tests for cert40.py (basic and capped modes).
import random, itertools
from cert40 import certify, fvals
def energy(A,u):
    S=set(A); lo=min(A)-u+1; hi=max(A); tot=0
    w=sum(1 for a in A if lo<=a<=lo+u-1)
    for y in range(lo,hi+1):
        tot+=w*w
        if y in S: w-=1
        if y+u in S: w+=1
    return tot
def weak_sets(f, Lmax):
    """all weak Sidon sets 0<=a_1<..<a_L with a_k<=f(k), by literal DFS (sets of off-diagonal sums)."""
    out={}
    def rec(A,sums):
        k=len(A); out.setdefault(k,[]).append(tuple(A))
        if k==Lmax: return
        lo=A[-1]+1 if A else 0
        for x in range(lo,f(k+1)+1):
            new=[x+a for a in A]
            if any(s in sums for s in new): continue
            rec(A+[x],sums|set(new))
    rec([],frozenset()); return out
Q=10**4
# (a) no certificate where sets exist
for (num,den,mmax) in [(1,2,10),(2,3,16),(1,1,28)]:
    bad=0
    for m in range(3,mmax+1):
        us=list(range(1,min(8*m+40,300)))+list(range(300,12*m+40,25))
        for u in us:
            for mode in ("basic","capped"):
                L,U=certify(mode,m,u,num,den,Q)
                if L>U: bad+=1; print("UNSOUND",mode,num,den,m,u)
    print(flush=True); print(f"(a) f=k^2*{num}/{den}, m=3..{mmax}: certificates fired = {bad}")
# (b) literal: LB <= energy for every weak Sidon set of the toy model f=floor(2k^2/3)
f=lambda k:(2*k*k)//3
S=weak_sets(f,16); tot=0
for m in range(3,17):
    for u in [1,2,3,5,8,13,21,34,55,89]:
        Lb,_=certify("basic",m,u,2,3,Q); Lc,_=certify("capped",m,u,2,3,Q)
        for A in S.get(m,[]):
            e=energy(A,u)*Q*Q
            assert Lb<=e and Lc<=e, (m,u,A)
            tot+=1
print(flush=True); print("(b) toy 2k^2/3: LB<=energy for",sum(len(v) for k,v in S.items() if k>=3),"sets,",tot,"(set,u) checks: OK")
# (b') prefixes of the three length-28 witnesses for k^2 (Fernando Moreno Ruiz, witnesses.txt W1) and random weak Sidon DFS sets
W1=[0,2,3,4,8,13,22,34,46,79,107,124,160,175,224,240,247,307,355,390,417,444,503,572,609,667,706,758]
random.seed(7); sets=[W1]
def rand_weak(m):
    A=[];sums=set()
    for k in range(1,m+1):
        lo=A[-1]+1 if A else 0
        c=[x for x in range(lo,k*k+1) if not any(x+a in sums for a in A)]
        if not c: return None
        x=random.choice(c[:max(1,len(c)//3)]); sums|={x+a for a in A}; A.append(x)
    return A
while len(sets)<60:
    A=rand_weak(random.randint(8,22))
    if A: sets.append(A)
cnt=0
for A in sets:
    for m in range(3,len(A)+1,5):
        P=A[:m]
        for u in [2,7,30,100,400]:
            for mode in ("basic","capped"):
                L,_=certify(mode,m,u,1,1,Q); assert L<=energy(P,u)*Q*Q; cnt+=1
print(flush=True); print("(b') k^2 model: LB<=energy on",cnt,"(prefix,u,mode) checks: OK")
# (c) thresholds of the capped certificate in toy models
for (num,den,start) in [(1,2,11),(2,3,17)]:
    for m in range(start,80):
        ok=False
        for u in range(1,8*m+40):
            L,U=certify("capped",m,u,num,den,Q)
            if L>U: ok=True; break
        if ok: print(f"(c) f=k^2*{num}/{den}: capped certificate first fires at m={m} (exhaustive max length: {start-1})"); break
