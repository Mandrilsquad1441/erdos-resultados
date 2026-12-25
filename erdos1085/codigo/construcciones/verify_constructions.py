# Independent integer check of the constructions (no imports from the other scripts).
# Points p_i = v_i / (s*sqrt(2)); |p_i-p_j| = 1  <=>  |v_i-v_j|^2 = 2 s^2.
from itertools import combinations
C = {
 8:  (9,  [(9,0,0),(-11,5,5),(4,20,5),(4,5,20),(0,9,0),(0,0,9),(9,9,9),(-3,12,12)]),
 9:  (33, [(33,0,0),(-11,44,44),(57,24,72),(0,33,0),(44,-11,44),(24,57,72),(0,0,33),(12,12,69),(33,33,33)]),
 10: (3,  [(3,0,0),(-3,0,0),(0,3,0),(0,-3,0),(0,0,3),(0,0,-3),(-1,-1,-1),(-4,-4,-1),(-4,-1,-4),(-1,-4,-4)]),
 11: (3,  [(3,0,0),(-3,0,0),(0,3,0),(0,-3,0),(0,0,3),(0,0,-3),(-1,-1,-1),(-4,-4,-1),(-4,-1,-4),(-1,-4,-4),(3,-3,-3)]),
 12: (3,  [(3,0,0),(-3,0,0),(0,3,0),(0,-3,0),(0,0,3),(0,0,-3),(-1,-1,-1),(-4,-4,-1),(-4,-1,-4),(-1,-4,-4),(3,-3,-3),(-3,3,-3)]),
}
for n,(s,V) in sorted(C.items()):
    assert len(V)==n and len(set(V))==n
    U=2*s*s
    d2=[sum((a-b)**2 for a,b in zip(V[i],V[j])) for i,j in combinations(range(n),2)]
    print('n=%2d  unit pairs = %d   (distinct points: %s; min squared distance / unit = %s/%s)'%(n,sum(1 for d in d2 if d==U),len(set(V))==n,min(d2),U))
