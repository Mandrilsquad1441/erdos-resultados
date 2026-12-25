# coordinator's own check for #129: colourings checked directly against the definition
# (every n-subset of K_N contains, for every colour, a triangle all of whose edges have that colour)
import sys, itertools
D=sys.argv[1]
def check(N,col,n):
    cols=sorted(set(col.values()))
    tri={c:[] for c in cols}
    for a,b,c in itertools.combinations(range(N),3):
        x=col[(a,b)]
        if col[(a,c)]==x and col[(b,c)]==x: tri[x].append((1<<a)|(1<<b)|(1<<c))
    full=(1<<N)-1
    for rem in itertools.combinations(range(N),N-n):
        S=full
        for v in rem: S&=~(1<<v)
        for c in cols:
            if not any(t&~S==0 for t in tri[c]): return len(cols),False
    return len(cols),True
def edges(N): return list(itertools.combinations(range(N),2))
# Theorem 4 colourings: lines "colour u v"; unlisted edges get colour 0
for N,r in [(10,7),(11,8),(12,9),(12,10)]:
    col={e:0 for e in edges(N)}
    for l in open(f'{D}/pack_{N}_{r}.txt'):
        c,u,v=map(int,l.split()); col[(min(u,v),max(u,v))]=c
    print('Thm4 K_%d'%N,'colours,ok =',check(N,col,N-1),' => R(%d;3,%d) > %d'%(N-1,r,N))
# Kirkman systems: partition check, then the Theorem 3 colouring for every j
for M in (9,15,21):
    cls=[[tuple(map(int,t.split(','))) for t in l.split()] for l in open(f'{D}/kts_{M}.txt') if l.strip()]
    seen=set(); okpart=len(cls)==(M-1)//2
    for C in cls:
        okpart&= sorted(v for t in C for v in t)==list(range(M))
        for t in C:
            for e in itertools.combinations(sorted(t),2): okpart&= e not in seen; seen.add(e)
    okpart&= len(seen)==M*(M-1)//2
    res=[]
    for j in range(1,M//3+1):
        q=(M//3)//j; col={}; c=0
        for C in cls:
            for g in range(q):
                grp=C[g*j:(g+1)*j] if g<q-1 else C[g*j:]
                for t in grp:
                    for e in itertools.combinations(sorted(t),2): col[e]=c
                c+=1
        n=M-j+1
        res.append((j,n,)+check(M,col,n))
    print('KTS(%d) partition ok:'%M,okpart,' (j, n, colours, every n-set has a triangle of each colour):',res)
for N,k in [(10,13),(11,17),(12,20)]:
    T=[tuple(sorted(map(int,l.split()))) for l in open(f'{D}/tri_{N}_{k}.txt') if l.strip()]
    E=[e for t in T for e in itertools.combinations(t,2)]
    print('packing K_%d:'%N,len(T),'triangles, edge-disjoint:',len(E)==len(set(E)),'in range:',all(0<=v<N for t in T for v in t))
