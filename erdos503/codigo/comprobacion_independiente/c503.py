# Comprobación independiente (Claude Opus 5.5, otra instancia) de las deducciones de #503 para 24 <= d <= 45.
# Usa solo aritmética entera/racional. Ingredientes citados: LRS, cota relativa (Yi lema 8.4),
# Lee-Yu teorema 1.2 (recalculado desde A = B_d + 3 - delta y la regla 4 | A), Bu et al. teorema 1.1, Yi corolario 1.5.
from fractions import Fraction as F
from math import comb
def m_es_B(n):            # M(n) = binom(n+1,2) salvo n = (2j+1)^2 - 3 (Glazyrin-Yu; Musin para 23<n<40)
    return all((2*j+1)**2 - 3 != n for j in range(30))
def cota_lee_yu(d):        # d impar, ab = 2 (mod 4)
    B = comb(d+1, 2); q = comb(d-1, 2); delta = q % 2; A = B + 3 - delta
    return A if A % 4 == 0 else A - 1
for d in range(24, 46):
    B = comb(d+1, 2); N = B + 2
    assert m_es_B(d) and m_es_B(d-1)
    ks = []
    for k in range(2, 100):
        if (2*k-1)**2 > 2*d: break                                  # LRS: (2k-1)^2 <= 2d
        if F((2*k-1)**2) * (N-1-d) <= (d+1) * (N-1): ks.append(k)   # cota relativa con N = B_d + 2
    if d % 2 == 1 and set(ks) <= {2, 3}:
        g = max(cota_lee_yu(d), B)       # razón 1:2 <= B_d (Bu); razón 2:3 <= cota de Lee-Yu
        estado = f"iso = {B+1}" if g <= B + 1 else f"{B+1} <= iso <= {g}"
    else:
        estado = f"sin cota nueva (k posibles: {ks})"
    print(d, "B_d+1 =", B+1, "| k posibles con N=B_d+2:", ks, "|", estado)
