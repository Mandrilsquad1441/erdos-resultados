#!/usr/bin/env python3
"""Comprobacion literal (fuerza bruta, enteros exactos) de los pasos 1-5 de la prueba
para n concretos (aleatorios y adversarios) y ventanas pequenas K=(yY,Y].
No prueba nada asintotico: comprueba que cada desigualdad de la cadena se cumple."""
import math, random, sys
from fractions import Fraction as F
def primes_upto(m):
    s=bytearray([1])*(m+1); s[0:2]=b'\0\0'
    for i in range(2,int(m**0.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(m+1) if s[i]]
def vp_binom(n,k,p):  # Legendre
    v=0; q=p
    while q<=n:
        v+= n//q - k//q - (n-k)//q; q*=p
    return v
def check(n, Y, y, PR):
    yY=(Y*y.numerator)//y.denominator; K=range(yY+1,Y+1); N=len(K)
    lam=math.log(n); H=math.ceil(3*Y/lam); lamp=math.log(n+H)
    ps=[p for p in PR if p<=Y]
    # suma exacta de log u(n,k) sobre K
    exact=sum(sum(vp_binom(n,k,p)*math.log(p) for p in ps if p<=k) for k in K)
    # nivel 1
    L1=sum(math.log(p) for k in K for p in ps if p<=k and k%p > n%p)
    # identidad con c_p(i)
    Kset=set(K); ident=0.0
    for p in ps:
        a=p-n%p
        for i in range(1,a):
            c=sum(1 for j in range(2,Y//p+2) if (j*p-i) in Kset)
            ident+=c*math.log(p)
    # cota con c'_p y min(a_p-1,H)
    lo=yY+H
    cpr={p: max(0, Y//p - max(1, lo//p)) for p in ps}
    L3=sum(math.log(p)*cpr[p]*min(p-n%p-1,H) for p in ps)
    # capacidad
    capok=all(sum(math.log(p) for p in ps if p-n%p<=i) <= sum(math.log(n+m) for m in range(1,i+1))+1e-9 for i in range(1,H+1))
    # cota final B
    cm=max(cpr.values()) if ps else 0; B=0.0
    for t in range(1,cm+1):
        th=sum(math.log(p) for p in ps if cpr[p]>=t)
        B+=sum(max(0.0,th-i*lamp) for i in range(1,H+1))
    ok = exact>=L1-1e-6 and abs(L1-ident)<1e-6 and L3<=L1+1e-6 and capok and B<=L3+1e-6
    return ok, exact/N, L1/N, L3/N, B/N
random.seed(20261225)
PR=primes_upto(2000)
y=F(3,4); allok=True
tests=[]
for Y in (60,120,240):
    for _ in range(3): tests.append((random.randrange(10**15,10**16),Y))
    # adversarios: n+1 divisible por todos los primos de (yY/2, Y]; y n = M_K - 1 (APSSV)
    P=1
    for p in PR:
        if Y//8<p<=Y: P*=p
    tests.append((P-1,Y))
    M=1
    for p in PR:
        if p<=Y//4: M*=p**(int(math.log(Y//4)/math.log(p))+1)
    tests.append((M-1,Y))
for n,Y in tests:
    ok,e,l1,l3,b=check(n,Y,y,PR); allok&=ok
    print("Y=%d n~10^%d  ok=%s  media exacta=%.2f  nivel1=%.2f  paso3=%.2f  cota B=%.2f  2log n=%.2f"%(Y,len(str(n))-1,ok,e,l1,l3,b,2*math.log(n)))
print("TODAS LAS DESIGUALDADES:", "OK" if allok else "FALLO")
