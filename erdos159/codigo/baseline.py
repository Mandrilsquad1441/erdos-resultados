# Best lower bounds for R(C4,K_m), m>=19, derivable from the published table by disjoint unions:
# a (C4,K_a;L(a)-1) graph and a (C4,K_b;L(b)-1) graph give a (C4,K_{a+b-1}; L(a)+L(b)-2) graph.
pub={2:4,3:7,4:10,5:14,6:18,7:22,8:26,9:30,10:36,11:40,12:44,13:49,14:53,15:57,16:64,17:67,18:74}
import sys
extra={}
if len(sys.argv)>1:
    for kv in sys.argv[1].split(','):
        k,v=kv.split(':'); extra[int(k)]=int(v)
L=dict(pub); L.update({k:max(v,L.get(k,0)) for k,v in extra.items()})
for m in range(19,46):
    best=L.get(m,0); arg=None
    for a in range(2,m):
        b=m+1-a
        if a in L and b in L and L[a]+L[b]-1>best: best=L[a]+L[b]-1; arg=(a,b)
    L[m]=max(L.get(m,0),best)
    print(m,L[m],arg)
