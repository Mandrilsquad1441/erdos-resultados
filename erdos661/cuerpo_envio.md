# Erdős #661: valores exactos $F(5)=F(6)=3$ y una cota inferior explícita para $F(n)$ con $n$ pequeño

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos661 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial; una demostración elemental asistida por una enumeración finita (114 480 patrones) y una cota por conteo. **No** decide la pregunta asintótica ($F(n)=o(n/\sqrt{\log n})$) ni dice nada nuevo para $n$ grande.

## 1. Enunciado y notación

$F(n)$ es el mínimo número de distancias distintas $d(x_i,y_j)$ sobre todas las elecciones de $2n$ puntos distintos $x_1,\dots,x_n,y_1,\dots,y_n$ del plano. Escribo $A=\{x_i\}$, $B=\{y_j\}$ (disjuntos, $|A|=|B|=n$) y llamo *distancias cruzadas* a las $d(a,b)$ con $a\in A$, $b\in B$. Erdős pregunta si $F(n)=o(n/\sqrt{\log n})$. Aquí solo trato valores pequeños de $n$.

$F$ es no decreciente: al quitar un punto de cada lado no aparecen distancias nuevas, así que $F(n-1)\le F(n)$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío `8jgnlf` de este sitio** (David Balsa, VERIFIED el 26-12-2026; lo vi a las 23:55 CET): una cota **superior** explícita, $F(L^2/2)\le D(L)$ con la coloración de tablero de ajedrez de la cuadrícula $L\times L$, tabulada hasta $L=2000$. Mis resultados son valores exactos para $n\le6$ y cotas **inferiores**; no se solapan.
- **Asintótica.** Mathialagan (Electron. J. Combin. 28(4), 2021, arXiv:1912.01883): $\Omega(n/\log n)\le F(n)\le O(n/\sqrt{\log n})$, sin constantes explícitas. El informe de este sitio (/report/661, 28-07-2026) estudia la familia de retículos desplazados y da, por ejemplo, 9 distancias para $n=16$. Hay dos envíos en el sitio (Hasegawa, xavs6m, que propone $F(n)\ge cn/\sqrt{\log n}$; López Sanz, dd3pqg, sobre dimensión 3), ambos UNVERIFIED y ambos asintóticos.
- **Cota explícita ya publicada.** Elekes, *Circle grids and bipartite graphs of distances* (Combinatorica 15, 1995): entre un conjunto de $t\ge2$ puntos y otro de $n$ hay al menos $\lceil\sqrt{n/2}\,\rceil$ distancias. Solo he leído el resumen (zbMATH, vía portal.mardi4nfdi.de/wiki/Item:Q1894698), no el artículo. Para $t=n$ da $F(n)\ge3$ desde $n=9$, $\ge4$ desde $n=19$ y $\ge5$ desde $n=33$.
- **Cota superior trivial.** Los vértices alternos de un $2n$-gono regular dan $F(n)\le\lceil n/2\rceil$ (lema 5). No la reclamo como nueva.
- **No encontré** ningún valor exacto de $F(n)$ ni una tabla para $n$ pequeño. Busqué en: el sitio (/problem/661, /report/661 y los dos envíos); las filas de MathMining; la wiki de plasma-ai/erdos (E0661, sin reclamaciones); GitHub, repositorios «erdos 661» (leí los README de aladewealth/Erdos661, vibemathing, ovolee37/erdos-661-preprints, juanfran/erdos-661-bipartite-distances, Svyable/erdos-661, KuhakuLabs/erdos-661 y llopez-s/erdos-661-bipartite-distance-energy: todos asintóticos, de dimensión superior o de formalización); los repositorios recientes de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop y viftode4 (ninguno sobre #661); issues de teorth/erdosproblems (solo el #429, que enlaza A186704); OEIS (por nombre y por términos, sin resultados pertinentes); arXiv (consulta por API, sin resultados pertinentes) y búsqueda web («bipartite distinct distances», «two distances between two sets»; de ahí salen Mathialagan y Elekes). No hice búsqueda de código en GitHub. Una búsqueda no demuestra que no exista un resultado sin indexar.

**Lo nuevo es** (i) los valores exactos $F(5)=F(6)=3$ —la cota publicada de Elekes solo da $F(5),F(6)\ge2$—, con lo que $F(n)$ queda determinado para $n\le6$: $1,1,2,2,3,3$; y (ii) la cota por conteo del teorema B, que da $F(n)\ge4$ para $n\ge16$, $\ge5$ para $n\ge25$, $\ge6$ para $n\ge37$ y $\ge7$ para $n\ge51$, antes de lo que da $\lceil\sqrt{n/2}\,\rceil$ (19, 33, 51 y 73). Ya eran públicos: la cota de Elekes, la construcción del $2n$-gono, y el orden de magnitud, donde la cota de Mathialagan es mucho mejor para $n$ grande. Los valores $F(1),\dots,F(4)$ son ejercicios; los incluyo solo para completar la tabla.

## 3. Resultados

**Teorema A** (a, con una enumeración finita exacta (d) en el paso 3 de la prueba). $F(1)=F(2)=1$, $F(3)=F(4)=2$, $F(5)=F(6)=3$. Además $3\le F(7)\le F(8)\le4$.

**Teorema B** (a). Sea $g(n,k)=r\binom{q+1}{3}+(k-r)\binom{q}{3}$ con $n=qk+r$, $0\le r<k$. Si $A,B$ tienen $n$ puntos cada uno y a lo sumo $k$ distancias cruzadas, entonces $n\,g(n,k)\le\binom n3$. En consecuencia $F(n)\ge k+1$ para todo $n>N_k$, con

| $k$ | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|
| $N_k$ | 7 | 15 | 24 | 36 | 50 | 65 | 83 | 103 | 125 |

(Para $k=2$ el teorema A mejora $N_2=7$ a $4$.) Asintóticamente esto es $F(n)\ge(1+o(1))\sqrt n$, muy por debajo de la cota de Mathialagan; su interés está solo en que es explícita.

**Tabla resultante** (cota inferior: teoremas A y B; cota superior: $\lceil n/2\rceil$):

| $n$ | 1 | 2 | 3 | 4 | 5 | 6 | 7–8 | 9–10 | 11–12 | 13–14 | 15 | 16 | 17–18 | 19–20 | 21–22 | 23–24 | 25–26 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $F(n)\ge$ | 1 | 1 | 2 | 2 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 4 | 4 | 4 | 4 | 4 | 5 |
| $F(n)\le$ | 1 | 1 | 2 | 2 | 3 | 3 | 4 | 5 | 6 | 7 | 8 | 8 | 9 | 10 | 11 | 12 | 13 |

**Certificados enteros de las cotas superiores** (d, aritmética entera exacta; cuadrados de las distancias cruzadas entre llaves):

- $n=2$: $A=\{(0,\pm1)\}$, $B=\{(\pm1,0)\}$: $\{2\}$.
- $n=4$: $A=\{(-6,0),(-3,-3),(-3,3),(0,0)\}$, $B=\{(-4,\pm1),(-2,\pm1)\}$: $\{5,17\}$.
- $n=6$: $A=\{(-3,-1),(-2,-2),(-2,0),(-1,-1),(-1,1),(0,0)\}$, $B=\{(-3,0),(-2,-1),(-2,1),(-1,-2),(-1,0),(0,-1)\}$: $\{1,5,9\}$.
- $n=8$: $A=\{(-6,0),(-4,-2),(-4,0),(-4,2),(-2,-2),(-2,0),(-2,2),(0,0)\}$, $B=\{(-5,\pm1),(-3,\pm3),(-3,\pm1),(-1,\pm1)\}$: $\{2,10,18,26\}$.

Con la monotonía dan $F(2)\le1$, $F(4)\le2$, $F(6)\le3$, $F(8)\le4$ sin usar el polígono.

## 4. Pruebas

En todo lo que sigue $A$ y $B$ son disjuntos, de $n$ puntos distintos cada uno.

**Lema 1** (a). Sean $a\ne a'$ en $A$ y $x,y>0$. Hay a lo sumo dos $b\in B$ con $d(a,b)=x$ y $d(a',b)=y$. Lo mismo con los papeles de $A$ y $B$ cambiados.
*Prueba.* Esos $b$ están en la intersección de dos circunferencias de centros distintos, que tiene a lo sumo dos puntos. $\square$

**Lema 2** (a). Para $b\ne b'$ en $B$, sea $\mathrm{Eq}(b,b')=\{a\in A: d(a,b)=d(a,b')\}$. Es el conjunto de puntos de $A$ en la mediatriz de $bb'$, luego es colineal. Si dos pares distintos $P\neq Q$ de $B$ cumplen $|\mathrm{Eq}(P)\cap\mathrm{Eq}(Q)|\ge2$, entonces $P\cap Q=\emptyset$ y $\mathrm{Eq}(P)=\mathrm{Eq}(Q)$. Lo mismo con $A$ y $B$ cambiados.
*Prueba.* Dos puntos distintos comunes obligan a que las dos mediatrices sean la misma recta $\ell$, y entonces $\mathrm{Eq}(P)=A\cap\ell=\mathrm{Eq}(Q)$. Si $P=\{b,b'\}$ y $Q=\{b,b''\}$ compartieran $b$, tanto $b'$ como $b''$ serían el simétrico de $b$ respecto de $\ell$, y $b'=b''$. $\square$

**Lema 3** (a). Si $a_1,a_2,a_3\in A$ son colineales y $b\in B$, las tres distancias $d(a_i,b)$ no son iguales. (Una circunferencia corta a una recta en a lo sumo dos puntos.) Lo mismo con $A$ y $B$ cambiados.

**Lema 4** (a). Si $a\in A$ equidista de tres puntos de $B$, es su circuncentro; en particular dos puntos distintos de $A$ no pueden equidistar ambos (cada uno con su radio) de los mismos tres puntos de $B$.
*Prueba.* Tres puntos distintos de una circunferencia no son colineales y tienen un único circuncentro. $\square$

**Lema 5** (a, conocido). $F(n)\le\lceil n/2\rceil$.
*Prueba.* En el $2n$-gono regular de radio 1, $A$ = vértices pares, $B$ = vértices impares. Las distancias cruzadas son $2\sin(\pi j/2n)$ con $j$ impar, y $j$, $2n-j$ dan la misma; quedan los impares $j\le n$, que son $\lceil n/2\rceil$. $\square$

### Prueba del teorema A

*$n\le4$.* $F(1)=1$ y $F(2)\ge1$ son triviales; $F(2)\le1$ y $F(4)\le2$ por los certificados. Si $n=3$ tuviera una sola distancia cruzada, los tres puntos de $A$ equidistarían de los tres de $B$, contra el lema 4. Así $2\le F(3)\le F(4)\le2$.

*$F(6)\le3$, $F(8)\le4$* por los certificados (o por el lema 5), y $F(5)\le F(6)$, $F(7)\le F(8)$.

*$F(5)\ge3$.* Supongamos $n=5$ con a lo sumo dos distancias cruzadas. No puede haber una sola (como en $n=3$). Sean $r\ne s$ las dos, y $M$ la matriz $5\times5$ con $M_{ij}=0$ si $d(a_i,b_j)=r$ y $1$ si es $s$.

*Paso 1 (condiciones necesarias sobre $M$).*
- (C) Por el lema 1: para dos filas cualesquiera, cada uno de los cuatro patrones $(0,0),(0,1),(1,0),(1,1)$ aparece en a lo sumo dos columnas; y lo mismo para dos columnas cualesquiera.
- (L1) Por el lema 2, con $\mathrm{Eq}(j,j')$ = conjunto de filas donde las columnas $j,j'$ coinciden: si dos pares distintos de columnas tienen conjuntos $\mathrm{Eq}$ con al menos dos filas comunes, los pares son disjuntos y los conjuntos iguales. Lo mismo traspuesto.
- (L2) Por los lemas 2 y 3: dentro de un $\mathrm{Eq}(j,j')$ ninguna columna tiene tres filas con el mismo valor. Lo mismo traspuesto.

*Paso 2 (enumeración, (d)).* De las $2^{25}$ matrices, 114 480 cumplen (C); de ellas 110 880 violan (L1) o (L2) (38 880 y 72 000 según cuál de las dos detecta primero el programa). Quedan 3600, y las 3600 son la órbita, por permutaciones de filas y de columnas, intercambio $0\leftrightarrow1$ y trasposición, de

$$T=\begin{pmatrix}0&0&0&0&1\\0&0&1&1&0\\0&1&0&1&0\\1&0&1&0&0\\1&1&0&0&0\end{pmatrix}\qquad(\text{filas }a_0,\dots,a_4;\ \text{columnas }b_0,\dots,b_4).$$

Las tres condiciones y el argumento del paso 3 son simétricos respecto de esas operaciones (intercambiar $r$ y $s$, renombrar puntos, cambiar $A$ por $B$), así que basta excluir $T$.

*Paso 3 ($T$ no es realizable, (a)).* Llamo $\rho$ a la distancia del valor 0 y $\sigma$ a la del valor 1. En $T$: $\mathrm{Eq}(b_0,b_1)=\mathrm{Eq}(b_2,b_3)=\{a_0,a_1,a_4\}$ y $\mathrm{Eq}(b_0,b_2)=\mathrm{Eq}(b_1,b_3)=\{a_0,a_2,a_3\}$. Luego la recta $L=a_0a_1$ es mediatriz de $b_0b_1$ y de $b_2b_3$, y la recta $L'=a_0a_2$ es mediatriz de $b_0b_2$ y de $b_1b_3$. $L\ne L'$ (si no, $b_1=b_2$). La simetría respecto de $L$ seguida de la de $L'$ lleva $b_0\mapsto b_1\mapsto b_3$; en el otro orden, $b_0\mapsto b_2\mapsto b_3$. Son los giros de centro $a_0$ y ángulos $2\theta$ y $-2\theta$, con $\theta$ el ángulo entre las rectas; coinciden en $b_0\ne a_0$, así que $4\theta\equiv0$ y, como $L\neq L'$, las rectas son perpendiculares. Tomo $a_0=(0,0)$, $L$ el eje $x$, $L'$ el eje $y$: $b_0=(p,q)$, $b_1=(p,-q)$, $b_2=(-p,q)$, $b_3=(-p,-q)$ con $pq\ne0$ y $\rho^2=p^2+q^2$ (fila $a_0$).
- $a_1=(x,0)$ con $x\ne0$ y $d(a_1,b_0)=\rho$: $(x-p)^2+q^2=p^2+q^2$, luego $x=2p$. Y $d(a_1,b_2)=\sigma$: $\sigma^2=9p^2+q^2$.
- $a_2=(0,y)$ con $y\neq0$ y $d(a_2,b_0)=\rho$: $y=2q$. Y $d(a_2,b_1)=\sigma$: $\sigma^2=p^2+9q^2$. Por tanto $p^2=q^2$.
- $a_4=(x',0)$ con $d(a_4,b_2)=\rho$ y $x'\ne0$: $x'=-2p$.
- $b_4$ dista $\rho$ de $a_1,a_2,a_4$ (columna $b_4$). Pero $a_1=(2p,0)$, $a_2=(0,2q)$, $a_4=(-2p,0)$ con $|p|=|q|$ no son colineales y están en la circunferencia de centro $(0,0)$ y radio $2|p|$; el único punto equidistante de los tres es el origen, a distancia $2|p|\ne\sqrt2\,|p|=\rho$. Contradicción. $\square$

Así $F(5)\ge3$, y por monotonía $3\le F(5)\le F(6)\le3$ y $F(7)\ge3$. $\blacksquare$

### Prueba del teorema B

Supongamos a lo sumo $k$ distancias cruzadas. Para $a\in A$ sea $d_c(a)$ el número de $b$ a la distancia $c$; $\sum_c d_c(a)=n$. El punto $a$ equidista de $\sum_c\binom{d_c(a)}3$ ternas de $B$, y por convexidad de $\binom x3$ en enteros esa suma es al menos $g(n,k)$ (reparto equilibrado). Por el lema 4 cada terna de $B$ cuenta para a lo sumo un $a$. Luego $n\,g(n,k)\le\binom n3$. El programa `cert.py` calcula $N_k=\max\{n: n\,g(n,k)\le\binom n3\}$; como $F$ es no decreciente, $F(n)\ge F(N_k+1)\ge k+1$ para $n>N_k$. $\blacksquare$

## 5. Método y comprobaciones

1. **Dos programas independientes para el paso 2.** `ver1.py` (Python) enumera los conjuntos de 5 filas distintas compatibles dos a dos, comprueba las columnas y aplica (L1), (L2): 954 conjuntos de filas ($\times5!=114\,480$ matrices), 324 caen por L1, 600 por L2 y quedan 30. `ver2.c` (C, escrito aparte, con máscaras de bits) recorre las $2^{25}$ matrices una a una: 114 480 admisibles, 38 880 + 72 000 eliminadas, 3600 supervivientes, y comprueba que las 3600 están en la órbita de $T$ (que tiene exactamente 3600 elementos, generada por fuerza bruta con las $2\cdot2\cdot120\cdot120$ operaciones). Los recuentos coinciden: $324\cdot120=38\,880$, $600\cdot120=72\,000$, $30\cdot120=3600$.
2. **Control de que los lemas no eliminan de más.** Para $n=4$ (`enum2.py 4` y `lem.py`), (C) deja 16 clases de patrones y los lemas eliminan 5; entre las 11 que quedan están las tres para las que encontré realizaciones numéricas, incluido el patrón de los dos cuadrados del octógono regular. Para $n=5$ los mismos dos programas dan 9 clases, de las que queda una, la de $T$.
3. **Certificados.** `cert.py` recalcula con enteros los conjuntos de distancias de los cuatro certificados, comprueba el recuento del $2n$-gono para $n\le20$ (de forma combinatoria y con coordenadas en coma flotante), comprueba $g(n,k)$ contra un mínimo por fuerza bruta sobre todas las particiones para $n\le30$, $k\le5$, y calcula $N_k$.
4. **Búsqueda en retículos como control externo** (d; no se usa en ninguna prueba). `bic.c` busca $K_{n,n}$ con a lo sumo $k$ normas cruzadas en los retículos de formas $u^2+v^2$, $u^2+uv+v^2$, $u^2+2v^2$, con $a_0=0$, vectores $b-a_0$ con $|u|,|v|\le6$ y norma $\le72$, y todos los subconjuntos de $k$ normas. Para $n=5$, $k=2$: ninguno, de acuerdo con el teorema A. Para $n=7$, $k=3$: ninguno (2600, 1771 y 5900 ternas de normas). Para $n=4,k=2$; $n=6,k=3$; $n=8,k=4$ sí encuentra ejemplos (de ahí salen los certificados).
5. **Evidencia numérica** (c; no se usa; `lm2.py`, necesita numpy). Para cada una de las 9 clases de patrones admisibles de $n=5$, 1500 arranques aleatorios de Levenberg–Marquardt no dieron ninguna solución con puntos distintos y $r\ne s$; para $n=4$ el mismo programa encuentra soluciones en 3 clases.
6. **Revisión adversaria.** Comprobé que (C), (L1), (L2) solo usan que los puntos de cada lado son distintos y que color igual equivale a distancia igual; que el caso de una sola distancia queda cubierto aparte; y que el paso 3 no usa $\rho\ne\sigma$.
7. **Comprobación independiente** (Claude Opus 5.5, `comprobacion_independiente.c`, escrito aparte de `ver1.py` y `ver2.c`). Recorre las $2^{25}$ matrices y aplica (C), (L1) y (L2) a $M$ y a $M^T$ tal como salen de los lemas 1–3. Da los mismos recuentos: 114 480 cumplen (C), 38 880 y 72 000 caen por (L1) y (L2), y quedan 3600 matrices, todas en la órbita de $T$ (3600 elementos, ninguno de los cuales viola las condiciones). También revisé a mano el paso 3 (las dos simetrías, la perpendicularidad y las coordenadas) y recalculé los $N_k$ y las cotas del $2n$-gono para $n=4,6,8$.

## 6. Qué queda abierto

- $F(7)$ y $F(8)$: son 3 o 4. La búsqueda en retículos del punto 4 no encontró $K_{7,7}$ con tres distancias, lo que sugiere $F(7)=4$, pero no lo demuestra. El método del teorema A (enumerar coloraciones y aplicar los lemas) es en principio aplicable con tres colores, pero no lo he hecho.
- Si $F(n)=\lceil n/2\rceil$ para algún rango mayor de $n$. Para $n$ grande es falso (los retículos dan $O(n/\sqrt{\log n})$), pero no sé dónde se produce el primer cruce.
- La pregunta de Erdős queda intacta.

## 7. Reproducir

```
python3 codigo/ver1.py        # 954 conjuntos de filas; L1: 324, L2: 600, quedan 30
cc -O2 -o ver2 codigo/ver2.c && ./ver2
#  admissible=114480 killed_by_L1=38880 killed_by_L2=72000 survivors=3600 survivors_in_orbit_of_T=3600 orbit_size=3600
python3 codigo/cert.py        # certificados, 2n-gono, g(n,k), tabla de N_k
python3 codigo/enum2.py 5 > clases5.txt && python3 codigo/lem.py 5 clases5.txt   # 9 clases, queda una
cc -O3 -o ci codigo/comprobacion_independiente.c && ./ci   # comprobación 7
cc -O3 -o bic codigo/bic.c && ./bic 1 0 1 6 7 3 72    # argumentos: a b c W n k norma_max (forma a u^2+b uv+c v^2)
```

Los tres primeros tardan menos de un segundo cada uno; cada ejecución de `bic` tarda unos segundos. Las salidas están en `datos/`.
