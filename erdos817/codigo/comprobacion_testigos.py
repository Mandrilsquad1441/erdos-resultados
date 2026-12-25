# Coordinator's literal witness check for #817 (own code): each row "k n g a1..an" must have n distinct
# integers in [1,g] with max = g, and the set of subset sums (0 included) must contain no k-term AP, d >= 1.
import sys
bad=0; rows=0
for line in open(sys.argv[1]):
    if not line.strip() or line.startswith('#'): continue
    v=list(map(int,line.split())); k,n,g,A=v[0],v[1],v[2],v[3:]
    H={0}
    for a in A: H|={h+a for h in H}
    S=max(H); ap=False
    for d in range(1,S//(k-1)+1):
        for x in H:
            if all(x+j*d in H for j in range(1,k)): ap=True; break
        if ap: break
    ok=len(A)==n and len(set(A))==n and min(A)>=1 and max(A)==g and not ap
    rows+=1; bad+= not ok
    if not ok: print("FAIL",line.strip())
print(f"{rows} witnesses checked, {bad} failures")
