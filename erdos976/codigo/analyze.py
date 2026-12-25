# analyze.py id listfile M [Nsmall]
# Statistics of F_f(n) (largest prime factor of f(1)...f(n)) from the ascending list of all
# m<=M with f(m) prime (uint32 little endian).
# Lemma 1: if f is increasing and positive on [1,n] and f(n) < 2 f(m0(n)), where
#          m0(n)=max{m<=n : f(m) prime}, then F_f(n) = f(m0(n)).
# Small n (n<=Nsmall) are computed independently by brute force (trial-division factorisation).
import sys
import numpy as np, hashlib, math
from fractions import Fraction
id_=int(sys.argv[1]); fn=sys.argv[2]; M=int(sys.argv[3])
F={1:lambda m:m*m+1,2:lambda m:m*m+m+1,3:lambda m:m*m+2,4:lambda m:m**3+2,5:lambda m:m**4+1}[id_]
NAME={1:'x^2+1',2:'x^2+x+1',3:'x^2+2',4:'x^3+2',5:'x^4+1'}[id_]
d={1:2,2:2,3:2,4:3,5:4}[id_]
Nsmall=int(sys.argv[4]) if len(sys.argv)>4 else {1:10000,2:10000,3:10000,4:3000,5:300}[id_]
_h=hashlib.sha256()
with open(fn,"rb") as _f:
    for _b in iter(lambda: _f.read(1<<24), b""): _h.update(_b)
h=_h.hexdigest()
ms=np.memmap(fn,dtype="<u4",mode="r")
N=len(ms)
assert N>0 and ms[0]>=1 and int(ms[-1])<=M
CH=1<<22
for s in range(0,N-1,CH):
    a=ms[s:s+CH+1].astype(np.int64); assert np.all(np.diff(a)>0)
print('polynomial',NAME,'degree',d,'M',M,'#{m<=M: f(m) prime} =',N)
print('sha256 of list file:',h)
for k in range(1,20):
    if 10**k<=M: print('  #{m<=10^%d: f(m) prime} ='%k, int(np.searchsorted(ms,10**k,side='right')))
if id_==1:
    out=[]
    for j in range(1,40):
        lim=math.isqrt(10**j-2)
        if lim<=M: out.append(int(np.searchsorted(ms,lim,side='right')))
    print('  #{primes of the form x^2+1 below 10^j}, j=1..%d:'%len(out),','.join(map(str,out)))
# record gaps between consecutive m with f(m) prime
recs=[];best=0
for s in range(0,N-1,CH):
    a=ms[s:s+CH+1].astype(np.int64); g=np.diff(a)
    cm=np.maximum.accumulate(np.concatenate([[best],g]))[:-1]
    for i in np.nonzero(g>cm)[0]: 
        if g[i]>best: best=int(g[i]); recs.append((int(a[i]),best))
print('  record gaps (m_i : m_{i+1}-m_i):',' '.join('%d:%d'%r for r in recs))
# Lemma 1 hypothesis on every plateau [m_i, e_i] (e_i=m_{i+1}-1, last e=M)
K=4 if d<=3 else 6     # (1+1/K)^d < 2
viol=[]; worst=0.0
for s in range(0,N,CH):
    a=ms[s:s+CH+1].astype(np.int64)
    e=np.empty(len(a),np.int64); e[:-1]=a[1:]-1; e[-1]=M if s+CH+1>=N else a[-1]
    sl=slice(0,len(a) if s+CH+1>=N else len(a)-1)
    a=a[sl]; e=e[sl]
    g=e-a+1
    big=(a>=100)
    bad=np.nonzero(big & (K*g>a))[0]   # sufficient condition e < (1+1/K) m fails
    for i in bad:   # exact test
        if not F(int(e[i]))<2*F(int(a[i])): viol.append((int(a[i]),int(e[i])))
    for i in np.nonzero(~big)[0]:
        if not F(int(e[i]))<2*F(int(a[i])): viol.append((int(a[i]),int(e[i])))
    if np.any(big): worst=max(worst,float(np.max(g[big]/a[big])))
print('  plateaus [m0,e] where f(e)<2f(m0) fails:',viol)
print('  max (e-m0+1)/m0 over plateaus with m0>=100: %.3e'%worst)
n_ok = viol[-1][1]+1 if viol else 1
print('  => Lemma 1 gives F(n)=f(m0(n)) for every n in [%d, %d]'%(n_ok,M))
# brute force for n<=Nsmall
LIM=int(math.isqrt(F(Nsmall)))+2
sv=bytearray([1])*(LIM+1); sv[0]=sv[1]=0
for i in range(2,math.isqrt(LIM)+1):
    if sv[i]: sv[i*i::i]=bytearray(len(sv[i*i::i]))
PR=[i for i in range(LIM+1) if sv[i]]
def Pplus(v):
    b=1
    for p in PR:
        if p*p>v: break
        if v%p==0:
            b=p
            while v%p==0: v//=p
    return max(b,v) if v>1 else b
Fb=[0]*(Nsmall+1); W=[0]*(Nsmall+1); cur=0; wm=0
for m in range(1,Nsmall+1):
    v=Pplus(F(m))
    if v>cur: cur=v; wm=m
    Fb[m]=cur; W[m]=wm
def m0(n): return int(ms[np.searchsorted(ms,n,side='right')-1])
bad=sum(1 for n in range(max(1,n_ok),Nsmall+1) if F(m0(n))!=Fb[n])
print('  brute force F(n) vs f(m0(n)) on [%d,%d]: %d mismatches'%(max(1,n_ok),Nsmall,bad))
print('  n<=%d with F(n)!=f(m0(n)):'%Nsmall,[n for n in range(1,Nsmall+1) if n<ms[0] or F(m0(n))!=Fb[n]])
small_rec=[n for n in range(1,Nsmall+1) if Fb[n]>(Fb[n-1] if n>1 else 0)]
for X in (10**4,10**5,10**6,10**7,10**8,10**9):
    if Nsmall<=X<=M: print('  #{n<=%d: F(n)>F(n-1)} = %d'%(X,len(small_rec)+int(np.searchsorted(ms,X,side='right')-np.searchsorted(ms,Nsmall,side='right'))))
def Fx(n): return Fb[n] if n<=Nsmall else F(m0(n))
def wit(n): return W[n] if n<=Nsmall else m0(n)
def fl(x): return x*x+1 if id_==1 else x*x+x+1 if id_==2 else x*x+2 if id_==3 else x**3+2 if id_==4 else x**4+1
print('  sharp constants c(A,B)=min_{A<=n<=B} F(n)/n^%d :'%d)
rows=[]
k=1
while 10**k<M:
    A=10**k; B=min(10**(k+1),M)
    cands=set()
    if A<=Nsmall:
        cands.add(min(range(A,min(B,Nsmall)+1),key=lambda n:Fraction(Fb[n],n**d)))
    if B>Nsmall:
        A2=max(A,Nsmall+1)
        lo=int(np.searchsorted(ms,A2,side='right'))-1   # plateau containing A2
        hi=int(np.searchsorted(ms,B,side='right'))       # plateaus starting <= B
        bestv=None
        for s in range(lo,hi,CH):
            a=ms[s:min(s+CH,hi)+1].astype(np.int64)
            st=a[:min(CH,hi-s)]
            en=np.empty(len(st),np.int64)
            nxt=a[1:len(st)+1]
            en[:len(nxt)]=nxt-1
            if len(nxt)<len(st): en[-1]=B
            en=np.minimum(en,B)
            r=fl(st.astype(np.float64))/en.astype(np.float64)**d
            mn=float(r.min())
            if bestv is None or mn<bestv*(1-1e-9): bestv=mn; keep=set()
            if mn<=bestv*(1+1e-9):
                for i in np.nonzero(r<=bestv*(1+1e-9))[0]: keep.add(int(en[i]))
        cands|=keep
    best=min(cands,key=lambda n:Fraction(Fx(n),n**d))
    fr=Fraction(Fx(best),best**d)
    rows.append((A,B,fr,best,wit(best)))
    print('   [%d, %d]  %d/%d  attained at n=%d (witness m=%d)  = %.15f'%(A,B,fr.numerator,fr.denominator,best,wit(best),float(fr)))
    k+=1
for i,(A,B,fr,best,w) in enumerate(rows):
    gm=min(r[2] for r in rows[i:]); j=[r[2] for r in rows].index(gm)
    print('   min over [%d, %d] = %.15f (at n=%d)'%(A,M,float(gm),rows[j][3]))
# longest plateau per decade (by start)
k=1
while 10**k<M:
    A=10**k;B=min(10**(k+1),M)
    lo=int(np.searchsorted(ms,A,side='left')); hi=int(np.searchsorted(ms,B,side='left'))
    if hi>lo+1 or (hi>lo and hi<N):
        a=ms[lo:min(hi+1,N)].astype(np.int64); g=np.diff(a); j=int(np.argmax(g))
        print('   longest plateau with m0 in [%d,%d): [%d, %d], length %d'%(A,B,a[j],a[j+1]-1,g[j]))
    k+=1
# uniform gap bound: max over n in [100,M] of (n-m0(n))/(ln n)^2 (attained at a plateau end)
bestk=-1.0; arg=None
for s in range(0,N,CH):
    a=ms[s:s+CH+1].astype(np.int64)
    if s+CH+1>=N: e=np.concatenate([a[1:]-1,[M]]); st=a
    else: e=a[1:]-1; st=a[:-1]
    sel=e>=100
    if not np.any(sel): continue
    e2=e[sel]; st2=st[sel]
    # plateaus that start below 100 but end above: n ranges from 100
    v=(e2-st2)/np.log(e2.astype(np.float64))**2
    j=int(np.argmax(v))
    if v[j]>bestk: bestk=float(v[j]); arg=(int(st2[j]),int(e2[j]))
print('  max_{100<=n<=M} (n-m0(n))/(ln n)^2 = %.6f at n=%d (m0=%d)'%(bestk,arg[1],arg[0]))
