# T1: LB(basic) <= sum w^2 for arbitrary sets with 0<=a_1<...<a_m, a_k<=k^2;
#     LB(capped) <= sum w^2 for those of them whose windows respect the caps U_y.
# T2: sum w^2 <= UB for weak Sidon sets; nu(d)<=2; #3-AP <= m-2 (Lemmas 1-3).
import random
from collections import Counter
from cert40 import certify, upper_bound, Fub
def windows(A,u,top):
    S=set(A); out=[]; lo=-u+1
    w=sum(1 for a in A if lo<=a<=lo+u-1)
    for y in range(lo,top+1):
        out.append((y,w))
        if y in S: w-=1
        if y+u in S: w+=1
    return out
def energy(A,u): return sum(w*w for _,w in windows(A,u,max(A)))
def energy_pairs(A,u): return sum(max(0,u-abs(a-b)) for a in A for b in A)
def respects_caps(A,u,top):
    return all(w<=Fub(min(y+u-1,top)-max(y,0)+1) for y,w in windows(A,u,top))
def is_weak_sidon(A):
    s=set()
    for i in range(len(A)):
        for j in range(i+1,len(A)):
            t=A[i]+A[j]
            if t in s: return False
            s.add(t)
    return True
random.seed(2026); Q=10**6
cnt=cntc=0
for m,u in [(130,1488),(121,1370),(60,500),(30,200),(130,300)]:
    lb,_=certify("basic",m,u,1,1,Q); lbc,_=certify("capped",m,u,1,1,Q)
    fams=[[k*k for k in range(1,m+1)],[k*k-1 for k in range(1,m+1)],[k-1 for k in range(1,m+1)]]
    for t in range(40):
        A=[];prev=-1
        for k in range(1,m+1):
            hi=k*k; lo=prev+1
            x=random.randint(lo,hi) if random.random()<0.3 else hi-random.randint(0,min(hi-lo,3*k))
            A.append(x); prev=x
        fams.append(A)
    for A in fams:
        assert A[0]>=0 and all(A[i]<A[i+1] for i in range(m-1)) and all(A[k-1]<=k*k for k in range(1,m+1))
        e=energy(A,u); assert e==energy_pairs(A,u)
        assert e*Q*Q>=lb; cnt+=1
        if respects_caps(A,u,m*m): assert e*Q*Q>=lbc; cntc+=1
print("T1: basic LB <= energy on",cnt,"sets; capped LB <= energy on",cntc,"cap-respecting sets: OK")
W1=[0,2,3,4,8,13,22,34,46,79,107,124,160,175,224,240,247,307,355,390,417,444,503,572,609,667,706,758]
sets=[W1]
while len(sets)<300:
    m=random.randint(3,60); A=[0]; x=0
    while len(A)<m:
        x+=random.randint(1,40)
        if is_weak_sidon(A+[x]): A.append(x)
    sets.append(A)
c2=0; maxT=0
for A in sets:
    m=len(A); assert is_weak_sidon(A)
    nu=Counter(b-a for a in A for b in A if b>a); assert max(nu.values())<=2
    S=set(A); T=sum(1 for a in A for d in range(1,max(A)+1) if a-d in S and a+d in S)
    assert T<=m-2 and T==sum(1 for v in nu.values() if v==2); maxT=max(maxT,T)
    top=max(A)
    for u in [1,2,5,17,60,200,1000]:
        e=energy(A,u); assert e<=upper_bound(m,u); c2+=1
        assert respects_caps(A,u,top)       # Lemma 4 on real weak Sidon sets
print("T2: energy <= UB and caps respected on",c2,"(set,u) pairs of",len(sets),"weak Sidon sets: OK; max #3-AP",maxT)
