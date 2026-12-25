#!/usr/bin/env python3
# Verificador independiente (aritmetica entera exacta, sin tablas de primos ni hashes).
# Entrada: fichero con lineas "r d  a1 b1  a2 b2 ...": r intervalos cerrados [a_i,b_i].
# Comprueba: exactamente r intervalos, 1<=a_1, a_i<=b_i, b_i<a_{i+1} (disjuntos y ordenados),
# longitud b_i-a_i+1 >= d, y que el producto de todos los enteros es un cuadrado perfecto (math.isqrt).
# Control negativo: al multiplicar por un primo mayor que todos los factores deja de ser cuadrado.
import sys, math
def check(r,d,iv):
    assert len(iv)==r, "numero de intervalos"
    prev=0; prod=1
    for a,b in iv:
        assert a>=1 and a<=b and a>prev, ("orden/disjuntos",a,b,prev)
        assert b-a+1>=d, ("longitud",a,b)
        for m in range(a,b+1): prod*=m
        prev=b
    s=math.isqrt(prod)
    assert s*s==prod, "no es cuadrado"
    q=prev+1
    while any(q%t==0 for t in range(2,int(q**0.5)+1)): q+=1
    t=math.isqrt(prod*q); assert t*t!=prod*q
    return s
ok=0
for line in open(sys.argv[1]):
    line=line.split('#')[0].split()
    if not line: continue
    v=list(map(int,line)); r,d=v[0],v[1]; iv=[(v[i],v[i+1]) for i in range(2,len(v),2)]
    s=check(r,d,iv); ok+=1
    print("OK r=%d d=%d  min_long=%d  max=%d  raiz tiene %d digitos"%(r,d,min(b-a+1 for a,b in iv),iv[-1][1],len(str(s))))
print("certificados verificados:",ok)
