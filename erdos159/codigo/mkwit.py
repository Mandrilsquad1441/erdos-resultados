# Build a witness graph file from ER_q (edges file) and a kept-vertex list.
# usage: python3 -I mkwit.py erq.txt keepfile out.txt
import sys
f=open(sys.argv[1]); n,m=map(int,f.readline().split())
E=[tuple(map(int,l.split())) for l in f if l.strip()]
keep=sorted(set(map(int,open(sys.argv[2]).read().split())))
idx={v:i for i,v in enumerate(keep)}
E2=[(idx[a],idx[b]) for a,b in E if a in idx and b in idx]
with open(sys.argv[3],'w') as o:
    o.write(f"{len(keep)} {len(E2)}\n")
    for a,b in E2: o.write(f"{a} {b}\n")
print(sys.argv[3],len(keep),len(E2))
