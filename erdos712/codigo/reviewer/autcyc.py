# Reviewer: cycle types (p, #p-orbits, #fixed) of prime-order automorphisms of a graph (adjacency-matrix file).
# Naive backtracking over vertex images with adjacency consistency; enumerates the whole group (small graphs only).
import sys, random
rows=[l.strip() for l in open(sys.argv[1]) if l.strip()]
n=len(rows); A=[[int(c) for c in r] for r in rows]
deg=[sum(r) for r in A]
auts=[]
def bt(img, used):
    k=len(img)
    if k==n: auts.append(tuple(img)); return
    for w in range(n):
        if used[w] or deg[w]!=deg[k]: continue
        if all(A[k][j]==A[w][img[j]] for j in range(k)):
            img.append(w); used[w]=1; bt(img,used); img.pop(); used[w]=0
bt([], [0]*n)
print("n=%d |Aut|=%d"%(n,len(auts)))
types={}
for g in auts:
    seen=[0]*n; cyc=[]
    for v in range(n):
        if not seen[v]:
            L=0; w=v
            while not seen[w]: seen[w]=1; w=g[w]; L+=1
            cyc.append(L)
    ls=set(cyc)-{1}
    if len(ls)==1:
        p=ls.pop()
        if all(p%q for q in range(2,p)):
            t=(p,cyc.count(p),cyc.count(1)); types[t]=types.get(t,0)+1
for t in sorted(types): print("p=%d orbits=%d fixed=%d count=%d"%(t+(types[t],)))
