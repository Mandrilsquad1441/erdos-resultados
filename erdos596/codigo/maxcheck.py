#!/usr/bin/env python3
"""Independent re-implementation of the maximality filter (brute force with explicit cycle search).
Reads graph6 from stdin, mode f or tf as argv[1]; prints the number of graphs kept and their sorted list hash."""
import sys, itertools, hashlib
def g6(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for c in s[1:]:
        v=ord(c)-63; bits+=[(v>>i)&1 for i in range(5,-1,-1)]
    A=[[0]*n for _ in range(n)]; k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: A[i][j]=A[j][i]=1
            k+=1
    return n,A
def has_c4_through(A,n,i,j):   # a 4-cycle i-j-b-a-i using the edge ij
    for a in range(n):
        if a in (i,j) or not A[i][a]: continue
        for b in range(n):
            if b in (i,j,a): continue
            if A[a][b] and A[b][j]: return True
    return False
def has_tri_through(A,n,i,j):
    return any(A[i][a] and A[j][a] for a in range(n) if a not in (i,j))
tf = sys.argv[1]=='tf'; kept=[]
for line in sys.stdin:
    n,A=g6(line); ok=True
    for i in range(n):
        for j in range(i+1,n):
            if A[i][j]: continue
            A[i][j]=A[j][i]=1
            bad = has_c4_through(A,n,i,j) or (tf and has_tri_through(A,n,i,j))
            A[i][j]=A[j][i]=0
            if not bad: ok=False; break
        if not ok: break
    if ok: kept.append(line.strip())
print(len(kept), hashlib.sha256('\n'.join(sorted(kept)).encode()).hexdigest()[:16])
