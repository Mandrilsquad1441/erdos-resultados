import sys, itertools
n=int(sys.argv[1]); fn=sys.argv[2]
def analyse(M):
    # M[i][j] colour of (a_i,b_j). returns reason string or None
    for side in (0,1):
        T=M if side==0 else [list(r) for r in zip(*M)]   # T[x][y]: x in X (points whose Eq sets we form are pairs of Y)
        # Eq(y,y') = set of x with T[x][y]==T[x][y']  (x on bisector of y,y')
        Eq={}
        for y,z in itertools.combinations(range(n),2):
            Eq[(y,z)]=frozenset(x for x in range(n) if T[x][y]==T[x][z])
        ps=list(Eq)
        for P,Q in itertools.combinations(ps,2):
            c=Eq[P]&Eq[Q]
            if len(c)>=2:
                if set(P)&set(Q): return "L1a side%d %s %s"%(side,P,Q)
                if Eq[P]!=Eq[Q]: return "L1b side%d %s %s"%(side,P,Q)
        # L2: collinear X-points in Eq(P): each y has <=2 per colour
        for P in ps:
            for y in range(n):
                for col in (0,1):
                    if sum(1 for x in Eq[P] if T[x][y]==col)>2: return "L2 side%d %s y=%d"%(side,P,y)
    return None
for line in open(fn):
    w=line.split()
    if len(w)==n and all(len(x)==n and set(x)<=set('01') for x in w):
        M=[[int(c) for c in x] for x in w]
        print(line.strip(), '->', analyse(M))
