#!/usr/bin/env python3
# Lee una lista (un entero por linea, creciente) por stdin; imprime SHA-256 del flujo,
# numero de terminos, ultimo termino y A(10^e) = #{1<=n<=10^e} para cada e.
import sys, hashlib
h = hashlib.sha256(); cnt = {}; last = None; tot = 0; prev = -1
for line in sys.stdin.buffer:
    h.update(line); s = line[:-1]; L = len(s); tot += 1
    if s == b'0': e = -1
    elif s == b'1' + b'0'*(L-1): e = L-1
    else: e = L
    cnt[e] = cnt.get(e, 0) + 1; last = s
    if L < 19:
        v = int(s); assert v > prev; prev = v
print('sha256', h.hexdigest()); print('terminos_incl_0', tot); print('ultimo', last.decode())
c = 0; emax = max(cnt)
for e in range(0, emax+1):
    c += cnt.get(e, 0); print('A(10^%d) = %d' % (e, c))
