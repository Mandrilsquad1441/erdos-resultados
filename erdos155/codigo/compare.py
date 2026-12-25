#!/usr/bin/env python3
"""compare.py A.txt B.txt S -- cruza las salidas de los dos programas.
A.txt: salida de dts_enum D S' (S' >= S): todas las parejas de reglas con alcance <= S'.
B.txt: salida de ord_sweep D S: todos los pares ordenados con b_1 = 0 y c_D = S.
De A se generan todos los pares ordenados con b_1 = 0, c_D = S (reflejando cada regla,
intercambiando papeles y trasladando C) y se comparan los conjuntos."""
import sys

def mirror(r):
    L = max(r); return tuple(sorted(L - x for x in r))

def from_A(path, S):
    out = set()
    for line in open(path):
        if not line.startswith("PAIR"):
            continue
        f = dict(t.split("=") for t in line.split()[1:])
        P = tuple(map(int, f["P"].split(","))); Q = tuple(map(int, f["Q"].split(",")))
        for B0, C0 in ((P, Q), (Q, P)):
            for B in {B0, mirror(B0)}:
                for C in {C0, mirror(C0)}:
                    if max(B) > S: continue
                    t = S - max(C)                  # c_D = S
                    Ct = tuple(c + t for c in C)
                    if all(b <= c for b, c in zip(B, Ct)):
                        out.add((B, Ct))
    return out

def from_B(path):
    out = set(); total = None
    for line in open(path):
        if line.startswith("SOL"):
            f = dict(t.split("=") for t in line.split()[1:])
            out.add((tuple(map(int, f["B"].split(","))), tuple(map(int, f["C"].split(",")))))
        elif line.startswith("RESULT"):
            total = int(line.split("solutions=")[1].split()[0])
    return out, total

if __name__ == "__main__":
    a = from_A(sys.argv[1], int(sys.argv[2 + 1]))
    b, tot = from_B(sys.argv[2])
    same = (a == b and tot == len(b))
    print(f"S={sys.argv[3]}  A:{len(a)}  B:{len(b)} (RESULT {tot})  {'COINCIDEN' if same else 'DIFIEREN'}")
    sys.exit(0 if same else 1)
