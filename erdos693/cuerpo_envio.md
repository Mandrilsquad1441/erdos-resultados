# Erdős #693: huecos máximos exactos $a_k(n)$ con una criba incremental — $k=2$ hasta $n=400\,000$, $k=3$ hasta $5000$, $k=4$ hasta $600$, $k=5$ hasta $160$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos693 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (d), con tres lemas elementales (a) que justifican el algoritmo y explican los picos aislados de la tabla. **No** prueba ni refuta la cota polilogarítmica que pide el problema.

## 1. Enunciado y notación

Para $k\ge2$ y $n\ge2$, $B_{n,k}$ es el conjunto de los enteros $b$ con $n\le b\le n^k$ que tienen un divisor $d$ con $n<d<2n$. Llamo $a_k(n)$ a la mayor diferencia entre dos elementos consecutivos de $B_{n,k}$ ($0$ si hay menos de dos) y $s_k(n)$ al menor elemento del **primer** par que la alcanza. Erdős pregunta si $a_k(n)\le(\log n)^{O(1)}$ para $n$ grande, con exponente independiente de $k$. $a_2(n)$ es OEIS A391118. Escribo $C_n=\{m\ge1: m \text{ tiene un divisor en } (n,2n)\}$, sin cota superior.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **OEIS A391118** (Beregovsky, 2025): $a_2(n)$, b-file hasta $n=1000$.
- **Informe del sitio** (/report/693, julio de 2026): $a_2$ hasta $2000$, $a_3$ hasta $300$, $a_4$ hasta $100$, y la cota $a_2(n)\ll n^{2/3}$. El informe extrapola que su verificador, de coste cúbico en $N$, necesitaría unas 990 horas de núcleo para todo $n\le10^5$ con $k=2$, y avisa de que no es una cota para algoritmos mejores.
- **chy4pro/erdos-693-divisor-gaps** (GitHub, septiembre de 2026): $a_2$ y $s_2$ hasta $n=22\,930$; $a_3$ y $s_3$ hasta $600$.
- **backlands420** (envío xmjjpe, 23-12-2026, veredicto PARTIAL): $a_2$ hasta $25\,000$, $a_3$ hasta $1500$, $a_4$ hasta $300$, $a_5$ hasta $100$. Últimos récords publicados: $a_2(24831)=50$, $a_3(1425)=44$, $a_4(271)=37$, $a_5(100)=33$. Los programas de chy4pro y de backlands420 (`maxgap.c`, `gap693s.c`, que he leído) criban, para cada $n$ por separado, el intervalo $[n,n^k]$ entero.
- **David Rosa** (envío c566s4, VERIFIED): $a_2(n)\le3\sqrt n$ para $n\ge256$; el paquete de verificación del sitio recuenta $a_2$ para todo $n\le3000$ y una muestra hasta $17\,357$.
- **rolottr** (`rolottr/erdos-693-maximal-gaps-k2-60k-k3-3k`, GitHub, creado el 25-12-2026 a las 07:39 UTC, mientras preparaba este envío): tablas exactas de $a_2$ y $s_2$ hasta $n=60\,000$ y de $a_3$ y $s_3$ hasta $3000$, con dos programas y **la misma idea incremental del lema 2** (contadores que solo cambian en los múltiplos de $n+1$, $2n$ y $2n+1$). Mis tablas coinciden con las suyas en las 62 998 filas comunes (solo difiere la convención de $s$ en $n=2$, donde $a=0$). Así que ese tramo y ese método ya son públicos.
- **David Rosa**, envíos 894gum (PARTIAL) y gbjxky (UNVERIFIED), 23 y 24-12-2026: resultados teóricos (criba en ventanas dispersas, límites de métodos de varianza); sin tablas.
- **Aparte de rolottr, no encontré** ningún valor de $a_2(n)$ con $n>25\,000$, de $a_3(n)$ con $n>1500$, de $a_4(n)$ con $n>300$ ni de $a_5(n)$ con $n>100$; con rolottr, nada con $n>60\,000$ ($k=2$), $n>3000$ ($k=3$), $n>300$ ($k=4$) ni $n>100$ ($k=5$). Busqué en: los envíos y el informe del sitio; las filas de MathMining; OEIS (A391118 y búsqueda por palabras); GitHub (repositorios «erdos 693», «erdos-693», «erdos693»; código que cita A391118, incluida la copia `chy4pro/automath`, que también acaba en $22\,930$; los repositorios de backlands420, davidbp87-droid, rolottr, jartox11, Javilop y TheAlex9817); el issue #215 de teorth/erdosproblems; la wiki de plasma-ai/erdos (#693 abierto, sin reclamaciones); DataCite, arXiv y una búsqueda web. En la búsqueda de código de GitHub, $29\,487\,683\,820$ da 3 resultados sin relación (ficheros CSV de otros temas) y $44\,116\,947\,452$ ninguno; las búsquedas de $1\,255\,883\,638$ y $1\,063\,606\,572$ devolvieron un error 408 y no las repetí. En DataCite figura un preprint del 29-09-2026 que afirma una «solución completa» de #693 (10.13140/rg.2.2.31922.57287); no lo he leído ni lo uso, y el sitio sigue dando el problema por abierto.

**Lo nuevo es** (i) las tablas exactas de $a_k(n)$ y $s_k(n)$ para $60\,001\le n\le400\,000$ ($k=2$), $3001\le n\le5000$ ($k=3$), $301\le n\le600$ ($k=4$) y $101\le n\le160$ ($k=5$), con sus récords (los marcados con * en las tablas de abajo con $n>60\,000$, $n>3000$, $n>300$ y $n>100$), en particular $\max_{n\le400\,000}a_2(n)=a_2(255\,517)=76$; y (ii) la observación, con su mecanismo (lema 3), de que la tabla tiene picos de un solo $n$. **Ya era público:** todo lo que está por debajo de esos rangos, incluidos $25\,001\le n\le60\,000$ ($k=2$) y $1501\le n\le3000$ ($k=3$), que rolottr publicó el 25-12-2026; mi programa reproduce todos esos valores. El algoritmo incremental del lema 2 lo encontré por mi cuenta, pero rolottr publicó la misma idea antes que yo, así que no lo reclamo como nuevo.

## 3. Resultados

### Resultado 1 (d): tablas exactas

Ficheros `datos/k2_n2-400000.txt`, `datos/k3_n2-5000.txt`, `datos/k4_n2-600.txt`, `datos/k5_n2-160.txt`; cada línea es `n a_k(n) s_k(n)`. Con * marco los récords nuevos (primer $n$ en que $a_k$ supera todos los valores anteriores). Los récords anteriores a cada rango coinciden con los publicados.

**$k=2$** (último récord publicado antes del 25-12: $a_2(24831)=50$; los tres primeros de esta tabla, con $n\le60\,000$, los publicó también rolottr el 25-12):

| $n$ | $a_2(n)$ | $s_2(n)$ | $a/\log^2 n$ |
|---|---|---|---|
| 25 447 * | 51 | 615 028 537 | 0,4956 |
| 38 953 * | 57 | 1 255 883 638 | 0,5102 |
| 49 417 * | 58 | 1 255 883 637 | 0,4965 |
| 75 787 * | 61 | 3 719 019 614 | 0,4832 |
| 114 795 * | 63 | 13 177 764 495 | 0,4641 |
| 190 219 * | 64 | 30 640 096 048 | 0,4331 |
| 215 071 * | 65 | 36 578 630 451 | 0,4311 |
| 255 517 * | 76 | 29 487 683 820 | 0,4902 |

Por tanto $\max_{n\le400\,000}a_2(n)=76$, y solo se alcanza en $n=255\,517$. Para $25\,000<n\le400\,000$ se cumple $45\le a_2(n)\le76$ y $0{,}3828\le a_2(n)/\log^2n\le0{,}5102$ (mínimo en $n=199\,270$, máximo en $n=38\,953$). Por tramos:

| tramo de $n$ | $\min a_2$ | $\max a_2$ | $\max a_2/\log^2n$ | $\max a_2/\sqrt n$ |
|---|---|---|---|---|
| 25 001–50 000 | 45 | 58 | 0,5102 | 0,320 |
| 50 001–100 000 | 52 | 61 | 0,4869 | 0,255 |
| 100 001–200 000 | 54 | 64 | 0,4641 | 0,193 |
| 200 001–400 000 | 58 | 76 | 0,4902 | 0,150 |

Para $25\,000<n\le400\,000$, $a_2$ cambia de valor solo 77 veces y toma 25 valores distintos. Los más frecuentes: 64 (49 246 valores de $n$), 65 (43 729), 57 (43 504), 68 (39 209) y 69 (35 664). La cota probada $3\sqrt n$ vale 1897 en $n=400\,000$; el valor real es 68.

**$k=3$** (último récord publicado antes del 25-12: $a_3(1425)=44$; los dos primeros de esta tabla, con $n\le3000$, los publicó también rolottr el 25-12):

| $n$ | $a_3(n)$ | $s_3(n)$ | $a/\log^2 n$ |
|---|---|---|---|
| 2058 * | 45 | 12 901 578 | 0,7731 |
| 2191 * | 46 | 1 343 321 802 | 0,7774 |
| 3166 * | 47 | 29 029 025 | 0,7234 |
| 3217 * | 48 | 4 687 744 818 | 0,7359 |
| 3375 * | 50 | 12 233 423 220 | 0,7576 |
| 4879 * | 52 | 44 116 947 452 | 0,7210 |

Para $1500<n\le5000$: $41\le a_3(n)\le52$ y $0{,}6740\le a_3(n)/\log^2n\le0{,}8225$.

**$k=4$** (último récord publicado: $a_4(271)=37$):

| $n$ | $a_4(n)$ | $s_4(n)$ | $a/\log^2 n$ |
|---|---|---|---|
| 338 * | 38 | 2 126 342 096 | 1,1207 |
| 353 * | 40 | 2 126 342 094 | 1,1623 |
| 440 * | 43 | 15 384 183 752 | 1,1606 |
| 443 * | 44 | 37 460 810 926 | 1,1850 |
| 503 * | 46 | 2 752 924 518 | 1,1888 |

Para $300<n\le600$: $34\le a_4(n)\le46$ y $1{,}0320\le a_4(n)/\log^2n\le1{,}1888$.

**$k=5$** (último récord publicado: $a_5(100)=33$):

| $n$ | $a_5(n)$ | $s_5(n)$ | $a/\log^2 n$ |
|---|---|---|---|
| 118 * | 34 | 22 630 744 710 | 1,4939 |
| 120 * | 35 | 20 611 507 420 | 1,5270 |
| 127 * | 36 | 2 319 948 864 | 1,5341 |

Para $100<n\le160$: $32\le a_5(n)\le36$ y $1{,}3506\le a_5(n)/\log^2n\le1{,}5493$. Los tres récords empiezan por encima de $n^4$, así que esos huecos no existen en el rango de $k=4$.

### Resultado 2 (d)+(a): picos de un solo $n$

En la tabla de $k=2$ hay 45 valores de $n\le400\,000$ con $a_2(n)>a_2(n-1)$ y $a_2(n)>a_2(n+1)$. Diez de ellos tienen $n>25\,000$ (ocho, $n>60\,000$): $n=32\,707$, $49\,417$, $61\,169$, $75\,787$, $81\,727$, $147\,139$, $190\,219$, $216\,233$, $255\,517$ y $298\,853$. Cuatro son además récords (49 417, 75 787, 190 219 y 255 517). El mayor salto es el del máximo global: $a_2(255\,516)=a_2(255\,518)=64$ y $a_2(255\,517)=76$. En los 45 casos el hueco máximo contiene en su interior un múltiplo $tn$ de $n$, y en los diez del rango nuevo $t$ es par; 34 de los 45 valores de $n$ son primos (nueve de los diez nuevos; $190\,219$ no lo es). El lema 3 da el mecanismo: $tn$ está en $C_{n-1}$ siempre y en $C_{n+1}$ si $t$ es par, pero puede faltar en $C_n$ (y falta siempre si $n$ es primo y $t<n$), y entonces dos huecos vecinos se funden solo para ese $n$. Para $255\,517$: $t=115\,404$ y $tn=s_2(n)+48$.

Consecuencia práctica (c): una tabla muestreada en $n$ puede perderse los récords. Un muestreo como el «cada 97» del paquete del sitio solo ve un pico si cae justo en ese $n$.

## 4. Lemas (a)

**Lema 1.** $B_{n,k}=C_n\cap[1,n^k]$.
*Prueba.* Todo elemento de $C_n$ tiene un divisor mayor que $n$, luego es mayor que $n$. $\square$

**Lema 2 (paso incremental).** Para $n\ge2$, los divisores admitidos para $n$ son $\{n+1,\dots,2n-1\}$ y para $n+1$ son $\{n+2,\dots,2n+1\}$. Así que, si $c_n(m)$ es el número de divisores de $m$ en $(n,2n)$,
$$c_{n+1}(m)=c_n(m)-[\,n+1\mid m\,]+[\,2n\mid m\,]+[\,2n+1\mid m\,],$$
y $m\in C_n$ si y solo si $c_n(m)>0$.
*Prueba.* Es la diferencia entre los dos conjuntos de divisores. $\square$

*Coste.* Al pasar de $n$ a $n+1$ solo cambian los contadores de los múltiplos de $n+1$, $2n$ y $2n+1$: unos $2n^{k-1}$ enteros de $[1,n^k]$, en lugar de los $n^k\log2$ marcados de una criba completa. Sumando sobre $n\le N$ salen unas $2N^k/k$ actualizaciones, más una criba inicial de cada bloque ($N^k\log 2$ marcas en total). Las cribas por $n$ separado cuestan $\sum_n n^k\log2\approx N^{k+1}\log2/(k+1)$. Para $k=2$ y $N=400\,000$ son unas $3\cdot10^{11}$ operaciones frente a $1{,}5\cdot10^{16}$.

**Lema 3 (picos).** Sean $n\ge3$ y $t\ge1$. Entonces $tn\in C_{n-1}$; si $t$ es par, $tn\in C_{n+1}$; en cambio, ni $n$ ni $2n$ sirven para $C_n$: $tn\in C_n$ solo si $tn$ tiene algún otro divisor en $(n,2n)$, cosa que puede fallar. Si $n=p$ es primo y $1\le t<p$, falla siempre: $tp\notin C_p$.
*Prueba.* $n\in(n-1,2n-2)$ porque $n\ge3$. Si $t$ es par, $2n$ divide a $tn$ y $2n\in(n+1,2n+2)$. Ni $n$ ni $2n$ están en $(n,2n)$. Si $p$ es primo y $t<p$, los divisores de $tp$ son $e$ y $ep$ con $e\mid t$; $e\le t<p$ queda fuera de $(p,2p)$, y $ep\in(p,2p)$ exigiría $1<e<2$. $\square$

## 5. Método y comprobaciones

**Programa A** (`codigo/inc693.c`, C, un hilo). Parte $[1,N^k]$ en bloques de $2^{22}$ enteros. Para cada bloque, $n$ va desde el primer $n$ con $n^k\ge$ inicio del bloque hasta $N$. El bloque se criba una vez para el primer $n$ y después se actualiza con el lema 2. Guarda un contador de 16 bits por entero, un mapa de bits ($c_n(m)>0$) y un histograma de las distancias entre elementos consecutivos de $C_n$ dentro del bloque, que se corrige en cada cambio $0\leftrightarrow1$ mirando el vecino anterior y el siguiente. El máximo del histograma es el mayor hueco interior del bloque. Los huecos que cruzan una frontera se obtienen de la última posición del bloque anterior, guardada para cada $n$. En el bloque que contiene $n^k$ solo cuenta el prefijo hasta $n^k$, que se examina directamente (lema 1). La posición $s_k(n)$ se localiza con un barrido del bloque cuando ese bloque mejora el máximo de $n$; como los bloques se recorren en orden y solo se acepta una mejora estricta, es el primer par. El programa aborta si un contador se desborda.

**Programa B** (`codigo/direct693.c`), escrito aparte: para **un** $n$, marca todos los múltiplos de todo $d\in(n,2n)$ en $[n,n^k]$ y recorre el resultado. No comparte código ni método con A.

**Programa C** (`codigo/brute693.py`): la definición literal, por división de prueba, sin criba.

**Programa D** (`codigo/cert693.c`): certificado de extremos. Para cada fila factoriza $s,s+1,\dots,s+a$ por división de prueba, lista sus divisores y comprueba que $n\le s$, que $s+a\le n^k$, que $s$ y $s+a$ tienen un divisor en $(n,2n)$ y que ningún entero intermedio lo tiene. Prueba $a_k(n)\ge a$ para cada fila, sin usar ninguna criba.

Comprobaciones hechas:

1. **A reproduce todas las tablas públicas, línea a línea, en $a$ y en $s$:** $k=2$ para $2\le n\le25\,000$ (chy4pro hasta 22 930 y backlands420 desde 22 931), $k=3$ para $n\le1500$, $k=4$ para $n\le300$ y $k=5$ para $n\le100$: 26 896 filas, 0 diferencias. También coincide con el b-file de OEIS A391118 ($3\le n\le1000$, 998 términos).
2. **C frente a A:** $k=2$ para $2\le n\le90$, $k=3$ para $n\le22$, $k=4$ para $n\le10$ y $k=5$ para $n\le7$: 0 diferencias.
3. **B frente a A en un tramo contiguo nuevo:** todo $n$ de $25\,001$ a $25\,250$ ($k=2$): 0 diferencias en $a$ y en $s$.
4. **B frente a A en los récords y en una muestra:** para cada $k$, todos los récords nuevos, el último $n$ de la tabla y una muestra pseudoaleatoria del rango nuevo (semilla 693): 25 valores de $n$ para $k=2$ (los 8 récords, $n=400\,000$ y 16 al azar entre $25\,001$ y $400\,000$), 15 para $k=3$, 14 para $k=4$ y 12 para $k=5$. En los 66 casos B da el mismo $a$ y el mismo $s$ que A. Listas y salidas en `datos/verificacion_B_k*.txt`.
5. **D sobre todas las filas** de las cuatro tablas (399 999, 4999, 599 y 159 filas): todas pasan. La única fila con $a=0$ es $n=2$, $k=2$, donde $B_{2,2}=\{3\}$.
6. **A con otro tamaño de bloque:** $k=2$ hasta $200\,000$ con bloques de $2^{20}$, $k=2$ hasta $60\,000$ con bloques de $2^{18}$ y $k=3$ hasta $1200$ con bloques de $2^{17}$ dan ficheros idénticos a los prefijos de las tablas principales (hechas con $2^{22}$). Esto ejercita las fronteras entre bloques.
7. **Un fallo que encontré y corregí:** la primera versión usaba contadores de 8 bits y abortó en $k=2$ al llegar a los enteros cercanos a $8\cdot10^{10}$: allí hay algún $m$ con más de 254 divisores en $(n,2n)$ para algún $n\le400\,000$. La versión final usa 16 bits y la tabla de $k=2$ se recalculó entera con ella. Las tablas de $k=4$ y $k=5$ también se hicieron con la versión final. La de $k=3$ se hizo con la de 8 bits, que por lo demás es idéntica: no abortó, así que ningún contador pasó de 254 y el resultado no depende del ancho del contador.
8. **Comprobación independiente** (Claude Opus 5.5, `comprobacion_independiente.c` y `comprobacion_independiente_reparto.py`, escritos aparte de A, B, C y D). Otra criba incremental por bloques de tamaño creciente, con su propio histograma de huecos y su propio recorrido por palabras de 64 bits; parte $[1,N^k]$ en trozos que se calculan en paralelo y se empalman cruzando los huecos de las fronteras. Coincide con C (la definición literal) en $k=2$, $n\le90$; $k=3$, $n\le22$; $k=4$, $n\le10$; y $k=5$, $n\le7$, con un trozo y con siete. Las cuatro tablas completas que produce ($k=2$ hasta $400\,000$, $k=3$ hasta $5000$, $k=4$ hasta $600$, $k=5$ hasta $160$) son **idénticas byte a byte** a las de `datos/`, $a$ y $s$ incluidos, en las 405 756 filas (unas 6,1 horas de CPU).

SHA-256 de las tablas: `k2_n2-400000.txt` 755216ec…408a6e; `k3_n2-5000.txt` 5fac3bd1…110de0; `k4_n2-600.txt` 7847bd01…9d605c; `k5_n2-160.txt` 9dcdaeb2…677222 (completos en `datos/SHA256SUMS`).

## 6. Qué queda abierto

Todo lo que pregunta Erdős. Los datos son compatibles con una cota del tipo $a_2(n)\le c\log^2n$ en el rango calculado, pero una tabla finita no dice nada sobre $n\to\infty$ (c). Cada fila de las cuatro tablas la calculan dos programas escritos por separado (A y el de la comprobación 8), que coinciden en todas; B lo confirma además en 316 valores de $n$ y D da la cota inferior $a_k(n)\ge a$ en todas las filas. No he calculado la variante de 1979 que cuenta también el hueco final hasta el siguiente elemento por encima de $n^k$.

## 7. Reproducir

```
cc -O3 -march=native -o inc693 codigo/inc693.c
cc -O3 -march=native -o direct693 codigo/direct693.c
cc -O3 -o cert693 codigo/cert693.c
cc -O3 -o codigo/m693 codigo/comprobacion_independiente.c   # comprobación 8
python3 codigo/comprobacion_independiente_reparto.py 2 400000 64 8 22 k2_b.txt && cmp k2_b.txt datos/k2_n2-400000.txt
./inc693 2 400000 > k2.txt        # unos 20 minutos en un hilo, menos de 100 MB
./inc693 3 5000 > k3.txt ; ./inc693 4 600 > k4.txt ; ./inc693 5 160 > k5.txt
./cert693 2 < k2.txt              # certificado de extremos de todas las filas
./direct693 2 255517 38953        # criba directa de un n: imprime n a s
python3 codigo/brute693.py 2 2 90 # definición literal
python3 codigo/records.py k2.txt 25000
```

`codigo/pick.py FICHERO NPUB CUENTA 693` da la muestra usada en la comprobación 4 (los récords nuevos, el último $n$ y CUENTA valores pseudoaleatorios con semilla 693).
