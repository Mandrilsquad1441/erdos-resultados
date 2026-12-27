#!/usr/bin/env python3
# Number of classes of nonempty connection sets S of Z_n under S -> uS (u unit mod n), by Burnside's lemma.
# Independent of the C programs: it never enumerates the sets. Usage: recuento_clases.py NMAX
import sys
from math import gcd
from fractions import Fraction
for n in range(3,int(sys.argv[1])+1):
    h=n//2
    perms=set()
    for u in range(1,n):
        if gcd(u,n)==1: perms.add(tuple(min(d*u%n,n-d*u%n) for d in range(1,h+1)))
    tot=0
    for p in perms:
        seen=[False]*(h+1); c=0
        for d in range(1,h+1):
            if not seen[d]:
                c+=1; x=d
                while not seen[x]: seen[x]=True; x=p[x-1]
        tot+=2**c
    q=Fraction(tot,len(perms)); assert q.denominator==1
    print(n,int(q)-1)
