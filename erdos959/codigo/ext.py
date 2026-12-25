# vertex extension: from feasible graphs H on n-1 vertices (lines "F g6 e m") produce all graphs
# G = H + new vertex v (N(v)=S) with Emin <= e(G) <= Emax, |S| <= minimum degree of G (v is a min-degree vertex),
# and G free of K4 and K_{2,3}.  Output graph6 (not canonical; pipe to labelg | sort -u).
import sys, itertools
Emin=int(sys.argv[1]); Emax=int(sys.argv[2])
def dec(s):
    n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63; bits+= [(v>>5)&1,(v>>4)&1,(v>>3)&1,(v>>2)&1,(v>>1)&1,v&1]
    adj=[0]*n; t=0
    for j in range(1,n):
        for i in range(j):
            if bits[t]: adj[i]|=1<<j; adj[j]|=1<<i
            t+=1
    return n,adj
def enc(n,adj):
    bits=[]
    for j in range(1,n):
        for i in range(j): bits.append((adj[i]>>j)&1)
    while len(bits)%6: bits.append(0)
    out=chr(n+63)
    for k in range(0,len(bits),6):
        v=0
        for b in bits[k:k+6]: v=v*2+b
        out+=chr(v+63)
    return out
pc=lambda x: bin(x).count("1")
for line in sys.stdin:
    t=line.split()
    if len(t)<4 or t[0]!="F": continue
    s=t[1]; n,adj=dec(s); e=sum(pc(a) for a in adj)//2
    deg=[pc(a) for a in adj]
    for d in range(max(0,Emin-e),Emax-e+1):
        if d>n: break
        for S in itertools.combinations(range(n),d):
            m=0
            for x in S: m|=1<<x
            # v must have minimum degree in G
            if any(deg[x]+((m>>x)&1)<d for x in range(n)): continue
            ok=True
            for x in range(n):
                if pc(adj[x]&m)>2: ok=False; break           # K_{2,3} with parts {x,v}
            if not ok: continue
            for a,b in itertools.combinations(S,2):
                if (adj[a]>>b)&1: 
                    # triangle a,b,v : K4 if a,b have a common neighbour inside S
                    if adj[a]&adj[b]&m: ok=False; break
                if pc(adj[a]&adj[b])>=2: ok=False; break       # a,b would have 3 common neighbours
            if not ok: continue
            na=adj[:]+[m]
            for x in S: na[x]|=1<<n
            print(enc(n+1,na))
