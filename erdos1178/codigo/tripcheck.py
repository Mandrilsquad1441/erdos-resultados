import sys
# is the system 3-partite (points 3-coloured so that every triple gets 3 different colours)?
tok=open(sys.argv[1]).read().split(); n=int(tok[0]); v=list(map(int,tok[1:])); T=[v[i:i+3] for i in range(0,len(v),3)]
col=[-1]*n; adj=[[] for _ in range(n)]
for t in T:
    for x in t: adj[x].append(t)
order=sorted(range(n),key=lambda x:-len(adj[x]))
sys.setrecursionlimit(10000)
def ok(x):
    for t in adj[x]:
        cs=[col[y] for y in t if col[y]>=0]
        if len(cs)!=len(set(cs)): return False
    return True
def rec(i):
    if i==n: return True
    x=order[i]
    for c in range(3):
        col[x]=c
        if ok(x) and rec(i+1): return True
    col[x]=-1; return False
print(sys.argv[1], 'tripartite' if rec(0) else 'not tripartite')
