# coordinator's own check of the #1085 constructions (points v/(t*sqrt2), unit pair iff |v-v'|^2 = 2 t^2).
from itertools import combinations
oct6=[(3,0,0),(-3,0,0),(0,3,0),(0,-3,0),(0,0,3),(0,0,-3)]
tet=[(-1,-1,-1),(-4,-4,-1),(-4,-1,-4),(-1,-4,-4)]
C={8:(9,[(9,0,0),(-11,5,5),(4,20,5),(4,5,20),(0,9,0),(0,0,9),(9,9,9),(-3,12,12)]),
   9:(33,[(33,0,0),(-11,44,44),(57,24,72),(0,33,0),(44,-11,44),(24,57,72),(0,0,33),(12,12,69),(33,33,33)]),
   10:(3,oct6+tet), 11:(3,oct6+tet+[(3,-3,-3)]), 12:(3,oct6+tet+[(3,-3,-3),(-3,3,-3)])}
claim={8:18,9:22,10:27,11:31,12:35}
for n,(t,P) in C.items():
    assert len(P)==n and len(set(P))==n
    d=[sum((a-b)**2 for a,b in zip(p,q)) for p,q in combinations(P,2)]
    e=sum(1 for x in d if x==2*t*t)
    print(f"n={n} t={t} unit pairs={e} claimed={claim[n]} min squared distance/unit={min(d)}/{2*t*t} {'OK' if e==claim[n] and min(d)>0 else 'MISMATCH'}")
# averaging bound (n-2) e <= n f(n-1)
f={7:15,8:18,9:22,10:27,11:31}
for n in (8,9,10,11,12): print(f"n={n}: floor(n*f(n-1)/(n-2)) = {n*f[n-1]//(n-2)}")
