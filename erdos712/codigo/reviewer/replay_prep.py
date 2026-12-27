# Reviewer: relabel a graph with a prime-order automorphism into rv_orbit's labelling (orbits first, then fixed,
# deviant first among fixed, other fixed sorted by orbit-mask descending) and write it out. Args: graphfile p a out
import sys
rows=[l.strip() for l in open(sys.argv[1]) if l.strip()]; n=len(rows); A=[[int(c) for c in r] for r in rows]
p=int(sys.argv[2]); a=int(sys.argv[3]); out=sys.argv[4]
deg=[sum(r) for r in A]; D=(n-1)//2
def find():
    def bt(img, used):
        k=len(img)
        if k==n:
            seen=[0]*n; cyc=[]
            for v in range(n):
                if not seen[v]:
                    L=0; w=v
                    while not seen[w]: seen[w]=1; w=img[w]; L+=1
                    cyc.append(L)
            if set(cyc)<= {1,p} and cyc.count(p)==a: return list(img)
            return None
        for w in range(n):
            if used[w] or deg[w]!=deg[k]: continue
            if all(A[k][j]==A[w][img[j]] for j in range(k)):
                img.append(w); used[w]=1; r=bt(img,used); img.pop(); used[w]=0
                if r: return r
        return None
    return bt([], [0]*n)
g=find(); assert g, "no automorphism of that type"
seen=[0]*n; orbits=[]; fixed=[]
for v in range(n):
    if seen[v]: continue
    if g[v]==v: fixed.append(v); seen[v]=1; continue
    o=[v]; seen[v]=1; w=g[v]
    while w!=v: o.append(w); seen[w]=1; w=g[w]
    orbits.append(o)
dev=[v for v in fixed if deg[v]!=D]
assert len(dev)<=1
rest=[v for v in fixed if v not in dev]
mask=lambda v: sum(1<<i for i,o in enumerate(orbits) if A[v][o[0]])
rest.sort(key=mask, reverse=True)
order=[x for o in orbits for x in o]+dev+rest
with open(out,'w') as f:
    for u in order: f.write(''.join(str(A[u][w]) for w in order)+'\n')
print("written", out, "orbits", len(orbits), "fixed", len(fixed), "deviant", dev)
