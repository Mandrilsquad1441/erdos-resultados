import numpy as np, sys, time
q=int("129511502555081082458723990740612592095319437933512025195406541068"+"394745828231264515958532145970461367703231950382110924410768870")
NMAX=int(sys.argv[1]); PL=int(sys.argv[2])
# primes up to PL
s=np.ones(PL+1,dtype=bool); s[:2]=False
for i in range(2,int(PL**0.5)+1):
    if s[i]: s[i*i::i]=False
P=np.nonzero(s)[0].astype(np.int64)
x0=np.array([(1+q*q)%int(p) for p in P],dtype=np.int64)
x1=np.array([(q*q+2*q)%int(p) for p in P],dtype=np.int64)
# forward
smallfac={}
a,b=x0.copy(),x1.copy()
for n in range(0,NMAX+1):
    if n%2==1:
        z=np.nonzero(a==0)[0]
        smallfac[n]=P[z[:3]].tolist() if len(z) else []
    a,b=b,(a+b)%P
# backward: x_{n-1}=x_{n+1}-x_n
a,b=x0.copy(),x1.copy()   # a=x_n,b=x_{n+1} with n=0
for n in range(-1,-NMAX-1,-1):
    a,b=(b-a)%P,a
    if n%2!=0:
        z=np.nonzero(a==0)[0]
        smallfac[n]=P[z[:3]].tolist() if len(z) else []
surv=sorted(n for n in smallfac if not smallfac[n])
print("odd n in [-%d,%d] with no prime factor <= %d:"%(NMAX,NMAX,PL),len(surv))
print(surv)
print("x_-1 small factors:",smallfac[-1])
