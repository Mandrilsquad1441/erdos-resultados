# Comprueba por definición que A ⊆ [1, N] tiene a lo sumo un entero con dos o más
# representaciones n = a + b, a <= b en A (se cuentan las diagonales a = b).
import sys
from collections import Counter
def check(N, A):
    A = sorted(A)
    assert len(set(A)) == len(A) and A[0] >= 1 and A[-1] <= N
    c = Counter(A[i] + A[j] for i in range(len(A)) for j in range(i, len(A)))
    rep = {s: v for s, v in c.items() if v > 1}
    return len(A), rep
if __name__ == "__main__":
    N = int(sys.argv[1]); A = [int(x) for x in sys.argv[2:]]
    n, rep = check(N, A)
    print("|A| =", n, " sumas repetidas:", rep, " ->", "VALIDO" if len(rep) <= 1 else "NO VALIDO")
    # control negativo: mover un elemento rompe la condición
    B = sorted(A); B[1] += 1
    if B[1] not in A[2:]:
        n2, rep2 = check(N, B)
        print("control (segundo elemento +1): sumas repetidas =", len(rep2), "->", "VALIDO" if len(rep2) <= 1 else "NO VALIDO")
