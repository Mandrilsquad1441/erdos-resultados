#!/usr/bin/env python3
# Erdos #620: table of bounds for f(n)=f_{3,4}(n), 1<=n<=NMAX.
#  T(n): upper bound that follows from the published values f(1..19) alone, using
#        (E1) f nondecreasing and (E2) f(a+b)<=f(a)+f(b).
#  U(n): the same closure after adding the explicit graphs of the witness file (name n t edges...).
#  L(n): lower bound from the published values and (E3) M(k)<=M(k-1)+k+1.
import sys
PUB=[None,1,2,2,3,4,4,4,5,5,6,6,6,7,7,8,8,8,8,9]   # f(1..19): OEIS A403071 (n<=17), Feingold (n=18,19)
NMAX=int(sys.argv[2]) if len(sys.argv)>2 else 52
def closure(direct):
    INF=10**9; U=[INF]*(NMAX+1); U[0]=0
    for n in range(1,NMAX+1):
        U[n]=min([v for m,v in direct.items() if m>=n]+[INF])        # E1: f(n)<=f(m) for m>=n
    ch=True
    while ch:
        ch=False
        for n in range(1,NMAX+1):
            b=min([U[a]+U[n-a] for a in range(1,n)]+[U[n]])              # E2
            b=min([b]+[U[m] for m in range(n,NMAX+1)])                   # E1
            if b<U[n]: U[n]=b; ch=True
    return U
pub={n:PUB[n] for n in range(1,20)}
T=closure(pub)
wit={}
for line in open(sys.argv[1]):
    p=line.split()
    if p and not p[0].startswith('#'): wit.setdefault(int(p[1]),[]).append((int(p[2]),p[0]))
direct=dict(pub)
for n,l in wit.items(): direct[n]=min(direct.get(n,10**9),min(t for t,_ in l))
U=closure(direct)
# lower bounds: M(k)<=M(k-1)+k+1 with M(8)=18
Mup={8:18}; k=9
while Mup[k-1]<NMAX+60: Mup[k]=Mup[k-1]+k+1; k+=1
def L(n):
    if n<=19: return PUB[n]
    k=9
    while Mup[k]<n: k+=1
    return k
print("| n | L(n) <= f(n) | f(n) <= U(n) | cota previa T(n) | testigo |"); print("|---|---|---|---|---|")
for n in range(20,NMAX+1):
    w=', '.join(nm for t,nm in wit.get(n,[]) if t==U[n])
    print("| %d | %d | %d%s | %d | %s |"%(n,L(n),U[n],' *' if U[n]<T[n] else '',T[n],w))
ks=sorted(set(U[20:]))
print(); print("M(k) >= :",', '.join("M(%d)>=%d"%(k,max(n for n in range(1,NMAX+1) if U[n]<=k)) for k in ks))
print("previo  :",', '.join("M(%d)>=%d"%(k,max(n for n in range(1,NMAX+1) if T[n]<=k)) for k in ks))
print("M(k) <= :",', '.join("M(%d)<=%d"%(k,Mup[k]) for k in range(9,13)))
print("mejoras (U<T):",sum(1 for n in range(20,NMAX+1) if U[n]<T[n]),"de",NMAX-19)
