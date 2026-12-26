#!/usr/bin/env python3
"""Decode a model of gen_sub.py / gen_subw.py into verifier JSON (Y relabelled 0..m-1)."""
import sys, json
M=json.load(open(sys.argv[1])); lines=open(sys.argv[2]).read().split("\n")
assert lines[0].startswith("s SATISFIABLE"), lines[0]
val=set()
for l in lines:
    if l.startswith("v"):
        for z in l.split()[1:]:
            z=int(z)
            if z>0: val.add(z)
n=M["n"]; Ds=M["Ds"]; addw=M.get("addw",False)
adj=[set() for _ in range(n+1)]
if isinstance(Ds,list):
    for i in range(n):
        for dd in Ds: adj[i].add((i+dd)%n); adj[i].add((i-dd)%n)
else:
    for i,l in enumerate(open(Ds.split(":",1)[1]).read().strip().split("\n")):
        for z in l.split(): adj[i].add(int(z)); adj[int(z)].add(i)
if addw:
    for v in range(n):
        if M["Nw"][v] in val: adj[n].add(v); adj[v].add(n)
D=[v for v in range(n) if M["Dv"][v] in val]
keep=[v for v in range(n+(1 if addw else 0)) if v not in D]
lab={v:i for i,v in enumerate(keep)}
B36="0123456789abcdefghijklmnopqrstuvwxyz"
m=len(keep)
rows="/".join("".join(B36[lab[u]] for u in sorted(adj[v],key=lambda z:lab.get(z,99)) if u in lab and lab[u]>lab[v]) or "-" for v in keep)
phis=[]
for i,s in enumerate(M["traces"]):
    P=sorted(lab[v] for v in keep if M["Xv"][i][v] in val)
    phis.append((s,"".join(B36[p] for p in P) or "-"))
sys.stderr.write("deleted D=%s kept=%d\n"%(D,m))
print(json.dumps({"r":M["r"],"X":M["X"],"t":M["t"],"m":m,"Y":rows,"Phi":phis,"base":("C%d(%s)"%(n,",".join(map(str,Ds))) if isinstance(Ds,list) else Ds),"deleted":D,"keep":keep}))
