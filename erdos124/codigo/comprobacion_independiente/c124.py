# Coordinator's independent check for #124 (written from the definitions, without reading the lane's solve.c/full.c/batch_check.py).
# P_k(D): multiset of d^e, d in D, e >= k. T_k(D): largest non-representable n (sum of a sub-multiset).
# Method: truncated subset-sum bitset (Python int) over the first m sorted powers, then a NON-symmetric interval induction:
# if [M, L] is covered by a_1..a_r and a_{r+1} <= L-M+1, then [M, L+a_{r+1}] is covered by a_1..a_{r+1}.
# Tail closed (sigma>1) once (sigma-1)*a_{r+1} >= S_r - L_r + C_k + M - 1, using: sum of powers < X  >=  sigma*X - C_k.
import sys, random
from fractions import Fraction as Fr
def minimal_sets(r):
    out=[]
    def rec(ch,s,start):
        j=r-len(ch)
        if j==0:
            return
        if j==1:
            # last element: s + 1/(d-1) >= 1, and s<1 (so the set minus the last is <1); minimality otherwise automatic
            if s>=1: return
            dmax=1+int(1/(1-s)) if s<1 else None
            for d in range(start,dmax+1):
                if s+Fr(1,d-1)>=1: out.append(tuple(ch+[d]))
            return
        d=start
        while True:
            if s+Fr(j,d-1)<1: break
            ns=s+Fr(1,d-1)
            if ns<1: rec(ch+[d],ns,d+1)
            d+=1
    rec([],Fr(0),3)
    # minimality: removing any single element gives sum < 1 (enough: removing the largest base, the smallest term)
    res=[]
    for D in out:
        S=sum(Fr(1,d-1) for d in D)
        if S>=1 and all(S-Fr(1,d-1)<1 for d in D): res.append(D)
    return res
def powers(D,k,lim):
    P=[]
    for d in D:
        x=d**k
        while x<=lim: P.append(x); x*=d
    P.sort(); return P
def T(D,k,claim,tailcap=10**40,maxbits=6*10**9):
    sig=sum(Fr(1,d-1) for d in D); Ck=sum(Fr(d**k,d-1) for d in D)
    M=claim+1
    P=powers(D,k,10**60)
    m0=sum(1 for a in P if a<M)
    m=m0; S=sum(P[:m])
    while S-P[m]<M+2: S+=P[m]; m+=1
    tries=0
    while True:
        tries+=1
        if tries>60: return ('no start',None)
        B=max(M+P[m]+2, S//2+2)
        if B>maxbits: return ('too big for bitset',None)
        mask=(1<<(B+1))-1; bits=1
        for a in P[:m]:
            if a>B: break
            bits|=(bits<<a)&mask
        if (bits>>(M-1))&1: return ('M-1 representable',None)
        y=bits>>M; idx=((y+1)&~y).bit_length()-1; L=M+idx-1
        if L>=S//2+1: L=max(L,S-M)
        if L-M+1<P[m]:
            S+=P[m]; m+=1; continue
        Sr=S; r=m; failed=False
        while True:
            a=P[r]
            if sig>1 and (sig-1)*a>=Sr-L+Ck+M-1: return ('ok',r)
            if a>tailcap: return ('ok up to cap (sigma=1)',r)
            if a>L-M+1: failed=True; break
            L+=a; Sr+=a; r+=1
        # restart with the bitset over the first r+1 elements
        while m<=r: S+=P[m]; m+=1
if __name__=='__main__':
    mode=sys.argv[1]
    if mode=='enum':
        for r in (3,4,5):
            Ls=minimal_sets(r); s1=sum(1 for D in Ls if sum(Fr(1,d-1) for d in D)==1)
            print('r=%d minimal sets: %d  sigma=1: %d  max base: %d'%(r,len(Ls),s1,max(max(D) for D in Ls)))
            if r==5: open('sets5_mine.txt','w').write('\n'.join(','.join(map(str,D)) for D in Ls))
    elif mode=='table4':
        import csv
        k=int(sys.argv[2]); cap=int(sys.argv[3]) if len(sys.argv)>3 else 10**18
        rows=list(csv.DictReader(open(sys.argv[4] if len(sys.argv)>4 else 'tabla.csv')))
        bad=0; n=0; skipped=0
        for row in rows:
            D=tuple(map(int,row['D'].split(','))); t=int(row['T%d'%k])
            if t>cap: skipped+=1; continue
            st,_=T(D,k,t); n+=1
            if not st.startswith('ok'): bad+=1; print('MISMATCH',D,t,st)
            elif st!='ok': print('note',D,t,st)
        print('four bases k=%d: checked %d, mismatches %d, skipped (T>%d) %d'%(k,n,bad,cap,skipped))
    elif mode=='five':
        k=int(sys.argv[2]); f=sys.argv[3]; cap=int(sys.argv[4]); samp=int(sys.argv[5])
        rows=[]
        for l in open(f):
            if l.startswith('#') or not l.strip(): continue
            a=l.replace('\t',' ').split()
            if ',' in a[0]: D=tuple(map(int,a[0].split(','))); t=int(a[2])
            else: D=tuple(map(int,a[:5])); t=int(a[6])
            rows.append((D,t))
        print('rows',len(rows),'max',max(rows,key=lambda x:x[1]))
        random.seed(1); sel=[x for x in rows if x[1]<=cap]
        if samp and samp<len(sel): sel=random.sample(sel,samp)
        bad=0; s1=0
        for D,t in sel:
            st,_=T(D,k,t)
            if not st.startswith('ok'): bad+=1; print('MISMATCH',D,t,st)
            elif st!='ok': s1+=1
        print('five bases k=%d: checked %d (cap %d), mismatches %d, sigma=1 tails left open %d'%(k,len(sel),cap,bad,s1))
    elif mode=='one':
        D=tuple(map(int,sys.argv[2].split(','))); k=int(sys.argv[3]); t=int(sys.argv[4])
        print(D,k,t,T(D,k,t)); print(D,k,t+1,'(should fail)',T(D,k,t+1)[0])
