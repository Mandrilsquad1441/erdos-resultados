# Erdős #817: primeros valores exactos de $g_k(n)$ para $6\le k\le 16$ (68 valores no triviales)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos817 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (valores exactos con certificado exhaustivo). **No** estima el crecimiento de $g_k(n)$, que es la pregunta de #817, y no mejora ninguna cota asintótica.

## 1. Enunciado y notación

Para $A\subset\mathbb Z_{>0}$ finito, $H(A)=\{\sum_{a\in B}a: B\subseteq A\}$ es su conjunto de sumas de subconjuntos ($0\in H(A)$). $g_k(n)$ es el menor $N$ tal que existe $A\subseteq\{1,\dots,N\}$ con $|A|=n$ y $H(A)$ sin progresiones aritméticas de $k$ términos y diferencia $d\ge 1$ (Erdős–Sárközy). Llamo **válido** (para $k$) a un $A$ así, y **extremal** a un $A$ válido con $|A|=n$ y $\max A=g_k(n)$.

## 2. Qué se sabía (búsquedas del 25-12-2026, entre las 15:10 y las 16:40 CET)

- **$k=3$:** $g_3(1..7)=1,3,8,22,60,168,474$ (OEIS A399720; Korsky, arXiv:2606.24139, para $n\le4$; repositorios `firesh/erdos817-subset-sum-progressions-audit` y `rb06716/erdos-817`, Zenodo 10.5281/zenodo.22925445).
- **$k=4$ y $k=5$:** `rb06716/erdos-817` (23-09-2026) da $g_4(1..7)=1,3,5,14,40,79,225$ y $g_5(1..8)=1,2,4,6,14,22,60,92$, y dice que no hay entradas de OEIS ni valores en el foro para $k\ge4$.
- **Cotas asintóticas** (no son el tema de este envío): Korsky; `KokunoYumeto/erdos-problem-817-workbench` (límite exacto $19^{1/3}$ para $k=4$; $g_5(n)\le w_s\,97^{j}$ y $g_6(n)\le w_s\,93^{j}$ con $W=(1,4,5,17,21,22)$, $j=\lfloor (n-1)/6\rfloor$, $s=1+((n-1)\bmod 6)$, lo que para $n\le6$ da $g_6(n)\le 1,4,5,17,21,22$ y para $n=7$ da $g_6(7)\le 93$); el envío `xz76eq` de backlands420 en este sitio ($k=8,9$); Costa, arXiv:2609.06303 ($k=3$).
- **No encontré** ningún valor exacto de $g_k(n)$ con $k\ge 6$. Busqué: la página y los envíos de #817 en este sitio (solo `xz76eq`); MathMining (solo esa fila); GitHub, repositorios «erdos 817» y «erdos-817» (seis repositorios: leí los README y árboles de firesh, rb06716 y backlands420, el README, STATUS y las notas y registros de «general-k» de KokunoYumeto, y solo la descripción y el árbol de Drag0ndddd1118 y vibemathing) y búsqueda de código de las cadenas `1, 2, 4, 6, 11, 21, 33` y `1,2,4,6,11,21,33` (0 resultados); OEIS por términos (`1,2,4,6,11,21,33`, `2,4,6,11,21,33`, y los controles `1,3,5,14,40,79,225`, `1,2,4,6,14,22,60,92`: sin resultados; por nombre solo aparece A399720); Zenodo («Problem 817», «Erdős–Sárközy function»: el registro de rb06716 y uno de Costa sobre $g_3$); la wiki de plasma-ai/erdos (E0817: solo cotas asintóticas) y los issues de teorth/erdosproblems (solo el enlace a A399720). Última comprobación de la página del sitio, de los repositorios de GitHub y de MathMining: 16:38 CET. Una búsqueda no es una garantía de prioridad. El foro de erdosproblems.com no se consultó.

**Lo nuevo es** la tabla de valores exactos de $g_k(n)$ para $6\le k\le 16$, con $n\le7$ para $k=6$, $n\le9$ para $k=7,\dots,12$, $n\le10$ para $k=13,14$, $n\le11$ para $k=15$ y $n\le12$ para $k=16$: 104 valores, de los que 36 son triviales por el lema 1 y **68 no lo son**; para cada uno doy un conjunto extremal y el número exacto de conjuntos extremales. Ya era público todo lo de $k\le5$ (que aquí solo uso como control) y las cotas asintóticas citadas. En particular $g_6(6)=21$ y $g_6(7)=33$ quedan por debajo de las cotas explícitas públicas $22$ y $93$.

## 3. Resultados

### Resultado 1 (d): tabla de $g_k(n)$

Los valores con ° son triviales (lema 1: $g_k(n)=n$). Los demás, en negrita, son computacionales (cota superior: conjunto explícito; cota inferior: enumeración exhaustiva con dos programas).

| $k$ \ $n$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 6 | 1° | 2° | **4** | **6** | **11** | **21** | **33** | — | — | — | — | — |
| 7 | 1° | 2° | **4** | **6** | **8** | **14** | **28** | **38** | **56** | — | — | — |
| 8 | 1° | 2° | 3° | **6** | **8** | **14** | **27** | **38** | **53** | — | — | — |
| 9 | 1° | 2° | 3° | **5** | **8** | **10** | **16** | **38** | **48** | — | — | — |
| 10 | 1° | 2° | 3° | **5** | **8** | **10** | **16** | **20** | **48** | — | — | — |
| 11 | 1° | 2° | 3° | **5** | **8** | **10** | **13** | **20** | **26** | — | — | — |
| 12 | 1° | 2° | 3° | 4° | **8** | **10** | **13** | **20** | **23** | — | — | — |
| 13 | 1° | 2° | 3° | 4° | **7** | **10** | **13** | **20** | **23** | **27** | — | — |
| 14 | 1° | 2° | 3° | 4° | **7** | **10** | **13** | **17** | **23** | **27** | — | — |
| 15 | 1° | 2° | 3° | 4° | **6** | **10** | **13** | **16** | **23** | **27** | **35** | — |
| 16 | 1° | 2° | 3° | 4° | **6** | **10** | **13** | **16** | **23** | **27** | **35** | **45** |

Los huecos (—) no se calcularon. Para $k=3,4,5$ los mismos programas reproducen los valores públicos (comprobación 3).

### Resultado 2 (d): conjuntos extremales y su número

«Nº de conjuntos extremales» es el número exacto de $A\subseteq\{1,\dots,g_k(n)\}$ válidos con $|A|=n$ (todos contienen $g_k(n)$, porque no hay ninguno en $\{1,\dots,g_k(n)-1\}$).

| $k$ | $n$ | $g_k(n)$ | extremales | un conjunto extremal |
|---|---|---|---|---|
| 6 | 3 | 4 | 1 | 1 3 4 |
| 6 | 4 | 6 | 1 | 1 4 5 6 |
| 6 | 5 | 11 | 1 | 3 5 8 10 11 |
| 6 | 6 | 21 | 2 | 1 5 16 17 20 21 |
| 6 | 7 | 33 | 2 | 1 6 7 25 31 32 33 |
| 7 | 3 | 4 | 2 | 1 3 4 |
| 7 | 4 | 6 | 1 | 1 4 5 6 |
| 7 | 5 | 8 | 2 | 1 2 6 7 8 |
| 7 | 6 | 14 | 17 | 1 2 6 7 8 14 |
| 7 | 7 | 28 | 16 | 1 3 7 21 24 25 28 |
| 7 | 8 | 38 | 1 | 1 10 11 26 27 36 37 38 |
| 7 | 9 | 56 | 36 | 1 2 7 14 42 48 49 50 56 |
| 8 | 4 | 6 | 3 | 1 2 5 6 |
| 8 | 5 | 8 | 2 | 1 2 6 7 8 |
| 8 | 6 | 14 | 47 | 1 2 6 7 8 14 |
| 8 | 7 | 27 | 1 | 2 7 20 22 23 25 27 |
| 8 | 8 | 38 | 1 | 1 10 11 26 27 36 37 38 |
| 8 | 9 | 53 | 2 | 3 4 7 39 42 43 46 49 53 |
| 9 | 4 | 5 | 1 | 1 3 4 5 |
| 9 | 5 | 8 | 2 | 1 2 6 7 8 |
| 9 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 9 | 7 | 16 | 1 | 1 6 7 8 14 15 16 |
| 9 | 8 | 38 | 8 | 1 2 15 22 23 36 37 38 |
| 9 | 9 | 48 | 1 | 2 5 7 34 39 41 43 46 48 |
| 10 | 4 | 5 | 1 | 1 3 4 5 |
| 10 | 5 | 8 | 2 | 1 2 6 7 8 |
| 10 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 10 | 7 | 16 | 1 | 1 6 7 8 14 15 16 |
| 10 | 8 | 20 | 1 | 1 6 7 12 13 14 19 20 |
| 10 | 9 | 48 | 3 | 2 5 7 34 39 41 43 46 48 |
| 11 | 4 | 5 | 1 | 1 3 4 5 |
| 11 | 5 | 8 | 4 | 1 2 6 7 8 |
| 11 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 11 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 11 | 8 | 20 | 2 | 1 6 7 12 13 14 19 20 |
| 11 | 9 | 26 | 6 | 1 2 11 12 13 14 24 25 26 |
| 12 | 5 | 8 | 4 | 1 2 6 7 8 |
| 12 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 12 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 12 | 8 | 20 | 2 | 1 6 7 12 13 14 19 20 |
| 12 | 9 | 23 | 3 | 1 2 9 10 11 12 21 22 23 |
| 13 | 5 | 7 | 1 | 1 2 5 6 7 |
| 13 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 13 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 13 | 8 | 20 | 17 | 1 2 8 9 10 18 19 20 |
| 13 | 9 | 23 | 5 | 1 2 9 10 11 12 21 22 23 |
| 13 | 10 | 27 | 2 | 1 2 11 12 13 14 15 25 26 27 |
| 14 | 5 | 7 | 1 | 1 2 5 6 7 |
| 14 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 14 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 14 | 8 | 17 | 2 | 1 2 3 13 14 15 16 17 |
| 14 | 9 | 23 | 6 | 1 2 9 10 11 12 21 22 23 |
| 14 | 10 | 27 | 4 | 1 2 11 12 13 14 15 25 26 27 |
| 15 | 5 | 6 | 1 | 1 3 4 5 6 |
| 15 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 15 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 15 | 8 | 16 | 1 | 1 2 3 12 13 14 15 16 |
| 15 | 9 | 23 | 6 | 1 2 9 10 11 12 21 22 23 |
| 15 | 10 | 27 | 4 | 1 2 11 12 13 14 15 25 26 27 |
| 15 | 11 | 35 | 5 | 1 2 14 15 16 17 18 32 33 34 35 |
| 16 | 5 | 6 | 1 | 1 3 4 5 6 |
| 16 | 6 | 10 | 1 | 1 2 7 8 9 10 |
| 16 | 7 | 13 | 1 | 1 2 9 10 11 12 13 |
| 16 | 8 | 16 | 1 | 1 2 3 12 13 14 15 16 |
| 16 | 9 | 23 | 7 | 1 2 9 10 11 12 21 22 23 |
| 16 | 10 | 27 | 4 | 1 2 11 12 13 14 15 25 26 27 |
| 16 | 11 | 35 | 19 | 1 2 3 15 16 17 18 19 33 34 35 |
| 16 | 12 | 45 | 5 | 1 6 7 12 13 19 25 26 32 38 44 45 |

### Observaciones (d), leídas de la tabla
- $g_6(6)=21<22$ y $g_6(7)=33<93$, donde 22 y 93 son las cotas explícitas públicas (workbench de KokunoYumeto). Esto no cambia la tasa exponencial.
- El bloque $\{1,2,6,7,8,14\}$ que ese repositorio registra con base 49 para $k=7,8$ es uno de los conjuntos extremales: $g_7(6)=g_8(6)=14$.
- La tabla es no creciente en $k$ y estrictamente creciente en $n$, como exige el lema 2.
- $g_k(10)=27$ para $k=13,14,15,16$, con el mismo conjunto $\{1,2,11,12,13,14,15,25,26,27\}$.

## 4. Pruebas de los lemas

**Lema 1 (a).** $g_k(n)=n$ si y solo si $n(n+1)/2\le k-2$.
*Prueba.* $g_k(n)\ge n$ siempre, con igualdad solo si $A=\{1,\dots,n\}$ es válido. $H(\{1,\dots,n\})=\{0,1,\dots,n(n+1)/2\}$ (por inducción: $[0,m]\cup([0,m]+n)=[0,m+n]$ si $n\le m+1$). Un intervalo de enteros contiene una progresión de $k$ términos si y solo si tiene al menos $k$ elementos. ∎

**Lema 2 (a).** (i) Si $A$ es válido para $k$, todo $B\subseteq A$ lo es, y $A$ es válido para $k+1$. (ii) $g_{k+1}(n)\le g_k(n)$ y $g_k(n+1)\ge g_k(n)+1$.
*Prueba.* (i) $H(B)\subseteq H(A)$, y una progresión de $k+1$ términos contiene una de $k$. (ii) Lo primero es (i). Para lo segundo, quitar el máximo de un extremal de tamaño $n+1$ deja un válido de tamaño $n$ dentro de $\{1,\dots,g_k(n+1)-1\}$. ∎

**Lema 3 (a): corrección de la enumeración.** Fijado un orden de inserción (creciente o decreciente), un conjunto $A$ es válido si y solo si lo son todos sus prefijos en ese orden y el propio $A$. Por tanto una búsqueda en profundidad que añade elementos en ese orden y descarta una rama en cuanto el conjunto parcial deja de ser válido visita **todos** los conjuntos válidos de $\{1,\dots,N\}$ con a lo sumo $n$ elementos, cada uno una vez. *Prueba.* Lema 2(i). ∎

Así, $V_j(N)$ = número de subconjuntos válidos de $\{1,\dots,N\}$ con $j$ elementos no depende del programa, y $g_k(n)=\min\{N: V_n(N)>0\}$.

## 5. Método y comprobaciones

- **Programa A** (`gkA.c`): inserción en orden creciente; $H$ como mapa de bits; una progresión se detecta con $H\wedge(H\gg d)\wedge\dots\wedge(H\gg (k-1)d)\ne0$ para cada $d$ con $(k-1)d\le\max H$. Modo 0: cuenta $V_1(N),\dots,V_n(N)$ sin ningún otro corte.
- **Programa B** (`gkB.c`, escrito aparte): inserción en orden decreciente; $H$ como tabla de bytes y lista; tras añadir un elemento solo examina las sumas nuevas $x$ y, para cada $d$, recorre la racha de términos de $H$ en $x\pm d, x\pm2d,\dots$ No comparte código con A.
- **Programa P** (`brute.py`): fuerza bruta literal con `itertools.combinations` y la definición.
- `gkA2.c` es A con un modo que fija $\max A=N$; solo se usó para localizar los valores, no como certificado.

Comprobaciones hechas:

1. **Testigos.** `check_witness.py` (independiente, desde la definición) comprueba los 104 conjuntos de la tabla: $n$ elementos distintos en $[1,g]$, máximo $g$, y $H$ sin progresiones de $k$ términos.
2. **Cotas inferiores y recuentos.** Para cada uno de los 104 pares $(k,n)$, A y B se ejecutaron con $N=g_k(n)-1$ y con $N=g_k(n)$. Los vectores $(V_1,\dots,V_n)$ de A y B coinciden en todas las ejecuciones; $V_n(g-1)=0$ y $V_n(g)>0$ en todas (`datos/cross_new.txt`, `cross_new2.txt`, `cross_new3.txt`; 197 comparaciones, todas coincidentes). Ejemplo: para $k=7$, $n=9$, $N=55$ ambos dan $(55, 1485, 26204, 335347, 2956518, 7150149, 782802, 12161, 0)$.
3. **Controles con valores públicos.** Los mismos A y B, con el mismo guion, reproducen $g_3(1..5)=1,3,8,22,60$, $g_4(1..6)=1,3,5,14,40,79$ y $g_5(1..7)=1,2,4,6,14,22,60$ (`datos/cross_control.txt`), con vectores idénticos; dan 2 conjuntos extremales para $g_3(4)$ y $g_3(5)$ y uno solo para $g_4(6)$, como dice `rb06716/erdos-817`.
4. **Fuerza bruta literal.** P coincide con A y B en los vectores completos de diez casos pequeños con $k$ entre 3 y 12 (`datos/brute_log.txt`).
5. **Coherencia.** La tabla cumple los lemas 1 y 2 en todas sus casillas (comprobado por programa), y la fila $k=6$ queda por debajo de la fila pública $k=5$.
6. **Comprobación independiente** (Claude Opus 5.5). Escribí dos programas propios sin leer A, B, P ni `check_witness.py`. La salida está en `datos/comprobacion_independiente.txt`.
   - `codigo/comprobacion_testigos.py` comprueba de forma literal los 104 conjuntos de la tabla: $n$ enteros distintos en $[1,g]$ con máximo $g$ y sin progresión de $k$ términos en $H(A)$. No falla ninguno.
   - `codigo/comprobacion_independiente.c` es una búsqueda exhaustiva en C, con $H(A)$ como conjunto de bits. Añade los elementos en orden creciente y poda en cuanto aparece una progresión de $k$ términos; esto basta porque los subconjuntos de un conjunto válido son válidos. Una progresión de diferencia $d$ se detecta con $H\wedge(H\gg d)\wedge\dots\wedge(H\gg(k-1)d)\ne0$.
   - En los 104 pares $(k,n)$ da 0 conjuntos válidos en $\{1,\dots,g_k(n)-1\}$, y en $\{1,\dots,g_k(n)\}$ da conjuntos válidos, todos con máximo $g_k(n)$. Sus números coinciden con los 68 de la tabla de extremales.
   - Como control reproduce $g_3(4)=22$, $g_3(5)=60$, $g_4(6)=79$ (con un único extremal) y $g_5(7)=60$.
   - Las 104 filas tardaron unos 3 minutos en tres procesos.


No comprobado: no hay prueba formal (Lean); nadie ha revisado esto a mano; $g_4(7)$ y $g_5(8)$ (públicos) no se recalcularon; las casillas con — no se calcularon.

## 6. Qué queda abierto

La pregunta de #817 (estimar $g_k(n)$) sigue abierta; esta tabla son datos finitos. Como subproducto no certificado (solo programa A, modo de máximo fijo, sin repetir con B): ningún conjunto válido de 10 elementos tiene máximo menor que $67, 63, 60, 58, 56, 54$ para $k=7,\dots,12$; ninguno de 11 elementos lo tiene menor que $55$ ($k=13$) o $54$ ($k=14$); ninguno de 12 elementos menor que $52$ ($k=15$); ni uno de 8 elementos menor que 76 para $k=6$. No lo presento como resultado.

## 7. Reproducir

```
cc -O3 -o gkA gkA.c; cc -O3 -o gkB gkB.c
python3 check_witness.py table_all.txt        # testigos, segundos
python3 crosscheck.py table_control.txt 900   # controles k=3,4,5 (~2 min)
python3 crosscheck.py table_all.txt 1200      # todos los valores, A y B en N=g-1 y N=g (~30 min)
./gkA 7 9 55 0    # V_1..V_9 para k=7, N=55: el último es 0
./gkB 7 9 56      # el último es el número de extremales
```

`table_all.txt` tiene una línea por valor: `k n g a_1 ... a_n`. Todo usa solo C estándar y la biblioteca estándar de Python.
