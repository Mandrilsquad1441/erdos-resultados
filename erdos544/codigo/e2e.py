#!/usr/bin/env python3
"""End-to-end test of a gadget: for host graphs G (triangle-free) find induced copies of X,
build H by the replacement rule, and compute alpha(G), alpha(H), triangle-freeness exactly
with ./alpha64 (a separate C program).  usage: e2e.py gadget.json host_spec [max_embeddings]
host_spec: circ:n:d1,d2,..  |  wagner  |  randmtf:n:seed (random maximal triangle-free graph)"""
import sys, json, itertools, random, subprocess
G=json.load(open(sys.argv[1])); spec=sys.argv[2]; maxemb=int(sys.argv[3]) if len(sys.argv)>3 else 3
B36="0123456789abcdefghijklmnopqrstuvwxyz"
r=G["r"]; X=[tuple(e) for e in G["X"]]; t=G["t"]; m=G["m"]
yadj=[set() for _ in range(m)]
for i,row in enumerate(G["Y"].split("/")):
    if row!="-":
        for ch in row: j=B36.index(ch); yadj[i].add(j); yadj[j].add(i)
Phi={s:(set() if p=="-" else {B36.index(ch) for ch in p}) for s,p in G["Phi"]}
def host(spec):
    if spec.startswith("circ:"):
        _,nn,ds=spec.split(":"); n=int(nn); D=[int(z) for z in ds.split(",")]
        A=[set() for _ in range(n)]
        for i in range(n):
            for d in D: A[i].add((i+d)%n); A[i].add((i-d)%n)
        return A
    if spec=="wagner":
        n=8; A=[set() for _ in range(n)]
        for i in range(n):
            for d in (1,7,4): A[i].add((i+d)%n)
        return A
    if spec.startswith("twin:"):
        # random maximal triangle-free graph Q, then duplicate a vertex u of degree>=2 and a neighbour w of u
        _,nn,sd=spec.split(":"); n=int(nn); rnd=random.Random(int(sd))
        A=[set() for _ in range(n)]
        pairs=[(u,v) for u in range(n) for v in range(u+1,n)]; rnd.shuffle(pairs)
        for u,v in pairs:
            if not (A[u]&A[v]): A[u].add(v); A[v].add(u)
        u=max(range(n),key=lambda z:len(A[z])); w=min(A[u])
        for src in (u,w):
            new=len(A); A.append(set(A[src]))
            for z in A[src]: A[z].add(new)
        return A
    if spec.startswith("randmtf:"):
        _,nn,sd=spec.split(":"); n=int(nn); rnd=random.Random(int(sd))
        A=[set() for _ in range(n)]
        pairs=[(u,v) for u in range(n) for v in range(u+1,n)]; rnd.shuffle(pairs)
        for u,v in pairs:
            if not (A[u]&A[v]): A[u].add(v); A[v].add(u)
        return A
def alpha_tri(A):
    n=len(A); inp="%d\n"%n+"\n".join("%d %s"%(len(A[i])," ".join(map(str,sorted(A[i])))) for i in range(n))+"\n"
    out=subprocess.run(["./alpha64"],input=inp,capture_output=True,text=True).stdout.split()
    return int(out[1].split("=")[1]), int(out[2].split("=")[1])
A=host(spec); n=len(A)
tri,aG=alpha_tri(A); assert tri==0
xe=set(X)|{(v,u) for u,v in X}
emb=0
for tup in itertools.permutations(range(n),r):
    ok=all(((tup[i] in A[tup[j]])==((i,j) in xe)) for i in range(r) for j in range(i+1,r))
    if not ok: continue
    Xs=set(tup); out=[v for v in range(n) if v not in Xs]
    if "traces_allowed" in G:
        trs={sum(1<<i for i in range(r) if tup[i] in A[v]) for v in out}-{0}
        if not trs<=set(G["traces_allowed"]): continue
    idx={v:i for i,v in enumerate(out)}; N=len(out)+m
    H=[set() for _ in range(N)]
    for v in out:
        for u in A[v]:
            if u in idx: H[idx[v]].add(idx[u])
        S=sum(1<<i for i in range(r) if tup[i] in A[v])
        if S:
            for y in Phi[S]: H[idx[v]].add(len(out)+y); H[len(out)+y].add(idx[v])
    for y in range(m):
        for z in yadj[y]: H[len(out)+y].add(len(out)+z)
    triH,aH=alpha_tri(H)
    print("host %s n=%d alpha(G)=%d | H n=%d tri=%d alpha(H)=%d  bound alpha(G)+t=%d  %s"%(spec,n,aG,N,triH,aH,aG+t,"OK" if triH==0 and aH<=aG+t else "FAIL"))
    emb+=1
    if emb>=maxemb: break
if emb==0: print("host %s: no induced copy of X"%spec)
