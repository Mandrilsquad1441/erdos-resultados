# Second, independent check (no path orientation): for real configurations P (exact integer points,
# no 4 collinear) and cyclic cubic configurations:
#  (1) an ordinary pair exists (Sylvester-Gallai sanity check);
#  (2) for every ordinary pair {v,u}: min over ALL transversals T of v's triples of deg_{P-v-T}(u)
#      is <= floor((r_v-1)/2)   [existence claim of Lemma 2'];
#  (3) the consequence of the proof: alpha(P) >= 2 + min{alpha(X): X subset of P, |X| = ceil(n/2)-1}.
import itertools, random
def triples_from_points(P):
    E=[]
    for a,b,c in itertools.combinations(range(len(P)),3):
        (x1,y1),(x2,y2),(x3,y3)=P[a],P[b],P[c]
        if (x2-x1)*(y3-y1)-(y2-y1)*(x3-x1)==0: E.append((a,b,c))
    return E
def indep_number(n,E,verts=None):
    verts=list(range(n)) if verts is None else list(verts)
    masks=[(1<<a)|(1<<b)|(1<<c) for a,b,c in E]
    best=0
    m=len(verts)
    for S in range(1<<m):
        k=bin(S).count('1')
        if k<=best: continue
        X=0
        for i in range(m):
            if S>>i&1: X|=1<<verts[i]
        if all(X&t!=t for t in masks): best=k
    return best
def run(n,E,label):
    masks=[(1<<a)|(1<<b)|(1<<c) for a,b,c in E]
    adj=[[False]*n for _ in range(n)]
    for a,b,c in E:
        for x,y in ((a,b),(a,c),(b,c)): adj[x][y]=adj[y][x]=True
    ordinary=[(v,u) for v in range(n) for u in range(n) if u!=v and not adj[v][u]]
    assert ordinary, 'no ordinary pair'
    for v,u in ordinary:
        vp=[tuple(x for x in e if x!=v) for e in E if v in e]
        d=len(vp); r=n-1-2*d
        best=None
        for choice in itertools.product((0,1),repeat=d):
            T={p[c] for p,c in zip(vp,choice)}
            deg=sum(1 for e in E if u in e and v not in e and not (set(e)&T))
            best=deg if best is None else min(best,deg)
        assert best<=(r-1)//2, (label,v,u,best,r)
    a=indep_number(n,E)
    m=(n+1)//2-1
    mn=min(indep_number(n,E,X) for X in itertools.combinations(range(n),m)) if m>0 else 0
    assert a>=mn+2, (label,a,mn)
    return a,mn
rng=random.Random(2026); cnt=0; tight=0
for it in range(120):
    a,b=rng.randint(4,6),rng.randint(4,6)
    pts=[(x,y) for x in range(a) for y in range(b)]; rng.shuffle(pts); P=[]
    target=rng.randint(6,12)
    for c in pts:
        if len(P)>=target: break
        if any(len(set(t))==3 and all((t[1][0]-t[0][0])*(q[1]-t[0][1])-(t[1][1]-t[0][1])*(q[0]-t[0][0])==0 for q in (t[2],c)) for t in itertools.combinations(P,3)): continue
        P.append(c)
    E=triples_from_points(P); A,mn=run(len(P),E,('grid',P)); cnt+=1; tight+=(A==mn+2)
for N in range(5,14):
    for s in range(N):
        S=list(range(N)); E=[t for t in itertools.combinations(S,3) if (sum(t)-s)%N==0]
        A,mn=run(N,E,('cyc',N,s)); cnt+=1; tight+=(A==mn+2)
print('configurations checked:',cnt,'; cases with alpha(P) = 2 + min alpha(X):',tight,'; ALL CHECKS PASSED')
