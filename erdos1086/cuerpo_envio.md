# Erdős #1086: cotas inferiores explícitas de $g(n)$ para $17\le n\le 30$ y máximos exactos sobre todos los subconjuntos de las rejillas $5\times5$ y $5\times6$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1086 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional, de $n$ pequeño. **No** dice nada sobre el crecimiento de $g(n)$ ni determina ningún valor exacto nuevo de $g$. Prolonga de $n\le 16$ a $n\le 30$ la tabla pública de cotas inferiores.

## 1. Enunciado y notación

$g(n)$ es el máximo, sobre los conjuntos de $n$ puntos del plano y las áreas $a>0$, del número de triángulos de área $a$ con vértices en el conjunto. Erdős pide estimar $g(n)$; se sabe $n^2\log\log n\ll g(n)\ll n^{20/9}$.

Para puntos enteros uso $D=|\det(q-p,\,r-p)|$, que es el doble del área. En todo lo que sigue el área común es $1$, es decir $D=2$. Para un conjunto finito $P$ escribo $T(P)$ para el mayor número de triángulos de $P$ con una misma área positiva.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Valores exactos:** $g(5),\dots,g(10)=7,12,18,28,36,48$ (Max Marquardt, repositorio `incrediblecrab/armchair-mathematics`, `results/erdos-1086`) y $g(11)=60$ (Iban Ameztoy, prueba en Lean, envío pe8poh, VERIFIED). Fernando Moreno Ruiz (ggcd2g, VERIFIED) probó que el conjunto de 10 puntos con 48 es único salvo afinidades.
- **Cotas inferiores públicas para $12\le n\le 16$:** $74, 91, 108, 128, 148$. Están en `results/claims.json` y `results/lower_search.json` del repositorio de Marquardt (búsqueda exhaustiva en las cajas $3\times12$ y $4\times9$ hasta $n=12$, y recocido simulado en cajas hasta $20\times20$ para $n\le16$). El repositorio `davidbp87-droid/erdos-1086-g12-bound` (24-12-2026) repite $g(12)\ge74$ y da los valores de una familia de tres filas hasta $n=16$ ($91,108,126,146$).
- **Cotas superiores:** `Aleznox/erdos-1086` (24-12-2026) deduce $g(12)\le80$ de $g(11)=60$ por el promedio habitual: $g(n)\le\lfloor n\,g(n-1)/(n-3)\rfloor$.
- **Para $n\ge17$ no encontré ninguna cota inferior publicada** distinta de las que da una rejilla rectangular completa (cuando $n=ab$) y de las que se obtienen añadiendo puntos a la configuración pública de 16 puntos. Las calculo en la sección 3 para comparar.
- **Dónde busqué:** las páginas /problem/1086 y /report/1086 del sitio y sus tres envíos (pe8poh, ggcd2g, ydzhwp); los datos de MathMining (tres filas sobre #1086, las mismas); GitHub (repositorios «erdos-1086» y «erdos 1086»: los cuatro que aparecen, leídos; una búsqueda de código con los valores 172, 196 y 228, sin resultados pertinentes); los issues de teorth/erdosproblems (#298 pide la sucesión; el PR #420 solo llega a $n=5$); la wiki de plasma-ai/erdos (#1086 abierto, sin reclamaciones); OEIS (las sucesiones $7,12,18,28,36,48,60$ y $74,91,108,128,148,172$ no están); y una búsqueda web de tablas clásicas (Erdős–Purdy 1971, Dumitrescu–Sharir–Tóth 2009, Raz–Sharir 2017: solo dan cotas asintóticas, ninguna tabla para $n$ pequeño).

**Lo nuevo es** (i) la tabla de cotas inferiores $g(n)\ge L(n)$ para $17\le n\le30$ con un conjunto testigo explícito para cada $n$ (resultado 1), y (ii) el máximo exacto de $T(P)$ sobre **todos** los subconjuntos de las rejillas $5\times5$ y $5\times6$, para cada tamaño y para todas las áreas a la vez (resultado 2). **No es nuevo:** ningún valor para $n\le16$ (los incluyo solo como control), el método (recocido sobre subconjuntos de una rejilla, el mismo que usó Marquardt) ni las cotas superiores por promedio.

## 3. Resultados

### Resultado 1 (d): cotas inferiores para $17\le n\le 30$

Para cada $n$ de la tabla existe un conjunto de $n$ puntos de $\mathbb Z^2$ con exactamente $L(n)$ triángulos de área $1$. Por tanto $g(n)\ge L(n)$.

| $n$ | 17 | 18 | 19 | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $L(n)$ (nuevo) | 172 | 196 | 228 | 255 | 286 | 318 | 352 | 392 | 429 | 468 | 512 | 556 | 604 | 649 |
| rejilla $a\times b=n$ | – | 190 | – | 250 | 272 | 220 | – | 380 | 424 | 312 | 476 | 538 | – | 638 |
| extensión voraz del 148 público | 170 | 193 | 220 | 248 | 276 | 308 | 341 | 374 | 409 | 447 | 485 | 524 | 565 | 609 |
| cota superior por promedio | 246 | 295 | 350 | 411 | 479 | 554 | 637 | 728 | 827 | 934 | 1050 | 1176 | 1311 | 1456 |

Las filas 2 y 3 son las cotas que ya se seguían de lo público, calculadas por mí con `base.py`: la mejor rejilla rectangular completa con $n$ puntos (mejor área) y la extensión punto a punto, eligiendo cada vez el punto entero que más triángulos de área 1 añade, de la configuración de 16 puntos con 148 de `lower_search.json`. $L(n)$ las supera en todos los casos. La fila 4 sale de $g(11)=60$ y $g(n)\le\lfloor n\,g(n-1)/(n-3)\rfloor$; no es nueva y solo muestra lo lejos que quedan las dos cotas.

**Testigos.** En los dibujos `#` es un punto de $\mathbb Z^2$: cada carácter es una columna y cada línea una fila consecutivas (el recuento no cambia al reflejar el dibujo). El fichero `datos/testigos.txt` da los mismos conjuntos en coordenadas, salvo una simetría de la rejilla.

```
n=17 (172)   n=18 (196)   n=19 (228)   n=20 (255)   n=21 (286)
...###       ####.        ..###        ...###       ####.
..#.#.       #####        .####        ..####       #####
.#####       #####        #####        .#####       #####
#.#.#.       .####        ####.        .####.       .####
####..                    ###..        ####..       ..###

n=22 (318)   n=23 (352)   n=24 (392)   n=25 (429)   n=26 (468)
###....      ...#####     .......###   ...###.      .#####
####...      ..#####.     .....####.   ..#####      .#####
#####..      .######.     ...#####..   .#####.      ######
.#####.      .####...     ..#####...   #####..      #####.
..#####      ###.....     .####.....   ####...      #####.
                          ###.......   ###....

n=27 (512)   n=28 (556)    n=29 (604)   n=30 (649)
#####..      #####......   ###..        ....###
.#####.      ..#####....   ####.        ...####
#######      ..#######..   #####        ..#####
.#####.      ....######.   #####        .#####.
..#####      ......#####   #####        #####..
                           .####        ####...
                           ..###        ###....
                                        .#.....
```

Observación (d): el testigo de $n=19$ es la imagen afín de los 19 puntos de la red triangular a distancia de red $\le2$ del origen (un hexágono con su interior). El hexágono de radio 1, con 7 puntos, da $18=g(7)$.

### Resultado 2 (d): máximos exactos dentro de las rejillas $5\times5$ y $5\times6$

Sea $M_{a\times b}(n)$ el máximo de $T(P)$ sobre todos los subconjuntos $P$ de $n$ puntos de la rejilla $\{0,\dots,a-1\}\times\{0,\dots,b-1\}$, contando todas las áreas positivas. Un recorrido completo de los $2^{25}$ y $2^{30}$ subconjuntos da:

| $n$ | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $M_{5\times5}(n)$ | 74 | 90 | 108 | 128 | 148 | 172 | 196 | 228 | 255 | 286 | 318 | 352 | 388 | 424 | | | | | |
| $M_{5\times6}(n)$ | 74 | 91 | 108 | 128 | 148 | 172 | 196 | 228 | 255 | 286 | 318 | 352 | 392 | 429 | 468 | 509 | 552 | 594 | 638 |

Para $3\le n\le 11$ ambas cajas dan $1,4,7,12,18,28,36,48,60$, que son los valores exactos conocidos de $g$. En todos los casos con $n\ge8$ el máximo se alcanza con $D=2$.

Consecuencias, todas (d):

- Para $17\le n\le 26$, $L(n)=M_{5\times6}(n)$: los testigos del resultado 1 son óptimos entre los subconjuntos de la rejilla $5\times6$ (para cualquier área, no solo $D=2$).
- Para $n=27,28,29,30$ los testigos del resultado 1 (512, 556, 604, 649) superan a $M_{5\times6}(n)$ (509, 552, 594, 638), así que no caben en esa caja ni son afínmente equivalentes a un subconjunto suyo.
- Ningún subconjunto de 12 puntos de la rejilla $5\times6$ tiene 75 triángulos de una misma área, y ninguno de 13, 14, 15 o 16 puntos supera 91, 108, 128, 148. Esto es compatible con que las cotas públicas para $12\le n\le16$ sean óptimas, pero **no lo prueba**: solo cubre conjuntos que caben en esa rejilla.

## 4. Pruebas de los lemas

**Lema 1 (a).** Para puntos $p,q,r\in\mathbb Z^2$, el área del triángulo $pqr$ es $\tfrac12|\det(q-p,r-p)|$, y el determinante es entero. Dos triángulos tienen la misma área si y solo si tienen el mismo $|\det|$. Es la fórmula del área; no hay aritmética de coma flotante en ningún paso.

**Lema 2 (a, conocido).** $g(n)\le\lfloor n\,g(n-1)/(n-3)\rfloor$. Si $P$ tiene $n$ puntos y $T$ triángulos de área $a$, cada triángulo está en $n-3$ de los $n$ subconjuntos de $n-1$ puntos, y cada uno de estos contiene a lo sumo $g(n-1)$; luego $(n-3)T\le n\,g(n-1)$. Solo se usa para la fila 4 de la tabla.

El resultado 1 no necesita más: cada cota es el recuento exacto de un conjunto explícito.

## 5. Método y comprobaciones

**Búsqueda.** `sa.c` hace recocido simulado sobre subconjuntos de $n$ puntos de una caja entera: un movimiento traslada un punto a una casilla libre cercana a él o a otro punto, y el cambio del recuento de triángulos con $|\det|=D$ se calcula exactamente con los $\binom{n-1}{2}$ pares. Ronda 1: caja $14\times14$, $10^7$ pasos, 6 reinicios, $D\in\{1,2,3,4,6,8,12\}$, $n=12,\dots,19$ (la interrumpí al empezar $n=20$). Ronda 2: caja $16\times16$, $2\cdot10^7$ pasos, 4 reinicios, $D\in\{2,4,6,12\}$, $n=17,\dots,30$. `exh.c` recorre con un código de Gray todos los subconjuntos de una rejilla de hasta 31 puntos, manteniendo el histograma completo de $|\det|$.

**Comprobaciones realizadas.**

1. *Dos contadores independientes.* `verifica1.py` (determinantes enteros, histograma completo) y `verifica2.py` (fórmula del cordón con `Fraction`, escrito aparte, compara áreas y no determinantes) recuentan los 19 conjuntos de `testigos.txt` ($n=12,\dots,30$) y dan los mismos números: 74, 91, 108, 128, 148 y los 14 valores de $L(n)$. `verifica1.py` comprueba además que en cada testigo el área 1 es la más frecuente y que el número de ternas es $\binom n3$.
2. *Tercer recuento.* `sa.c` vuelve a contar desde cero la mejor configuración de cada ejecución y aborta si no coincide con el recuento incremental; no abortó nunca.
3. *Control con valores conocidos.* El recorrido exhaustivo reproduce $g(4),\dots,g(11)=4,7,12,18,28,36,48,60$ en las dos cajas y las cotas públicas 74, 91, 108, 128, 148 en la $5\times6$. El recocido reproduce 74, 91, 108, 128, 148 para todo $D$ par probado.
4. *Dos métodos, mismo valor.* Para $17\le n\le26$ el recocido en caja $16\times16$ y el recorrido exhaustivo de la $5\times6$ dan el mismo número. Para $17\le n\le23$ lo da también la $5\times5$.
5. *Estabilidad del recocido.* En la ronda 2, para cada $n$ de 17 a 30, las cuatro ejecuciones ($D=2,4,6,12$, semillas distintas) terminaron en el mismo valor $L(n)$. Con $D=1$ y $D=3$ (ronda 1) los valores son menores. Una tercera ronda con otras semillas, caja $20\times20$, $3\cdot10^7$ pasos, 3 reinicios y $D\in\{2,24\}$, para $n=24,\dots,30$, repitió $L(n)$ en las 14 ejecuciones salvo una: $n=30$ con $D=24$ se quedó en 647. Ninguna superó $L(n)$.
6. *Comparación con lo público.* `base.py` calcula las filas 2 y 3 de la tabla y comprueba primero que la configuración pública de 16 puntos da 148.
7. *Intento de refutación.* Busqué algo mejor que 74, 91, 108, 128, 148 para $12\le n\le16$ (lo que habría sido un resultado más fuerte): ni el recocido en ninguna de las $7$ áreas ni el recorrido exhaustivo lo encontraron.

**Lo que no se ha hecho.** No hay ninguna prueba de optimalidad fuera de las cajas $5\times5$ y $5\times6$. Para $n\ge27$ los valores son solo lo mejor que encontró el recocido. No busqué configuraciones con coordenadas irracionales; las racionales quedan cubiertas en principio por $D$ mayores, pero solo probé hasta $D=12$ (y $D=24$ para $n\ge24$).

## 6. Qué queda abierto

- El crecimiento de $g(n)$, que es la pregunta de Erdős.
- Los valores exactos desde $g(12)$: hoy $74\le g(12)\le80$.
- Si $g(n)$ coincide con el máximo sobre subconjuntos de $\mathbb Z^2$ para todo $n$. Coincide para $n\le11$. (c) Los datos sugieren que $L(n)$ es ese máximo reticular para $17\le n\le26$, pero no lo he probado.
- Si los testigos de $n=27,\dots,30$ son mejorables.

## 7. Reproducir

```
cc -O3 -march=native -o sa sa.c -lm
cc -O3 -march=native -o exh exh.c
python3 -I verifica1.py ../datos/testigos.txt      # 19 líneas OK, «TODO OK»
python3 -I verifica2.py ../datos/testigos.txt      # 19 líneas OK, «TODO OK»
./exh 5 5 > exh55.log                              # unos segundos
./exh 5 6 > exh56.log                              # unos 10 minutos en un hilo
./sa 19 16 16 2 20000000 4 19009                   # n W H D pasos reinicios semilla -> best=228
./run2.sh 0 ; ./run2.sh 1                          # ronda 2 completa (unos 50 min por hilo)
./run4.sh "24 25 26 27 28 29 30"                   # ronda 3
python3 -I base.py                                 # filas 2 y 3 de la tabla
```

`datos/` contiene `testigos.txt`, las salidas de los dos verificadores, `exh55.log`, `exh56.log` (con un subconjunto óptimo y el número de subconjuntos óptimos para cada $n$), los registros de las rondas de recocido y `base.out`. Cada línea de `testigos.txt` es `n D cuenta x,y x,y …`. Sirve como comprobación mínima el testigo de $n=19$:

`19 2 228 0,0 0,1 0,2 1,0 1,1 1,2 1,3 2,0 2,1 2,2 2,3 2,4 3,1 3,2 3,3 3,4 4,2 4,3 4,4`
