# Larger test of the reduction on the cubic configurations of Bitmatico section 1:
# points j = 0..N-1, triple {i,j,k} collinear iff i+j+k = s (mod N). Also random subsets of them.
# For every ordinary (non-adjacent) pair (v,u) [all pairs for the full sets, a sample for subsets]:
# build T (orientation rule), B = H - v - T, T' = one point of each u-pair inside B, B' = B - u - T',
# and check |B'| >= ceil(n/2) - 1 = floor((n-1)/2) and alpha(B') <= alpha(H) - 2 (exact branch and bound).
# For the full configurations it also reports min and max of |B'| over all ordinary pairs.
import itertools, random
def alpha_sub(V, by):
    V=sorted(V); best=0
    pos={x:i for i,x in enumerate(V)}
    def rec(i,S,k):
        nonlocal best
        if k>best: best=k
        if k+len(V)-i<=best or i==len(V): return
        x=V[i]
        if not any(S&m==m for m in by[x]): rec(i+1,S|1<<x,k+1)
        rec(i+1,S,k)
    rec(0,0,0); return best
def build(N,s,S):
    Ss=set(S); E=[t for t in itertools.combinations(sorted(S),3) if (sum(t)-s)%N==0]
    by={x:[] for x in S}
    for a,b,c in E: by[c].append((1<<a)|(1<<b))   # each triple stored at its largest vertex
    return E,by
def by_restricted(E,V):
    Vs=set(V); by={x:[] for x in V}
    for a,b,c in E:
        if a in Vs and b in Vs and c in Vs: by[c].append((1<<a)|(1<<b))
    return by
def reduce_pair(E,S,v,u):
    vp=[tuple(x for x in e if x!=v) for e in E if v in e]
    up=[tuple(x for x in e if x!=u) for e in E if u in e]
    adj={}
    for p in vp:
        for x in p: adj.setdefault(x,[]).append(('v',p))
    for p in up:
        for x in p: adj.setdefault(x,[]).append(('u',p))
    seen=set(); T=set()
    for s0 in adj:
        if s0 in seen: continue
        comp=[]; st=[s0]; seen.add(s0)
        while st:
            x=st.pop(); comp.append(x)
            for _,p in adj[x]:
                for y in p:
                    if y not in seen: seen.add(y); st.append(y)
        ends=[x for x in comp if len(adj[x])==1]
        ve=[x for x in ends if adj[x][0][0]=='v']
        start=ve[0] if ve else (ends[0] if ends else comp[0])
        cur=start; used=set()
        while True:
            nxt=[(t,p) for t,p in adj[cur] if p not in used]
            if not nxt: break
            t,p=nxt[0]; used.add(p); y=p[0] if p[1]==cur else p[1]
            if t=='v': T.add(y)
            cur=y
            if cur==start: break
    assert len(T)==len(vp) and u not in T
    B=set(S)-{v}-T
    Tp={p[0] for p in up if p[0] in B and p[1] in B}
    Bp=B-{u}-Tp
    return Bp
rng=random.Random(589); total=0
cases=[(29,0),(29,1),(31,0),(33,0),(35,0),(37,1),(41,0)]
for N,s in cases:
    S=list(range(N)); E,by=build(N,s,S); aH=alpha_sub(S,by)
    adjH={(min(a,b),max(a,b)) for e in E for a,b in itertools.combinations(e,2)}
    ordinary=[(v,u) for v in S for u in S if v!=u and (min(u,v),max(u,v)) not in adjH]
    worst=10**9; mn=10**9; mx=0
    for v,u in ordinary:
        Bp=reduce_pair(E,S,v,u); assert len(Bp)>=(N+1)//2-1; mn=min(mn,len(Bp)); mx=max(mx,len(Bp))
    for v,u in rng.sample(ordinary,min(25,len(ordinary))):
        Bp=reduce_pair(E,S,v,u); a=alpha_sub(Bp,by_restricted(E,Bp)); assert a<=aH-2; worst=min(worst,aH-a)
        total+=1
    print(f'Z/{N} s={s}: n={N} alpha={aH} ordinary pairs={len(ordinary)} min|B\'|={mn} max|B\'|={mx} (bound {(N+1)//2-1}) min(alpha(H)-alpha(B\'))={worst}',flush=True)
for it in range(60):
    N=rng.randint(30,41); s=rng.randrange(N); n=rng.randint(22,N); S=sorted(rng.sample(range(N),n))
    E,by=build(N,s,S); aH=alpha_sub(S,by)
    adjH={(min(a,b),max(a,b)) for e in E for a,b in itertools.combinations(e,2)}
    ordinary=[(v,u) for v in S for u in S if v!=u and (min(u,v),max(u,v)) not in adjH]
    for v,u in rng.sample(ordinary,min(5,len(ordinary))):
        Bp=reduce_pair(E,S,v,u); assert len(Bp)>=(n+1)//2-1
        a=alpha_sub(Bp,by_restricted(E,Bp)); assert a<=aH-2; total+=1
print('alpha checks on B\':',total,' ALL ASSERTIONS PASSED')
