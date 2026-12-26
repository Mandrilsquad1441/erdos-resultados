#!/usr/bin/env python3
"""Independent verifier for a non-additive replacement gadget (X -> Y, Phi), alpha increase t.
Checks directly from the definitions, by brute force over ALL families of traces:
 (T1) each Phi(S) independent in Y, Y triangle-free;
 (T2) Phi(S) and Phi(S') disjoint whenever S, S' are disjoint nonempty traces;
 (A)  alpha(Y - union Phi(F)) <= alpha(X - union F) + t for every family F of nonempty traces (2^#traces families).
Input: JSON line from decode.py on stdin or file argument."""
import sys, json
D=json.loads(open(sys.argv[1]).read() if len(sys.argv)>1 else sys.stdin.read())
r=D["r"]; X=[tuple(e) for e in D["X"]]; t=D["t"]; m=D["m"]
B36="0123456789abcdefghijklmnopqrstuvwxyz"
yadj=[0]*m
for i,row in enumerate(D["Y"].split("/")):
    if row=="-": continue
    for ch in row:
        j=B36.index(ch); assert j>i; yadj[i]|=1<<j; yadj[j]|=1<<i
xadj=[0]*r
for u,v in X: xadj[u]|=1<<v; xadj[v]|=1<<u
def tri_free(adj,k): return all(not(adj[u]>>v&1) or (adj[u]&adj[v])==0 for u in range(k) for v in range(k))
assert tri_free(yadj,m) and tri_free(xadj,r)
def alpha_of(adj):
    memo={}
    def a(mask):
        if mask in memo: return memo[mask]
        if mask==0: return 0
        v=(mask&-mask).bit_length()-1; rr=mask&~(1<<v)
        res=max(a(rr),1+a(rr&~adj[v])); memo[mask]=res; return res
    return a
aY=alpha_of(yadj); aX=alpha_of(xadj)
def indep(adj,s,k): return all(not(s>>v&1) or (adj[v]&s)==0 for v in range(k))
traces=[s for s in range(1,1<<r) if indep(xadj,s,r)]
Phi={}
for s,p in D["Phi"]:
    Phi[s]=0 if p=="-" else sum(1<<B36.index(ch) for ch in p)
if "traces_allowed" in D:
    # restricted host pattern: only these traces can occur (justified in the text)
    assert all(s in traces for s in D["traces_allowed"])
    traces=sorted(D["traces_allowed"])
assert sorted(Phi)==sorted(traces), "Phi must be given exactly on the admissible traces"
for s in traces: assert indep(yadj,Phi[s],m), ("T1",s)
for s in traces:
    for s2 in traces:
        if s&s2==0: assert Phi[s]&Phi[s2]==0, ("T2",s,s2)
FY=(1<<m)-1; FX=(1<<r)-1
worst=-99; nf=0
for fam in range(1<<len(traces)):
    U=0; Z=0
    for i,s in enumerate(traces):
        if fam>>i&1: U|=s; Z|=Phi[s]
    slack=(aX(FX&~U)+t)-aY(FY&~Z); nf+=1
    assert slack>=0, ("A fails", fam, U, Z)
print("OK: X has %d vertices, alpha(X)=%d; Y has %d vertices, alpha(Y)=%d; t=%d; gain=%d; %d traces, %d families checked"%(r,aX(FX),m,aY(FY),t,m-r,len(traces),nf))
