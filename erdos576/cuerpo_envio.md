# Erdős #576: cotas inferiores explícitas nuevas para $\mathrm{ex}(n;Q_3)$ en 16 valores de $n$ entre 43 y 60

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos576 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: grafos explícitos sin $Q_3$ que mejoran la mejor cota inferior publicada de $\mathrm{ex}(n;Q_3)$ en 16 valores de $n$. **No** dice nada sobre el orden de crecimiento (la pregunta del problema), ni sobre la optimalidad de ningún valor.

## 1. Enunciado y notación

$Q_3$ es el cubo: 8 vértices $\{0,1\}^3$, 12 aristas entre palabras que difieren en una coordenada. $\mathrm{ex}(n;Q_3)$ es el máximo número de aristas de un grafo simple con $n$ vértices que no contiene $Q_3$ como subgrafo (no necesariamente inducido). El problema pide el orden de crecimiento; para el cubo se sabe $(\tfrac12+o(1))n^{3/2}\le \mathrm{ex}(n;Q_3)=O(n^{8/5})$ (Erdős–Simonovits 1970) y la pregunta sigue abierta. Este envío solo trata valores finitos de $n$.

## 2. Qué se sabía (búsqueda del 24 y 25 de diciembre de 2026; última revisión el 25-12-2026 hacia las 02:00 CET)

- **OEIS A402951** (30-11-2026): valores exactos para $n\le19$ (…, 60, 65, 71, 76 en $n=16,\dots,19$). Es la única sucesión de OEIS sobre $Q_3$ que encontré (búsquedas por nombre y por tramos de valores).
- **HaogeBob/erdos576-cube** (último cambio 24-11-2026): valores exactos $n=8,\dots,14$ (SAT) y una tabla de cotas inferiores para $15\le n\le50$ con los grafos en `data/lower-bounds/m_best_n<N>.json`, hallados por búsqueda local; el propio README dice que para $n\ge41$ se calculó poco. Su artículo (`paper-src/cube-free-furedi.tex`) da además tres familias explícitas: si $H$ es un grafo sin $C_4$ con $N$ vértices y $e$ aristas, (A) da $n=2N$, $4e+N$ aristas; (B) da $n=2N+1$, $4e+2N$; (C) da $n=2N+1$, $4e+2N+|S|$, con $S$ los vértices de $H$ que no están en ningún triángulo.
- **rolottr/erdos-576-cube-turan-lower-bounds** (commit e8c1444, 24-12-2026): $+1$ sobre HaogeBob en $n=43,44,49$ (249, 256, 296) y primeros valores para $n=51,\dots,60$ (314, 322, 331, 339, 347, 355, 364, 373, 382, 392).
- **Aleznox/erdos-576** (24-12-2026): $\mathrm{ex}(20;Q_3)\ge83$, igual que HaogeBob.
- **davidbp87-droid/erdos-576-cube-exact-small** y el envío **1utu5k** de este sitio: valores exactos $n=8,\dots,11$ (DRAT). El envío **89b7rd** trata $Q_k$ con $k\ge10$, no el cubo.
- Sin nada sobre estos valores: el informe /report/576 (problema saltado), las filas de MathMining (solo 1utu5k y 89b7rd), la wiki de plasma-ai/erdos (E0576 abierto, sin reclamaciones), los issues de teorth/erdosproblems (el #578 solo enlaza A402951), la búsqueda de repositorios de GitHub «erdos-576» y «erdos 576» (los demás tratan $Q_3$ menos una arista, en Lean, o solo enuncian el problema), y una búsqueda de código en GitHub («Q3-free graph edges», «ex(n; Q3)», «erdos 576 Q3»), que solo devolvió HaogeBob y artículos sobre densidades de Turán dentro del hipercubo, otro problema.
- **Valores derivables de lo publicado.** Además de las tablas, calculé lo que se obtiene sin búsqueda: (i) quitar un vértice de grado mínimo de un grafo publicado, o añadir un vértice de grado 2 (lema 3); (ii) las familias A y B con $e=\mathrm{ex}(N;C_4)$ de OEIS A006855; (iii) la familia C sobre los grafos de polaridad $ER_q$ ($q=2,3,4,5$), sobre $ER_5$ menos $k$ vértices y sobre extensiones de $ER_5$. La columna «derivable» de la tabla es el máximo de todo eso (programa `baseline.py`).

## 3. Resultado (d)

Para cada $n$ de la tabla hay un grafo explícito con $n$ vértices y $m$ aristas sin $Q_3$ (fichero `datos/testigos/n<n>_m<m>.txt`). Por tanto $\mathrm{ex}(n;Q_3)\ge m$.

| $n$ | mejor publicado | mejor derivable | **nuevo** $m$ | ganancia | $m/n^{3/2}$ |
|---|---|---|---|---|---|
| 43 | 249 (rolottr) | 249 | **250** | +1 | 0,8866 |
| 44 | 256 (rolottr) | 256 | **257** | +1 | 0,8806 |
| 45 | 264 (HaogeBob) | 264 | **265** | +1 | 0,8779 |
| 47 | 280 (HaogeBob) | 280 | **281** | +1 | 0,8721 |
| 48 | 288 (HaogeBob) | 288 | **289** | +1 | 0,8690 |
| 49 | 296 (rolottr) | 296 | **297** | +1 | 0,8659 |
| 50 | 305 (HaogeBob) | 305 | **306** | +1 | 0,8655 |
| 51 | 314 (rolottr) | 314 | **315** | +1 | 0,8649 |
| 52 | 322 (rolottr) | 322 | **323** | +1 | 0,8614 |
| 54 | 339 (rolottr) | 339 | **340** | +1 | 0,8568 |
| 55 | 347 (rolottr) | 347 | **349** | +2 | 0,8556 |
| 56 | 355 (rolottr) | 355 | **359** | +4 | 0,8567 |
| 57 | 364 (rolottr) | 364 (también familia C sobre $ER_5$ menos 3 vértices) | **367** | +3 | 0,8528 |
| 58 | 373 (rolottr) | 373 | **376** | +3 | 0,8512 |
| 59 | 382 (rolottr) | 383 (familia C sobre $ER_5$ menos 2 vértices) | **387** | +4 | 0,8540 |
| 60 | 392 (rolottr) | 394 (familia C sobre $ER_5$ menos 1 vértice, $n=61$, quitando un vértice de grado mínimo) | **395** | +1 | 0,8499 |

«Ganancia» es la diferencia con el máximo de las dos columnas anteriores. Respecto de la tabla publicada las ganancias son las mismas salvo en $n=59$ (+5) y $n=60$ (+3). Cada testigo es además maximal: añadir cualquier no-arista crea un $Q_3$ (comprobación 3).

En los demás valores con $37\le n\le60$ ($n=37,\dots,42$, $46$, $53$) mis grafos solo igualan el valor publicado, así que no reclamo nada allí; para $n\le36$ no hice una búsqueda seria.

**Lo nuevo es** la cota $\mathrm{ex}(n;Q_3)\ge m$ en las 16 filas de la tabla, con su grafo testigo: cada valor supera en 1 a 4 aristas el máximo entre el mejor valor publicado que encontré y todo lo que pude derivar de lo publicado (columna «derivable»). Lo ya publicado son los valores exactos para $n\le19$, las tablas de HaogeBob ($n\le50$) y rolottr ($n\le60$) y las familias A, B y C; aquí solo los uso como comparación.

## 4. Lemas

**Lema 1 (a).** $Q_3$ es $K_{4,4}$ menos un emparejamiento perfecto.
*Prueba.* Las clases de paridad de peso $\{000,011,101,110\}$ y $\{001,010,100,111\}$ forman una bipartición. Cada vértice es adyacente a los tres de la otra clase salvo a su antípoda (que está en la otra clase), y la antipodia es un emparejamiento perfecto. $\square$

**Lema 2 (a).** $G$ contiene $Q_3$ si y solo si hay cuatro vértices distintos $x_1,\dots,x_4$ y cuatro vértices distintos $y_1,\dots,y_4$ fuera de $\{x_i\}$ con $y_i\in\bigcap_{j\ne i}N(x_j)$ para cada $i$. Esto equivale a que los conjuntos $T_i=\bigcap_{j\ne i}N(x_j)\setminus\{x_1,\dots,x_4\}$ tengan un sistema de representantes distintos, es decir (Hall) $|\bigcup_{i\in I}T_i|\ge|I|$ para todo $I\ne\emptyset$.
*Prueba.* Es el lema 1 escrito con $y_i$ el vértice no adyacente (en la copia) a $x_i$. $\square$

**Lema 3 (a).** $\mathrm{ex}(n+1;Q_3)\ge\mathrm{ex}(n;Q_3)+2$.
*Prueba.* Un vértice nuevo con dos vecinos no puede estar en una copia de $Q_3$, que es 3-regular. $\square$

**Lema 4 (a; solo lo usa la búsqueda).** Sea $H$ sin $Q_3$ y $H'$ el resultado de añadir un vértice $v$ unido a un conjunto $S$. $H'$ contiene $Q_3$ si y solo si $H$ contiene una copia de $Q_3$ menos un vértice (centro $c$, tres vecinos $m_1,m_2,m_3$ de $c$, y $a_{ij}$ vecino común de $m_i,m_j$, los siete distintos) con $\{a_{12},a_{13},a_{23}\}\subseteq S$.
*Prueba.* Por transitividad de vértices de $Q_3$, $v$ hace de $000$; sus vecinos en la copia son $100,010,001$, y el resto de la copia es $Q_3-000$ dentro de $H$. $\square$

Los resultados de la sección 3 no dependen de los lemas 3 y 4: cada testigo se comprueba entero (sección 5).

## 5. Método y comprobaciones

**Búsqueda** (`q3vtx.c`, `q3vtx2.c`, C). Recocido simulado sobre grafos sin $Q_3$ con dos movimientos: (1) añadir una no-arista $e$ y quitar un conjunto que corte todas las copias de $Q_3$ por $e$ (las copias se enumeran anclando $e$ como arista $x_1y_2$ de la descripción del lema 1); (2) reinsertar un vértice: borrar sus aristas y unirlo a un conjunto máximo $S$ que no contenga ninguna terna del lema 4 (conjunto independiente máximo en un hipergrafo 3-uniforme, por ramificación y poda con límite de nodos). Semillas: los grafos publicados, los de $n\pm1$ (quitando un vértice de grado mínimo o añadiendo uno) y grafos de la familia C sobre $ER_5$. Unos 60–150 s de CPU por valor de $n$. La búsqueda no forma parte de la prueba.

**Comprobaciones** (`verificacion.txt`):

1. **Detector B** (`verB.c`, C): recorre los $\binom n4$ conjuntos $X$ y aplica el criterio de Hall del lema 2. Comprueba además que el fichero es un grafo simple con el número de aristas declarado. Todos los testigos: PASS.
2. **Detector C** (`verC.py`, Python sin dependencias, escrito aparte): busca inmersiones de $Q_3$ vértice a vértice (orden $0,\dots,7$, cada vértice entre los vecinos comunes de los ya colocados), sin máscaras de bits ni el lema 1. Todos los testigos: PASS.
3. **Detector de la búsqueda** (anclado en aristas, `q3ls3.c`): revisa cada arista de cada testigo; 0 copias. Al intentar después añadir cada no-arista (en orden aleatorio) no añade ninguna, así que cada testigo es maximal.
4. **Controles positivos:** $Q_3$ (1 copia, 48 inmersiones), $K_8$ (840 copias), $K_{4,4}$ (24 copias) y un $Q_3$ plantado en un grafo aleatorio de 30 vértices: B y C lo detectan. **Controles negativos:** $K_7$, $Q_3$ menos una arista, $K_2\vee2K_5$ (12 vértices, 41 aristas $=\mathrm{ex}(12;Q_3)$): ambos dan PASS.
5. **Control por testigo:** a cada testigo le añado una no-arista elegida al azar (semilla fija, `plus_edge.py`); B y C encuentran un $Q_3$ en los 16 casos.
6. **Coherencia:** B da PASS en los 49 grafos publicados de HaogeBob (36) y rolottr (13) y en los grafos de la familia C que uso para comparar. Desde cero, con 6 s por valor, la búsqueda alcanza exactamente los valores exactos de A402951 para $n=12,\dots,19$ (41, 45, 50, 55, 60, 65, 71, 76) sin superarlos nunca, y en $n=20$ y $n=26$ llega a 83 y 125, los valores de HaogeBob.
7. **Sumas SHA-256** de los testigos en `datos/SHA256SUMS`.

## 6. Qué queda abierto

- El orden de crecimiento de $\mathrm{ex}(n;Q_3)$ (exponente entre $3/2$ y $8/5$): no se toca.
- Ningún valor de la tabla se afirma óptimo; no hay cotas superiores nuevas.
- **Límite de la comparación (c).** La columna «derivable» usa las familias A y B con cualquier grafo extremal sin $C_4$ (basta conocer $\mathrm{ex}(N;C_4)$) y la familia C solo sobre $ER_q$ y sobre $ER_5$ menos 1, 2 o 3 vértices (todas las elecciones, comprobado exhaustivamente). La familia C sobre otro grafo sin $C_4$ con muchos vértices fuera de triángulos podría dar más; no conozco ninguno publicado ni lo he descartado. En $n=60$ el margen sobre la familia C es de una sola arista.
- **Más allá de $n=60$ no reclamo nada.** Ahí la familia C sobre $ER_5$ es muy fuerte: da 428 aristas en $n=63$ y, quitando vértices de grado mínimo, 416 en $n=62$ y 405 en $n=61$. Mi búsqueda solo iguala esos valores y no sale de esos grafos (ningún movimiento de los dos tipos los mejora). En $n=64,66,67,68,70$ encontré grafos (433, 447, 455, 464, 484 aristas) por encima de todo lo que derivé, pero el margen es pequeño frente a lo que la familia C podría dar con grafos extremales sin $C_4$ de 32 a 35 vértices, que no tengo; por eso no los incluyo. Calcular bien esa familia para $N\ge32$ sería el siguiente paso natural.

## 7. Reproducir

```
cc -O2 -o verB codigo/verB.c
for f in datos/testigos/*.txt; do ./verB $f; python3 -I codigo/verC.py $f; done
zsh codigo/verify_all.sh datos/testigos      # B, C y el control G+e de cada testigo
python3 -I codigo/verC.py datos/controles/q3.txt --count   # 48 inmersiones
```

La búsqueda: `cc -O3 -march=native -o q3vtx2 codigo/q3vtx2.c -lm`, luego `./q3vtx2 n semilla.txt prefijo segundos rng 0.25 0.08 2000000 0.002 200000` (`-DBIG` para $n>64$). `codigo/driver3.sh` encadena valores de $n$. La columna «derivable» sale de `codigo/baseline.py` (con `er.py`, `famseeds.py`, `erext.py`; los grafos usados están en `datos/derivados/`); lee los JSON públicos de HaogeBob y rolottr, cuyas rutas hay que ajustar. `datos/tabla_comparacion.csv` tiene la comparación para $20\le n\le70$. Formato de los testigos: primera línea `n m`, luego `m` líneas `u v` con vértices $0,\dots,n-1$.
