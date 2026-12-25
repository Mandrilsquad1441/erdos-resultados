# coordinator's own check for #568 (written without reading the lane's programs).
# reads graph6 lines (connected graphs from geng -c n) from stdin; classifies with rules R1-R5 on blocks.
import sys, itertools
from functools import lru_cache
def g6(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+= [(v>>(5-i))&1 for i in range(6)]
    E=set(); k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: E.add((i,j))
            k+=1
    return n, frozenset(E)
def adj(V,E):
    A={v:set() for v in V}
    for a,b in E: A[a].add(b); A[b].add(a)
    return A
def connected(V,E):
    V=list(V)
    if not V: return True
    A=adj(V,E); seen={V[0]}; st=[V[0]]
    while st:
        u=st.pop()
        for w in A[u]:
            if w not in seen: seen.add(w); st.append(w)
    return len(seen)==len(V)
def induced(S,E): return frozenset(e for e in E if e[0] in S and e[1] in S)
def two_conn(S,E):
    if len(S)<3: return False
    Es=induced(S,E)
    if not connected(S,Es): return False
    return all(connected(S-{x}, induced(S-{x},Es)) for x in S)
def blocks(V,E):
    V=frozenset(V); bl=[]
    subs=[frozenset(c) for k in range(len(V),2,-1) for c in itertools.combinations(sorted(V),k)]
    tc=[S for S in subs if two_conn(S,E)]
    maxi=[S for S in tc if not any(S<T for T in tc)]
    cov=set()
    for S in maxi:
        bl.append((S,induced(S,E))); cov|=induced(S,E)
    for e in E:
        if e not in cov: bl.append((frozenset(e),frozenset([e])))
    return bl
def is_forest(V,E):
    # forest iff edges = vertices - components
    V=set(V); A=adj(V,E); seen=set(); comp=0
    for v in V:
        if v in seen: continue
        comp+=1; st=[v]; seen.add(v)
        while st:
            u=st.pop()
            for w in A[u]:
                if w not in seen: seen.add(w); st.append(w)
    return len(E)==len(V)-comp
def bipartite_sides(V,E):
    A=adj(V,E); col={}; v0=next(iter(V)); col[v0]=0; st=[v0]
    while st:
        u=st.pop()
        for w in A[u]:
            if w not in col: col[w]=1-col[u]; st.append(w)
            elif col[w]==col[u]: return None
    return [ {v for v in V if col[v]==c} for c in (0,1)]
def k4_subdivision(V,E):
    A=adj(V,E); deg={v:len(A[v]) for v in V}
    br=[v for v in V if deg[v]==3]
    if len(br)!=4 or any(deg[v] not in (2,3) for v in V): return False
    pairs=set()
    for b in br:
        for w in A[b]:
            prev,cur=b,w
            while deg[cur]==2:
                nx=[z for z in A[cur] if z!=prev][0]; prev,cur=cur,nx
            if cur==b: return False
            p=tuple(sorted((b,cur)))
            pairs.add(p)
    return len(pairs)==6
def dist(V,E,x,y):
    A=adj(V,E); D={x:0}; q=[x]
    for u in q:
        for w in A[u]:
            if w not in D: D[w]=D[u]+1; q.append(w)
    return D.get(y)
def rule(V,E,depth=0):
    V=frozenset(V); v=len(V); e=len(E)
    if e<=v+1: return 'R1'
    if any(is_forest(V-{x}, induced(V-{x},E)) for x in V): return 'R2'
    if v>=6 and k4_subdivision(V,E): return 'R3'
    sd=bipartite_sides(V,E)
    if sd:
        A=adj(V,E)
        if any(all(len(A[u])<=2 for u in side) for side in sd): return 'R4'
    # R5: an ear of internal degree-2 vertices between x != y of length r >= d_{B0}(x,y)+3, B0 certified
    A=adj(V,E)
    for s in V:
        if len(A[s])!=2: continue
        # grow maximal degree-2 path containing s
        path=[s]; ends=[]
        for start in A[s]:
            prev,cur=s,start; seg=[]
            while len(A[cur])==2 and cur!=s:
                seg.append(cur); nx=[z for z in A[cur] if z!=prev][0]; prev,cur=cur,nx
            if cur==s: break
            ends.append((cur,seg))
        if len(ends)!=2: continue
        (x,s1),(y,s2)=ends
        internal=set(s1)|set(s2)|{s}
        if x==y: continue
        r=len(internal)+1
        V0=V-internal; E0=induced(V0,E)
        d=dist(V0,E0,x,y)
        if d is None: continue
        if r>=d+3 and certified(V0,E0,depth+1): return 'R5'
    return None
def certified(V,E,depth=0):
    if not connected(V,E): return False
    return all(rule(S,Es,depth) for S,Es in blocks(V,E) if len(S)>=2)
def eligible(V,E):
    V=sorted(V)
    for k in range(3,len(V)+1):
        for S in itertools.combinations(V,k):
            if len(induced(set(S),E))>2*k-3: return False
    return True
def tw2(V,E):
    # series-parallel reduction on a multigraph
    M={}
    for a,b in E: M[(a,b)]=M.get((a,b),0)+1
    Vs=set(V)
    def nb(v): return {(b if a==v else a) for (a,b) in M if v in (a,b)}
    changed=True
    while changed and Vs:
        changed=False
        for v in list(Vs):
            N=nb(v)
            if len(N)<=1:
                for k in [k for k in M if v in k]: del M[k]
                Vs.discard(v); changed=True; break
            if len(N)==2:
                a,b=sorted(N)
                for k in [k for k in M if v in k]: del M[k]
                M[(a,b)]=1; Vs.discard(v); changed=True; break
    return not Vs
n=int(sys.argv[1]); C=El=Ce=NC=NC2=MIN=TW=TWMIN=0; out=[]
for line in sys.stdin:
    nn,E=g6(line); V=frozenset(range(nn)); C+=1
    if not eligible(V,E): continue
    El+=1
    if certified(V,E): Ce+=1; continue
    NC+=1
    if two_conn(V,E):
        NC2+=1
        minimal=all(certified(V,E-{e}) for e in E)
        MIN+=minimal
        t=tw2(V,E); TW+=t; TWMIN+=(t and minimal)
        out.append(f"{line.strip()} e={len(E)} tw2={t} minimal={minimal}")
print(f"n={n}: connected={C} eligible={El} certified={Ce} not_certified={NC} not_cert_2conn={NC2} minimal={MIN} tw<=2:{TW} (minimal {TWMIN})")
for o in out: print('  ',o)
