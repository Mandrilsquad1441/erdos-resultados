# Method C: literal definitions, small x.  phi by trial-division factorisation.
# V(x) uses the cutoff m <= 2x^2 (phi(m) >= sqrt(m/2)), not the capture lemma used by A and B.
import sys
def phi(m):
    r=m; n=m; p=2
    while p*p<=n:
        if n%p==0:
            while n%p==0: n//=p
            r-=r//p
        p+=1
    if n>1: r-=r//n
    return r
X=int(sys.argv[1]); M=2*X*X
vals=[0]*(M+1)
for m in range(1,M+1): vals[m]=phi(m)
seen=set(); Vp=[0]*(X+1)
for x in range(1,X+1):
    seen.add(vals[x]); Vp[x]=len(seen)
tot=set(v for v in vals[1:] if v<=X)
V=[0]*(X+1); c=0
for x in range(1,X+1):
    if x in tot: c+=1
    V[x]=c
for g in [10,20,50,100,200,500,1000]:
    if g<=X: print('grid',g,'V=%d'%V[g],'Vp=%d'%Vp[g])
open(sys.argv[2],'w').write('\n'.join('%d %d %d'%(x,V[x],Vp[x]) for x in range(1,X+1)))
