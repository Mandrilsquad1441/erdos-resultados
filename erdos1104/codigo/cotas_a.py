# Metodo A (Python): cotas inferiores L(k) <= h_3(k) para k >= 7.
# h_3(k) = menor orden de un grafo sin triangulos con chi = k.  f(n) = max{k : h_3(k) <= n}.
# Todo grafo G sin triangulos con n vertices y chi(G) = k (k >= 4) cumple (no hace falta criticidad):
#   (R) n - alpha(G) >= h_3(k-1)    [quitar un independiente maximo baja chi como mucho en 1]
#       y alpha(G) >= a(n) := max{t : R(3,t) <= n}   [G no tiene triangulos]
#   (D) n - 1 - Delta(G) >= h_3(k-1) y Delta(G) >= D(k) = max(k, ceil(3(k-2)/2))  [Brooks, Kostochka]
# L(k) = menor n que cumple (R) y (D) con las cotas conocidas.  Uso: python3 cotas_a.py [base6] [kmax] [fuentes]
import sys
base6 = int(sys.argv[1]) if len(sys.argv) > 1 else 33      # cota inferior usada para h_3(6): 32 o 33
kmax = int(sys.argv[2]) if len(sys.argv) > 2 else 12
src = sys.argv[3] if len(sys.argv) > 3 else 'ds1'          # 'ds1' = tabla DS1.18; 'rev' = solo publicadas revisadas + recursion; 'gr13' = sin Angeltveit
# cotas superiores de R(3,t)
exact = {1: 1, 2: 3, 3: 6, 4: 9, 5: 14, 6: 18, 7: 23, 8: 28, 9: 36}
ds1 = {10: 41, 11: 50, 12: 59, 13: 68, 14: 77, 15: 87, 16: 97, 17: 109, 18: 120,
       19: 132, 20: 145, 21: 157, 22: 171, 23: 185}
rev = {10: 41, 11: 50, 13: 68, 14: 77, 15: 87, 16: 98}        # Angeltveit 2025; Goedgebeur-Radziszowski 2013
R = dict(exact)
gr13 = {10: 42, 11: 50, 13: 68, 14: 77, 15: 87, 16: 98}       # solo Goedgebeur-Radziszowski 2013 (sin Angeltveit)
tab = {'ds1': ds1, 'rev': rev, 'gr13': gr13}[src]
for t in range(10, 400):
    rec = R[t - 1] + t                                        # R(3,t) <= R(3,t-1) + R(2,t)
    if R[t - 1] % 2 == 0 and t % 2 == 0 and t - 1 in exact:   # -1 solo si ambos valores son exactos y pares
        rec -= 1
    R[t] = min(rec, tab.get(t, rec))
def a(n):                                                     # alpha minima garantizada en n vertices
    return max(t for t in R if R[t] <= n)
def D(k):
    return max(k, -(-3 * (k - 2) // 2))
L = {6: base6}
why = {}
for k in range(7, kmax + 1):
    n = 1
    while True:
        okR = n - a(n) >= L[k - 1]
        okD = n - 1 - D(k) >= L[k - 1]
        if okR and okD:
            break
        n += 1
    L[k] = n
    nR = next(m for m in range(1, 10 ** 6) if m - a(m) >= L[k - 1])
    nD = L[k - 1] + 1 + D(k)
    why[k] = (nR, nD)
print('base h_3(6) >=', base6, ' fuentes R(3,t):', src)
for k in range(7, kmax + 1):
    print('k=%d  h_3(k) >= %d   [solo (R): %d, solo (D): %d]  => f(n) <= %d para n <= %d'
          % (k, L[k], why[k][0], why[k][1], k - 1, L[k] - 1))
