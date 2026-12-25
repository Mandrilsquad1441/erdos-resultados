#!/usr/bin/env python3
"""verify.py -- checks of the output files of minmono_lr and minmono_mid (python3, standard library only).
Usage: python3 -I verify.py k file_lr file_mid
For every line "n A nodes seconds colouring" of each file:
  * the colouring has length n and exactly A monochromatic k-term progressions, counted from the definition;
For every n present in both files: the two programs report the same A.
For k=3 the values are compared with OEIS A121385 (first 65 terms, copied from the OEIS entry);
for k=4 with the public values A(n;4)=n-34 for 35<=n<=43, A(47..49)=10,11,12."""
import sys
A121385=[0,0,0,0,0,0,0,0,1,1,2,2,3,4,5,6,7,8,10,12,14,16,18,20,22,24,26,28,31,34,37,40,43,46,49,52,55,58,62,66,70,74,78,82,86,90,95,100,104,110,114,119,124,130,135,140,146,151,157,163,169,174,181,187,194]
def mono(col,k):
    n=len(col); c=0
    for a in range(n):
        d=1
        while a+(k-1)*d<n:
            if all(col[a+j*d]==col[a] for j in range(1,k)): c+=1
            d+=1
    return c
def load(fn,k):
    r={}
    for line in open(fn):
        p=line.split()
        if len(p)<5 or not p[0].isdigit(): continue
        n,a,col=int(p[0]),int(p[1]),p[4]
        assert len(col)==n and set(col)<=set('01'), (fn,n)
        assert mono(col,k)==a, (fn,n,'witness count differs')
        r[n]=a
    return r
k=int(sys.argv[1]); R1=load(sys.argv[2],k); R2=load(sys.argv[3],k)
both=sorted(set(R1)&set(R2))
for n in both: assert R1[n]==R2[n], (n,R1[n],R2[n])
allv=dict(R2); allv.update(R1)
ns=sorted(allv)
for n in ns:
    if n-1 in allv: assert allv[n]>=allv[n-1]
if k==3:
    for n in ns:
        if n<=len(A121385): assert allv[n]==A121385[n-1], n
    print("k=3: agreement with OEIS A121385 for n <=",min(max(ns),len(A121385)))
if k==4:
    for n in ns:
        if n<=34: assert allv[n]==0
        if 35<=n<=43: assert allv[n]==n-34
        if 47<=n<=49: assert allv[n]==n-37
    print("k=4: agreement with the public values (n<=43 and 47<=n<=49)")
print("witnesses recounted: file1 n<=%d, file2 n<=%d; both programs agree for n<=%d"%(max(R1),max(R2),max(both)))
print(" ".join("%d:%d"%(n,allv[n]) for n in ns if allv[n]>0 or n==ns[-1]))
