# Program 1: enumerate admissible patterns for n=5 as sets of rows, apply lemmas L1/L2 to every one of them (not only class representatives)
import itertools
n=5; full=31
pc=[bin(x).count('1') for x in range(32)]
def comp(x,y): return pc[x&y]<=2 and pc[(~x&~y)&full]<=2 and pc[x&~y&full]<=2 and pc[~x&y&full]<=2
def cols(rows): return [sum(((rows[i]>>j)&1)<<i for i in range(n)) for j in range(n)]
def lem(M):
    for side in (0,1):
        T=M if side==0 else [list(r) for r in zip(*M)]
        Eq={(y,z):frozenset(x for x in range(n) if T[x][y]==T[x][z]) for y,z in itertools.combinations(range(n),2)}
        for P,Q in itertools.combinations(list(Eq),2):
            if len(Eq[P]&Eq[Q])>=2 and (set(P)&set(Q) or Eq[P]!=Eq[Q]): return 'L1'
        for P in Eq:
            for y in range(n):
                for col in (0,1):
                    if sum(1 for x in Eq[P] if T[x][y]==col)>2: return 'L2'
    return None
adm=0; surv=[]; from collections import Counter; C=Counter()
for rows in itertools.combinations(range(32),5):
    if all(comp(x,y) for x,y in itertools.combinations(rows,2)):
        c=cols(rows)
        if all(comp(x,y) for x,y in itertools.combinations(c,2)):
            adm+=1; M=[[(r>>j)&1 for j in range(n)] for r in rows]; k=lem(M); C[k]+=1
            if k is None: surv.append(rows)
print("admissible row-sets:",adm,"x 5! orderings =",adm*120, dict(C))
def inv(rows):
    c=cols(rows); return (tuple(sorted(pc[r] for r in rows)),tuple(sorted(pc[x] for x in c)))
print("survivors:",len(surv),"invariants (row weights, column weights):",Counter(inv(r) for r in surv))
