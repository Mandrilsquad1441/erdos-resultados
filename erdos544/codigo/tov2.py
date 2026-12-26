import sys, json
G=json.load(open(sys.argv[1])); B36="0123456789abcdefghijklmnopqrstuvwxyz"
r=G["r"]; m=G["m"]; xa=[0]*r
for u,v in G["X"]: xa[u]|=1<<v; xa[v]|=1<<u
ya=[0]*m
for i,row in enumerate(G["Y"].split("/")):
    if row!="-":
        for ch in row: j=B36.index(ch); ya[i]|=1<<j; ya[j]|=1<<i
print(r,G["t"],m,1 if "traces_allowed" in G else 0); print(" ".join(map(str,xa))); print(" ".join("%x"%a for a in ya)); print(len(G["Phi"]))
for s,p in G["Phi"]: print(s,"%x"%(0 if p=="-" else sum(1<<B36.index(ch) for ch in p)))
