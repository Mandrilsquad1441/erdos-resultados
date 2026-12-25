# addvertex.py in.txt out.txt : same graph plus one isolated vertex (label n)
import sys
tok=open(sys.argv[1]).read().split(); n,m=int(tok[0]),int(tok[1])
E=[(int(tok[2+2*k]),int(tok[3+2*k])) for k in range(m)]
with open(sys.argv[2],'w') as f:
    f.write(f"{n+1} {m}\n")
    for u,v in E: f.write(f"{u} {v}\n")
