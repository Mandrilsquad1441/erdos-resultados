# Erdős #1178: cotas inferiores nuevas para $f_3(n;7,4)$: $M(29)\ge54$ y $M(30)\ge58$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1178 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (sistemas de ternas explícitos). Solo mejora cotas inferiores finitas del primer caso abierto, el $(7,4)$. No dice nada sobre si $f_3(n;7,4)=o(n^2)$.

## 1. Enunciado y notación

$M(n)=f_3(n;7,4)$ es el mayor número de ternas (subconjuntos distintos de 3 puntos) de un conjunto de $n$ puntos tales que ningún conjunto de 7 puntos contiene 4 o más de ellas. Para $n\ge7$ equivale a que **cuatro ternas cualesquiera cubran al menos 8 puntos**. Llamo *libre* a un sistema así. El informe del sitio reduce #1178 a este caso: la conjetura equivale a $f_3(n;e+3,e)=o(n^2)$ para todo $e$, y $e=4$ es el primer caso abierto.

La convención es la del informe del sitio, de Wu y Peng y de Bitmatico. Lo comprobé reproduciendo valores exactos con un programa propio (§5, control 4).

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Informe del sitio** (/report/1178, 28-07-2026): $M(7..12)=3,4,6,7,9,12$ y $|E|<\tfrac49n^2+2n$ módulo Gishboliner–Solymosi.
- **P. Wu y Q. Peng**, Zenodo 10.5281/zenodo.25067086 (v3.0.0, 11-12-2026): $M(7..15)$ exactos; intervalos hasta $n=25$; el óptimo tripartito equilibrado $F(N)$, exacto para $N\le8$ ($F(8)=42$ en 24 puntos: sistema $W$), y las cotas inferiores certificadas $F(9)\ge48$ (27 puntos: sistema $B_9$) y $F(10)\ge57$ (30 puntos: sistema $B_{10}$), dadas como tableros en su programa `verify_tripartite_and_templates.py`.
- **Bitmatico**, envío cdj8tc (VERIFIED) y Zenodo 10.5281/zenodo.25527017: $M(16..21)=18,21,23,25,28,31$.
- **David Balsa**, envío o75zhu (VERIFIED) y github.com/davidbp87-droid/erdos-1178-f3-22-7-4: $M(22)\ge34$.
- **Bitmatico**, Zenodo 10.5281/zenodo.25615113 (24-12-2026): $M(22)=34$, $M(24)=42$, $37\le M(23)\le38$, $M(25)\le46$.
- **rolottr**, github.com/rolottr/erdos-1178-74free-witnesses (creado el 25-12-2026 a las 04:02 UTC, después de escribir esta nota y antes de enviarla): testigos de $M(26)\ge44$, $M(27)\ge48$, $M(28)\ge51$, $M(29)\ge52$, $M(30)\ge55$, $M(33)\ge64$ y $M(36)\ge75$, y cotas tripartitas $F(9..12)$.
- **ToskElCalcetin** (6 envíos): cotas de densidad asintóticas, sin valores finitos.
- **Cotas inferiores públicas para $n=25..30$.** Hasta el 24-12-2026 nadie las enunciaba para $n=26..30$. Las mejores que se deducen de los sistemas publicados quitando puntos o añadiendo puntos aislados son estas (comprobadas con mis programas, §5, control 3):

| $n$ | 25 | 26 | 27 | 28 | 29 | 30 |
|---|---|---|---|---|---|---|
| mejor cota deducible | 42 | 43 | 48 | 49 | 53 | 57 |
| origen | $W$ + punto aislado | $B_9$ menos un punto de grado 5 | $B_9$ | $B_{10}$ menos sus dos puntos de grado 4 | $B_{10}$ menos un punto de grado 4 | $B_{10}$ |
| mejor cota pública el 25-12 (con rolottr) | 42 | **44** | 48 | **51** | 53 | 57 |

  $W$ y $B_9$ no admiten ninguna terna por un punto nuevo. Los dos puntos de grado 4 de $B_{10}$ no comparten terna, así que quitar ambos deja $57-8=49$. Las uniones disjuntas de sistemas conocidos dan bastante menos.
- **Busqué también**: GitHub (repositorios «erdos 1178», «erdos-1178», «brown-erdos-sos» y los repositorios de Balsa: solo existe el suyo sobre $n=22$; Bitmatico publica en Zenodo), Zenodo (títulos con «1178» o «Brown Sós»: los tres registros citados), OEIS (la sucesión $3,4,6,7,9,12,13,15,18$ no está), la wiki de plasma-ai/erdos (E1178, sin valores finitos), las 8 filas de MathMining sobre #1178, los issues de teorth/erdosproblems (ninguno sobre #1178) y todos los envíos de este sitio sobre #1178. Hasta el 24-12 no encontré ninguna cota inferior para $n\ge26$ salvo las deducibles de $B_9$ y $B_{10}$; el 25-12 apareció el repositorio de rolottr citado arriba.

## 3. Resultados

Puntos en base 36 ($0..9$, luego $a=10$, $b=11$, …); cada palabra es una terna.

**Resultado 1 (d): $M(30)\ge58$.** Numero los puntos de $B_{10}$ así: filas $0..9$, columnas $10..19$, símbolos $20..29$ (la casilla de la fila $i$ y la columna $j$ con símbolo $s$ es la terna $\{i,10+j,20+s\}$). En $B_{10}$ quito las ternas $\{2,17,20\}$ y $\{7,18,27\}$ y pongo $\{0,2,27\}$, $\{2,14,21\}$ y $\{5,7,24\}$. El resultado, $S_{30}$, tiene 58 ternas y es libre:

```
02r 0as 0bn 0fq 0ik 0jo 1bs 1co 1dk 1gr 1il 2cs 2dp 2el 2gt 2im 3al 3ds 3eq 3fm 3in 3jr 4bm 4es 4ft 4gn 4io 57o 5cn
5fs 5gk 5ip 5jl 6ap 6do 6gs 6hl 6iq 6jm 7am 7bq 7dt 7hs 8ak 8bl 8cm 8dn 8eo 8fp 8gq 8hr 8jt 9bp 9cq 9ek 9hn 9it 9js
```

Es lineal (dos ternas comparten a lo sumo un punto) y ya no es tripartito. Grados: dos puntos de grado 4 ($h=17$ y $r=27$), diez de grado 5, quince de grado 6, uno de grado 8 y dos de grado 9.

**Resultado 2 (d): $M(29)\ge54$.** Quito de $S_{30}$ el punto $17$, de grado 4: quedan $58-4=54$ ternas en 29 puntos.

**Resultado 3 (d): $M(28)\ge51$.** Quito de $S_{30}$ los puntos $17$ y $27$. Los dos tienen grado 4 y comparten exactamente una terna, $\{8,17,27\}$, así que desaparecen $4+4-1=7$ ternas: quedan 51 en 28 puntos.

**Resultado 4 (d): $M(26)\ge44$.** Este sistema salió de una búsqueda desde cero (no de un sistema publicado):

```
02j 03h 068 0an 0be 0fk 13j 15i 189 1bl 1ep 2eo 2fl 2im 34d 35o 3km 456 48l 4ak 4eg 5ac
5fp 5mn 6bm 6hi 6jp 78n 7cj 7go 7il 7kp 8cf 9aj 9fg 9ho 9ik alo bdf cdi ceh dgn gjm hnp
```

Es lineal, no es tripartito y tiene grados $4^3\,5^{18}\,6^5$.

Los resultados 2 y 3 salen del 1 por el lema de §4. Aun así comprobé directamente los cuatro sistemas, con los dos comprobadores (§5).

**Lo nuevo es** que $M(29)\ge54$ y $M(30)\ge58$, frente a las mejores cotas públicas: 53 y 57 (deducibles de $B_{10}$ de Wu y Peng; rolottr da 52 y 55). Los resultados 3 y 4, $M(28)\ge51$ y $M(26)\ge44$, igualan los valores que rolottr publicó el 25-12-2026 a las 04:02 UTC. Los encontré por separado y con otros sistemas, pero él los publicó antes que este envío, así que **no** los reclamo como nuevos; los dejo como testigos independientes. Conviene decir con claridad de dónde sale cada uno. El de 30 puntos es una modificación pequeña del sistema $B_{10}$ de Wu y Peng (cambio 2 ternas por 3); la encontró una búsqueda local exhaustiva, y no es una simple extensión por un punto. Los de 29 y 28 puntos se obtienen de él quitando puntos. El de 26 puntos es independiente. Todo lo demás de §2 ya era público; aquí solo lo recalculo como control. No reclamo nada sobre $n=23,25,27$.

## 4. Pruebas (a)

**Lema (borrado y monotonía).** Si en un sistema libre con $n$ puntos quito un conjunto $X$ de puntos, las ternas que no tocan $X$ forman un sistema libre con $n-|X|$ puntos. Su número es el total menos las ternas que tocan $X$. Añadir puntos aislados también conserva la libertad. *Prueba:* cuatro ternas del sistema nuevo son cuatro ternas del original y cubren los mismos puntos. $\square$

Por el lema: (i) las cotas de la tabla de §2 salen de los grados de $W$, $B_9$ y $B_{10}$; (ii) los resultados 2 y 3 salen del 1. En el resultado 3, las ternas que tocan $\{17,27\}$ son $\{6,17,21\},\{7,17,28\},\{8,17,27\},\{9,17,23\},\{1,16,27\},\{3,19,27\},\{0,2,27\}$, que son 7.

## 5. Método y comprobaciones

**Cómo se encontraron (no forma parte de la prueba).**
- *Recocido simulado* (`sa.c`, C) sobre sistemas lineales con $n$ puntos y $m$ ternas. Minimiza el número de cuartetos malos (4 ternas en $\le7$ puntos). Un movimiento cambia una terna del sistema por otra de fuera que no comparta dos puntos con ninguna terna que se quede; el cambio de coste se calcula enumerando solo los cuartetos que contienen la terna nueva. El resultado 4 salió con `sa 26 44 61 5000000 1.5 0.15` en 29 s de CPU.
- *Búsqueda local exhaustiva* (`rmfill.c`, C). Para cada conjunto $R$ de $j\le J$ ternas de un sistema, busca por ramificación el máximo número de ternas nuevas (sobre los mismos puntos y distintas de las de $R$) que se pueden añadir a $S-R$ sin perder la libertad, y avisa si pasa de $j$. Aplicada a $B_{10}$ con $J=2$, dio el resultado 1.

**Comprobaciones de los cuatro sistemas.**

1. **Literal sobre todos los 7-subconjuntos** (`check7.c`, C): recorre los $\binom{n}{7}$ subconjuntos de 7 puntos ($657\,800$, $1\,184\,040$, $1\,560\,780$ y $2\,035\,800$ para $n=26,28,29,30$) y cuenta las ternas que contiene cada uno. El máximo es 3 en los cuatro sistemas. También comprueba que las ternas son distintas y están bien formadas.
2. **Segundo programa, escrito aparte** (`check4.py`, Python, solo biblioteca estándar): recorre todos los cuartetos de ternas ($\binom{44}{4}$, $\binom{51}{4}$, $\binom{54}{4}$, $\binom{58}{4}$). En los cuatro casos la unión más pequeña tiene 8 puntos.
3. **Cotas públicas.** Reconstruí $W$, $B_9$ y $B_{10}$ a partir de los tableros de Wu y Peng, y tomé de su repositorio el sistema de Balsa. Los dos comprobadores los dan por libres, con 42, 48, 57 y 34 ternas. `ext.c` busca de forma exhaustiva el máximo número de ternas por un punto nuevo: 0 para $W$ y $B_9$, y 3 para $B_{10}$ y para el sistema de Balsa. Los grados son $5^{21}7^3$ para $W$, $5^{24}8^3$ para $B_9$ y $4^2 5^{14}6^{11}9^3$ para $B_{10}$.
4. **Convención.** `exact.c` (C, búsqueda exhaustiva aparte, sin suponer linealidad) da $M(7),\dots,M(10)=3,4,6,7$, como el informe y Wu–Peng. Además `sa.c` encontró sistemas libres con 23, 25, 28 y 42 ternas en 18, 19, 20 y 24 puntos, que alcanzan los valores exactos de Bitmatico.
5. **Control negativo.** En cada uno de los cuatro sistemas cambié la última terna por otra contenida en la unión de dos ternas que se cortan. Los dos comprobadores rechazan los cuatro sistemas alterados (unión mínima 6).
6. **Tripartición.** `tripcheck.py` (búsqueda exhaustiva de una 3-coloración que dé colores distintos a cada terna) confirma que $W$ es tripartito y que ninguno de los cuatro sistemas nuevos lo es.

**Búsquedas sin resultado (heurísticas; no prueban nada).** No encontré sistemas libres con $(n,m)=(23,38)$, $(25,43)$, $(26,45)$ ni $(27,49)$ por recocido (varias semillas, unos 4 minutos de CPU cada una; también recocido restringido a sistemas invariantes por un elemento de orden 3). `rmfill` con $J=3$ (quitar hasta 3 ternas y poner una más de las quitadas) no mejora ninguno de los cuatro sistemas nuevos, $B_9$, $B_9$ menos un punto ni $W$ más un punto aislado. Quitar puntos de $S_{30}$ da a lo sumo 47 ternas en 27 puntos y 43 en 26 (búsqueda exhaustiva), menos que lo ya conocido. Búsqueda exhaustiva entre los sistemas invariantes por una permutación de ciclos dados (más puntos fijos): para $n=25$, con ciclos $(7,7,7)$, $(8,8,8)$, $(10,10)$, $(11,11)$ y $(12,12)$, ninguno llega a 43; para $n=26$, con $(8,8,8)$, $(9,9,6)$, $(11,11)$, $(12,12)$ y $(13,13)$, ninguno llega a 44.

## 6. Qué queda abierto

- $M(23)\in\{37,38\}$, $M(25)\in[42,46]$ y $M(27)\ge48$ quedan igual.
- $M(26)\in[44,52]$; la cota 52 es solo el promedio $\lfloor26\cdot46/23\rfloor$ a partir de $M(25)\le46$ (Bitmatico) y no la reclamo como nueva. Para $n=28,29,30$ no conozco cotas superiores cercanas.
- El problema asintótico, $f_3(n;7,4)=o(n^2)$, sigue abierto; estos valores finitos no lo tocan.

## 7. Reproducir

Cada fichero de `datos/` tiene $n$ en la primera línea y una terna por línea (puntos $0..n-1$). Los programas están en `codigo/`. Desde la carpeta del envío:

```
cc -O3 -o check7 codigo/check7.c
for f in M26_44 M28_51 M29_54 M30_58; do ./check7 < datos/$f.txt | tail -1; done   # FREE las cuatro veces
python3 -I codigo/check4.py datos/M26_44.txt datos/M28_51.txt datos/M29_54.txt datos/M30_58.txt
mkdir -p data; python3 -I codigo/mkpublic.py     # escribe W, B9, B10, Balsa y Bitmatico (n=21) en data/
cc -O3 -o rmfill codigo/rmfill.c; ./rmfill data/pub30_wp57.txt 2 3   # encuentra el cambio 2 por 3 en B10
cc -O3 -o sa codigo/sa.c -lm; ./sa 26 44 61 5000000 1.5 0.15          # reencuentra un sistema (26,44)
cc -O3 -o exact codigo/exact.c; ./exact 9 6; ./exact 9 7; ./exact 10 7; ./exact 10 8
```

Núcleo de `check4.py` (el fichero completo añade la lectura de argumentos y el informe de linealidad):

```python
from itertools import combinations
def load(path):
    tok = open(path).read().split(); n = int(tok[0]); v = list(map(int, tok[1:]))
    return n, [frozenset(v[i:i + 3]) for i in range(0, len(v), 3)]
def check(n, tri):
    assert all(len(t) == 3 for t in tri) and all(0 <= x < n for t in tri for x in t)
    assert len(set(tri)) == len(tri)
    return min(len(a | b | c | d) for a, b, c, d in combinations(tri, 4))   # libre si >= 8
```
