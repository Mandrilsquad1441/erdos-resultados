# Erdős #714: $\mathrm{ex}(2r+4;K_{r,r})$ exacto para $r=10,11,12$, $\mathrm{ex}(23;K_{9,9})=226$ y $\mathrm{ex}(20;K_{7,7})=160$ (y confirmación independiente de once casillas de Bitmatico)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos714 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional, en el régimen finito $n=2r+h$ con $h$ pequeño. **No** dice nada sobre la pregunta asintótica ($r$ fijo, $n\to\infty$). Continúa la fila $n=2r+4$ hasta $r=12$ y añade una casilla con $h=5$ y otra con $h=6$. Las otras once casillas de mi tabla ya las había publicado Bitmatico (envío rswnjb); en ellas mis valores y recuentos coinciden con los suyos.

## 1. Enunciado y notación

Erdős pregunta si $\mathrm{ex}(n;K_{r,r})\gg n^{2-1/r}$. Aquí calculo valores exactos de $\mathrm{ex}(n;K_{r,r})$ con $n=2r+h$.

Sea $G$ un grafo con $n=2r+h$ vértices y $H=\overline G$ su complementario. $G$ contiene $K_{r,r}$ si y solo si hay dos $r$-conjuntos disjuntos $A,B$ sin ninguna arista de $H$ entre ellos. Llamo **$r$-unido** a un grafo $H$ en el que dos $r$-conjuntos disjuntos cualesquiera están unidos por al menos una arista. Sea
$$m_h(r)=\min\{e(H):\ H \text{ es } r\text{-unido con } 2r+h \text{ vértices}\},\qquad \mathrm{ex}(2r+h;K_{r,r})=\tbinom{2r+h}{2}-m_h(r).$$
Un grafo extremal de $\mathrm{ex}$ es el complementario de un $H$ $r$-unido con $m_h(r)$ aristas; contar unos o otros salvo isomorfismo da lo mismo.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **rolottr, repositorio `rolottr/erdos-714-krr-exact-24-and-bounds`** (25-12-2026, 13:37 UTC; sin entrada en este sitio cuando miré). Lo creó cuatro horas después de que esta tabla se publicara en nuestro repositorio (09:16 UTC), y no lo cita.
  - Da $\mathrm{ex}(24;K_{10,10})=251$, con una cota superior teórica para $n=2r+4$ y dos testigos. Es el mismo valor que el mío, obtenido por otro camino.
  - Da también los intervalos $\mathrm{ex}(26;K_{11,11})\in\{298,299\}$, $\mathrm{ex}(28;K_{12,12})\in\{350,351\}$ y $\mathrm{ex}(23;K_{9,9})\in\{225,226\}$, más otros fuera de mi tabla.
  - Mis tres valores exactos caen dentro de esos intervalos y los cierran. Para $\mathrm{ex}(20;K_{7,7})$ no da nada.
- **Bitmatico, envío rswnjb** (24-12-2026, VERIFIED el 25-12; Zenodo 10.5281/zenodo.25608696; lo vi después de escribir esto). Publica nueve valores exactos con $5\le r\le9$ y $2r+4\le n\le2r+7$, con sus recuentos de grafos extremales. Publica además 73, 84 y 100, que ya estaban en el registro de su primer paquete (Zenodo 25545932, público desde el 22-12-2026). Son 11 de mis 16 casillas: $(r,h)=(6,4)$, $(7,4)$, $(8,4)$, $(9,4)$, $(5,5)$, $(6,5)$, $(7,5)$, $(8,5)$, $(5,6)$, $(6,6)$ y $(5,7)$. Mis valores coinciden en todas, y también mis recuentos donde él los da. No reclamo ninguna de ellas.
- **$h\le1$:** informe de este sitio (/report/714, 28-07-2026).
- **$h=2$ ($n=2r+2$), todo $r$:** backlands420 (kqf535), jartox11 (pmfrqk) y Fernando Moreno Ruiz (vrh5jp), todos del 22-12-2026.
- **$h=3$ ($n=2r+3$), todo $r\ge3$:** backlands420 (799mma). Fernando Moreno Ruiz (275juv) da los valores para $r\le8$ y el número de grafos extremales para $r=2,\dots,7$: 5, 3, 23, 22, 5, 645. Bitmatico (Zenodo 10.5281/zenodo.25545931, 22-12-2026) da otra prueba de las fórmulas de $h=2$ y $h=3$.
- **$h=4$ ($n=2r+4$):** David Balsa (i2q9oj, 24-12-2026): $\mathrm{ex}(10;K_{3,3})=30$, $\mathrm{ex}(12;K_{4,4})=49$, $\mathrm{ex}(14;K_{5,5})=73$ y $100\le\mathrm{ex}(16;K_{6,6})\le101$. Su búsqueda SAT con 19 aristas no terminó. También publica la cota de promediado del lema 3(ii).
- **Columnas completas:** $r=2$ es $\mathrm{ex}(n;C_4)$ (OEIS A006855). $r=3$ es OEIS A400308 ($n\le20$). $r=4$: Bitmatico (Zenodo 25545931 y envío ty9kpf) da $n\le17$, con el número de grafos extremales, y las cotas 96–97 y 105–108 para $n=18,19$.
- **$h$ fijo y $r\to\infty$:** backlands420 (erzfbh) da $m_h(r)=r+2\sqrt{(2h-3)r/3}+O_h(1)$, sin constantes ni valores exactos para $h\ge4$.
- **No encontré** ningún valor de $\mathrm{ex}(2r+4;K_{r,r})$ con $r\ge6$ (salvo las cotas de $r=6$), ni ningún valor con $n\ge2r+5$ y $r\ge5$. Busqué en los 8 envíos de este sitio sobre #714 y en su informe; en las filas de MathMining (ninguna de Juan Beltran sobre #714); en la wiki de plasma-ai/erdos (E0714 solo registra los resultados clásicos); en los issues de teorth/erdosproblems (solo el enlace a A400308); en GitHub (repositorios «erdos 714» y los de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop, viftode4, f3rnandomoreno y alpalbayrak91-boop; búsqueda de código con «K_{6,6}», «K_{5,5}», «2r+4», «2r+5» y los valores nuevos); en OEIS (no hay sucesión para $\mathrm{ex}(n;K_{4,4})$, $\mathrm{ex}(n;K_{5,5})$ ni para la fila 73, 100, 132, 167, 207); en arXiv y en la web.

## 3. Resultados

### Resultado (d): valores exactos (en negrita, los nuevos; † = ya publicado por Bitmatico, rswnjb)

| $r$ | $n=2r+h$ | $h$ | $\mathrm{ex}(n;K_{r,r})$ | $m_h(r)$ | cota de promediado | grafos extremales (salvo isomorfismo) |
|---|---|---|---|---|---|---|
| 6 | 16 | 4 | 100 † | 20 | 19 | 22 |
| 7 | 18 | 4 | 132 † | 21 | 21 | 18 |
| 8 | 20 | 4 | 167 † | 23 | 22 | 743 |
| 9 | 22 | 4 | 207 † | 24 | 22 | 290 |
| 10 | 24 | 4 | **251** | 25 | 24 | 6 |
| 11 | 26 | 4 | **298** | 27 | 25 | no contados |
| 12 | 28 | 4 | **350** | 28 | 26 | no contados |
| 5 | 15 | 5 | 84 † | 21 | 21 | 1 |
| 6 | 17 | 5 | 112 † | 24 | 23 | 10 |
| 7 | 19 | 5 | 147 † | 24 | 24 | 1 |
| 8 | 21 | 5 | 184 † | 26 | 26 | 2 |
| 9 | 23 | 5 | **226** | 27 | 27 | 5 |
| 5 | 16 | 6 | 92 † | 28 | 24 | 6 |
| 6 | 18 | 6 | 124 † | 29 | 27 | 23 |
| 7 | 20 | 6 | **160** | 30 | 27 | 47 (solo con la comprobación 7; 11 con grado máximo $\le3$) |
| 5 | 17 | 7 | 103 † | 33 | 32 | 3 |

La «cota de promediado» es $\lceil n\,m_{h-1}(r)/(n-2)\rceil$ (lema 3(ii)). Se alcanza en 5 de las 16 casillas: $(7,4)$, $(5,5)$, $(7,5)$, $(8,5)$ y $(9,5)$.

Fila completa $n=2r+4$ para $3\le r\le12$, con los siete primeros valores ya publicados (Balsa y Bitmatico): $m_4(r)=15,17,18,20,21,23,24,25,27,28$, es decir $\mathrm{ex}(2r+4;K_{r,r})=30,49,73,100,132,167,207,251,298,350$.

**Lo nuevo es** el valor exacto en las 5 casillas en negrita de la tabla. $\mathrm{ex}(24;K_{10,10})=251$ lo publicó también rolottr el mismo día, después que nosotros. En $\mathrm{ex}(26;K_{11,11})$, $\mathrm{ex}(28;K_{12,12})$ y $\mathrm{ex}(23;K_{9,9})$, rolottr deja un intervalo de dos valores y aquí se da el exacto. Las casillas son: $\mathrm{ex}(24;K_{10,10})=251$, $\mathrm{ex}(26;K_{11,11})=298$, $\mathrm{ex}(28;K_{12,12})=350$, $\mathrm{ex}(23;K_{9,9})=226$ y $\mathrm{ex}(20;K_{7,7})=160$, con los recuentos de grafos extremales de esas casillas. Las otras 11 casillas son una comprobación independiente de las de Bitmatico (rswnjb). **Ya era público:** todo $h\le3$; $h=4$ con $r\le9$ (Balsa; Bitmatico); las casillas de Bitmatico con $h=5,6,7$; las columnas $r\le4$; la cota de promediado; la asintótica para $h$ fijo. Esos valores publicados solo los uso aquí como controles (sección 5).

### Observación (c)

En la fila $h=4$, $m_4(r)-r-2\sqrt{5r/3}$ vale entre 6,8 y 7,8 para $3\le r\le 12$. Es compatible con la asintótica de erzfbh, pero no he encontrado una fórmula cerrada que ajuste los diez valores: las diferencias $m_4(r+1)-m_4(r)$ son 2, 1, 2, 1, 2, 1, 1, 2, 1.

## 4. Lemas (a) y sus pruebas

Sea $H$ un grafo con $n=2r+h$ vértices.

**Lema 1 (criterio de componentes).** $H$ es $r$-unido si y solo si, para todo $S\subseteq V$ con $|S|=h$, ninguna unión de componentes conexas de $H-S$ tiene exactamente $r$ vértices.
*Prueba.* Si $A,B$ son $r$-conjuntos disjuntos sin aristas entre ellos, sea $S=V\setminus(A\cup B)$, con $|S|=h$. En $H-S$ cada componente cae entera en $A$ o en $B$, así que $A$ es una unión de componentes con $r$ vértices. Recíprocamente, si $U$ es una unión de componentes de $H-S$ con $|U|=r$, entonces $A=U$ y $B=V\setminus(S\cup U)$ son $r$-conjuntos sin aristas entre ellos. $\square$

**Lema 2 (criterio de vecindades).** $H$ es $r$-unido si y solo si todo $r$-conjunto $A$ cumple $|N_H[A]|\ge r+h+1$, donde $N_H[A]=A\cup N_H(A)$.
*Prueba.* Existe un $r$-conjunto $B$ disjunto de $A$ y sin aristas hacia $A$ si y solo si $V\setminus N_H[A]$ tiene al menos $r$ vértices, es decir, si y solo si $|N_H[A]|\le n-r=r+h$. $\square$

**Lema 3 (herencia).** Si $H$ es $r$-unido y $T\subseteq V$ con $|T|=t\le h$, entonces $H-T$ es $r$-unido (con $2r+h-t$ vértices).
*Prueba.* Dos $r$-conjuntos disjuntos de $V\setminus T$ están unidos por una arista de $H$, y esa arista no toca $T$. $\square$
Consecuencias, para $h\ge1$ y $H$ $r$-unido con $e$ aristas: (i) $e-\deg v=e(H-v)\ge m_{h-1}(r)$ para todo $v$, luego $\Delta(H)\le e-m_{h-1}(r)$; (ii) sumando (i) sobre los $n$ vértices, cada arista se cuenta $n-2$ veces: $(n-2)e\ge n\,m_{h-1}(r)$ (la cota de i2q9oj); (iii) todo subgrafo inducido de $H$ con $k\ge 2r$ vértices es $r$-unido.

**Lema 4 (monotonía).** Añadir aristas a un grafo $r$-unido lo deja $r$-unido. Por tanto $m_h(r)>e$ si y solo si ningún grafo $r$-unido con $n$ vértices tiene exactamente $e$ aristas. $\square$

**Lema 5 (extensión).** Sea $H$ $r$-unido con $n$ vértices y $e$ aristas, $h\ge1$, y sea $v$ un vértice de grado máximo $\Delta$. Entonces $\lceil 2e/n\rceil\le\Delta\le e-m_{h-1}(r)$, y $H-v$ es $r$-unido, tiene $e-\Delta$ aristas y grado máximo $\le\Delta$.
*Prueba.* $\Delta$ es al menos el grado medio $2e/n$; la cota superior es el lema 3(i); lo demás es el lema 3. $\square$

Por ejemplo, para $(r,h,e)=(7,4,20)$, $(5,5,20)$, $(7,5,23)$, $(8,5,25)$ y $(9,5,26)$ el intervalo del lema 5 es vacío, así que esas cotas inferiores son aritméticas.

## 5. Método y comprobaciones

Para cada $r$ calculo $m_0(r),m_1(r),\dots$ en cadena. En el nivel $h$ pruebo $e=$ (cota de promediado) $-1$, y luego $e+1,\dots$, hasta encontrar un grafo $r$-unido. Para cada $e$ uso el grado máximo $\Delta\le e-m_{h-1}(r)$ del lema 3(i) (en $h=0$, sin cota). Por el lema 4 basta mirar grafos con exactamente $e$ aristas. Todo lo que sigue usa solo los valores $m_{h-1}(r)$ calculados por los mismos programas.

- **A** (C, filtro `PRUNE` de `geng` de nauty 2.8.9): `geng` construye cada grafo añadiendo vértices, y cada grafo intermedio es un subgrafo inducido del final. Por el lema 3(iii), rechazo todo grafo intermedio con $k\ge 2r$ vértices que no sea $r$-unido. Uso el lema 1: recorro los $S$ de tamaño $k-2r$, calculo las componentes de $H-S$ con máscaras de bits y las sumas de subconjuntos de sus órdenes con un conjunto de bits.
- **B** (C, escrito aparte): el mismo generador, con un filtro que usa el lema 2: búsqueda en profundidad sobre los $r$-conjuntos $A$, manteniendo $N_H[A]$ y cortando la rama cuando $|N_H[A]|>r+h$ (solo puede crecer).
- **C** (C, sin `geng` en el paso final): para cada cota inferior nueva $m_h(r)>e$, aplica el lema 5. Para cada $\Delta$ del intervalo toma de A una lista que contiene todos los grafos $r$-unidos del nivel $h-1$ con $e-\Delta$ aristas y grado máximo $\le\Delta$ (a veces con una cota de grado mayor, lo que solo añade candidatos). Les añade un vértice unido a cada $\Delta$-subconjunto posible y comprueba cada candidato con la **definición literal**: busca en $G=\overline H$ un $r$-conjunto con al menos $r$ vecinos comunes.
- **D** (C): fuerza bruta literal sobre **todos** los grafos etiquetados $H$ con $n$ vértices y a lo sumo $e$ aristas, sin teoría ni generador.
- **E** (Python puro): para los grafos testigo construye $G$ explícitamente y comprueba con la definición que no contiene $K_{r,r}$ y que, al devolver a $G$ cualquier arista de $H$, aparece un $K_{r,r}$.

Comprobaciones:
1. **A y B dan lo mismo** en todas las casillas calculadas ($2\le r\le11$ y todos los niveles intermedios; para $r=12$, las corridas de $h=4$ con 27 aristas y de $h=3$ con 24) y las mismas listas de grafos salvo isomorfismo: 292 pares de ficheros comparados con las formas canónicas de `labelg`, sin ninguna diferencia (`datos/logs/compare_AB.log`); también coinciden las 7 listas auxiliares `L_…` de C. Los recuentos de la tabla son los de A y B. Para $(6,4)$, $(8,4)$, $(9,4)$ y $(6,5)$ los obtuve en corridas aparte con la cota de grado completa; A y B dan 22, 743, 290 y 10.
2. **Controles con valores publicados (todos coinciden):** $\mathrm{ex}(n;C_4)$ para $4\le n\le 9$ (4, 6, 7, 9, 11, 13); A400308 para $6\le n\le12$ (12, 16, 19, 24, 30, 34, 40); la columna $K_{4,4}$ de Bitmatico para $n=10,\dots,15$ (35, 41, 49, 57, 63, 71) y sus recuentos de extremales (3, 23, 1, 1, 32, 12); la fórmula de $h=2$ para $2\le r\le12$ y la de $h=3$ para $3\le r\le12$; los recuentos de 275juv para $h=3$ (5, 3, 23, 22, 5, 645 para $r=2,\dots,7$); y los tres valores de i2q9oj para $h=4$.
3. **C confirma todas las cotas inferiores nuevas.** $(6,4,19)$: los 5 grafos $r$-unidos de $(6,3)$ con 16 aristas, por 455 extensiones, dan 2 275 candidatos; ninguno sirve. $(8,4,22)$: 176 358 candidatos. $(9,4,23)$: 90 440. $(10,4,24)$: 3 498 484. $(11,4,26)$: 19 336 100 con $\Delta=3$; con $\Delta=2$ no hay ningún grafo de partida. $(12,4,27)$: 6 461 325 con $\Delta=3$ (2 209 grafos de partida); con $\Delta=2$, ninguno. $(6,5,23)$: 9 520. $(6,6,28)$: 23 800. $(7,6,29)$: 127 908 + 46 512 + 11 628. $(5,6,27)$: 66 885 + 12 012 + 5 005. $(5,7,32)$: 10 920. Ningún candidato es $r$-unido. Los otros cinco casos son aritméticos (lema 5).
4. **Sin poda:** para la casilla principal, los 1 387 860 grafos con 16 vértices, 19 aristas y grado máximo $\le3$ que da `geng` sin filtro pasan por el filtro de B; ninguno es $6$-unido.
5. **D (fuerza bruta literal)** reproduce $m_h(r)$ en $(r,h)=(2,0..4)$, $(3,0..3)$, $(4,0..2)$ y $(5,0..1)$; el mayor caso son los $\sum_{j\le10}\binom{45}{j}\approx4{,}3\cdot10^9$ grafos etiquetados con 10 vértices para $r=4$.
6. **E** comprueba un testigo de cada una de las 16 casillas de la tabla (y los tres de $(5,7)$ y tres de $(6,4)$): $G$ no contiene $K_{r,r}$ y cada arista de $H$ es necesaria.
7. **Comprobación independiente** (Claude Opus 5.5, `codigo/comprobacion_independiente.cpp`, escrito aparte y **sin nauty**). Genera los grafos $r$-unidos con $n$ vértices y $E$ aristas añadiendo un vértice de grado máximo $\Delta$ a los grafos $r$-unidos con $n-1$ vértices, $E-\Delta$ aristas y grado máximo $\le\Delta$, y elimina isomorfos con una forma canónica propia (refinamiento de colores e individualización). Controles: el número de grafos con $n\le9$ vértices (1, 2, 4, 11, 34, 156, 1044, 12 346, 274 668), $\mathrm{ex}(n;C_4)$ para $4\le n\le12$, los tres valores de i2q9oj y los recuentos de 275juv. Resultados: da los 16 valores de la tabla y, en las 13 casillas con recuento, el mismo número de grafos extremales; en $(6,4)$, $(5,5)$, $(5,6)$, $(7,4)$ y en los 11 de $(7,6)$ con grado máximo $\le3$, las mismas listas salvo isomorfismo que A. En $(7,6)$ cuenta 47 extremales en total (28 con grado máximo 4, 11 con 3 y 8 con 5). Para $(11,4)$ y $(12,4)$ comprueba que no hay ningún grafo $r$-unido con 26 y con 27 aristas (1 477 s y 5 078 s; por el lema 4 basta ese número exacto de aristas) y que los testigos de A, con 27 y 28 aristas, son $r$-unidos. Registros en `datos/logs/comprobacion_independiente/`.

## 6. Qué queda abierto

La pregunta de Erdős para $r\ge4$ fijo. En el régimen finito: una fórmula exacta para $n=2r+4$ válida para todo $r$; la casilla $(r,h)=(8,6)$, donde solo sé, con A, que $m_6(8)\ge31$, es decir $\mathrm{ex}(22;K_{8,8})\le200$; y la columna $r=5$ para $n\ge18$. El tiempo de cálculo crece con la cota de grado: en $r=11$ la corrida de 26 aristas tardó 104 s (A) y 367 s (B), y en $r=12$ la de 27 aristas, 277 s (A) y 1794 s (B).

## 7. Reproducir

Programas en `codigo/`; las salidas y listas de grafos, en `datos/`. Con `NA` la carpeta de nauty 2.8.9 ya compilada:

```
cc -O3 -I$NA -DMAXN=WORDSIZE -DWORDSIZE=32 -DPRUNE=prune714 -DSUMMARY=summ714 \
   -o geng714A $NA/geng.c prune714.c $NA/gtoolsW.o $NA/nautyW1.o $NA/nautilW1.o \
   $NA/naugraphW1.o $NA/schreier.o $NA/naurng.o
# igual con prune714B.c (-DPRUNE=prune714B -DSUMMARY=summ714B) -> geng714B
cc -O3 -o ext714 ext714.c ; cc -O3 -o brute brute.c ; cc -O3 -o filterB filterB.c
./chain3.sh 6 4 ./geng714A A      # cadena m_0..m_4 para r=6 (A); con geng714B B para B
R714=6 ./geng714A 16 19:19 -D3 out.g6           # casilla principal: 0 grafos
c++ -O3 -std=c++17 -o ci comprobacion_independiente.cpp ; ./ci min 6 4 ; ./ci cell 12 4 27   # comprobación 7
./ext714 6 3 < datos/grafos/A_r6_h3_e16.D3.g6          # método C: 0 de 2275
geng 16 19:19 -D3 | ./filterB 6                 # sin poda: 0 de 1387860
./brute 9 3 12                                   # fuerza bruta literal
python3 verify_witness.py 6 datos/grafos/A_r6_h4_e20.D3.g6
```

`chain3.sh r hmax` (escribe las listas en `../data/`) imprime, para cada $h$, cada $e$ probado, la cota de grado usada y el número de grafos $r$-unidos hallados. En $e=m_h(r)$ busca primero testigos con grado máximo $\le3$ y solo hace la corrida completa si no los encuentra. Los registros completos están en `datos/logs/`. En `datos/grafos/`, `A_r{r}_h{h}_e{e}.D{d}.g6` es la lista (formato graph6, un grafo $H$ por línea, salvo isomorfismo) de todos los grafos $r$-unidos con $2r+h$ vértices, $e$ aristas y grado máximo $\le d$ hallados por A; `B_…` es la misma lista hallada por B; `L_…` son listas auxiliares para C; `testigos/` tiene un testigo por casilla nueva. Los ficheros `*.incompleta.g6` son de corridas que paré antes de terminar (solo sirven como testigos).
