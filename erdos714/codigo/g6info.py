import sys
def parse(s):
    s=s.strip(); n=ord(s[0])-63; bits=[]
    for ch in s[1:]:
        v=ord(ch)-63
        for k in range(5,-1,-1): bits.append((v>>k)&1)
    adj=[set() for _ in range(n)]; p=0
    for j in range(1,n):
        for i in range(j):
            if bits[p]: adj[i].add(j); adj[j].add(i)
            p+=1
    return n,adj
for line in open(sys.argv[1]):
    if not line.strip(): continue
    n,adj=parse(line)
    deg=[len(a) for a in adj]
    iso=deg.count(0); e=sum(deg)//2
    seen=set(); comps=[]
    for v in range(n):
        if v in seen or deg[v]==0: continue
        st=[v]; c=set([v])
        while st:
            u=st.pop()
            for w in adj[u]:
                if w not in c: c.add(w); st.append(w)
        seen|=c; ce=sum(deg[u] for u in c)//2
        comps.append((len(c),ce,sorted([deg[u] for u in c],reverse=True).count(3), max(deg[u] for u in c)))
    print(line.strip(), 'iso=%d e=%d'%(iso,e), 'comps(v,e,#deg3,maxdeg)=',comps)
