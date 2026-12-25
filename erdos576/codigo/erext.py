# erext.py : extend ER_5 by new vertices keeping the graph C4-free (greedy, maximising edges,
# then the family-C bonus |S|); report family B/C values for N = 32..35.
import sys, itertools, random
sys.path.insert(0, sys.argv[1])
from er import er, tri_free_vertices, famC
N,E=er(5)
adj=[set() for _ in range(N)]
for u,v in E: adj[u].add(v); adj[v].add(u)
def c4free_add(adj, T):
    # adding a new vertex w adjacent to T keeps C4-freeness iff no two vertices of T have a common
    # neighbour, and no vertex x outside T ... (C4 w-a-x-b-w) ; also C4 w-a-b-? needs w adjacent to b' : covered
    for a,b in itertools.combinations(T,2):
        if adj[a]&adj[b]: return False
    return True
def is_c4free(adj):
    n=len(adj)
    return all(len(adj[u]&adj[v])<=1 for u,v in itertools.combinations(range(n),2))
best_overall={}
rng=random.Random(1)
for trial in range(300):
    A=[set(s) for s in adj]
    for N2 in range(32,36):
        # choose T maximal with pairwise no common neighbours, random greedy, best of 200 tries
        bestT=None
        n0=len(A)
        for t in range(200):
            order=list(range(n0)); rng.shuffle(order); T=[]
            for x in order:
                if all(not (A[x]&A[y]) and True for y in T):
                    T.append(x)
            if bestT is None or len(T)>len(bestT): bestT=T
        w=n0; A.append(set(bestT))
        for x in bestT: A[x].add(w)
        assert is_c4free(A)
        e=sum(len(s) for s in A)//2
        EE={(u,v) for u in range(len(A)) for v in A[u] if u<v}
        S,_=tri_free_vertices(len(A),EE)
        val=4*e+2*len(A)+len(S)
        key=len(A)
        if key not in best_overall or (e,val)>best_overall[key][:2]:
            best_overall[key]=(e,val,len(S),EE)
for N2 in sorted(best_overall):
    e,val,s,EE=best_overall[N2]
    n,F=famC(N2,EE,set(tri_free_vertices(N2,EE)[0]))
    fn=f'struct/famC_ER5ext_N{N2}_n{n}_m{len(F)}.txt'
    with open(fn,'w') as f:
        f.write(f"{n} {len(F)}\n")
        for u,v in F: f.write(f"{u} {v}\n")
    print('N',N2,'e',e,'|S|',s,'famB',4*e+2*N2,'famC',val,'n',2*N2+1, fn)
