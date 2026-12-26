# Planted controls for programs A, B, C: products of primes with known rank of apparition.
import sys, random, math, subprocess
sys.path.insert(0,'.')
import progA
from terms import uv
def fibmod(n,p):
    a,b=0,1
    for bit in bin(n)[2:]:
        c=a*(2*b-a)%p; d=(a*a+b*b)%p
        a,b=(d,(c+d)%p) if bit=='1' else (c,d)
    return a
def factor(n):
    f={};d=2
    while d*d<=n:
        while n%d==0: f[d]=f.get(d,0)+1; n//=d
        d+=1
    if n>1: f[n]=f.get(n,0)+1
    return f
def isprime(n):
    if n<2: return False
    d=2
    while d*d<=n:
        if n%d==0: return False
        d+=1
    return True
def rank(p):
    if p==5: return 5
    m = p-1 if pow(5,(p-1)//2,p)==1 else p+1
    z=m
    for r in factor(m):
        while z%r==0 and fibmod(z//r,p)==0: z//=r
    assert fibmod(z,p)==0
    return z
def smooth(n,Y): return max(factor(n))<=Y if n>1 else True
print("z(379) =",rank(379),factor(rank(379)))
random.seed(2026)
U=abs(uv(-61)[0])
Y=1000
ok=0
for trial in range(6):
    ps=[];sm=0;ns=0
    while len(ps)<4:
        p=random.randrange(10**5,10**7)
        if not isprime(p): continue
        s_=smooth(rank(p),Y)
        if s_ and sm<2: ps.append(p); sm+=1
        elif (not s_) and ns<2: ps.append(p); ns+=1
    w=U
    for p in ps: w*=p
    expect=1
    for p in ps:
        if smooth(rank(p),Y): expect*=p
    outB=subprocess.run(['python3','-I','runB.py',str(Y),str(w)],capture_output=True,text=True).stdout
    gB=int(outB.split('gcd(V^2-4,N)=')[1].split()[0])
    outC=subprocess.run(['python3','-I','runC.py',str(Y),str(w)],capture_output=True,text=True).stdout
    gC=int(outC.split('gcd(F_S,w)=')[1].split()[0])
    gA=progA.test(w,Y)
    print([ (p,rank(p),smooth(rank(p),Y)) for p in ps], "expected",expect,"A",gA,"B",gB,"C",gC)
    ok += (gA==gB==gC==expect)
print("controls passed:",ok,"of 6")

# Positive control on the real sequence: x_{-1} = 2q-1 is divisible by 379, z(379)=378=2*3^3*7.
from terms import q
N1=2*q-1
for Yc in (3,5,7,100,1000):
    gA=progA.test(N1,Yc)
    oB=subprocess.run(['python3','-I','runB.py',str(Yc),str(N1)],capture_output=True,text=True).stdout
    gB=int(oB.split('gcd(V^2-4,N)=')[1].split()[0])
    oC=subprocess.run(['python3','-I','runC.py',str(Yc),str(N1)],capture_output=True,text=True).stdout
    gC=int(oC.split('gcd(F_S,w)=')[1].split()[0])
    print("x_-1=2q-1, Y=%d: A %d B %d C %d"%(Yc,gA,gB,gC))
