#!/usr/bin/env python3
"""Window test: with few sieving primes many x survive.  Compare the survivor sets of
sieveA (two configurations), sieveB and a direct pure-Python evaluation (x mod q -> product mod q -> membership)."""
import subprocess, sys, os
HERE=os.path.dirname(os.path.abspath(__file__))
def F(x,k,q):
    r=1
    for i in range(k): r=r*((x+i)%q)%q
    return r
def informative(k1,k2,n):
    out=[];q=5
    while len(out)<n:
        if all(q%d for d in range(2,int(q**.5)+1)):
            vals={F(y,k2,q) for y in range(q)}
            tab=[F(x,k1,q) in vals for x in range(q)]
            if not all(tab): out.append((q,tab))
        q+=1
    return out
def direct(k1,k2,lo,hi,nprimes):
    inf=informative(k1,k2,nprimes)
    return [x for x in range(lo,hi+1) if all(tab[x%q] for q,tab in inf)]
tests=[(5,4,10**15-2*10**6,10**15,9,3),(5,4,10**16-2*10**6,10**16,10,3),(5,4,1,2*10**6,3,4),(6,5,3*10**12-2*10**6,3*10**12,6,6),(6,4,2*10**13,2*10**13+2*10**6,7,4),(7,6,5*10**10-10**6,5*10**10,4,6),(7,4,10**10,10**10+10**6,3,7),(11,7,1,10**6,2,8),(9,8,10**8,10**8+10**6,2,9),(20,13,1,10**5,0,6)]
ok=True
for k1,k2,lo,hi,W,S in tests:
    a=subprocess.run([HERE+'/sieveA',str(k1),str(k2),str(lo),str(hi),str(W),str(S),'1','3'],capture_output=True,text=True).stdout.split('\n')
    a2=subprocess.run([HERE+'/sieveA',str(k1),str(k2),str(lo),str(hi),str(W),str(S),'3','1'],capture_output=True,text=True).stdout.split('\n')
    b=subprocess.run([HERE+'/sieveB',str(k1),str(k2),str(lo),str(hi),str(W),str(S)],capture_output=True,text=True).stdout.split('\n')
    sa=sorted(int(l[2:]) for l in a if l.startswith('S ')); sa2=sorted(int(l[2:]) for l in a2 if l.startswith('S '));sb=sorted(int(l[2:]) for l in b if l.startswith('C '))
    sd=direct(k1,k2,lo,hi,W+S)
    good=(sa==sb==sd==sa2); ok&=good
    print(k1,k2,lo,hi,'W',W,'S',S,'survivors A,A2,B,direct:',len(sa),len(sa2),len(sb),len(sd),'EQUAL' if good else 'MISMATCH'); sys.stdout.flush()
print('ALL OK' if ok else 'FAIL')
