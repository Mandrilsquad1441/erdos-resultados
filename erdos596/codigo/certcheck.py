#!/usr/bin/env python3
"""Literal certificate checker (no code shared with the solvers).
Reads lines "<graph6> <colours>" (colours of the edges in lexicographic order, digits 0..r-1) and checks:
 (1) the colour string has one digit < r per edge,
 (2) no colour class contains a path a-b-c-d with 4 distinct vertices (searched directly),
 (3) the set of graph6 strings equals the set in the reference file (if given).
usage: certcheck.py r certs.txt[.gz] [reference.g6[.gz]]"""
import sys, gzip
def op(p): return gzip.open(p,'rt') if p.endswith('.gz') else open(p)
def g6(s):
    n=ord(s[0])-63; bits=[]
    for c in s[1:]:
        v=ord(c)-63; bits+=[(v>>i)&1 for i in range(5,-1,-1)]
    E=[];k=0
    for j in range(1,n):
        for i in range(j):
            if bits[k]: E.append((i,j))
            k+=1
    return n,sorted(E)
r=int(sys.argv[1]); seen=set(); cnt=0; ram=0
for line in op(sys.argv[2]):
    g,c=line.split(); seen.add(g)
    if c=='RAMSEY': ram+=1; continue
    n,E=g6(g); assert len(c)==len(E),line
    nb=[[set() for _ in range(n)] for _ in range(r)]
    for (i,j),ch in zip(E,c):
        k=int(ch); assert 0<=k<r; nb[k][i].add(j); nb[k][j].add(i)
    for k in range(r):
        for b in range(n):
            for cc in nb[k][b]:
                # path a-b-cc-d with a in N(b)\{cc}, d in N(cc)\{b}, a != d
                A=nb[k][b]-{cc}; D=nb[k][cc]-{b}
                for a in A:
                    assert not (D-{a}), ("monochromatic P4",line)
    cnt+=1
msg=f"r={r} certificates verified={cnt} ramsey_lines={ram}"
if len(sys.argv)>3:
    ref=set(l.strip() for l in op(sys.argv[3])); assert ref==seen, "graph sets differ"; msg+=f" ; graph set equals reference ({len(ref)})"
print(msg)
