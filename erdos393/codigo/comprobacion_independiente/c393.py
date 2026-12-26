# Independent check for Erdos #393 (Claude Opus 5.5, my own code; not derived from fa.c/fa2.c/fb.py).
# f(n) = least m >= 1 with n! = a_1 ... a_t, a_1 < ... < a_t = a_1 + m.
# feasible(n, m): is there a factorization of n! into distinct integers in some window [a, a+m]?
# Reduction (checked by hand): if such a factorization has t >= 2 factors and a_1 >= 2, then
# a_1 <= b_t = floor(n!^(1/t)) < a_t, so a_1 lies in [b_t - m + 1, b_t] and every factor in [a_1, a_1 + m];
# t <= m + 1.  (a_1 = 1 can be dropped when t >= 3; t = 2 with a_1 = 1 has span n! - 1.)
# For each candidate a_1 (a divisor of n!), W = divisors of n! in [a_1, a_1+m]; a factorization inside W exists
# iff some O <= W has prod(O) = prod(W)/n!.  O is searched prime by prime, from the largest prime down:
# the elements whose largest prime factor is p must supply exactly the remaining exponent of p.
import sys, math
def primes_upto(n):
    s=bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,int(n**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(range(i*i,n+1,i)))
    return [i for i in range(n+1) if s[i]]
LIMIT=4_000_000
spf=list(range(LIMIT+1))
for i in range(2,int(LIMIT**0.5)+1):
    if spf[i]==i:
        for j in range(i*i,LIMIT+1,i):
            if spf[j]==j: spf[j]=i
def iroot(F,t):
    L=F.bit_length(); sh=max(0,L-60); lg=math.log2(F>>sh)+sh; g=lg/t
    if g<1000: x=int(2.0**g*(1+1e-9))+2
    else:
        ig=int(g); x=(int(2.0**(g-ig+52)*(1+1e-9))<<(ig-52))+2
    while pow(x,t)<=F: x=x*2
    while True:
        y=((t-1)*x+F//pow(x,t-1))//t
        if y>=x: break
        x=y
    while pow(x,t)>F: x-=1
    while pow(x+1,t)<=F: x+=1
    return x
def make(n):
    P=primes_upto(n); idx={p:i for i,p in enumerate(P)}
    vp=[]
    for p in P:
        e=0; q=p
        while q<=n: e+=n//q; q*=p
        vp.append(e)
    F=math.factorial(n)
    return P,idx,vp,F
def factor_vec(x,n,P,idx,vp,F):
    """exponent dict of x if x | n!, else None"""
    d={}
    if x<=LIMIT:
        while x>1:
            p=spf[x]
            if p>n: return None
            e=0
            while x%p==0: x//=p; e+=1
            i=idx[p]
            if e>vp[i]: return None
            d[i]=e
        return d
    if F%x: return None
    for i,p in enumerate(P):
        if x%p==0:
            e=0
            while x%p==0: x//=p; e+=1
            d[i]=e
    assert x==1
    return d
def feasible(n,m,ctx):
    P,idx,vp,F=ctx
    if m<1: return None
    # regions to examine
    starts=[]; regions=[]
    for t in range(2,m+2):
        b=iroot(F,t)
        lo=max(2,b-m+1)
        if b<lo: continue
        starts.append((lo,b)); regions.append((lo,b+m))
    def merge(iv):
        iv=sorted(iv); out=[]
        for a,b in iv:
            if out and a<=out[-1][1]+1: out[-1]=(out[-1][0],max(out[-1][1],b))
            else: out.append((a,b))
        return out
    regions=merge(regions); starts=merge(starts)
    D=[]; V={}
    for a,b in regions:
        for x in range(a,b+1):
            v=factor_vec(x,n,P,idx,vp,F)
            if v is not None: D.append(x); V[x]=v
    import bisect
    def is_start(x):
        k=bisect.bisect_right(starts,(x,float('inf')))-1
        return k>=0 and starts[k][0]<=x<=starts[k][1]
    A=[x for x in D if is_start(x)]
    # sliding windows over D
    k=len(P); S=[0]*k; deficit=sum(1 for i in range(k) if vp[i]>0)
    def add(x,s):
        nonlocal deficit
        for i,e in V[x].items():
            before=S[i]>=vp[i]; S[i]+=s*e; after=S[i]>=vp[i]
            if before and not after: deficit+=1
            elif after and not before: deficit-=1
    lo_i=hi_i=0; inwin=[]
    stats={'D':len(D),'starts':len(A),'passed':0}
    for a1 in A:
        while hi_i<len(D) and D[hi_i]<=a1+m: add(D[hi_i],1); hi_i+=1
        while D[lo_i]<a1: add(D[lo_i],-1); lo_i+=1
        if deficit: continue
        stats['passed']+=1
        W=D[lo_i:hi_i]
        d=[S[i]-vp[i] for i in range(k)]
        O=solve_omit(W,d,V,k)
        if O is not None:
            Sset=[x for x in W if x not in O]
            prod=1
            for x in Sset: prod*=x
            assert prod==F and Sset==sorted(Sset) and Sset[-1]-Sset[0]<=m
            return Sset,stats
    return None,stats
def solve_omit(W,d,V,k):
    cand=[x for x in W if all(e<=d[i] for i,e in V[x].items())]
    groups={}
    for x in cand:
        groups.setdefault(max(V[x]),[]).append(x)
    order=sorted([i for i in range(k) if d[i]>0 or i in groups],reverse=True)
    failed=set()
    def rec(pos,r):
        if pos==len(order): return [] if not any(r) else None
        i=order[pos]
        key=(pos,tuple(r[:i+1]))
        if key in failed: return None
        G=[x for x in groups.get(i,[]) if all(e<=r[j] for j,e in V[x].items())]
        need=r[i]
        res=None
        # choose U subset of G with sum of v_i == need, componentwise <= r
        def choose(j,cur,picked):
            nonlocal res
            if res is not None: return
            if cur[i]==need:
                sub=rec(pos+1,cur)
                if sub is not None: res=picked+sub
                return
            if j==len(G): return
            # remaining capacity check
            rem=sum(V[x][i] for x in G[j:])
            if cur[i]+rem<need: return
            x=G[j]; vx=V[x]
            if all(cur[jj]+0>=e for jj,e in vx.items()):
                for jj,e in vx.items(): cur[jj]-=e
                cur_i_ok=True
                choose(j+1,cur,picked+[x])
                for jj,e in vx.items(): cur[jj]+=e
            choose(j+1,cur,picked)
        # cur holds the remaining requirement; track achieved v_i separately via need - remaining
        # rewrite: use rr (remaining) and stop when rr[i]==0
        rr=list(r)
        def choose2(j,picked):
            nonlocal res
            if res is not None: return
            if rr[i]==0:
                sub=rec(pos+1,list(rr))
                if sub is not None: res=picked+sub
                return
            if j==len(G): return
            if sum(V[x][i] for x in G[j:])<rr[i]: return
            x=G[j]; vx=V[x]
            if all(rr[jj]>=e for jj,e in vx.items()):
                for jj,e in vx.items(): rr[jj]-=e
                choose2(j+1,picked+[x])
                for jj,e in vx.items(): rr[jj]+=e
            if res is None: choose2(j+1,picked)
        choose2(0,[])
        if res is None: failed.add(key)
        return res
    sys.setrecursionlimit(100000)
    out=rec(0,list(d))
    return None if out is None else set(out)
if __name__=='__main__':
    mode=sys.argv[1]
    if mode=='check':                       # file of "n f" lines: verify feasible(n,f) and not feasible(n,f-1)
        import time
        for line in open(sys.argv[2]):
            if not line.strip() or line.startswith('#'): continue
            n,f=map(int,line.split()[:2])
            if n<3: continue
            if len(sys.argv)>3 and not (int(sys.argv[3])<=n<=int(sys.argv[4])): continue
            t0=time.time(); ctx=make(n)
            sol,st1=feasible(n,f,ctx)
            neg,st2=feasible(n,f-1,ctx) if f>1 else (None,{})
            ok= sol is not None and neg is None
            print(n,f,'OK' if ok else 'FAIL', 'found_at_f' if sol else 'NONE_at_f', 'none_below' if neg is None else 'FOUND_BELOW', st2, f'{time.time()-t0:.1f}s', flush=True)
