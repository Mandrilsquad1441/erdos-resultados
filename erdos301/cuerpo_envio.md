# Erdős #301: valores exactos de $f(N)$ para $86\le N\le 100$ (y confirmación independiente de $77\le N\le 85$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos301 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** dice nada sobre $\liminf f(N)/N$, que es la pregunta del problema. Amplía la tabla exacta de $f(N)$, que es pública hasta $N=85$, hasta $N=100$.

## 1. Enunciado y notación

Una **relación** en $\{1,\dots,N\}$ es un conjunto $\{a,b_1,\dots,b_k\}$ de enteros distintos con $k\ge2$ y
$$\frac1a=\frac1{b_1}+\cdots+\frac1{b_k}.$$
$A$ es **libre** si no contiene ninguna relación. $f(N)$ es el mayor tamaño de un $A\subseteq\{1,\dots,N\}$ libre (OEIS A390394). Erdős pregunta por $\liminf_{N\to\infty} f(N)/N$.

## 2. Qué se sabía (búsqueda del 25-12-2026, repetida el 26-12-2026 a las 10:20 y a las 21:20 CET)

- **OEIS A390394** da $a(1),\dots,a(74)$ (b-file hasta 74). Los términos 39 a 60 los calculó W. A. Carney (agosto de 2026, programación lineal entera con restricciones generadas de forma perezosa), y la entrada también le atribuye $a(72)=53$. $a(73)=54$ y $a(74)=55$ los añadió D. Orakwue (noviembre de 2026) con un argumento $p$-ádico.
- **$f(75)=55$**: David Balsa, envío `sa0bzi` de este sitio (24-12-2026, VERIFIED), repositorio `davidbp87-droid/erdos-301-exact-f73-f75` (CEGAR sobre SAT con CaDiCaL; el revisor rehízo la cota superior con Kissat y drat-trim).
- Cotas asintóticas (contexto, no las toco): las mejores cotas superiores que este sitio ha comprobado son de bloques de divisores (método de Della Pietra), $\approx0{,}785N$ (envío `bt5932`), y hay una cota condicional $\approx0{,}7408N$ (envío `hpvvyy`).
- **$f(76)=56$**: Aleznox, repositorio `Aleznox/erdos-301` (25-12-2026, 15:10 UTC; código escrito por IA, Muse Spark), con un testigo explícito de 56 elementos y la cota $f(76)\le f(75)+1$. Lo publicó antes de que yo enviara esto; mi valor coincide.
- **$f(76),\dots,f(85)$**: thealex9817, envío `egypt3` de este sitio (enviado el 25-12-2026, VERIFIED el 26-12-2026), repositorio `TheAlex9817/erdos-mining` (carpeta `erdos/301`, commit 3b4060b del 25-12, 21:03 UTC): $55,56,56,56,57,58,59,60,61,61,62$ para $N=75,\dots,85$. Lo publicó antes que yo. Mis valores para $77\le N\le85$ coinciden uno a uno con los suyos y **no los reclamo**; los obtuve por otro método (§4), así que valen como confirmación independiente.
- **No encontré** ningún valor de $f(N)$ para $N\ge86$ (el repositorio de thealex9817 llega a $N=85$). Busqué en los envíos de este sitio para #301 (6) y en su informe, en las filas de MathMining para #301, en la wiki de plasma-ai/erdos (E0301), en GitHub (repositorios «erdos 301», código «A390394»; también los repositorios de Balsa, rolottr, TWildberger, backlands420 los dosieres `oneski/left-to-solve-dossiers` y `techno-optimist/erdos-frontier-atlas`, y `vibemathing`), y en la OEIS (entrada y b-file).

**Lo nuevo es** la tabla exacta de $f(N)$ para $N=86,\dots,100$ (15 valores). Incluyo $N=76,\dots,85$ en la tabla solo para que se lea seguida: $f(76)$ es de Aleznox y $f(76),\dots,f(85)$ de thealex9817; mis valores coinciden con los suyos:

| $N$ | 76 | 77 | 78 | 79 | 80 | 81 | 82 | 83 | 84 | 85 | 86 | 87 | 88 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $f(N)$ | 56 | 56 | 56 | 57 | 58 | 59 | 60 | 61 | 61 | 62 | 63 | 64 | 65 |

| $N$ | 89 | 90 | 91 | 92 | 93 | 94 | 95 | 96 | 97 | 98 | 99 | 100 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $f(N)$ | 66 | 66 | 67 | 68 | 69 | 70 | 71 | 71 | 72 | 73 | 73 | 74 |

Además (sin novedad, como control) mis programas reproducen todos los valores publicados $f(6),\dots,f(76)$: los de la OEIS, el $f(75)=55$ de Balsa y el $f(76)=56$ de Aleznox, por un método distinto de los suyos.

## 3. Resultados

**Teorema 1 (d).** Los valores de la tabla son exactos.

Cada valor se apoya en dos hechos elementales (a):

- **Monotonía:** $f(N-1)\le f(N)\le f(N-1)+1$. Lo primero porque un conjunto libre de $\{1,\dots,N-1\}$ lo es en $\{1,\dots,N\}$. Lo segundo porque si $A$ es libre, $A\setminus\{N\}$ también lo es.
- **Testigo o imposibilidad:** para cada $N$ doy o bien un conjunto libre de tamaño $f(N-1)+1$ (entonces $f(N)=f(N-1)+1$), o bien una prueba de que no existe ninguno (entonces $f(N)=f(N-1)$).

Testigos. Escribo $A=\{1,\dots,N\}\setminus H$:

- $N=76$, $|A|=56$: $H=\{2,3,4,5,6,7,8,12,14,18,20,24,28,30,36,42,50,60,63,66\}$.
- $N=79,\dots,83$, $|A|=N-22$: siempre el mismo $H_{22}=\{2,3,4,5,6,7,8,9,10,11,12,14,15,16,18,20,21,22,24,28,30,39\}$.
- $N=85,\dots,89$, $|A|=N-23$: $H=H_{22}\cup\{84\}$.
- $N=91,\dots,95$, $|A|=N-24$: $H_{24}=\{2,3,4,5,6,7,8,9,10,12,14,15,16,18,20,30,33,44,56,60,70,72,78,84\}$.
- $N=97,98$, $|A|=N-25$: $H=H_{24}\cup\{32\}$.
- $N=100$, $|A|=74$: $H=\{2,3,4,5,6,7,8,9,10,11,12,14,15,16,18,20,21,22,24,28,30,32,36,40,60,78\}$.

Imposibilidades (no existe conjunto libre del tamaño indicado):

| $N$ | 75 | 77 | 78 | 84 | 90 | 96 | 99 |
|---|---|---|---|---|---|---|---|
| tamaño imposible | 56 | 57 | 57 | 62 | 67 | 72 | 74 |
| relaciones del certificado | 1081 | 1399 | 1989 | 2332 | 2912 | 3085 | 4261 |

La de $N=75$ confirma el $f(75)=55$ de Balsa. El certificado de cada imposibilidad es la lista de relaciones de `datos/pool_N.txt` (§4, lema 4).

## 4. Pruebas de los lemas

**Lema 1 (a).** En una relación $1/a=\sum 1/b_i$ con $k\ge2$, todos los $b_i$ son mayores que $a$.
*Prueba.* Cada sumando es positivo y hay al menos dos, así que $1/b_i<1/a$. $\square$

**Lema 2 (poda $p$-ádica) (a).** Fijado $a$, ordeno los candidatos $b>a$ por su mayor factor primo $P(b)$, de mayor a menor. Supongamos decididos (dentro o fuera de la suma) todos los $b$ con $P(b)\ge p$, y sea $R=1/a-\sum_{\text{elegidos}}1/b$. Si la relación existe, la valoración $p$-ádica de $R$ es $\ge0$.
*Prueba.* Los candidatos que quedan tienen $P(b)<p$, luego no son múltiplos de $p$, y su suma tiene valoración $p$-ádica $\ge0$. Esa suma debe ser $R$. $\square$

**Lema 3 (a).** Si $p$ es primo y $N/2<p\le N$, $p$ no está en ninguna relación de $\{1,\dots,N\}$.
*Prueba.* $p$ es el único múltiplo de $p$ en $\{1,\dots,N\}$. En $\sum_i 1/b_i-1/a=0$, el término con $p$ tiene valoración $-1$ y los demás $\ge0$, así que la suma tendría valoración $-1$ y no podría ser 0. $\square$
Es el mismo argumento que la OEIS usa para $a(73)$. Da directamente $f(89)=f(88)+1$ y $f(97)=f(96)+1$, que coinciden con lo calculado.

**Aritmética.** Trabajo con enteros $L/b$, con $L=\mathrm{mcm}(1,\dots,\min(N,88))$, que cumple $L<2^{123}$. Para $N\le100$ los únicos enteros que no dividen a $L$ son 89 y 97, que por el lema 3 no están en ninguna relación: el programa los excluye. Las sumas son $<4{,}2L<2^{125}$, así que no hay desbordamiento en 128 bits. La condición del lema 2 es $p^{e}\mid LR$, donde $p^e\,\|\,L$.

**Lema 4 (certificado de imposibilidad) (a).** Sea $\mathcal P$ una familia de relaciones contenidas en $\{1,\dots,N\}$. Si ningún $H$ con $|H|\le N-K$ corta a todos los conjuntos de $\mathcal P$, entonces no hay conjunto libre de tamaño $\ge K$.
*Prueba.* Si $A$ es libre y $|A|\ge K$, ningún miembro de $\mathcal P$ está contenido en $A$. Entonces $H=\{1,\dots,N\}\setminus A$ corta a todos y $|H|\le N-K$. $\square$

## 5. Método y comprobaciones

**Programa A** (C, `exact.c` y `rel.c`). Es un bucle CEGAR:

1. Busca, por ramificación y acotación exacta, un $H$ con $|H|\le N-K$ que corte a toda la familia $\mathcal P$. Ramifica sobre los elementos libres del conjunto no cortado con menos elementos libres, excluyendo en cada rama los elementos ya probados. Poda con una cota de empaquetamiento: si hay $c$ conjuntos no cortados disjuntos dos a dos, hacen falta $c$ elementos más.
2. Si no existe tal $H$, por el lema 4 la respuesta es «imposible».
3. Si existe, comprueba de forma exacta si $A=\{1,\dots,N\}\setminus H$ es libre. Para cada $a\in A$ busca relaciones $1/a=\sum1/b$ con los $b\in A$ mayores que $a$ (lema 1). La búsqueda es en profundidad por grupos de igual mayor factor primo, con la poda del lema 2 y la poda por tamaño $0\le R\le$ suma de lo que queda. Si $A$ es libre, es un testigo. Si no, añade a $\mathcal P$ hasta 6 relaciones por cada $a$ y vuelve al paso 1.

Cada $N$ arranca con la familia del $N$ anterior, y a $N=75$ se llega desde una familia construida en $N=74$.

**Programa B** (C, `hs2.c`, escrito por separado). Lee la familia final $\mathcal P$ de cada caso «imposible» y decide si existe un $H$ con $|H|\le N-K$. Ramifica de forma binaria sobre el elemento que está en más conjuntos no cortados. Propaga: un conjunto con un único elemento permitido obliga a tomarlo. Acota con un empaquetamiento construido de otra forma.

**Programa C** (Python, solo biblioteca estándar, aritmética exacta con `Fraction`).

- `verify_pool.py` comprueba que cada línea de cada familia es una relación auténtica: $1/\min R=\sum_{b\in R\setminus\{\min R\}}1/b$.
- `verify_witness.py` comprueba que cada testigo es libre con un recorrido distinto, elemento a elemento y con fracciones reducidas. No excluye el 89 ni el 97, así que también comprueba el lema 3 en los casos usados.

Comprobaciones:

1. **Testigos.** Los 19 testigos ($N=76$, $79$–$83$, $85$–$89$, $91$–$95$, $97$, $98$, $100$) son libres según A y según C.
2. **Imposibilidades.** En los 7 casos de la tabla, C comprueba que todas las relaciones de la familia son auténticas (0 fallos), y B confirma que no hay $H$ de tamaño $\le N-K$ (presupuestos de 19 a 25). B recorre entre 0,3 y 6,8 millones de nodos.
3. **Calibración con lo publicado.** `calibrar.sh` reproduce con A cada $a(N)$ de la OEIS para $6\le N\le74$: un testigo de tamaño $a(N)$ y la imposibilidad con $a(N)+1$, 69 de 69. También coincide con $f(75)=55$.
4. **Reproducibilidad.** Rehice la cadena varias veces desde cero; la última, hasta 100, con la versión final del código. Las familias de relaciones cambian de una ejecución a otra, pero los valores salen siempre iguales. La ejecución completa con todas las comprobaciones (`reproducir.sh`) tarda unos 6 minutos de CPU en un núcleo.
5. **Exploración previa.** Antes del programa A, una búsqueda heurística mía (recocido simulado con relaciones exactas añadidas sobre la marcha) encontró testigos de tamaño 56 en $N=76$ y los de $N=79$ a $83$. No encontró ninguno de tamaño 57 en $N=77$ ni en $N=78$, ni de 62 en $N=84$. No interviene en las pruebas.

6. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos sin leer A, B ni C; `codigo/comprobacion_independiente_*`, salida en `datos/comprobacion_independiente.txt`):
   - **Testigos, con otro método.** Para $N\le100$ todo entero tiene a lo sumo un primo $\ge11$, y entonces es $p\cdot m$ con $m\le9<p$. Agrupo los $b$ por ese primo: la valoración $p$-ádica obliga a que la suma de los $1/m$ elegidos (menos $1/m_a$ si $p\mid a$) sea $\equiv0\pmod p$. Lo que queda tiene denominadores que dividen a $2^6\cdot3^4\cdot5^2\cdot7^2$, así que cada pregunta «¿hay relación con $a$?» es una suma de subconjuntos entera, que decido de forma exacta con conjuntos de bits. Los 19 testigos son libres. El programa coincide con la fuerza bruta literal en 4616 casos pequeños al azar, 741 de ellos con relación.
   - **Relaciones.** Las 15 059 relaciones de los siete certificados son auténticas (fracciones exactas, todas en $\{1,\dots,N\}$ y distintas).
   - **Cortes.** Con un ramificar y acotar propio (ramifico sobre el conjunto no cortado con menos elementos permitidos y acoto con conjuntos disjuntos), ninguno de los siete certificados admite un conjunto de corte del tamaño $N-K$.

Límites: las imposibilidades descansan en dos programas míos (A y B) que operan sobre la misma familia de relaciones, y cada relación la comprueba un tercero (C). No hay certificado DRAT ni prueba en Lean. El programa está limitado a $N\le100$; me detuve ahí por tiempo, no por una barrera del método.

## 6. Qué queda abierto

El valor de $\liminf f(N)/N$ (y de $\limsup$). La tabla llega a $N=100$, donde $f(100)/100=0{,}74$, y no dice nada sobre el límite.

## 7. Reproducir

```
cd codigo
./reproducir.sh     # recompila, rehace f(75..100) y ejecuta las comprobaciones 1 y 2
./calibrar.sh       # comprobación 3: a(6..74) de la OEIS
```

Código (`codigo/`): `rel.c` (búsqueda exacta de relaciones), `exact.c` (CEGAR con ramificación y acotación), `hs2.c` (segundo programa para las imposibilidades), `verify_pool.py`, `verify_witness.py` y los dos guiones.

Datos (`datos/`): `ex_N_K.txt` (resultado de cada caso, con el testigo si lo hay), `pool_N.txt` (las familias; las de 75, 77, 78, 84, 90, 96 y 99 son los certificados), `check_*.txt` (salidas de B y C), `resumen.txt` y `calibracion_6_74.txt`.
