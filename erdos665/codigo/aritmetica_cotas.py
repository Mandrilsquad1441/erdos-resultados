#!/usr/bin/env python3
# Erdos #665. Programa 4: repasa la aritmetica de la prueba del teorema A (no existe PBD propio con todos los
# bloques >= 6 para 32 <= n <= 41). No es una busqueda de disenos: solo enumera los tipos locales (r,a) y las
# congruencias que usa la prueba escrita.   Uso: python3 -I aritmetica_cotas.py
from math import comb
for n in range(32,42):
    print('n=%d'%n)
    # (i) todos los bloques de tamano 6
    if (n-1)%5==0:
        r=(n-1)//5; b=n*r/6
        print('  todos 6: r=%d, b=n*r/6=%s %s'%(r,b,'(entero: 2-(%d,6,1), plano afin de orden 6 -> Tarry)'%n if n*r%6==0 else '(no entero: imposible)'))
    else: print('  todos 6: 5 no divide a n-1: imposible')
    # (ii) bloque maximo K>=7: hace falta n-1 >= 5K
    Ks=[K for K in range(7,42) if 5*K<=n-1]
    print('  K>=7 posibles (5K<=n-1):',Ks)
    if 8 in Ks:
        print('  K=8: r_x=8 y n-1=40 para x fuera de B -> n=41; puntos fuera de B: %d, divisible por 5: %s'%(n-8,(n-8)%5==0))
    if 7 in Ks:
        tipos=[(r,n-1-5*r) for r in range(6,n) if 0<=n-1-5*r<=r]
        print('  K=7: tipos (r,a) con n-1=5r+a, r>=6, 0<=a<=r:',tipos)
        print('        C(n,2)=%d, mod 3 = %d (15*b6+21*t es multiplo de 3)'%(comb(n,2),comb(n,2)%3))
        if len(tipos)==1:
            r,a=tipos[0]; print('        tipo unico: 7t = n*a = %d, mod 7 = %d'%(n*a,(n*a)%7))
