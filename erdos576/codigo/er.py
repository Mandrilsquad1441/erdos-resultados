# er.py : Erdos-Renyi polarity graphs ER_q (q prime) and HaogeBob's families A/B/C built on them
import itertools, sys
def er(q):
    pts=[]
    for x in range(q):
        for y in range(q): pts.append((x,y,1))
    for x in range(q): pts.append((x,1,0))
    pts.append((1,0,0))
    N=len(pts); E=set()
    for i in range(N):
        for j in range(i+1,N):
            a,b=pts[i],pts[j]
            if (a[0]*b[0]+a[1]*b[1]+a[2]*b[2])%q==0: E.add((i,j))
    return N,E
def tri_free_vertices(N,E):
    adj=[set() for _ in range(N)]
    for u,v in E: adj[u].add(v); adj[v].add(u)
    return [v for v in range(N) if not any(adj[v]&adj[w] for w in adj[v])], adj
def famC(N,E,S):
    # apex 0; vertex v of H -> 1+2v, 2+2v
    F=set()
    for v in range(N):
        F.add((0,1+2*v)); F.add((0,2+2*v))
        if v in S: F.add((1+2*v,2+2*v))
    for u,v in E:
        for a in (1+2*u,2+2*u):
            for b in (1+2*v,2+2*v): F.add((min(a,b),max(a,b)))
    return 2*N+1,sorted(F)
if __name__=='__main__':
    for q in (2,3,5,7):
        N,E=er(q); S,adj=tri_free_vertices(N,E)
        c4=any(len(adj[u]&adj[v])>1 for u,v in itertools.combinations(range(N),2))
        n,F=famC(N,E,set(S))
        print(f"q={q} N={N} e={len(E)} C4={c4} |S|={len(S)} famB: n={2*N+1} m={4*len(E)+2*N}  famC: n={n} m={len(F)}")
        with open(f'struct/famC_q{q}_n{n}_m{len(F)}.txt','w') as f:
            f.write(f"{n} {len(F)}\n")
            for u,v in F: f.write(f"{u} {v}\n")
