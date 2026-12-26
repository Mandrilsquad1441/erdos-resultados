# Erdős #620: cotas superiores explícitas de $f_{3,4}(n)$ para $22\le n\le 52$ (entre ellas $f(22)\le10$, $f(25)\le11$, $f(28)\le12$, $f(31)\le13$, $f(35)\le14$, $f(42)\le16$, $f(48)\le18$) y el mejor circulante para cada $n$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos620 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** determina ningún valor nuevo de $f_{3,4}$ y no toca la asintótica, que ya está resuelta (Morris–Sahasrabudhe–Verstraëte). Da doce grafos explícitos que mejoran, en 31 de los 33 valores $20\le n\le52$, la cota superior que se deduce de los valores publicados, y una búsqueda exhaustiva de circulantes.

## 1. Enunciado y notación

Para un grafo $G$, $\alpha_\triangle(G)$ es el mayor número de vértices de un subgrafo inducido sin triángulos. $f(n)=f_{3,4}(n)$ es el mínimo de $\alpha_\triangle(G)$ sobre los grafos sin $K_4$ con $n$ vértices (OEIS A403071), y $M(k)=\max\{n: f(n)\le k\}$. $C_n(S)$ es el circulante sobre $\mathbb Z_n$: $i\sim j$ si $\pm(i-j)\in S$. El problema #620 pide el orden de crecimiento de $f$; aquí solo trato valores finitos.

## 2. Qué se sabía (búsqueda del 26-12-2026, de 23:47 a 23:50 CET; página del sitio y GitHub repetidos el 27-12 a las 00:24)

- **Asintótica:** $f(n)=\Theta(\sqrt{n\log n})$ (Morris, Sahasrabudhe y Verstraëte, arXiv:2607.16118). El enunciado principal figura resuelto en Lean.
- **Valores exactos:** $f(1..17)=1,2,2,3,4,4,4,5,5,6,6,6,7,7,8,8,8$ (OEIS A403071, que remite a Wolfovitz 2013). $f(18)=8$ y $f(19)=9$, es decir $M(8)=18$ (Josh Feingold, envíos y24ugu y hxxvay de este sitio, 10 y 14-12-2026; también backlands420, envío 6srcdz y repositorio `backlands420/erdos-620-a18`).
- **Cotas:** $f(21)\le10$ por el circulante $C_{21}(1,2,4,7,9)$ de Feingold; $f(20),f(21)\in\{9,10\}$. Observación: $f(21)\le10$ también sale de $f(18)+f(3)=8+2$ (unión disjunta, E2 abajo), así que la tomo como cota previa en todo caso.
- **Búsquedas negativas públicas:** Feingold indica que ningún circulante, 2-circulante ni circulante con ápice de 18 vértices tiene $\alpha_\triangle\le8$.
- **No encontré** ninguna cota superior de $f(n)$ para $n\ge22$ mejor que la que dan los valores anteriores, ni una tabla de circulantes. Busqué en la página /problem/620 de este sitio y sus tres envíos (sin cambios a las 23:47), en GitHub (repositorios por fecha de actualización: «erdos 620», «erdos-620», «A403071», «erdos-rogers»; código: «A403071 circulant» y similares; leí el paquete `pw/erdosproblemaday-verification/620`), en OEIS A403071 (datos hasta $n=17$) y en el listado de MathMining descargado esa tarde (actualizado a las 18:29 CET; solo los tres envíos citados). La consulta a la API de arXiv no devolvió respuesta; después, el 27-12 hacia las 00:25 CET, se buscó «Erdős-Rogers» en el buscador de arXiv (18 resultados, de 2401.02548 a 2612.06264): todos tratan la asintótica, variantes o hipergrafos, y ninguno da valores o cotas explícitas para $n$ pequeño. No leí erdosproblems.com.

## 3. Resultados

**Teorema 1 (d, computacional; cada grafo comprobado con al menos dos programas).** Los doce grafos siguientes no contienen $K_4$ y cumplen $\alpha_\triangle=t$:

| nombre | $n$ | $t$ | grafo | grado |
|---|---|---|---|---|
| C22 | 22 | 10 | $C_{22}(1,3,4,6,8)$ | 10 |
| C24 | 24 | 11 | $C_{24}(1,2,4,8,9)$ | 10 |
| G25 | 25 | 11 | lista de aristas abajo | 10–11 |
| C28 | 28 | 12 | $C_{28}(1,4,5,8,10,11)$ | 12 |
| C30 | 30 | 13 | $C_{30}(2,4,5,8,9,10)$ | 12 |
| G31 | 31 | 13 | lista de aristas abajo | 12–13 |
| C35 | 35 | 14 | $C_{35}(3,4,6,10,11,12,15)$ | 14 |
| C36 | 36 | 15 | $C_{36}(1,2,6,7,9,10,12)$ | 14 |
| C42 | 42 | 16 | $C_{42}(1,2,5,6,8,12,15,17)$ | 16 |
| C48 | 48 | 18 | $C_{48}(3,4,6,8,11,13,15,16,17)$ | 18 |
| C49 | 49 | 19 | $C_{49}(3,4,6,8,11,13,15,16,17)$ | 18 |
| C52 | 52 | 20 | $C_{52}(3,6,7,8,10,12,14,15,16)$ | 18 |

**Corolario 2 (a, a partir del teorema 1 y de los valores publicados).** Sea $T(n)$ la mejor cota superior que se obtiene de $f(1..19)$ con E1 y E2 (sección 4), y $U(n)$ la que se obtiene añadiendo los doce grafos. Sea $L(n)$ la cota inferior de la proposición 3. Entonces $L(n)\le f(n)\le U(n)$:

| $n$ | $L(n)$ | $U(n)$ | $T(n)$ | testigo |
|---|---|---|---|---|
| 20 | 9 | 10 | 10 |  |
| 21 | 9 | 10 | 10 |  |
| 22 | 9 | 10 * | 11 | C22 |
| 23 | 9 | 11 * | 12 |  |
| 24 | 9 | 11 * | 12 | C24 |
| 25 | 9 | 11 * | 12 | G25 |
| 26 | 9 | 12 * | 13 |  |
| 27 | 9 | 12 * | 13 |  |
| 28 | 9 | 12 * | 14 | C28 |
| 29 | 10 | 13 * | 14 |  |
| 30 | 10 | 13 * | 14 | C30 |
| 31 | 10 | 13 * | 15 | G31 |
| 32 | 10 | 14 * | 15 |  |
| 33 | 10 | 14 * | 16 |  |
| 34 | 10 | 14 * | 16 |  |
| 35 | 10 | 14 * | 16 | C35 |
| 36 | 10 | 15 * | 16 | C36 |
| 37 | 10 | 16 * | 17 |  |
| 38 | 10 | 16 * | 18 |  |
| 39 | 10 | 16 * | 18 |  |
| 40 | 11 | 16 * | 19 |  |
| 41 | 11 | 16 * | 20 |  |
| 42 | 11 | 16 * | 20 | C42 |
| 43 | 11 | 17 * | 20 |  |
| 44 | 11 | 18 * | 21 |  |
| 45 | 11 | 18 * | 21 |  |
| 46 | 11 | 18 * | 22 |  |
| 47 | 11 | 18 * | 22 |  |
| 48 | 11 | 18 * | 22 | C48 |
| 49 | 11 | 19 * | 23 | C49 |
| 50 | 11 | 20 * | 23 |  |
| 51 | 11 | 20 * | 24 |  |
| 52 | 12 | 20 * | 24 | C52 |

El asterisco marca $U(n)<T(n)$: 31 de los 33 valores. En términos de $M$: $M(10)\ge22$, $M(11)\ge25$, $M(12)\ge28$, $M(13)\ge31$, $M(14)\ge35$, $M(15)\ge36$, $M(16)\ge42$, $M(17)\ge43$, $M(18)\ge48$, $M(19)\ge49$, $M(20)\ge52$ (antes, con $T$: 21, 22, 25, 27, 30, 32, 36, 37, 39, 40, 43). En particular $f(22)\in\{9,10\}$ y $f(23),f(24),f(25)\in\{9,10,11\}$.

**Proposición 3 (a, elemental; seguramente conocida).** $M(k)\le M(k-1)+k+1$. Con $M(8)=18$: $M(9)\le28$, $M(10)\le39$, $M(11)\le51$; es decir $f(n)\ge10$ para $n\ge29$, $f(n)\ge11$ para $n\ge40$ y $f(n)\ge12$ para $n\ge52$.

**Proposición 4 (d, dos programas que coinciden).** Sea $c(n)$ el mínimo de $\alpha_\triangle$ sobre los circulantes sin $K_4$ de $n$ vértices. Para $20\le n\le52$:

| $n$ | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33 | 34 | 35 | 36 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $c(n)$ | 11 | 10 | 10 | 11 | 11 | 12 | 12 | 12 | 12 | 13 | 13 | 14 | 14 | 14 | 15 | 14 | 15 |
| nº de $S$ | 24 | 6 | 10 | 11 | 4 | 20 | 30 | 27 | 12 | 35 | 12 | 105 | 64 | 70 | 80 | 12 | 18 |

| $n$ | 37 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 45 | 46 | 47 | 48 | 49 | 50 | 51 | 52 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $c(n)$ | 16 | 16 | 16 | 16 | 16 | 16 | 18 | 18 | 18 | 18 | 18 | 18 | 19 | 20 | 20 | 20 |
| nº de $S$ | 342 | 207 | 84 | 24 | 20 | 12 | 1011 | 455 | 276 | 77 | 23 | 16 | 168 | 910 | 896 | 516 |

«nº de $S$» cuenta los conjuntos de conexión $S\subseteq\{1,\dots,\lfloor n/2\rfloor\}$ que alcanzan $c(n)$ (sin identificar circulantes isomorfos). Consecuencias: ningún circulante da $f(20)=9$ ni $f(21)=9$; y $c(25)=12>11$, $c(31)=14>13$, así que G25 y G31 son mejores que todo circulante de su tamaño.

**Proposición 5 (d, un solo programa, con controles).** Sea $\Gamma$ un grupo que actúa de forma semirregular con $b$ órbitas sobre los vértices. No existe ningún grafo sin $K_4$ invariante por $\Gamma$ con:
- $n=20$ y $\alpha_\triangle\le9$, para $\Gamma=\mathbb Z_{20}$, $\mathbb Z_2\times\mathbb Z_{10}$, $D_{10}$, $\mathrm{Dic}_5$, $\mathbb Z_5\rtimes\mathbb Z_4$ ($b=1$) y $\mathbb Z_{10}$, $D_5$ ($b=2$);
- $n=21$ y $\alpha_\triangle\le9$, para $\mathbb Z_{21}$, $\mathbb Z_7\rtimes\mathbb Z_3$ ($b=1$) y $\mathbb Z_7$ ($b=3$);
- $\alpha_\triangle\le c(n)-1$ (para $n=34$ solo $\le13=c(34)-2$) en los 66 casos (grupo, $n$) con $25\le n\le48$ de `datos/familias_cayley.log` (grafos de Cayley de $\mathbb Z_5^2$, $D_{13}$, $\mathbb Z_3^3$, $D_{14}$, trece grupos de orden 32, once de orden 36, nueve de orden 40, etc., y los 2-circulantes de 26, 28 y 30 vértices).

**Lo nuevo es** (hasta donde busqué): los doce grafos del teorema 1 y las cotas $U(n)<T(n)$ del corolario 2, en particular $f(22)\le10$, $f(25)\le11$, $f(28)\le12$, $f(31)\le13$, $f(35)\le14$, $f(36)\le15$, $f(42)\le16$ y $f(48)\le18$; la tabla $c(n)$ de la proposición 4; y las búsquedas negativas de la proposición 5. **Ya era público:** $f(1..19)$, $M(8)=18$, $f(21)\le10$ y la asintótica. La proposición 3 es una recurrencia de dos líneas (Feingold usa el mismo vértice de grado mínimo para $f(19)=9$); la incluyo solo para dar el intervalo. **No** mejoro ninguna cota inferior con cálculo.

## 4. Pruebas

**E1 (a).** $f$ es no decreciente: al borrar un vértice de un grafo sin $K_4$, $\alpha_\triangle$ no crece.

**E2 (a).** $f(a+b)\le f(a)+f(b)$: la unión disjunta de dos grafos sin $K_4$ no tiene $K_4$, y un conjunto sin triángulos corta a cada parte en un conjunto sin triángulos. En particular $f(n+1)\le f(n)+1$.

**Proposición 3.** Sea $G$ sin $K_4$ con $n$ vértices y $\alpha_\triangle(G)\le k$, y $v$ un vértice. $N(v)$ no contiene triángulos (con $v$ formarían un $K_4$), luego $\deg v\le k$. Sea $H=G-N[v]$. Si $X\subseteq V(H)$ no tiene triángulos, $X\cup\{v\}$ tampoco, porque $v$ no tiene vecinos en $X$; luego $\alpha_\triangle(H)\le k-1$ y $|V(H)|\le M(k-1)$. Así $n\le 1+k+M(k-1)$. $\square$

**Corolario 2.** $T$ y $U$ son el cierre de las cotas directas bajo E1 y E2; lo calcula `tabla.py`. Ejemplos: $T(22)=f(18)+f(4)=11$; $U(23)=U(22)+1$; $U(43)=U(42)+1$.

**Teorema 1 y proposiciones 4 y 5:** son cálculos finitos; ver sección 5.

**Listas de aristas.** G25 (133 aristas):
`0-3 0-4 0-8 0-9 0-13 0-15 0-18 0-20 0-23 0-24 1-2 1-4 1-5 1-9 1-10 1-12 1-15 1-17 1-21 1-23 1-24 2-3 2-4 2-6 2-8 2-10 2-11 2-17 2-18 2-22 2-24 3-5 3-7 3-11 3-12 3-13 3-18 3-19 3-21 3-24 4-7 4-8 4-11 4-12 4-13 4-14 4-20 4-21 5-9 5-12 5-13 5-14 5-16 5-21 5-22 5-24 6-7 6-10 6-14 6-15 6-17 6-19 6-21 6-22 6-24 7-8 7-10 7-13 7-15 7-16 7-21 7-23 8-9 8-12 8-16 8-17 8-22 8-23 8-24 9-10 9-13 9-17 9-19 9-20 9-22 10-11 10-13 10-14 10-18 10-19 10-23 11-13 11-15 11-16 11-19 11-20 11-22 11-23 12-14 12-17 12-18 12-19 12-20 12-23 13-14 13-15 14-15 14-16 14-18 14-22 15-16 15-17 15-23 15-24 16-17 16-18 16-20 16-21 16-24 17-18 17-19 18-20 18-22 18-23 19-20 19-21 19-24 20-21 20-22 20-24 21-22 21-23 22-23`

G31 (195 aristas):
`0-2 0-6 0-7 0-8 0-11 0-13 0-14 0-19 0-20 0-21 0-22 0-25 0-28 1-3 1-5 1-6 1-10 1-12 1-17 1-19 1-20 1-22 1-23 1-28 1-29 1-30 2-4 2-6 2-10 2-13 2-15 2-17 2-21 2-23 2-26 2-28 2-29 3-5 3-6 3-7 3-8 3-12 3-14 3-15 3-21 3-25 3-28 3-29 4-7 4-9 4-10 4-12 4-14 4-18 4-23 4-24 4-25 4-26 4-27 4-29 5-7 5-9 5-10 5-13 5-15 5-21 5-22 5-25 5-26 5-27 6-8 6-9 6-10 6-11 6-14 6-16 6-17 6-18 6-23 7-9 7-11 7-17 7-18 7-19 7-26 7-27 7-28 8-10 8-12 8-13 8-17 8-18 8-24 8-25 8-27 8-28 8-30 9-10 9-11 9-14 9-17 9-20 9-22 9-28 9-29 9-30 10-12 10-15 10-20 10-21 10-27 10-30 11-13 11-15 11-16 11-20 11-21 11-23 11-27 11-30 12-14 12-15 12-16 12-17 12-18 12-19 12-21 13-15 13-18 13-22 13-24 13-26 13-29 13-30 14-16 14-19 14-22 14-23 14-24 14-25 14-30 15-18 15-19 15-20 15-23 15-24 16-17 16-18 16-20 16-21 16-24 16-26 16-27 16-30 17-22 17-26 17-27 17-29 18-20 18-22 18-23 18-25 18-28 19-21 19-23 19-24 19-26 19-27 19-29 19-30 20-22 20-24 20-25 20-28 20-29 21-22 21-23 21-26 21-29 22-23 22-24 22-27 23-27 23-28 24-26 24-27 24-28 24-29 25-26 25-27 25-29 25-30 26-28 26-30 28-30`

G25 y G31 salieron de una búsqueda local que parte de C24 y C30 más un vértice aislado; no les conozco simetría.

## 5. Método y comprobaciones

- **Programa A (`circ.c`, C).** Recorre todos los $S\subseteq\{1..\lfloor n/2\rfloor\}$ con grado $\le K-1$, descarta los que tienen $K_4$ por el vértice 0 y busca en profundidad un conjunto sin triángulos de $K$ vértices que contenga al 0 (basta, por transitividad). Da $c(n)$ y el número de $S$.
- **Programa B (`gs64.c` + `grp2.py`).** Enumera con código de Gray todas las uniones de órbitas de aristas bajo un grupo dado por permutaciones; comprueba $K_4$ y busca conjuntos sin triángulos **sin** fijar ningún vértice. Con $\Gamma=\mathbb Z_n$ reproduce la proposición 4: para cada $20\le n\le52$ da el mismo número de circulantes con $\alpha_\triangle\le c(n)$ que A, y cero con $\alpha_\triangle\le c(n)-1$ (`datos/contraste_circulantes.log`). Con otros grupos da la proposición 5.
- **Programa C (`verifica.py`, Python, escrito aparte).** Para cada testigo: comprueba que no hay $K_4$ (para cada arista, la vecindad común es independiente), busca un conjunto sin triángulos de $t+1$ vértices con conjuntos de Python y orden por grado, y exhibe uno de $t$ vértices. Para C22, C24 y G25 recorre además **todos** los subconjuntos de $t+1$ vértices ($\binom{22}{11}$, $\binom{24}{12}$, $\binom{25}{12}$) y todos los de 4. Los doce pasan (`datos/verifica_salida.txt`); en Python C48, C49 y C52 tardan 4, 5 y 24 minutos, el resto segundos.
- **Programa D (`busqueda_local.c`).** Recocido a temperatura fija que minimiza el número de conjuntos sin triángulos de $K$ vértices manteniendo la ausencia de $K_4$; encontró G25 y G31 y cuenta 0 para ambos.
- **Controles.** B con $\mathbb Z_3^2$ y dos órbitas encuentra 108 grafos de 18 vértices con $\alpha_\triangle\le8$ (el grafo público de backlands420 es de este tipo), y ninguno con $\mathbb Z_{18}$, $\mathbb Z_9$ (dos órbitas) o $D_9$, de acuerdo con lo que indica Feingold. Control negativo del recorrido literal de C: al quitar la diferencia 8 de C22 aparecen 1498 conjuntos de 11 vértices sin triángulos. A, sobre valores conocidos: con $n=13$ da 2 circulantes con $\alpha_\triangle\le7$ ($f(13)=7$), con $n=17$ da 2 con $\alpha_\triangle\le8$ ($f(17)=8$), con $n=18$ ninguno con $\alpha_\triangle\le8$, y con $n=21$ da 6 con $\alpha_\triangle\le10$, entre ellos el $C_{21}(1,2,4,7,9)$ de Feingold.

- **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A–D ni leyó su código; `codigo/comprobacion_independiente/c620.c`, salida en `datos/salida_comprobacion_independiente.txt`). Lee `datos/testigos.txt` y, para cada grafo, comprueba que no hay $K_4$, si es invariante por $i\mapsto i+1$ (y entonces lee su conjunto de conexión) y calcula $\alpha_\triangle$ **exactamente** por ramificación y poda (fijando el vértice 0 solo en los circulantes). Los doce dan exactamente el $t$ de la tabla, con los conjuntos de conexión del teorema 1; C52 tarda unos segundos. Controles: $C_{21}(1,2,4,7,9)$ da 10; $C_{22}(1,3,4,6)$ (sin la diferencia 8) da 12; en seis grafos aleatorios de 13 vértices coincide con la fuerza bruta. Además recalculé con un programa propio las columnas $L(n)$, $U(n)$ y $T(n)$ del corolario 2 para $20\le n\le52$: coinciden las 33 filas, con $U<T$ exactamente en $22\le n\le52$.

**Qué descansa en un solo programa:** la proposición 5 (programa B). La proposición 4 la dan A y B, que comparten autor pero no algoritmo. El teorema 1 lo dan A, B y C para los circulantes (y D, que cuenta 0 conjuntos de $t+1$ vértices en los doce: `datos/comprobacion_D.log`), y C y D para G25 y G31. Nadie revisó nada de esto a mano.

**Intentos sin resultado (c).** La búsqueda local no encontró un grafo de 20 vértices con $\alpha_\triangle\le9$ (partiendo del grafo público de 18 vértices más dos vértices, o de un circulante óptimo de 22 menos dos; los mejores intentos dejaron 3 conjuntos de 10 vértices sin triángulos), ni de 23 con $\alpha_\triangle\le10$ (quedaron 3), ni de 26 con $\alpha_\triangle\le11$, ni de 32 con $\alpha_\triangle\le13$. No es evidencia fuerte: la misma búsqueda, partiendo de cero, tampoco reencuentra el grafo conocido de 18 vértices. Además, según `ext1.c` (un solo programa, sin control positivo), ninguno de los diez circulantes óptimos de 22 vértices admite un vértice nuevo que conserve $\alpha_\triangle\le10$ y la ausencia de $K_4$.

## 6. Qué queda abierto

- $f(20)$, $f(21)$ y $f(22)$: cada uno es 9 o 10. $M(9)\in[19,28]$.
- Las cotas superiores para $n\ge23$ vienen de grafos muy simétricos o de retoques locales, y los intervalos son anchos ($10\le f(29)\le13$, $11\le f(42)\le16$). No afirmo que ninguna $U(n)$ sea óptima.
- Las cotas inferiores de la proposición 3 son débiles; mejorarlas pide un cálculo del tipo del de Feingold para $n=19$.

## 7. Reproducir

Código y datos en `erdos620/codigo` y `erdos620/datos`. Solo hace falta un compilador de C y Python 3.

```
cc -O3 -o circ circ.c; cc -O3 -o gs64 gs64.c; cc -O3 -o ls64 busqueda_local.c -lm
./circ 22 11 2            # circulantes de 22 vértices con alpha_tri <= 10
sh runcirc.sh 20 52 9     # tabla c(n) (programa A)
sh xcheck.sh              # contraste con el programa B, unos 8 minutos
python3 verifica.py ../datos/testigos.txt   # unos 35 minutos en total
sh sweep.sh 10 Z10@2 D10@1   # proposición 5: grupo@órbitas, K = cota + 1
python3 tabla.py ../datos/testigos.txt 52
```
