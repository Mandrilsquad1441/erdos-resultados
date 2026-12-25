# Paley tournament P_p (p prime, p = 3 mod 4; x->y iff y-x is a nonzero square) as a "bicirculant + fixed point":
# m=(p-1)/2, q generates the squares; (i,0)=q^i, (i,1)=-q^i, oo=0. Prints A,B,C as hex residue masks.
import sys
p=int(sys.argv[1]); m=(p-1)//2
Q={x*x%p for x in range(1,p)}
q=next(g for g in sorted(Q) if len({pow(g,k,p) for k in range(m)})==m)
A=[d for d in range(1,m) if (pow(q,d,p)-1)%p in Q]
B=[d for d in range(1,m) if (pow(q,d,p)-1)%p not in Q]
C=[d for d in range(m) if (pow(q,d,p)+1)%p not in Q]
mk=lambda S: format(sum(1<<d for d in S),'x')
# literal check of the labelling: build both tournaments and compare arcs
lab=[pow(q,i,p) for i in range(m)]+[(-pow(q,i,p))%p for i in range(m)]+[0]
def arc_bic(u,v):
    if u==2*m: return v<m
    if v==2*m: return u>=m
    iu,ou=u%m,u//m; iv,ov=v%m,v//m; d=(iv-iu)%m
    if ou==0 and ov==0: return d in A
    if ou==1 and ov==1: return d in B
    if ou==0 and ov==1: return d in C
    return ((iu-iv)%m) not in C
for u in range(2*m+1):
    for v in range(2*m+1):
        if u!=v: assert arc_bic(u,v)==(((lab[v]-lab[u])%p) in Q)
print(mk(A),mk(B),mk(C))
