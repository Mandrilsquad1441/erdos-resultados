# exact rational check of the error models for n <= 3000 using brute_100000.txt
from fractions import Fraction as F
import sys
M=3000
ps=[p for p in range(2,M+1) if all(p%q for q in range(2,int(p**.5)+1))]
u=F(1,2**53); Q=2**100; s92=2**92
rows={}
for line in open('brute_100000.txt'):
    a=line.split(); n=int(a[0])
    if n>M: break
    rows[n]=a
bad=0
for n in range(1,M+1):
    S=sum(F(1,p) for p in ps if p<=n and 2*(n%p)>p); H=sum(F(1,p) for p in ps if p<=n)
    a=rows[n]; Sfl=F(int(a[1]),s92); Hfl=F(int(a[2]),s92); C=int(a[3]); A=int(a[4]); B=int(a[5]); pi=int(a[6])
    ok = Sfl/(1+u) <= S <= Sfl/(1-u) and Hfl/(1+u)<=H<=Hfl/(1-u) and F(A,Q)<=S<=F(A+C,Q) and F(B,Q)<=H<=F(B+max(pi-1,0),Q)
    # literal definition with residues r, p/2<r<p
    S2=sum(F(1,p) for p in ps if p<=n and F(p,2) < n%p < p)
    ok = ok and S2==S
    if not ok: bad+=1; print("BAD",n)
print("checked n<=%d, bad=%d"%(M,bad))
