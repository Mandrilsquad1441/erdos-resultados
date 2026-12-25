# cotas.py -- comprobación literal (math.gcd) de los conjuntos citados en el texto.
from math import gcd
def Q(A): return {a//gcd(a,b) for a in A for b in A}
S = {
 "Balsa, 14 elementos (h(14) <= 11)": [18,24,27,36,48,54,72,81,96,108,144,162,216,288],
 "extremal 13 (2 primos)": [8,12,16,18,24,27,36,48,54,72,81,108,162],
 "extremal 13 (3 primos)": [6,10,12,15,18,20,30,45,50,60,75,90,150],
}
for k,A in S.items():
    assert len(set(A)) == len(A)
    print(k, "| n =", len(A), "| |Q| =", len(Q(A)), "|", sorted(Q(A)))
# controles negativos (conjuntos de 14 elementos con 14 cocientes)
print("control {1..14}:", len(Q(range(1,15))), "| potencias de 2:", len(Q([2**i for i in range(14)])))
