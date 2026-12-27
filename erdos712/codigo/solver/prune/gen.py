# builds C5-free (almost) regular graphs following [BdHS] lemmas; prints adjacency as hex rows
import sys
def empty(n): return [[0]*n for _ in range(n)]
def union(A,B):
    a,b=len(A),len(B); M=empty(a+b)
    for i in range(a):
        for j in range(a): M[i][j]=A[i][j]
    for i in range(b):
        for j in range(b): M[a+i][a+j]=B[i][j]
    return M
def comp(A):
    n=len(A); return [[0 if i==j else 1-A[i][j] for j in range(n)] for i in range(n)]
def K(n): return comp(empty(n))
def grid(parts):
    sizes=[len(p) for p in parts]; off=[0]
    for s in sizes: off.append(off[-1]+s)
    M=empty(off[-1])
    for k,P in enumerate(parts):
        for i in range(len(P)):
            for j in range(len(P)): M[off[k]+i][off[k]+j]=P[i][j]
    for k in range(9):
        for l in range(9):
            if k!=l and (k//3==l//3 or k%3==l%3):
                for i in range(sizes[k]):
                    for j in range(sizes[l]): M[off[k]+i][off[l]+j]=1
    return M
def reg(n,d):
    assert 0<=d<=n-1 and (n*d)%2==0,(n,d)
    if n==1: return empty(1)
    if n%2==0:
        m=n//2
        if d==m-1: return union(K(m),K(m))
        if d<=m-2:
            r=d+1 if (d+1)%2==0 else d+2
            return union(reg(r,d),reg(n-r,d))
        return comp(reg(n,n-1-d))
    m=(n-1)//2
    if d==m:
        assert m%4==0,(n,d); r=m//4
        a=reg(r,r-1); z=reg(r,0)
        return grid([empty(1),a,a,a,z,z,a,z,z])
    if d<=m-1: return union(reg(n-d-1,d),K(d+1))
    return comp(reg(n,n-1-d))
def alm(n,d):  # almost d-regular, one vertex of degree d+1 (d < (n-1)/2) ; (3,1): path? use 1 edge + isolated (deviant -1)
    if (n,d)==(3,1): M=empty(3); M[0][1]=M[1][0]=1; return M
    m=(n-1)//2
    if d<m:
        H=K(d+2)
        for i in range(0,d+1,2): H[i][i+1]=H[i+1][i]=0
        return union(reg(n-d-2,d),H) if n-d-2>0 else H
    return comp(alm(n,n-1-d))
def out(M):
    print(len(M)); print(" ".join("%x"%sum(M[i][j]<<j for j in range(len(M))) for i in range(len(M))))
if __name__=="__main__":
    spec=eval(sys.argv[1])  # list of 9 (kind,n,d)
    parts=[(alm(n,d) if k=='a' else reg(n,d)) for (k,n,d) in spec]
    out(grid(parts))
