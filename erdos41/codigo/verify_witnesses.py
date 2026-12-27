#!/usr/bin/env python3
# Independent check of every witness, straight from the definitions (standard library only).
# File format (datos/testigos_densidad.txt), one witness per line:
#   p q X Y : a_1 a_2 ... a_K        meaning: the set is B_3 and |A ∩ [1,N]| >= (p/q) N^(1/3) for all X <= N <= Y
# File format (datos/testigos_reglas.txt):   k span : marks       meaning: B_3 set with k marks and that span
import sys
def is_b3(S):
    seen=set(); S=sorted(S); n=len(S)
    for i in range(n):
        for j in range(i,n):
            for k in range(j,n):
                s=S[i]+S[j]+S[k]
                if s in seen: return False
                seen.add(s)
    return len(seen)==n*(n+1)*(n+2)//6
def dense(S,p,q,X,Y):
    S=sorted(S); idx=0; p3=p**3; q3=q**3
    for N in range(1,Y+1):
        while idx<len(S) and S[idx]<=N: idx+=1
        if N>=X and idx**3*q3 < p3*N: return False   # exact integer test of idx >= (p/q) N^(1/3)
    return True
def main(fd,fr):
    bad=0; n=0
    for line in open(fd):
        line=line.split('#')[0].strip()
        if not line: continue
        head,marks=line.split(':'); p,q,X,Y=map(int,head.split()); S=list(map(int,marks.split()))
        ok = len(set(S))==len(S) and min(S)>=1 and is_b3(S) and dense(S,p,q,X,Y)
        # the window is maximal for THIS set: it must fail at Y+1 (sanity; optimality over all sets is the census)
        fails_next = not dense(S,p,q,X,Y+1)
        n+=1; bad+= (not ok)
        print("densidad c=%d/%d X=%d Y=%d K=%d : %s%s"%(p,q,X,Y,len(S),"OK" if ok else "FALLA",""if fails_next else " (este conjunto sigue siendo denso en Y+1)"))
    for line in open(fr):
        line=line.split('#')[0].strip()
        if not line: continue
        head,marks=line.split(':'); k,span=map(int,head.split()); S=list(map(int,marks.split()))
        ok = len(S)==k and len(set(S))==k and max(S)-min(S)==span and is_b3(S)
        n+=1; bad+=(not ok)
        print("regla k=%d diametro=%d : %s"%(k,span,"OK" if ok else "FALLA"))
    # negative controls: a 3-term AP-like collision and a perturbed witness must be rejected
    assert not is_b3([1,2,3]) and not is_b3([0,1,2,5]) and is_b3([0,1,4]) and is_b3([0,1,7,11])
    assert not dense([1,2,5,14,33],5,4,2,65) and dense([1,2,5,14,33],5,4,2,64)
    print("controles negativos: OK"); print("TOTAL %d testigos, %d fallos"%(n,bad)); return bad
if __name__=="__main__": sys.exit(1 if main(sys.argv[1],sys.argv[2]) else 0)
