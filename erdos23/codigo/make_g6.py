#!/usr/bin/env python3
"""Writes G_m (m = 2..7) in graph6, vertex order as in bf.c."""
def Gm(m):
    n=5*m+2; A=[list(range(i*m,(i+1)*m)) for i in range(5)]; x,y=5*m,5*m+1; E=set()
    for i in range(5):
        for u in A[i]:
            for v in A[(i+1)%5]: E.add((min(u,v),max(u,v)))
    a1,a4=A[1][0],A[4][0]
    for u,v in [(x,a1),(x,a4),(x,y)]+[(y,u) for u in A[1][1:]+A[4][1:]]: E.add((min(u,v),max(u,v)))
    return n,E
def g6(n,E):
    bits=[1 if (i,j) in E else 0 for j in range(1,n) for i in range(j)]
    while len(bits)%6: bits.append(0)
    return chr(n+63)+''.join(chr(63+int(''.join(map(str,bits[k:k+6])),2)) for k in range(0,len(bits),6))
for m in range(2,8):
    n,E=Gm(m); print(m,n,len(E),g6(n,E))
