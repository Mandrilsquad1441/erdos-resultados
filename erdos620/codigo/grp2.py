# Generators (as permutations of {0..h*blocks-1}) of `blocks` copies of the left regular representation
# of a direct product of factors: Zm | Dm (dihedral, order 2m) | Dicm (dicyclic, order 4m) | Zp:Zq:r (semidirect, x -> r*x).
# usage: grp2.py NAME blocks      e.g.  grp2.py Z3xZ3 2 ;  grp2.py D5xZ3 1 ; grp2.py Z7:Z3:2 1
import sys, itertools
def factor(name):
    if name.startswith('Dic'):
        m=int(name[3:]); els=[(i,j) for i in range(2*m) for j in range(2)]
        def mul(p,q):
            i,j=p;k,l=q; e=(i+(k if j==0 else -k))%(2*m); t=j+l
            if t==2: e=(e+m)%(2*m); t=0
            return (e,t)
        return els,mul,[(1,0),(0,1)]
    if name.startswith('D'):
        m=int(name[1:]); els=[(i,j) for i in range(m) for j in range(2)]
        return els,(lambda p,q: ((p[0]+(q[0] if p[1]==0 else -q[0]))%m,(p[1]+q[1])%2)),[(1,0),(0,1)]
    if ':' in name:
        p,q,r=name.split(':'); p=int(p[1:]);q=int(q[1:]);r=int(r); assert pow(r,q,p)==1
        els=[(i,j) for i in range(p) for j in range(q)]
        return els,(lambda a,b: ((a[0]+pow(r,a[1],p)*b[0])%p,(a[1]+b[1])%q)),[(1,0),(0,1)]
    m=int(name[1:]); return list(range(m)),(lambda a,b:(a+b)%m),[1]
def build(name):
    fs=[factor(t) for t in name.split('x')]
    els=list(itertools.product(*[f[0] for f in fs]))
    ids=[f[0][0] for f in fs]
    for f,e in zip(fs,ids):  # identity is first element of each factor
        assert all(f[1](e,x)==x for x in f[0])
    mul=lambda a,b: tuple(f[1](x,y) for f,x,y in zip(fs,a,b))
    gens=[]
    for i,f in enumerate(fs):
        for g in f[2]:
            gens.append(tuple(g if j==i else ids[j] for j in range(len(fs))))
    return els,mul,gens
if __name__=='__main__':
    name=sys.argv[1]; blocks=int(sys.argv[2])
    els,mul,gens=build(name); h=len(els); idx={e:i for i,e in enumerate(els)}
    for a in els:
        for b in els:
            for c in gens: assert mul(mul(a,b),c)==mul(a,mul(b,c))
    print(h*blocks,len(gens))
    for g in gens:
        print(' '.join(str(bl*h+idx[mul(g,e)]) for bl in range(blocks) for e in els))
