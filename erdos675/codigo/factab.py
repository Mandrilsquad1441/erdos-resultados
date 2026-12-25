import sys, math
rows=[l.split() for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
pl=[]
for n,t in rows:
    n=int(n);t=int(t)
    if pl and pl[-1][2]==t: pl[-1][1]=n
    else: pl.append([n,n,t])
def fac(x):
    f=[];p=2
    while p*p<=x and p<3*10**7:
        if x%p==0:
            e=0
            while x%p==0: x//=p;e+=1
            f.append((p,e))
        p+=1 if p==2 else 2
    if x>1: f.append((x,1))
    return ' '.join('%d^%d'%(p,e) if e>1 else '%d'%p for p,e in f)
for a,b,t in pl:
    print('%d-%d | %d | %s | lnT/sqrt(N1)=%.3f'%(a,b,t,fac(t),math.log(t)/math.sqrt(a)))
