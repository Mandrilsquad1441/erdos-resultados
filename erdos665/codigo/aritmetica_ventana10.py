#!/usr/bin/env python3
# Erdos #665. Repasa la aritmetica del Teorema C: no hay PBD propio con todos los bloques >= 10 para 92 <= n <= 109
# (salvo los dos casos que se remiten al teorema de Lam-Thiel-Swiercz: n = 100 y n = 101). No busca disenos.
# Tipos de punto: n-1 = 9 r + e, con e = suma de (|C|-10) sobre los bloques por el punto, 0 <= e <= r (K-10).
from math import comb
for n in range(92,110):
    Kmax=(n-1)//9                       # Lema 1: 9 K <= n-1
    print('n=%d: K <= %d'%(n,Kmax),end='; ')
    if Kmax==10:
        print('todos los bloques de 10 puntos: 9 | n-1 ?',(n-1)%9==0); assert (n-1)%9!=0; continue
    casos=[]
    if (n-1)%9==0:
        r=(n-1)//9; b=n*r/10
        casos.append('K=10: r=%d, b=%s%s'%(r,b,' (entero: plano afin de orden 10, Lam)' if b==int(b) else ' (no entero)'))
    for K in range(11,Kmax+1):
        tipos=[(r,n-1-9*r) for r in range(10,n) if 0<=n-1-9*r<=r*(K-10) and (r>=K or True)]
        tipos=[(r,e) for (r,e) in tipos if r>=10]
        casos.append('K=%d: tipos (r,e)=%s'%(K,tipos))
        if K==11 and len(tipos)==1:
            r,e=tipos[0]; casos.append('  cada punto en e=%d bloques de 11: 11 | e*n=%d ? %s'%(e,e*n,(e*n)%11==0)); assert (e*n)%11!=0
    if n==109:
        casos.append('  K=12: fuera de B todo punto es (12,0); 9 | n-12=%d ? %s'%(n-12,(n-12)%9==0))
        casos.append('  K=11: 45 b10 + 55 b11 = C(109,2) = %d; 5 | ? %s'%(comb(109,2),comb(109,2)%5==0)); assert comb(109,2)%5!=0 and (n-12)%9!=0
    if n==101: casos.append('  K=11: sin punto (10,10) cada punto esta en un unico bloque de 11: 11 | 101 ? %s; con punto (10,10): TD(10,10)'%(101%11==0))
    if n==100: casos.append('  K=11: los puntos de B serian (10,9), todos en los mismos 9 bloques de 11: imposible')
    print(); [print('   ',c) for c in casos]
print('aritmetica del Teorema C: OK')
