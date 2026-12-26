"""Tercer programa (Python, fuerza bruta directa) para el rango pequeno:
lista los primos p <= X con p - k! compuesto para todo k con k! < p
(convencion estricta y OEIS) y la compara con el b-file de OEIS A064152.
Uso: python3 -I control_python.py X [b064152.txt [testigos.jsonl]]
Con el tercer argumento comprueba tambien que los testigos p_m <= X del
resultado 2 estan en la lista estricta."""
import sys
from math import factorial
X = int(sys.argv[1])
s = bytearray([1]) * (X + 1); s[0] = s[1] = 0
for i in range(2, int(X ** 0.5) + 1):
    if s[i]: s[i*i::i] = bytearray(len(range(i*i, X + 1, i)))
F = [factorial(k) for k in range(1, 20)]
estricta, oeis = [], []
for p in range(2, X + 1):
    if not s[p]: continue
    difs = [p - f for f in F if f < p]
    if all(not s[d] for d in difs):          # ninguno primo
        oeis.append(p)
        if all(d > 1 for d in difs): estricta.append(p)
print('X =', X, ' estricta:', len(estricta), ' OEIS:', len(oeis))
print('primeros (estricta):', estricta[:12])
if len(sys.argv) > 2:
    b = [int(l.split()[1]) for l in open(sys.argv[2]) if l.strip() and not l.startswith('#')]
    n = min(len(b), len([x for x in oeis if x <= b[-1]]))
    print('b-file:', len(b), 'terminos; ultimo', b[-1], '; coinciden los', n, 'primeros:', b[:n] == oeis[:n])
if len(sys.argv) > 3:
    import json
    est = set(estricta)
    for l in open(sys.argv[3]):
        w = json.loads(l)
        if w.get('fallo'): continue
        p = w['c'] * factorial(w['m'] - w['j']) + 1
        if p <= X: print('testigo m =', w['m'], 'p =', p, 'en la lista estricta:', p in est)
