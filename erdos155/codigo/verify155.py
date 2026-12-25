#!/usr/bin/env python3
"""verify155.py -- comprobaciones de la entrega sobre Erdos #155 (solo biblioteca estandar).
Uso: python3 -I verify155.py            (comprobaciones)
     python3 -I verify155.py --self-test (controles negativos: deben fallar)
"""
import sys

# Ejemplos optimos publicados por J. B. Shearer (pagina "Optimal difference triangle
# sets"; M(2,9) tambien en Shearer, EJC 6 (1999) R31, tabla 2).  M(2,8)=94: 2 ejemplos
# distintos; M(2,9)=121: 1 ejemplo; M(2,7)=70: 1 ejemplo.
SHEARER = {
    7: [((0, 6, 11, 18, 28, 37, 62, 70), (0, 1, 4, 24, 40, 54, 67, 69))],
    8: [((0, 10, 15, 29, 45, 51, 77, 85, 94), (0, 1, 3, 24, 28, 61, 74, 81, 92)),
        ((0, 14, 16, 22, 34, 43, 62, 79, 94), (0, 4, 7, 37, 42, 68, 81, 91, 92))],
    9: [((0, 4, 13, 45, 46, 69, 94, 109, 116, 121), (0, 3, 19, 21, 29, 57, 87, 101, 107, 118))],
}
M2 = {7: 70, 8: 94, 9: 121}          # valores exactos de M(2,J) (Shearer)
# cotas inferiores LP de Shearer (EJC 6 (1999) R31, tabla 1, columna I=2), J=10..20
M2_LB = {10: 132, 11: 161, 12: 194, 13: 229, 14: 268, 15: 311, 16: 356, 17: 405,
         18: 457, 19: 512, 20: 571}
# umbrales ordenados publicados (itsfinidi D<=7; rolottr/Martini D=8)
L2ORD = {1: 1, 2: 3, 3: 8, 4: 14, 5: 24, 6: 37, 7: 53, 8: 73}
OGR = [0, 0, 1, 3, 6, 11, 17, 25, 34, 44, 55, 72, 85, 106, 127, 151, 177, 199]

def diffs(r):
    return [b - a for i, a in enumerate(r) for b in r[i + 1:]]

def is_dts(rulers):
    d = [x for r in rulers for x in diffs(r)]
    return all(x > 0 for x in d) and len(d) == len(set(d))

def mirror(r):
    L = max(r)
    return tuple(sorted(L - x for x in r))

def placements(P, Q, S):
    """Todos los pares ordenados (B,C) con B,C en [0,S], b_1=0, b_i<=c_i,
    obtenidos de {P,Q} por reflexion de cada regla, intercambio y traslacion."""
    out = set()
    for B0, C0 in ((P, Q), (Q, P)):
        for B in {B0, mirror(B0)}:
            for C in {C0, mirror(C0)}:
                if max(B) > S:
                    continue
                tmin = max(0, max(b - c for b, c in zip(B, C)))
                for t in range(tmin, S - max(C) + 1):
                    out.add((B, tuple(c + t for c in C)))
    return sorted(out)

def span(B, C):
    return max(max(B), max(C)) - min(min(B), min(C))

def ordered_ok(B, C):
    return all(b <= c for b, c in zip(B, C)) and is_dts([B, C])

def windows_ok(B, C, L2):
    """c_j - b_i + 1 >= L2(j-i+1) para i<=j, (i,j) != (1,D), cuando L2(j-i+1) es conocido."""
    D = len(B)
    for i in range(D):
        for j in range(i, D):
            if (i, j) == (0, D - 1):
                continue
            d = j - i + 1
            if d in L2 and C[j] - B[i] + 1 < L2[d]:
                return False
    return True

def F_small(k):
    """F(k) = max r con OGR(r) <= k-1 (para k <= 178)."""
    return max(r for r in range(1, len(OGR)) if OGR[r] <= k - 1)

def main():
    ok = True
    def check(cond, msg):
        nonlocal ok
        print(("OK   " if cond else "FAIL ") + msg)
        ok = ok and cond
    # 1. los ejemplos de Shearer son conjuntos de triangulos de diferencias
    for J, exs in SHEARER.items():
        for P, Q in exs:
            check(len(P) == J + 1 and len(Q) == J + 1 and is_dts([P, Q])
                  and max(max(P), max(Q)) == M2[J],
                  f"(2,{J}) ejemplo de Shearer: DTS de alcance {M2[J]}")
    # 2. D = 9: pares ordenados de amplitud <= 94
    pl9 = [x for P, Q in SHEARER[8] for x in placements(P, Q, 94)]
    check(len(pl9) == 2 and all(span(B, C) == 94 and ordered_ok(B, C) for B, C in pl9),
          "D=9: exactamente 2 pares ordenados de amplitud <= 94, ambos de amplitud 94")
    for B, C in pl9:
        print("     B =", B, " C =", C)
    check(all(windows_ok(B, C, L2ORD) for B, C in pl9),
          "D=9: ambos cumplen las restricciones de ventana con L2ord(1..8)")
    ex2 = [x for x in placements(SHEARER[8][1][0], SHEARER[8][1][1], 120)]
    check(min(span(B, C) for B, C in ex2) == 102,
          "D=9: el segundo ejemplo de Shearer solo se ordena con amplitud >= 102")
    # 3. D = 10: el unico ejemplo optimo no se ordena con amplitud <= 126
    pl10 = placements(SHEARER[9][0][0], SHEARER[9][0][1], 130)
    m10 = min(span(B, C) for B, C in pl10)
    check(m10 == 127, f"D=10: amplitud ordenada minima del unico (2,9)-DTS optimo = {m10} (esperado 127)")
    best = [x for x in pl10 if span(*x) == 127]
    for B, C in best:
        print("     B =", B, " C =", C, " ventanas:", windows_ok(B, C, {**L2ORD, 9: 95}))
    # 4. control: testigo publicado de rolottr para D=8 (amplitud 72)
    B8 = (0, 1, 3, 22, 35, 60, 65, 71); C8 = (5, 14, 21, 31, 45, 60, 68, 72)
    check(ordered_ok(B8, C8) and span(B8, C8) == 72, "control: testigo D=8 de rolottr, ordenado, amplitud 72")
    pl8 = placements(SHEARER[7][0][0], SHEARER[7][0][1], 72)
    check(len(pl8) == 0, "control: el unico (2,7)-DTS optimo no se ordena con amplitud <= 72 (cf. L2ord(8)=73)")
    # 5. tabla de consecuencias
    print("\nCotas F(N+k)-F(N) <= J para todo k <= K y N >= k:")
    table = [(8, 94, "M(2,8)=94"), (9, 122, "M(2,9)=121, ejemplo unico")]
    table += [(J, v, f"M(2,{J})>={v} (LP)") for J, v in M2_LB.items()]
    for J, K, why in table:
        extra = f"  F(K)={F_small(K)}" if K <= 178 else ""
        print(f"  J={J:2d}  K={K:3d}   [{why}]{extra}")
    print("\nTODO CORRECTO" if ok else "\nHAY FALLOS")
    return 0 if ok else 1

def self_test():
    """Controles negativos: cada uno debe ser rechazado."""
    bad = 0
    P, Q = SHEARER[8][0]
    Pb = (P[0], P[1] + 1) + P[2:]                    # marca alterada
    if is_dts([Pb, Q]): bad += 1; print("FALLO: DTS alterado aceptado")
    if ordered_ok((0, 5, 9), (1, 3, 12)): bad += 1; print("FALLO: b_2 > c_2 aceptado")
    if len([x for x in placements(P, Q, 93)]) != 0: bad += 1; print("FALLO: amplitud 93")
    if windows_ok((0, 1, 3), (0, 1, 10), {2: 3}): bad += 1; print("FALLO: ventana violada aceptada")
    print("self-test:", "4/4 controles rechazados correctamente" if bad == 0 else f"{bad} fallos")
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(self_test() if "--self-test" in sys.argv else main())
