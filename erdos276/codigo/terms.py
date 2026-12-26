q=int("129511502555081082458723990740612592095319437933512025195406541068"+"394745828231264515958532145970461367703231950382110924410768870")
def F(n):
    a,b=0,1
    for _ in range(abs(n)): a,b=b,a+b
    return a if n>=0 else (a if (-n)%2==1 else -a)
def Lu(n): return F(n-1)+F(n+1)
def uv(n):
    assert n%2!=0
    k=(n-1)//2
    return F(k)+q*F(k+1), Lu(k)+q*Lu(k+1)
