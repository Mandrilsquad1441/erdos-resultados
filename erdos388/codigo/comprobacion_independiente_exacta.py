# exact check of sieve survivors: lines "k1 k2 x" -> equalities P_k1(x) = P_k2(y)
import sys
def P(x,k):
    p=1
    for i in range(k): p*=x+i
    return p
seen=set(); eq=[]
for line in open(sys.argv[1]):
    k1,k2,x=map(int,line.split())
    if (k1,k2,x) in seen: continue
    seen.add((k1,k2,x))
    T=P(x,k1); lo,hi=1,2
    while P(hi,k2)<T: hi*=2
    while lo<hi:
        m=(lo+hi)//2
        if P(m,k2)<T: lo=m+1
        else: hi=m
    if P(lo,k2)==T: eq.append((T,k1,x,k2,lo))
eq.sort()
for T,k1,x,k2,y in eq:
    disj = x+k1-1 < y
    print(f"[{x}..{x+k1-1}] = [{y}..{y+k2-1}]  P={T}  {'DISJOINT' if disj else ''}")
print(f"# survivors {len(seen)}, exact equalities {len(eq)}, disjoint {sum(1 for e in eq if e[2]+e[1]-1<e[4])}", file=sys.stderr)
