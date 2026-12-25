import numpy as np, math, sys
# LP relaxation of the cover problem: min sum x_d s.t. sum_{d in H_u} x_d >= 1, x>=0.
# Solve the dual max sum y_u s.t. sum_{u in S_d} y_u <= 1, y >= 0 by a dense simplex (standard form, slack basis).
def lp(N):
    n=N+1
    A=np.zeros((n,n))  # rows d, cols u
    for d in range(n):
        m=0
        while d+m*m<=N: A[d,d+m*m]=1; m+=1
    # tableau: max c^T y, A y <= 1
    T=np.zeros((n+1,2*n+1)); T[:n,:n]=A; T[:n,n:2*n]=np.eye(n); T[:n,-1]=1; T[n,:n]=-1
    basis=list(range(n,2*n))
    it=0
    while True:
        it+=1
        j=int(np.argmin(T[n,:-1]))
        if T[n,j]>-1e-12: break
        col=T[:n,j]; pos=col>1e-12
        ratios=np.full(n,np.inf); ratios[pos]=T[:n,-1][pos]/col[pos]
        i=int(np.argmin(ratios))
        T[i]/=T[i,j]
        for r in range(n+1):
            if r!=i and T[r,j]!=0: T[r]-=T[r,j]*T[i]
        basis[i]=j
        if it>20000: break
    return T[n,-1], it
for N in map(int,sys.argv[1:]):
    v,it=lp(N); print(N, 'LP=%.4f'%v, 'iters',it)
