# Disjoint union of a witness graph with k triangles (K3 is C4-free with alpha=1), lemma 2.
# usage: python3 -I mkunion.py witness.txt k out.txt
import sys
f=open(sys.argv[1]); n,m=map(int,f.readline().split()); E=[tuple(map(int,l.split())) for l in f if l.strip()]
assert len(E)==m
k=int(sys.argv[2])
for i in range(k):
    a=n+3*i; E+= [(a,a+1),(a,a+2),(a+1,a+2)]
N=n+3*k
open(sys.argv[3],'w').write(f"{N} {len(E)}\n"+"".join(f"{a} {b}\n" for a,b in E))
print(sys.argv[3],N,len(E))
