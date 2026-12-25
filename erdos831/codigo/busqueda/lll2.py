# LLL with integer basis and Decimal Gram-Schmidt (incremental size reduction, full GS refresh on swap).
from decimal import Decimal as Dm, getcontext
def lll(B, prec=700):
    getcontext().prec=prec
    B=[list(map(int,b)) for b in B]; n=len(B)
    def gs():
        Bs=[]; mu=[[Dm(0)]*n for _ in range(n)]; Bn=[]
        for i in range(n):
            v=[Dm(x) for x in B[i]]
            for j in range(i):
                mu[i][j]=sum(Dm(a)*b for a,b in zip(B[i],Bs[j]))/Bn[j]
                v=[a-mu[i][j]*b for a,b in zip(v,Bs[j])]
            Bs.append(v); Bn.append(sum(a*a for a in v))
        return Bs,mu,Bn
    Bs,mu,Bn=gs(); k=1; delta=Dm('0.99')
    while k<n:
        for j in range(k-1,-1,-1):
            q=int(mu[k][j].to_integral_value())
            if q:
                B[k]=[a-q*b for a,b in zip(B[k],B[j])]
                for l in range(j): mu[k][l]-=q*mu[j][l]
                mu[k][j]-=q
        if Bn[k] >= (delta-mu[k][k-1]**2)*Bn[k-1]: k+=1
        else:
            B[k],B[k-1]=B[k-1],B[k]; Bs,mu,Bn=gs(); k=max(k-1,1)
    return B
