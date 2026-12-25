#!/usr/bin/env python3
# Verificador literal (Erdos #1100 iii, forma de pesos). Solo biblioteca estandar, enteros exactos.
# Entrada: lineas "k valor : w_1 ... w_k". Para cada una: construye las 2^k sumas de subconjuntos,
# comprueba que son todas distintas, las ordena y cuenta los pares consecutivos de soportes disjuntos.
import sys
def cuenta(w):
    k = len(w)
    assert all(isinstance(x, int) and x > 0 for x in w)
    sumas = []
    for mask in range(1 << k):
        s = 0
        for i in range(k):
            if (mask >> i) & 1:
                s += w[i]
        sumas.append((s, mask))
    sumas.sort()
    for i in range(len(sumas) - 1):
        if sumas[i][0] == sumas[i + 1][0]:
            return None
    return sum(1 for i in range(len(sumas) - 1) if sumas[i][1] & sumas[i + 1][1] == 0)
def tau_perp(n):  # definicion literal sobre divisores, para controles
    from math import gcd
    d = [x for x in range(1, n + 1) if n % x == 0]
    return sum(1 for i in range(len(d) - 1) if gcd(d[i], d[i + 1]) == 1)
if __name__ == "__main__":
    # controles: valores conocidos tau(30)=4, tau(210)=7, tau(14630)=13
    assert tau_perp(30) == 4 and tau_perp(210) == 7 and tau_perp(14630) == 13
    assert cuenta([1, 2, 4]) == 3 and cuenta([2, 3, 4]) == 4
    assert cuenta([1, 1, 3]) is None  # empate => rechazado
    ok = True
    for line in open(sys.argv[1]):
        line = line.strip()
        if not line or line.startswith("#"): continue
        head, ws = line.split(":")
        k, val = map(int, head.split()); w = [int(x) for x in ws.split()]
        c = cuenta(w)
        good = (len(w) == k and c == val)
        ok &= good
        print(f"k={k} declarado={val} contado={c} max_peso={max(w)} {'OK' if good else 'FALLO'}")
    print("PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
