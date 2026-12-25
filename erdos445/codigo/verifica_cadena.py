#!/usr/bin/env python3
"""verifica_cadena.py (Erdos #445): comprueba certificados de cadena escritos por `cadena445 ... 1`.
Cada linea:  p=<p> W=<W> k=<k>: s0,e0 s1,e1 ...
Comprueba, solo con enteros de Python:
  * p es primo (division por tentativa) y  W + 1 <= floor(p^(161/200))  (es decir (W+1)^200 <= p^161);
  * 1 <= s_i <= e_i <= p-1,  s_i*e_i = 1 (mod p),  s_0 = e_0 = 1,  s_k = e_k = p-1,  s_i < s_{i+1};
  * e_{i+1} <= s_i + W  (condicion de cadena), y W >= 2.
Por el lema de la cadena, todo bloque de W enteros consecutivos contiene a, b con ab = 1 (mod p).
Uso: python3 -I verifica_cadena.py fichero [c_num c_den]"""
import sys
def primo(p):
    if p < 2: return False
    i = 2
    while i * i <= p:
        if p % i == 0: return False
        i += 1
    return True
num, den = (int(sys.argv[2]), int(sys.argv[3])) if len(sys.argv) > 3 else (161, 200)
n = 0
for linea in open(sys.argv[1]):
    if not linea.startswith("p="): continue
    cab, resto = linea.split(":")
    p, W, k = (int(t.split("=")[1]) for t in cab.split())
    pares = [tuple(map(int, t.split(","))) for t in resto.split()]
    assert len(pares) == k and primo(p) and W >= 2
    assert (W + 1) ** den <= p ** num, ("W demasiado grande", p)
    assert pares[0] == (1, 1) and pares[-1] == (p - 1, p - 1)
    for i, (s, e) in enumerate(pares):
        assert 1 <= s <= e <= p - 1 and s * e % p == 1, (p, s, e)
        if i:
            assert s > pares[i - 1][0] and e <= pares[i - 1][0] + W, (p, i)
    n += 1
print("certificados de cadena correctos:", n)
