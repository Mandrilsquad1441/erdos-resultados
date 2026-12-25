# Test of Lemma 1 + Lemma 2' (u NOT adjacent to v) on (a) random abstract linear 3-graphs,
# (b) real configurations: random no-4-collinear subsets of integer grids (exact integer collinearity)
# and subsets of cyclic cubic configurations Z/N (triples i+j+k = s mod N).
# For every non-adjacent pair (v,u): T = heads of v-pairs with the orientation rule; check
#  T transversal of v's pairs, u not in T; deg_B(u) == #uu-paths <= floor((r_v-1)/2);
#  |B'| = n-2-d-deg_B(u) >= ceil(n/2)-1; and by brute force alpha(B) <= alpha(H)-1, alpha(B') <= alpha(H)-2.
import random, itertools, sys
def alpha(V, Es):
    V=sorted(V); Vs=set(V); E=[e for e in Es if e<=Vs]
    for k in range(len(V),0,-1):
        for S in itertools.combinations(V,k):
            s=set(S)
            if not any(e<=s for e in E): return k
    return 0
def pairs_of(x,E): return [tuple(sorted(e-{x})) for e in E if x in e]
def orient_T(Mv,Mu):
    adj={}
    for p in Mv:
        for x in p: adj.setdefault(x,[]).append(('v',p))
    for p in Mu:
        for x in p: adj.setdefault(x,[]).append(('u',p))
    assert all(len(l)<=2 for l in adj.values())
    seen=set(); T=set(); uu=0
    for s0 in list(adj):
        if s0 in seen: continue
        comp=[]; st=[s0]; seen.add(s0)
        while st:
            x=st.pop(); comp.append(x)
            for t,p in adj[x]:
                for y in p:
                    if y not in seen: seen.add(y); st.append(y)
        ends=[x for x in comp if len(adj[x])==1]
        if ends:
            ve=[x for x in ends if adj[x][0][0]=='v']
            start=ve[0] if ve else ends[0]
            if not ve: uu+=1
        else: start=comp[0]
        cur=start; used=set()
        while True:
            nxt=[(t,p) for t,p in adj[cur] if p not in used]
            if not nxt: break
            t,p=nxt[0]; used.add(p); y=p[0] if p[1]==cur else p[1]
            if t=='v': T.add(y)
            cur=y
            if cur==start: break
    return T,uu
def check_config(n,E,rng,sample=0.3):
    E=[frozenset(e) for e in E]
    aH=alpha(range(n),E); cases=0
    for v in range(n):
        Nv={x for e in E if v in e for x in e}-{v}
        for u in range(n):
            if u==v or u in Nv: continue
            Mv=pairs_of(v,E); Mu=pairs_of(u,E)
            assert not set(Mv)&set(Mu)
            T,uu=orient_T(Mv,Mu); d=len(Mv); r=n-1-2*d
            assert len(T)==d and all(len(set(p)&T)==1 for p in Mv) and u not in T and v not in T
            Bv=set(range(n))-{v}-T
            degBu=sum(1 for e in E if u in e and e<=Bv)
            assert degBu==uu and degBu<=(r-1)//2, (degBu,uu,r)
            Bsize=n-2-d-degBu
            assert Bsize>=(n+1)//2-1
            cases+=1
            if rng.random()<sample:
                assert alpha(Bv,E)<=aH-1
                pu=[tuple(sorted(e-{u})) for e in E if u in e and e<=Bv]
                Tp={p[rng.randrange(2)] for p in pu}
                Bp=Bv-{u}-Tp; assert len(Bp)==Bsize
                assert alpha(Bp,E)<=aH-2
    return cases
def rand_linear(n,m,rng):
    used=set(); E=[]
    for _ in range(20000):
        if len(E)>=m: break
        t=tuple(sorted(rng.sample(range(n),3))); ps={(t[0],t[1]),(t[0],t[2]),(t[1],t[2])}
        if ps&used: continue
        used|=ps; E.append(t)
    return E
def grid_config(a,b,n,rng):
    pts=[(x,y) for x in range(a) for y in range(b)]; rng.shuffle(pts); P=[]
    def col(p,q,r): return (q[0]-p[0])*(r[1]-p[1])-(q[1]-p[1])*(r[0]-p[0])==0
    for c in pts:
        if len(P)>=n: break
        ok=True
        for t in itertools.combinations(P,3):
            if col(*t) and col(t[0],t[1],c): ok=False;break
        if ok: P.append(c)
    E=[t for t in itertools.combinations(range(len(P)),3) if col(P[t[0]],P[t[1]],P[t[2]])]
    return len(P),E
rng=random.Random(12345); tot=0; nconf=0
for it in range(150):
    n=rng.randint(6,13); E=rand_linear(n,rng.randint(1,n*(n-1)//6),rng); tot+=check_config(n,E,rng); nconf+=1
for it in range(150):
    n,E=grid_config(rng.randint(4,6),rng.randint(4,6),rng.randint(7,13),rng); tot+=check_config(n,E,rng); nconf+=1
for N in range(7,16):
    for s in range(N):
        S=sorted(rng.sample(range(N),min(N,rng.randint(7,13))))
        idx={x:i for i,x in enumerate(S)}
        E=[(idx[a],idx[b],idx[c]) for a,b,c in itertools.combinations(S,3) if (a+b+c-s)%N==0]
        tot+=check_config(len(S),E,rng); nconf+=1
print('configurations:',nconf,' non-adjacent pairs checked:',tot,' ALL ASSERTIONS PASSED')
