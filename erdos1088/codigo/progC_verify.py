#!/usr/bin/env python3
# Program C (Python, standard library only). Exact integer check of the three witnesses.
# Points are (a,b) in the basis (1,0),(1/2,sqrt(3)/2); squared distance = da^2 + da*db + db^2.
# A K-subset is "rainbow" if its C(K,2) distances are pairwise distinct.
# We count rainbow K-subsets by depth-first extension (a subset is abandoned as soon as a distance repeats,
# which loses nothing: every subset of a rainbow set is rainbow).
import sys, itertools
def hexagon(R): return [(a,b) for a in range(-R,R+1) for b in range(-R,R+1) if abs(a+b)<=R]
def q(p,r):
    da,db=p[0]-r[0],p[1]-r[1]; return da*da+da*db+db*db
def count_rainbow(P,K):
    n=len(P); D=[[q(P[i],P[j]) for j in range(n)] for i in range(n)]
    cnt=0
    def ext(sel,used,start):
        nonlocal cnt
        if len(sel)==K: cnt+=1; return
        for x in range(start,n):
            new=[D[x][s] for s in sel]
            if len(set(new))<len(new): continue
            if any(d in used for d in new): continue
            ext(sel+[x],used|set(new),x+1)
    ext([],frozenset(),0); return cnt
W5=[(-3,0),(-3,1),(-3,2),(-3,3),(-2,-1),(-2,0),(-2,1),(-2,2),(-2,3),(-1,-2),(-1,-1),(-1,0),(-1,1),(-1,2),
    (0,-2),(0,-1),(0,0),(0,1),(0,2),(1,-2),(1,-1),(1,0),(1,1),(2,-1)]
assert len(set(W5))==24 and set(W5)<=set(hexagon(3))
# literal check for the 24-point set: every 5-subset, no pruning
lit=sum(1 for S in itertools.combinations(W5,5) if len({q(a,b) for a,b in itertools.combinations(S,2)})==10)
print("W5: 24 points, distinct squared distances:",sorted({q(a,b) for a,b in itertools.combinations(W5,2)}))
print("W5: rainbow 5-subsets (literal, all 42504 subsets):",lit,"; by DFS:",count_rainbow(W5,5))
H3=hexagon(3); print("H3:",len(H3),"points,",len({q(a,b) for a,b in itertools.combinations(H3,2)}),"distances; rainbow 6-subsets:",count_rainbow(H3,6),"; rainbow 5-subsets:",count_rainbow(H3,5))
if len(sys.argv)>1:
    H4=hexagon(4); print("H4:",len(H4),"points,",len({q(a,b) for a,b in itertools.combinations(H4,2)}),"distances; rainbow 7-subsets:",count_rainbow(H4,7),flush=True)
    H2=hexagon(2); print("H2 rainbow 4-subsets:",count_rainbow(H2,4))
    for R,K in ((5,8),(6,9)):
        if len(sys.argv)>2 or R==5:
            H=hexagon(R); print("H%d:"%R,len(H),"points,",len({q(a,b) for a,b in itertools.combinations(H,2)}),"distances; rainbow %d-subsets:"%K,count_rainbow(H,K),"; rainbow %d-subsets:"%(K-1),count_rainbow(H,K-1),flush=True)
