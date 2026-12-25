# Floating-point beam search: add points at intersections of three unit spheres.
import numpy as np, itertools, sys
tol=1e-7
def tri(a,b,c):
    ab=b-a; ac=c-a; n=np.cross(ab,ac); nn=n@n
    if nn<1e-12: return []
    # circumcenter
    cc=a+(np.cross(n,ab)*(ac@ac)+np.cross(ac,n)*(ab@ab))/(2*nn)
    R2=(cc-a)@(cc-a); h2=1-R2
    if h2<-1e-12: return []
    h=np.sqrt(max(h2,0)); u=n/np.sqrt(nn)
    return [cc+h*u, cc-h*u] if h>1e-9 else [cc]
def units(P):
    D=((P[:,None,:]-P[None,:,:])**2).sum(-1)
    return int((np.abs(D-1)<tol).sum()//2), D
def key(P):
    _,D=units(P); iu=np.triu_indices(len(P),1)
    return tuple(np.round(np.sort(D[iu]),5))
# start: regular tetrahedron with unit edges
T=np.array([[1,0,0],[0,1,0],[0,0,1],[1,1,1]],float)/np.sqrt(2)
def bip(R2):
    R=np.sqrt(R2); h=np.sqrt(1-R2)
    P=[[R*np.cos(2*np.pi*k/5),R*np.sin(2*np.pi*k/5),0] for k in range(5)]+[[0,0,h],[0,0,-h]]
    return np.array(P)
O=np.array([[1,0,0],[-1,0,0],[0,1,0],[0,-1,0],[0,0,1],[0,0,-1]],float)/np.sqrt(2)
seeds={6:[O],7:[bip((5+np.sqrt(5))/10),bip((5-np.sqrt(5))/10)]}
for P in seeds[7]: print('seed7 units',units(P)[0])
beam=[T]; N=int(sys.argv[1]); W=int(sys.argv[2])
for n in range(5,N+1):
    new={}
    for P in beam+[S for S in seeds.get(n-1,[])]:
        u0,D=units(P)
        for i,j,k in itertools.combinations(range(len(P)),3):
            if D[i,j]>4+1e-9 or D[i,k]>4+1e-9 or D[j,k]>4+1e-9: continue
            for x in tri(P[i],P[j],P[k]):
                d=((P-x)**2).sum(1)
                if d.min()<1e-6: continue
                Q=np.vstack([P,x]); kq=key(Q)
                if kq not in new: new[kq]=(units(Q)[0],Q)
    L=sorted(new.values(),key=lambda t:-t[0]); beam=[Q for u,Q in L[:W]]
    print(n,'best',L[0][0],'configs',len(L),'nbest',sum(1 for t in L if t[0]==L[0][0]),flush=True)
    np.save('fbest_%d.npy'%n,L[0][1])
