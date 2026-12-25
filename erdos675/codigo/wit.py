import sys
rows=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
T={int(a):int(b) for a,b in rows}
def sqdivs(x,lim=3*10**6):
    out=[];p=2
    while p<lim and p*p<=x:
        if x%(p*p)==0: out.append(p)
        p+=1 if p==2 else 2
    return out
for p in (17,19,23,29,31):
    for c in range(1,4):
        j=c*p*p
        for N in sorted(T):
            if N>=j and T[N]%(p*p)!=0 and (N==j or T[N]!=T[N-1]):
                print('j=%d=%d*%d^2 N=%d T mod p^2=%d : prime q with q^2 | j+T: %s'%(j,c,p,N,T[N]%(p*p),sqdivs(j+T[N])))
