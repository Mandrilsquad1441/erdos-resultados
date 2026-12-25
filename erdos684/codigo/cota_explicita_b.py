#!/usr/bin/env python3
"""Programa independiente de cota_explicita.c (misma cantidad B, otro camino).
theta_t se calcula como suma de log p sobre la UNION de intervalos enteros
  p in (lo/j, Y/(j+t-1)],  j >= 2     (equivale a c'_p >= t),
con sumas prefijas de log p; y sum_i (theta_t - i*lam)_+ se suma termino a termino.
Uso: python3 -I cota_explicita_b.py lambda C y_num y_den"""
import sys, math
lam=float(sys.argv[1]); C=float(sys.argv[2]); yn=int(sys.argv[3]); yd=int(sys.argv[4])
Y=math.floor(C*lam*lam); H=math.ceil(3*Y/lam); yY=(Y*yn)//yd; N=Y-yY; lo=yY+H
sv=bytearray([1])*(Y+1); sv[0]=sv[1]=0
for i in range(2,math.isqrt(Y)+1):
    if sv[i]: sv[i*i::i]=bytearray(len(range(i*i,Y+1,i)))
pre=[0.0]*(Y+1); acc=0.0
for m in range(1,Y+1):
    if sv[m]: acc+=math.log(m)
    pre[m]=acc
def theta_t(t):
    ivs=[]
    j=2
    while True:
        a=lo//j; b=Y//(j+t-1)       # primos p con a < p <= b
        if b<1: break
        if lo*(j+t)<=Y*j:            # desde este j los intervalos se encadenan: union (0,b]
            ivs.append((0,b)); break
        if a<b: ivs.append((a,b))
        j+=1
    ivs.sort(); tot=0.0; ca,cb=ivs[0] if ivs else (0,0)
    for a,b in ivs[1:]:
        if a<=cb: cb=max(cb,b)
        else: tot+=pre[cb]-pre[ca]; ca,cb=a,b
    if ivs: tot+=pre[cb]-pre[ca]
    return tot
B=0.0; t=1
while True:
    th=theta_t(t)
    if th<lam: break
    i=1
    while i<=H and th-i*lam>0:
        B+=th-i*lam; i+=1
    t+=1
B/=N
print("lambda=%.1f C=%.3f y=%d/%d Y=%d H=%d |K|=%d  B=%.4f  2*lambda=%.1f  B/(2lambda)=%.5f %s"%(lam,C,yn,yd,Y,H,N,B,2*lam,B/(2*lam),"CERTIFICA" if B>2*lam else "no basta"))
