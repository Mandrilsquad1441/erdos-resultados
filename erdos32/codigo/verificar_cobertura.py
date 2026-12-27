# Comprueba que el conjunto A de 16 desplazamientos cubre [2, N]: todo n con 2 <= n <= N es p + a con p primo y a en A.
# Uso: python3 verificar_cobertura.py [N]   (por defecto N = 1265). Escribe un testigo (n, a, p) por línea en testigos.txt.
import sys
A = [0, 1, 2, 3, 4, 6, 25, 31, 45, 47, 50, 123, 166, 218, 239, 388]
N = int(sys.argv[1]) if len(sys.argv) > 1 else 1265
LIM = N + 200
es_primo = [True] * (LIM + 1); es_primo[0] = es_primo[1] = False
for i in range(2, int(LIM ** 0.5) + 1):
    if es_primo[i]:
        for j in range(i * i, LIM + 1, i): es_primo[j] = False
def testigo(n):
    for a in A:
        if n - a >= 2 and es_primo[n - a]: return a
    return None
assert len(set(A)) == 16
fallos = [n for n in range(2, LIM + 1) if testigo(n) is None]
print("A tiene", len(set(A)), "desplazamientos; primer n sin cubrir:", fallos[0])
print("cubre [2,%d]:" % N, all(testigo(n) is not None for n in range(2, N + 1)))
with open("testigos.txt", "w") as f:
    for n in range(2, N + 1):
        a = testigo(n); f.write("%d %d %d\n" % (n, a, n - a))
n = fallos[0]
print("n = %d: n - a para cada a:" % n, [(a, n - a) for a in A])
for a in A:
    B = [b for b in A if b != a]
    m = next(k for k in range(2, LIM + 1) if not any(k - b >= 2 and es_primo[k - b] for b in B))
    print("  sin a = %d, el primer fallo es %d" % (a, m))
