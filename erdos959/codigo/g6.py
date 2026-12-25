import sys, itertools
def parse(s):
    n=ord(s[0])-63
    bits=[]
    for c in s[1:]:
        v=ord(c)-63
        for k in range(5,-1,-1): bits.append((v>>k)&1)
    E=[]; idx=0
    for j in range(1,n):
        for i in range(j):
            if bits[idx]: E.append((i,j))
            idx+=1
    return n,E
def diamonds(n,E):
    adj=[set() for _ in range(n)]
    for a,b in E: adj[a].add(b); adj[b].add(a)
    tips=set()
    for a,b in E:
        c=sorted(adj[a]&adj[b])
        for x,y in itertools.combinations(c,2):
            tips.add((x,y))
    tri=sum(len(adj[a]&adj[b]) for a,b in E)//3
    return tips,tri,adj
if __name__=="__main__":
    U=[0,0,1,3,5,7,9,12,14,18,20,23,27,30,33,37,41,43,46,50,54,57]
    for line in open(sys.argv[1]):
        nn,s=line.split()
        n,E=parse(s)
        tips,tri,adj=diamonds(n,E)
        degs=sorted(len(a) for a in adj)
        print(nn,s,"n=%d e=%d ok=%s tri=%d diamonds(tip pairs)=%d mindeg=%d"%(n,len(E),len(E)==U[n] and n==int(nn),tri,len(tips),degs[0]))
