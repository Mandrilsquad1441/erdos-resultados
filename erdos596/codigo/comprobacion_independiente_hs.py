# Coordinator's own Hoffman-Singleton construction (Robertson pentagons/pentagrams) and check of H42 = HS - N[v]
from collections import deque
P=lambda h,j:5*h+j; Q=lambda i,j:25+5*i+j
E=set()
def add(a,b): E.add((min(a,b),max(a,b)))
for h in range(5):
    for j in range(5):
        add(P(h,j),P(h,(j+1)%5)); add(Q(h,j),Q(h,(j+2)%5))
        for i in range(5): add(P(h,j),Q(i,(h*i+j)%5))
n=50; A=[set() for _ in range(n)]
for u,v in E: A[u].add(v); A[v].add(u)
deg=set(len(a) for a in A)
lam=set(len(A[u]&A[v]) for u,v in E); mu=set(len(A[u]&A[v]) for u in range(n) for v in range(u+1,n) if v not in A[u])
print('HS: vertices',n,'edges',len(E),'degrees',deg,'lambda',lam,'mu',mu)
def girth(V):
    g=99
    for s in V:
        d={s:0}; p={s:None}; q=deque([s])
        while q:
            x=q.popleft()
            for y in A[x]:
                if y not in V: continue
                if y not in d: d[y]=d[x]+1; p[y]=x; q.append(y)
                elif p[x]!=y: g=min(g,d[x]+d[y]+1)
    return g
res=set()
for v in range(n):
    V=set(range(n))-A[v]-{v}
    res.add((len(V),sum(len(A[u]&V) for u in V)//2,tuple(sorted(set(len(A[u]&V) for u in V))),girth(V)))
print('HS - N[v] over all 50 v: (vertices, edges, degrees, girth) =',res,'| 42 mod 4 =',42%4)
