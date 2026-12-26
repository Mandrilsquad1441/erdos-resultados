import sys, re, itertools
# usage: cliques.py "cand list" Ffile...
X=set(map(int,sys.argv[1].split()))
F={}
for fn in sys.argv[2:]:
    for l in open(fn):
        m=re.match(r'x=(\d+) F:([\d ]*)\(',l)
        if m: F[int(m.group(1))]=set(map(int,m.group(2).split()))
V=sorted(x for x in X if x in F)
adj={x:set(y for y in V if y!=x and y in F[x] and x in F.get(y,set())) for x in V}
asym=[(x,y) for x in V for y in V if x<y and ((y in F[x])!=(x in F[y]))]
print('vertices with F:',len(V),'of',len(X),' asymmetric pairs:',asym[:10])
best=[];allbest=[]
def bk(R,P,Xs):
    global best,allbest
    if not P and not Xs:
        if len(R)>len(best): best=R[:]; allbest=[R[:]]
        elif len(R)==len(best): allbest.append(R[:])
        return
    for v in list(P):
        bk(R+[v],P&adj[v],Xs&adj[v]); P=P-{v}; Xs=Xs|{v}
bk([],set(V),set())
print('max clique size',len(best))
for c in allbest[:30]: print(sorted(c))
