# Erdős #1104: $f(42)=6$, $h_3(7)\ge 43$ y $h_3(8)\ge 54$ con un lema de Ramsey de una línea

**Tipo:** resultado parcial (valores exactos nuevos de $f(n)$ y cotas inferiores nuevas para el menor grafo sin triángulos de número cromático 7 y 8). **No** toca la asintótica $f(n)\asymp\sqrt{n/\log n}$. Mejora $n_4(7)\ge41$ y $n_4(8)\ge51$ de Exoo–Goedgebeur (2019).

## 1. Enunciado y notación

$f(n)$ es el máximo de $\chi(G)$ sobre los grafos $G$ sin triángulos con $n$ vértices. $h_3(k)$ es el menor orden de un grafo sin triángulos con $\chi=k$ (OEIS A292528; en Exoo–Goedgebeur se llama $n_4(k)$; es también el objeto de #1013). $R(3,t)$ es el número de Ramsey y $a(n)=\max\{t: R(3,t)\le n\}$, calculado con cotas superiores publicadas de $R(3,t)$, de modo que todo grafo sin triángulos con $n$ vértices cumple $\alpha(G)\ge a(n)$.

**Lema 0 (a).** $f(n)\ge k \iff h_3(k)\le n$. *Prueba.* Si $\chi(G)\ge k$, borrando vértices uno a uno ($\chi$ baja como mucho 1 cada vez) se llega a un subgrafo inducido con $\chi=k$ y como mucho $n$ vértices. Al revés, se añaden vértices aislados. $\square$

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Goedgebeur** (arXiv:1707.07581, JGT 93, 2020): $32\le h_3(6)\le40$ (cálculo), con un grafo explícito de 40 vértices. Su Claim 8: un $(6,32)$-grafo tendría $\Delta=6$.
- **Exoo–Goedgebeur** (arXiv:1805.06713, DMTCS 21:3, 2019), tabla 1: $41\le n_4(7)\le77$ y $51\le n_4(8)\le155$. Las cotas inferiores para $k\ge7$ salen de su lema 1, $n_4(k)\ge n_4(k-1)+\max(k,\lceil 3(k-2)/2\rceil)+1$ (Brooks y Kostochka). La tabla no da cotas para $k\ge9$. No usan ningún argumento de Ramsey.
- **Informe del sitio para #1013** (/report/1013, 29-07-2026): deduce $h_3(6)\ge33$ del Claim 8 de Goedgebeur y de un teorema de Abrishami–Erfanian (Discrete Math. 346 (2023) 113609) sobre la cota de Reed. Su tabla llega a $k=6$ y sigue usando $h_3(7)\ge41$. **No leí** el artículo de Abrishami–Erfanian (es de acceso cerrado y zbMATH no muestra la reseña). Cito $h_3(6)\ge33$ tal como lo da el informe.
- **Informe del sitio para #1104** (/report/1104, 27-07-2026): $f(n)$ exacto hasta $n=31$ (literatura) y recálculo propio hasta $n=18$. Con el informe de #1013 se tiene además $f(32)=5$. Por $h_3(6)\le40$ y $n_4(7)\ge41$, **$f(40)=6$ ya se sabía**.
- **Cotas de Ramsey usadas:** $R(3,10)\le42$, $R(3,11)\le50$, $R(3,13)\le68$, $R(3,14)\le77$, $R(3,15)\le87$, $R(3,16)\le98$ (Goedgebeur–Radziszowski, arXiv:1210.5826, EJC 20(1), 2013); $R(3,10)\le41$ (Angeltveit, arXiv:2401.00392, EJC 32(4) P4.30, 2025); los valores exactos $R(3,t)$ para $t\le9$ y la tabla de la revisión 18 (abril de 2026) del survey DS1 de Radziszowski. Todas son cálculos por ordenador publicados.
- **Lo que no encontré:** ninguna cota $h_3(7)\ge42$ ni $\ge43$, ninguna mejora de $n_4(8)\ge51$ ni ningún valor de $f(42)$. Quitar un conjunto independiente máximo es una técnica estándar (la usa, por ejemplo, arXiv:2612.32022 para un número de Folkman de vértices). Lo que no encontré es su combinación con las cotas de $R(3,t)$ para acotar $h_3(7)$ y $h_3(8)$. Busqué en el sitio (#1104: 0 envíos; #1013: solo n2vb8b, de jartox11, que no trata $h_3(7)$; #1175), en los datos de MathMining (nada sobre #1104), en el repositorio `pw/erdosproblemaday-verification` (no hay carpetas 1104 ni 1013), en plasma-ai/erdos (E1104 y E1013 abiertos y sin reclamaciones), en OEIS A292528 (solo $32\le a(6)\le40$), en GitHub (repositorios, código e issues de teorth/erdosproblems: «h_3(7)», «n_4(7)», «triangle-free 7-chromatic», «A292528», «R(3,10)» con «chromatic»), en arXiv (búsquedas de vertex Folkman, triangle-free chromatic, R(3,10)) y en la web.
- **Observación honesta:** $h_3(7)\ge42$, y por tanto $f(41)=6$, **ya se deducía** de lo publicado: el lema 1 de Exoo–Goedgebeur con $h_3(6)\ge33$ da $33+8+1=42$. No lo encontré escrito, pero no lo reclamo como nuevo. Lo nuevo son las cotas $h_3(7)\ge43$ (o sea $f(42)=6$) y $h_3(8)\ge54$, y también $h_3(7)\ge42$, $h_3(8)\ge53$ sin Abrishami–Erfanian (teorema 2′). Los lemas 1 y 2 son observaciones elementales: no los reclamo como técnica nueva.

## 3. Resultados

**Lema 1 (a).** Sea $G$ sin triángulos con $n$ vértices y $\chi(G)=k$. Si $I$ es un conjunto independiente máximo, entonces $\chi(G-I)\ge k-1$, y por tanto
$$n-\alpha(G)\ge h_3(k-1).$$
Si además $n\ge R(3,t)$, entonces $n-t\ge h_3(k-1)$. En particular, $n-a(n)\ge h_3(k-1)$ (b, porque $a(n)$ usa cotas citadas de $R(3,t)$).

**Lema 2 (a).** Si $h_3(k)\ge R(3,t)$, entonces $h_3(k)\ge h_3(k-1)+t$.

**Teorema 1 (b).** $h_3(7)\ge h_3(6)+10$ y $h_3(8)\ge h_3(7)+11$. Usa $R(3,10)\le41$ con $n_4(7)\ge41$, y $R(3,11)\le50$ con $n_4(8)\ge51$.

**Teorema 2 (b).** Con $h_3(6)\ge33$ (informe de #1013):
$$h_3(7)\ge43,\qquad h_3(8)\ge54,\qquad\text{y por tanto}\qquad f(40)=f(41)=f(42)=6,\quad f(n)\le7\ \ (n\le53).$$
Para $h_3(7)\ge43$ basta $R(3,10)\le42$ (2013), así que **no depende de Angeltveit**. Tampoco usa Brooks ni Kostochka.

**Teorema 2′ (b), sin Abrishami–Erfanian.** Solo con $h_3(6)\ge32$ (Goedgebeur) y $R(3,10)\le41$ (Angeltveit): $h_3(7)\ge42$ y $h_3(8)\ge53$. Ya con los datos de 2013 ($R(3,10)\le42$, $R(3,11)\le50$) salía $h_3(8)\ge52>51$.

**Tabla (b, d).** Cotas inferiores de $h_3(k)$. Columna L1: el lema 1 de Exoo–Goedgebeur iterado. Columna R+L1: el mínimo $n$ que cumple a la vez el lema 1 de este envío y el lema 1 de Exoo–Goedgebeur. Las cotas de $R(3,t)$ son las de DS1 rev. 18. Solo las filas $k=7,8$ tienen una cota publicada con la que comparar.

| $k$ | publicado | L1 desde 32 | R+L1 desde 32 | L1 desde 33 | R+L1 desde 33 |
|---|---|---|---|---|---|
| 7 | 41 | 41 | **42** | 42 | **43** |
| 8 | 51 | 51 | **53** | 52 | **54** |
| 9 | — | 63 | 65 | 64 | 66 |
| 10 | — | 76 | 79 | 77 | 80 |
| 11 | — | 91 | 94 | 92 | 95 |
| 12 | — | 107 | 111 | 108 | 112 |
| 13 | — | 125 | 129 | 126 | 130 |
| 14 | — | 144 | 149 | 145 | 150 |

Para $k\ge12$ las cifras dependen de cotas de DS1 que no comprobé en sus fuentes, como $R(3,12)\le59$ y $R(3,16)\le97$. Con solo las cotas revisadas de 2013 y 2025 salen $111, 129, 148$ (desde 33) para $k=12,13,14$. Las tres variantes están en `datos/`.

## 4. Pruebas

*Lema 1.* Se colorea $G-I$ con $\chi(G-I)$ colores y se da a $I$ un color nuevo; así $k\le\chi(G-I)+1$. $G-I$ no tiene triángulos y tiene $n-\alpha(G)$ vértices, luego $n-\alpha(G)\ge h_3(k-1)$ por el lema 0. Como $G$ no tiene triángulos y $n\ge R(3,a(n))$, se tiene $\alpha(G)\ge a(n)$. No hace falta que $G$ sea crítico. $\square$

*Lema 2.* Se toma $G$ con $n=h_3(k)\ge R(3,t)$ vértices y $\chi=k$. Entonces $\alpha(G)\ge t$ y, por el lema 1, $n-t\ge n-\alpha(G)\ge h_3(k-1)$. $\square$

*Teorema 1.* Por la tabla 1 de Exoo–Goedgebeur, $h_3(7)\ge41\ge R(3,10)$ y $h_3(8)\ge51\ge R(3,11)$. Basta aplicar el lema 2 con $t=10$ y $t=11$. $\square$

*Teorema 2.* Por el lema 1, si $\chi(G)=7$ entonces $n-a(n)\ge h_3(6)\ge33$. Pero con $R(3,t)=1,3,6,9,14,18,23,28,36$ para $t\le9$ y $R(3,10)\le42$, el máximo de $n-a(n)$ para $n\le42$ es $32$: se alcanza en $n=41$ ($a=9$) y en $n=42$ ($a=10$), y antes es menor (por ejemplo $35-8=27$). Luego $h_3(7)\ge43$.

Para $k=8$: con $R(3,9)=36$ y $R(3,11)\le50$, el máximo de $n-a(n)$ para $n\le53$ es $\max(49-9,\ 53-11)=42<43\le h_3(7)$. Luego $h_3(8)\ge54$.

Por último, $f(40)\ge6$ por el grafo de 40 vértices, $f(42)\le6$ por $h_3(7)\ge43$, y $f$ es no decreciente. La prueba no usa ni Brooks, ni Kostochka, ni las cotas publicadas de $h_3(7)$ y $h_3(8)$. $\square$

*Teorema 2′.* Con $R(3,10)\le41$, para $n\le41$ se tiene $n-a(n)\le31<32$ (el máximo está en $n=40$ y $n=41$). Para $n\le52$, $n-a(n)\le\max(49-9,\ 52-11)=41<42$. Con los datos de 2013 y $h_3(7)\ge41$: para $n\le51$, $n-a(n)\le\max(49-9,\ 51-11)=40<41$, lo que da $h_3(8)\ge52$. $\square$

Los programas de §5 rehacen estas cuentas recorriendo todos los $n$.

*Columna «R+L1» de la tabla.* $L(k)$ es el mínimo $n$ con $n-a(n)\ge L(k-1)$ y $n-1-D(k)\ge L(k-1)$, donde $D(k)=\max(k,\lceil3(k-2)/2\rceil)$. La segunda condición es el lema 1 de Exoo–Goedgebeur. Vale para todo $G$ con $\chi=k$, porque $\chi(G-N[v])\ge k-1$: $N(v)$ es independiente y $v$ puede reutilizar un color. Como $L(k-1)\le h_3(k-1)$, todo grafo con $\chi=k$ cumple las dos condiciones, y por tanto $h_3(k)\ge L(k)$. En las filas 7 y 8 manda la primera condición, y por eso Brooks y Kostochka no intervienen en los teoremas 2 y 2′.

## 5. Método y comprobaciones

El teorema es elemental. Los programas comprueban la aritmética, la tabla y las pruebas en casos pequeños.

1. **Dos programas independientes para la tabla.**
   - `cotas_a.py` (Python): para cada $k$, busca el menor $n$ que cumple las dos condiciones.
   - `cotas_b.c` (C, escrito aparte): recurre en $n$ y calcula una cota superior $U(n)\ge f(n)$ con $U(n)=\max(U(n-1),\max\{k: U(n-a(n))\ge k-1,\ U(n-1-D(k))\ge k-1\})$. Después lee los saltos de $U$.

   Coinciden en las seis variantes: base 32 o 33, y cotas de Ramsey de DS1, «revisadas» o «solo 2013». También coinciden con Brooks en lugar de Kostochka (mismas cifras). Con la base mínima $f(1)=1$, B da $h_3(3)\ge5$ y $h_3(4)\ge10$, que son cotas válidas (los valores reales son 5 y 11).
2. **Fuerza bruta literal (d).** `pequenos.c` lee todos los grafos sin triángulos con $n\le12$ vértices, generados con `geng -t` de nauty (1, 2, 3, 7, 14, 38, 107, 410, 1897, 12172, 105071 y 1262180 grafos, que coinciden con OEIS A006785). Calcula $\alpha$ y $\chi$ exactos por ramificación y comprueba en **todos** los grafos que:
   - $\alpha\ge a(n)$;
   - $n-\alpha\ge h_3(\chi-1)$ (lema 1);
   - $\chi(G-N[v])\ge\chi-1$ para todo $v$;
   - $n-1-\Delta\ge h_3(\chi-1)$ y $\Delta\ge\chi$ (Brooks).

   Hubo 0 fallos. Recupera además $\min\alpha=1,1,2,2,2,3,3,3,4,4,4,4$, que da $R(3,3)=6$ y $R(3,4)=9$, y $f(n)=1,2,2,2,3,3,3,3,3,3,4,4$, que da $h_3(3)=5$ y $h_3(4)=11$. Tarda unos 2 s.
3. **Grafo de 40 vértices (d; ya comprobado en el informe de #1013 con dos resolvedores SAT).** La lista de adyacencia del apéndice de arXiv:1707.07581v3 y la cadena graph6 del informe de #1013 dan, tras convertirlas, cadenas graph6 **idénticas**: 40 vértices, 213 aristas, 0 triángulos. Hay dos programas exactos distintos:
   - `colorea_a.c`: DSATUR con ramificación completa, 1,3 millones de nodos;
   - `colorea_b.c`: orden estático por grado, comprobación hacia delante y rotura de simetría de colores, 270 millones de nodos.

   Los dos concluyen que el grafo **no es 5-coloreable** y dan una 6-coloración, que se verifica. Esto da $h_3(6)\le40$ y $f(40)\ge6$.
4. **Comprobación adversarial.**
   - El lema 1 no usa criticidad. La recursión usa cotas inferiores de $h_3(k-1)$ y superiores de $R(3,t)$, que es la dirección correcta.
   - La regla $R(3,t)\le R(3,t-1)+t-1$ (cuando los dos son pares) solo se aplica con valores exactos.
   - $h_3(7)\ge43$ solo necesita $R(3,10)\le42$ (2013). $h_3(8)\ge54$ solo necesita $R(3,9)=36$ y $R(3,11)\le50$, además de $h_3(7)\ge43$.
   - El 43 depende de la cota exacta $h_3(6)\ge33$: con $h_3(6)\ge32$ solo sale 42.
   - Si fallara $h_3(6)\ge33$, el teorema 2′ seguiría en pie.

## 6. Qué queda abierto

- **$h_3(7)=43$** no queda excluido. En ese caso, para todo $G$ extremal, $\alpha(G)=10$ exactamente y $G-I$ es un $(6,33)$-grafo para todo independiente máximo $I$. Así, $h_3(7)=43$ implicaría $h_3(6)=33$, y $h_3(6)\ge34$ daría $h_3(7)\ge44$ (teorema 1). Probé a contar aristas con $e(3,10,n)$ y $e(3,11,42)$ y no obtuve contradicción (c).
- $f(n)$ para $33\le n\le39$ sigue en $\{5,6\}$, y para $43\le n\le53$ en $\{6,7\}$.
- La asintótica de $f(n)$, que es la pregunta de Erdős, no cambia. La ganancia sobre el lema 1 de Exoo–Goedgebeur crece despacio (+1 en $k=7$, +5 en $k=14$), porque $R(3,t)$ crece como $t^2/\log t$.

## 7. Reproducir

```
python3 codigo/cotas_a.py 33 14 ds1     # también: 32|33 y ds1|rev|gr13
cc -O2 -o cotas_b codigo/cotas_b.c && ./cotas_b 32 5 1 0 160   # base f(32)=5; 4º arg: 0 DS1, 1 revisadas, 2 solo 2013
cc -O3 -o pequenos codigo/pequenos.c
for n in 1 2 3 4 5 6 7 8 9 10 11 12; do geng -tq $n | ./pequenos $n; done
python3 codigo/lista_a_g6.py datos/g40_goedgebeur_adj.txt     # = datos/g40_informe1013.g6
cc -O3 -o colorea_a codigo/colorea_a.c && ./colorea_a -l datos/g40_goedgebeur_adj.txt 5
cc -O3 -o colorea_b codigo/colorea_b.c && ./colorea_b datos/g40_informe1013.g6 5
```

Salidas: `datos/cotas_metodo_a.txt`, `datos/cotas_metodo_b.txt`, `datos/pequenos_salida.txt`, `datos/g40_coloracion.txt`. nauty 2.8.9; macOS, 1 hilo, todo tarda menos de 30 s.

### codigo/cotas_a.py (método A, el núcleo de la tabla)

```python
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
```

Los demás programas están en `codigo/`.
