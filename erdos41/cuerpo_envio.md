# Erdős #41: umbrales finitos exactos de densidad para conjuntos $B_3$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos41 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (valores exactos finitos y una reformulación finita). El problema sigue abierto.

## 1. Enunciado y notación

Un conjunto $A\subseteq\mathbb N=\{1,2,\dots\}$ es $B_3$ si las sumas $a+b+c$ con $a\le b\le c$ en $A$ son todas distintas. Escribo $A(N)=|A\cap[1,N]|$. Erdős pregunta si todo $B_3$ infinito cumple $\liminf A(N)/N^{1/3}=0$.

Para $c>0$ y enteros $1\le X\le Y$ digo que $A$ es **$c$-denso en $[X,Y]$** si $A(N)\ge cN^{1/3}$ para todo entero $N$ con $X\le N\le Y$. Defino

$$Y^*(c,X)=\sup\{Y\ge X-1:\ \text{existe un conjunto } B_3 \text{ que es } c\text{-denso en } [X,Y]\}$$

(con $Y=X-1$ la condición es vacía). Es decir: **todo** conjunto $B_3$, finito o infinito, tiene algún $N\in[X,\,Y^*(c,X)+1]$ con $A(N)<cN^{1/3}$, y hay un conjunto $B_3$ que aguanta hasta $Y^*(c,X)$. Para $c>1$ tomo $X\ge2$, porque $A(1)\le1<c$.

$D(k)$ es el menor diámetro de un $B_3$ de $k$ elementos (OEIS A227358).

## 2. Qué se sabía

Búsqueda hecha el 27 de diciembre de 2026: primera pasada entre las 07:30 y las 08:25 CET, repetición a las 09:48 CET y otra a las 11:49 CET, justo antes de entregar. Miré la página del problema 41 de erdosproblemaday.com y sus 3 envíos, la del problema 241 y sus 8 envíos (uno, b2mzf3, es de Juan Beltran y trata diámetros de $B_3$ con $k=29$ a $48$), GitHub (repositorios y código, con README y notas), OEIS y la literatura. No leí erdosproblems.com.

- **Cotas asintóticas del $\liminf$** (para todo $B_3$ infinito): Green (2001) da $\le(7/2)^{1/3}\approx1{,}518$ para conjuntos finitos; Parobek (nov. 2026) $\le1{,}1999$; Voskresenskii (Zenodo 25465347) $<53/46\approx1{,}1522$; Italiano (envíos 5ufbkv y ftqc67, veredicto PARTIAL; Zenodo 25507944) $<1{,}13855$. Ninguna da un $N$ explícito y ninguna dice nada para $c\le1{,}138$.
- **Valores de $D(k)$:** exactos hasta $k=11$ ($D(11)=445$, Kwaczyński, 2026). Para $k\ge12$ solo cotas: tabla de O'Bryant (arXiv:2308.12406), $D(13)\le1013$, $D(15)\le1873$; $D(12)\le670$ (envío 2tdj2w en #241); $D(13)\le1200$ (envío 09yozk de David Balsa en #41, peor que O'Bryant, como ya dijo el revisor).
- **Notas de otros** (dhhjejjd/erdos-b3-density, doublegate/Erdos_41): tratan ventanas y envolventes de forma asintótica. tunaovul/erdos41-even-lean formaliza en Lean el caso par ($B_{2k}$, Chen 1993), que no cubre $B_3$. No encontré en ningún sitio los umbrales finitos $Y^*(c,X)$ ni un cálculo exhaustivo equivalente.

## 3. Resultados

**Lo nuevo es** el cálculo exacto de $Y^*(c,X)$: 23 valores con $X=2$ (tabla 1) y 752 valores con $X$ variable (tabla 2), más la reformulación del resultado 1 (elemental; no la encontré escrita, pero es un argumento de compacidad estándar y no la cuento como mérito). Lo que ya cubría lo publicado: para $c\ge1{,}14$ la *finitud* de $Y^*(c,X)$ se deduce de la cota de Italiano (si se da por buena; el sitio la tiene como PARTIAL), para $c\ge1{,}16$ de la de Voskresenskii y para $c\ge1{,}20$ de la de Parobek, pero sin ningún valor numérico. De los 23 umbrales de la tabla 1, **11 (los de $c\le1{,}13$) no se deducen de ningún resultado publicado, ni siquiera su finitud**; en los otros 12 lo nuevo es solo el valor exacto. En la tabla 2 quedan fuera de lo publicado las filas $c=1{,}13$ y $c=1{,}10$ (99 y 59 valores); en las otras 594 entradas lo nuevo es solo el valor exacto. Hay además una fila extra ($c=1{,}02$), hecha con el programa 1 y repetida con un tercer programa independiente, `y41.c`, no con el 2. Las dos cotas de $D(k)$ del resultado 4 mejoran en 29 y en 8 las de la tabla de O'Bryant.

**Resultado 1 (reformulación finita) (a).** Son equivalentes:
- (i) la conjetura de Erdős #41: todo $B_3$ infinito tiene $\liminf A(N)/N^{1/3}=0$;
- (ii) $Y^*(c,X)<\infty$ para todo $c>0$ y todo $X\ge1$;
- (iii) $Y^*(c,1)<\infty$ para todo $c\in(0,1]$.

Además $Y^*(c,X)=t_{K^*+1}-1$, donde $t_m=\max\{X,\lfloor (m-1)^3/c^3\rfloor+1\}$ y $K^*$ es la mayor longitud de una cadena $B_3$ $1=a_1<a_2<\dots<a_K$ con $a_m\le t_m$ para todo $m$.

**Resultado 2 (umbrales con $X=2$) (d).** La tabla 1 da $K^*$ e $Y^*(c,2)$ para $c=1{,}25,\,1{,}24,\dots,1{,}03$. En particular:

- todo conjunto $B_3$ tiene algún $N$ con $2\le N\le 3749$ y $A(N)<1{,}03\,N^{1/3}$, y existe un $B_3$ con $A(N)\ge1{,}03\,N^{1/3}$ para todo $2\le N\le3748$;
- lo mismo con $1{,}05$ y $2916$, con $1{,}10$ y $1651$, y con $1{,}13$ y $923$.

Como $Y^*$ no crece con $c$, cada fila vale como cota superior para todo $c$ mayor.

**Tabla 1** ($X=2$).

| $c$ | $K^*$ | $Y^*(c,2)$ | cadenas máximas | cota publicada que da la finitud |
|---|---|---|---|---|
| $1{,}25$ | 5 | 64 | 1 | Parobek |
| $1{,}24$ | 6 | 113 | 2 | Parobek |
| $1{,}23$ | 6 | 116 | 2 | Parobek |
| $1{,}22$ | 6 | 118 | 4 | Parobek |
| $1{,}21$ | 7 | 193 | 4 | Parobek |
| $1{,}20$ | 7 | 198 | 6 | Parobek |
| $1{,}19$ | 8 | 303 | 8 | Voskresenskii |
| $1{,}18$ | 9 | 443 | 2 | Voskresenskii |
| $1{,}17$ | 9 | 455 | 10 | Voskresenskii |
| $1{,}16$ | 10 | 640 | 4 | Voskresenskii |
| $1{,}15$ | 10 | 657 | 13 | Italiano |
| $1{,}14$ | 11 | 898 | 1 | Italiano |
| $1{,}13$ | 11 | 922 | 7 | ninguna |
| $1{,}12$ | 12 | 1229 | 1 | ninguna |
| $1{,}11$ | 12 | 1263 | 9 | ninguna |
| $1{,}10$ | 13 | 1650 | 1 | ninguna |
| $1{,}09$ | 13 | 1696 | 9 | ninguna |
| $1{,}08$ | 13 | 1744 | 163 | ninguna |
| $1{,}07$ | 14 | 2239 | 12 | ninguna |
| $1{,}06$ | 14 | 2303 | 235 | ninguna |
| $1{,}05$ | 15 | 2915 | 22 | ninguna |
| $1{,}04$ | 16 | 3641 | 2 | ninguna |
| $1{,}03$ | 16 | 3748 | 59 | ninguna |

"Cadenas máximas" es el número de cadenas $B_3$ de longitud $K^*$ con $a_1=1$ que cumplen todos los plazos. Para $c=1{,}03$ el programa 2 se ejecutó en 3 partes (el árbol se reparte por prefijos de longitud 7) y las cuentas se suman con `sum_shards.py`.

**Fila extra (d).** $Y^*(1{,}02;2)=4629$, con $K^*=17$ y 4 cadenas máximas. La cota inferior tiene testigo comprobado. La cota superior (no hay cadena de longitud 18 entre $9{,}8\cdot10^8$ cadenas enumeradas) sale del programa 1, en dos partes de 36 min, y de un tercer programa escrito aparte (`y41.c`, sección 5), que da las mismas cuentas en los 17 niveles. No la repetí con el programa 2.

**Resultado 3 (dependencia de $X$) (d).** La tabla 2 da $Y^*(c,X)$ para todo $2\le X\le100$ con $c\in\{1{,}40;\,1{,}35;\,1{,}30;\,1{,}25;\,1{,}20;\,1{,}15;\,1{,}13\}$ y para $2\le X\le60$ con $c=1{,}10$. Para $c=1{,}10$ el umbral es $1650$ para **todos** los $X$ de 2 a 60, y para $c=1{,}13$ es $1197$ para todos los $X$ de 10 a 100: empezar la ventana más tarde no ayuda en esos rangos.

**Tabla 2.** Cada entrada es «rango de $X$: $Y^*(c,X)$».

- $c=1{,}40$: 2–3: 2; 4: 3; 5–10: 9; 11: 10; 12–18: 23; 19–42: 45; 43–79: 78; 80: 79; 81: 80; 82: 81; 83–100: 125.
- $c=1{,}35$: 2–4: 3; 5–11: 10; 12–15: 26; 16–34: 50; 35–69: 87; 70–100: 139.
- $c=1{,}30$: 2–4: 3; 5: 12; 6–13: 29; 14–31: 56; 32–60: 98; 61–100: 156.
- $c=1{,}25$: 2–3: 64; 4–65: 175; 66–100: 262.
- $c=1{,}20$: 2–3: 198; 4–16: 296; 17–100: 421.
- $c=1{,}15$: 2–8: 657; 9–100: 875.
- $c=1{,}13$: 2–9: 922; 10–100: 1197.
- $c=1{,}10$: 2–60: 1650.

**Resultado 4 (cotas de $D(k)$, secundario) (d).** $D(13)\le984$ y $D(15)\le1865$, con los testigos

- $\{0,1,8,30,141,205,386,469,705,896,964,981,984\}$,
- $\{0,1,8,30,101,262,460,1048,1137,1262,1688,1800,1845,1862,1865\}$.

Las mejores cotas que encontré publicadas son 1013 y 1873 (O'Bryant). Este resultado trata el mismo objeto que el problema #241, donde Juan Beltran ya tiene un envío con cotas para $k=29..48$; lo incluyo aquí porque el envío 09yozk de #41 trata justo $D(13)$. No afirmo que sean óptimas.

**Resultado 5 (caso $c=1$, solo cota inferior) (d).** $Y^*(1,1)\ge5832$: el conjunto
$\{1,2,7,28,51,86,216,235,317,623,800,1269,1696,1893,2603,2955,4081,4689\}$
es $B_3$ y cumple $A(N)\ge N^{1/3}$ para todo $1\le N\le5832$. No sé si $Y^*(1,1)$ es finito; por el resultado 1, eso es parte de la conjetura.

## 4. Pruebas

Escribo $\mathrm{need}(N)=\lceil cN^{1/3}\rceil$, el menor entero $m$ con $m^3\ge c^3N$. Para $c=p/q$ todo se decide con enteros: $m^3q^3\ge p^3N$.

**Lema 1 (plazos) (a).** Sea $A=\{a_1<a_2<\dots\}$ y $t_m$ como en el resultado 1. Entonces $A$ es $c$-denso en $[X,Y]$ si y solo si, para todo $m$ con $t_m\le Y$, existe $a_m$ y $a_m\le t_m$.

*Prueba.* Para $N\ge X$ se tiene $\mathrm{need}(N)\ge m\iff c^3N>(m-1)^3\iff N\ge\lfloor(m-1)^3/c^3\rfloor+1$. Luego $t_m$ es el menor $N\ge X$ con $\mathrm{need}(N)\ge m$, y $t_m$ no decrece con $m$. ($\Rightarrow$) Si $t_m\le Y$, la densidad en $N=t_m$ da $A(t_m)\ge m$, es decir $a_m\le t_m$. ($\Leftarrow$) Dado $N\in[X,Y]$ y $m=\mathrm{need}(N)$, es $t_m\le N\le Y$, luego $a_m\le t_m\le N$ y $A(N)\ge m\ge cN^{1/3}$. $\square$

**Lema 2 (normalización) (a).** Si existe una cadena $B_3$ de longitud $K$ con $a_m\le t_m$, existe una con $a_1=1$. *Prueba.* Trasladar por $-(a_1-1)$ conserva la propiedad $B_3$ y baja todos los elementos. $\square$

**Fórmula $Y^*=t_{K^*+1}-1$ (a).** Si $K^*<\infty$: una cadena de longitud $K^*$ es $c$-densa en $[X,t_{K^*+1}-1]$ por el lema 1, porque los $m$ con $t_m\le t_{K^*+1}-1$ son $m\le K^*$. Y ningún $B_3$ es $c$-denso en $[X,t_{K^*+1}]$: sus $K^*+1$ primeros elementos formarían una cadena de longitud $K^*+1$ (todo subconjunto de un $B_3$ es $B_3$). Si $K^*=\infty$, hay cadenas de toda longitud e $Y^*=\infty$. $\square$

**Prueba del resultado 1 (a).** (ii)$\Rightarrow$(i): si un $B_3$ infinito $A$ tuviera $\liminf>0$, hay $c>0$ y $X$ con $A(N)\ge cN^{1/3}$ para todo $N\ge X$, así que $Y^*(c,X)=\infty$. (i)$\Rightarrow$(ii): si $Y^*(c,X)=\infty$ hay cadenas con $a_1=1$ de toda longitud. Sus prefijos forman un árbol infinito en el que cada nodo tiene un número finito de hijos ($a_{m+1}\le t_{m+1}$). Por el lema de König hay una rama infinita $a_1<a_2<\dots$ con $a_m\le t_m$ para todo $m$. Es $B_3$, porque una coincidencia de sumas solo usa un número finito de elementos, y es $c$-densa en $[X,\infty)$ por el lema 1. Entonces $\liminf\ge c>0$. (ii)$\Rightarrow$(iii) es trivial. (iii)$\Rightarrow$(i), por contrarrecíproco: si $A$ es $B_3$ infinito con $A(N)\ge cN^{1/3}$ para $N\ge X$, lo traslado por $-(a_1-1)$ para que $1\in A$; la función $A(N)$ no baja, así que la desigualdad se conserva. Para $N<X$ es $A(N)\ge1\ge X^{-1/3}N^{1/3}$. Con $c'=\min(c,X^{-1/3})\le1$, $A$ es $c'$-denso en $[1,\infty)$ e $Y^*(c',1)=\infty$, contra (iii). $\square$

**Monotonía (a).** $Y^*(c,X)$ no crece con $c$ (ser $c$-denso implica ser $c'$-denso si $c'\le c$) y no decrece con $X$ (un conjunto $c$-denso en $[X,Y]$ lo es en $[X',Y]$ si $X\le X'\le Y$, y siempre $Y^*(c,X')\ge X'-1$).

**Caso degenerado (a).** $Y^*(c,X)=X-1$ si y solo si ningún $B_3$ tiene $\mathrm{need}(X)$ elementos en $[1,X]$, es decir, si y solo si $D(\mathrm{need}(X))\ge X$. Esto liga el cálculo con A227358 y lo uso como control (sección 5).

**Resultados 2 y 3 (d).** Por el lema 2 y la fórmula, basta enumerar todas las cadenas $B_3$ con $a_1=1$ y $a_m\le t_m$. El conjunto es finito en cada nivel y los programas lo recorren entero, sin ninguna poda aparte de la propia condición $B_3$ y de los plazos. $K^*$ es la mayor longitud alcanzada.

## 5. Método y comprobaciones

- **Programa 1** (`census1.c`): búsqueda en profundidad; guarda en un mapa de bits las sumas triples ya usadas y, al añadir $x$, comprueba las sumas nuevas $3x$, $2x+y$, $x+2y$, $x+y+z$.
- **Programa 2** (`census2.c`), escrito aparte con otro método: mantiene para cada entero $x$ un contador de motivos por los que $x$ no puede entrar ($3x$, $2x+y$ o $x+p$ es una suma triple existente; $2x$ es una suma doble; $x=p-y$ con $y$ que no es sumando de $p$) y lo actualiza al añadir y quitar elementos. No comparte código con el programa 1.
- **Coincidencia:** en los 23 casos de la tabla 1 los dos programas dan el mismo número de cadenas **en todos los niveles** (no solo el mismo $K^*$) y la misma primera cadena máxima. En los 752 casos de la tabla 2 comparé $K^*$, $t_{K^*+1}$ y el número de cadenas máximas: los dos ficheros de salida son idénticos. En el caso mayor ($c=1{,}03$) se enumeran $2{,}6\cdot10^8$ cadenas; hay 59 de longitud 16 y ninguna de 17.
- **Fuerza bruta desde la definición** (`brute.py`): enumera todos los subconjuntos $B_3$ de $[1,Y_{\max}]$, sin plazos ni normalización, y mide la ventana directamente. Da $Y^*(1{,}25;2)=64$, $Y^*(1{,}3;5)=12$, $Y^*(1{,}3;24)=56$ e $Y^*(1{,}4;12)=23$, igual que los censos.
- **Testigos** (`verify_witnesses.py`): comprueba desde la definición que cada cadena máxima es $B_3$, que es $c$-densa en $[X,Y^*]$ con aritmética entera y que deja de serlo en $Y^*+1$. Comprueba también los dos conjuntos del resultado 4 y el del resultado 5. Resultado: 56 testigos, 0 fallos. Incluye controles negativos que debe rechazar.
- **Control con A227358:** en la tabla 2, $K^*$ sube exactamente donde lo permite $D(k)$. Por ejemplo, con $c=1{,}40$ sale $Y^*=X-1$ para $X=10,11$ y para $X=79,\dots,82$, donde hacen falta 4 y 7 elementos; el cuarto solo cabe desde $X=12=D(4)+1$ y el séptimo desde $X=83=D(7)+1$.
- **Qué descansa en un solo programa:** ninguna entrada de las tablas 1 y 2; todas se hicieron con los dos programas. Además, `chain2.c` (un buscador anterior, que busca una longitud fija) dio el mismo $K^*$ para $c=1{,}03$, $1{,}04$, $1{,}05$, $1{,}10$, $1{,}15$, $1{,}20$ y $1{,}25$; usa el mismo mapa de bits que el programa 1, así que no lo cuento como comprobación independiente. La fila extra de $c=1{,}02$ no se repitió con el programa 2, pero sí con `y41.c` (punto siguiente). Los conjuntos de los resultados 4 y 5 salieron de búsquedas no exhaustivas (`dfs4.c`, `chain2.c`); como son solo testigos, basta el verificador.
- **Comprobación independiente** (otra instancia, Claude Opus 5.5, que no escribió los programas 1 y 2). Escribió desde la definición un tercer enumerador, `codigo/comprobacion_independiente/y41.c`, sin código común con los otros, y un comprobador de testigos, `wit41.py`. Resultados:
  - `y41.c` da las mismas cuentas por nivel que los dos programas en las 23 filas de la tabla 1 (46 comparaciones) y que el programa 1 en la fila $c=1{,}02$ (76 min).
  - En las 752 filas de la tabla 2 da los mismos $K^*$, $Y^*$ y número de cadenas máximas.
  - `wit41.py` acepta los 54 testigos de `datos/testigos_densidad.txt`, los dos conjuntos del resultado 4 (que son $B_3$ y tienen diámetros 984 y 1865) y el del resultado 5 ($B_3$ y denso en $[1,5832]$).
  - Leyó a mano las pruebas de la sección 4 (lemas 1 y 2, la fórmula, el resultado 1, la monotonía y el caso degenerado) y no encontró errores.
  - El informe está en `datos/comprobacion_independiente.txt`.
- **Coste:** $c=1{,}03$: 16 min con el programa 1 y 40 min con el 2; $c=1{,}04$: 7 y 15 min; $c=1{,}02$: 72 min con el programa 1; el resto de la tabla 1, menos de 3 min por caso; la tabla 2, unos 15 min (programa 1) y 30 min (programa 2). Un hilo de un portátil.

## 6. Qué queda abierto

- La conjetura queda igual. Los umbrales son finitos y con $X$ pequeño; el $\liminf$ depende de todos los $X$, y la tabla 2 muestra que $Y^*(c,X)$ crece con $X$ para $c\ge1{,}13$.
- No sé si $Y^*(1,1)$ es finito. Con $c=1$ busqué una cadena de longitud 19 durante 25 min ($2{,}3\cdot10^8$ nodos) sin encontrarla; la búsqueda no fue exhaustiva y no prueba nada.
- Falta seguir con $c\le1{,}01$; el coste se multiplica por 3 o 4 con cada centésima.
- Intentos sin éxito (d): para $D(12)$ mi búsqueda solo llegó a 692, peor que el 670 ya público; para $D(14)$ no bajé de 1235 (O'Bryant). Recocido simulado y búsqueda por vecindades dieron peores resultados que la búsqueda en profundidad alternando extremos.

## 7. Reproducir

```
cd codigo
cc -O3 -o census1 census1.c && cc -O3 -o census2 census2.c
./census1 105 100 2          # c=105/100, X=2: cuentas por nivel, K* y siguiente plazo
./census2 105 100 2          # debe dar las mismas líneas
mkdir out1 && sh run_t1.sh census1 out1     # tabla 1
sh run_t2.sh census1 t2.txt                 # tabla 2
./census2 103 100 2 38 7 3 0                # parte 0 de 3 (también 1 y 2); luego sum_shards.py
./census1 102 100 2 38 7 2 0                # fila extra: parte 0 de 2 (también 1), 36 min cada una
python3 brute.py                            # unos 3 min
python3 verify_witnesses.py ../datos/testigos_densidad.txt ../datos/testigos_reglas.txt
cd comprobacion_independiente && cc -O3 -o y41 y41.c
./y41 103 100 2 30                          # tercer programa: c=1,03, cuentas por nivel, K* e Y*
./y41 102 100 2 30                          # fila extra, unos 76 min
python3 wit41.py ../../datos/testigos_densidad.txt
```

En `datos/` están las salidas de los dos programas (`tabla1_prog1/`, `tabla1_prog2/`, `tabla2_prog1.txt`, `tabla2_prog2.txt`; columnas de la tabla 2: $c$, $X$, $\mathrm{need}(X)$, $K^*$, $t_{K^*+1}$, número de cadenas máximas), los testigos y los registros de `chain2`, `dfs4`, `brute.py` y del verificador.
