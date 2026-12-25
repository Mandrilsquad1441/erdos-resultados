import sys, itertools
from filt import g6dec
def has_cycle(vs,adj):
    # induced subgraph on vs has a cycle?  (edges >= vertices in some component) -> use union-find
    p={v:v for v in vs}
    def f(x):
        while p[x]!=x: p[x]=p[p[x]]; x=p[x]
        return x
    for a,b in itertools.combinations(vs,2):
        if adj[a][b]:
            ra,rb=f(a),f(b)
            if ra==rb: return True
            p[ra]=rb
    return False
def check(n,adj):
    reasons=[]
    for a,b in itertools.combinations(range(n),2):
        C=[v for v in range(n) if v not in (a,b) and adj[a][v] and adj[b][v]]
        # L3: max degree <=2 in induced common neighbourhood
        for v in C:
            if sum(adj[v][w] for w in C)>2: reasons.append(('L3deg',a,b)); break
        if adj[a][b] and has_cycle(C,adj): reasons.append(('L2cyc',a,b))
    for A in itertools.combinations(range(n),3):
        C=[v for v in range(n) if v not in A and all(adj[x][v] for x in A)]
        if len(C)>=3: reasons.append(('K33',A))
    return reasons
if __name__=='__main__':
    for line in open(sys.argv[1]):
        n,adj=g6dec(line)
        r=check(n,adj)
        print(line.strip(), 'EXCLUDED' if r else 'SURVIVES', r[:3])
