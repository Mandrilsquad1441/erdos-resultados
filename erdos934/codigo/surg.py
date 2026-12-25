import sys, random, itertools
def load(fn):
    rows=[l.split() for l in open(fn) if l.strip() and not l.startswith('#')]
    n=int(rows[0][0]); E=[(int(a),int(b)) for a,b in rows[1:]]; return n,E
def nbad(n,E,t,stop=True):
    adj=[0]*n
    for a,b in E: adj[a]|=1<<b; adj[b]|=1<<a
    B=[adj[v]|(1<<v) for v in range(n)]
    for r in range(2,t):
        nb=[]
        for v in range(n):
            x=B[v]; m=adj[v]
            while m:
                l=m&-m; x|=B[l.bit_length()-1]; m^=l
            nb.append(x)
        B=nb
    full=(1<<n)-1; bad=0
    for a,b in E:
        out=full&~(B[a]|B[b]); m=out
        while m:
            l=m&-m; w=l.bit_length()-1; m^=l
            c=bin(adj[w]&out).count('1')
            if c:
                bad+=c
                if stop: return bad
    return bad//2
def save(fn,n,E,comment=""):
    with open(fn,'w') as f:
        f.write("%d %d\n"%(n,len(E)))
        for a,b in E: f.write("%d %d\n"%(a,b))
        if comment: f.write("# "+comment+"\n")
