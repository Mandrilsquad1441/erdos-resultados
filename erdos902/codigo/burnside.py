# number of orbits of the affine group {x -> u x + t : u unit, t} of Z_m on subsets of Z_m (Burnside)
import sys, math
for m in map(int, sys.argv[1:]):
    units=[u for u in range(1,m) if math.gcd(u,m)==1]
    tot=0
    for u in units:
        for t in range(m):
            seen=[False]*m; c=0
            for x in range(m):
                if not seen[x]:
                    c+=1; y=x
                    while not seen[y]: seen[y]=True; y=(u*y+t)%m
            tot+=2**c
    assert tot % (len(units)*m)==0
    print(m, tot//(len(units)*m))
