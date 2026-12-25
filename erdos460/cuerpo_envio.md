# Erdős #460: mínimos exactos de las sumas truncadas en cada bloque diádico hasta $n<2^{22}$ (suma total en las dos convenciones y parte rugosa)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos460 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si las sumas tienden a infinito. Amplía de $n\le 50\,000$ (censo de David Balsa, envío ah2a6p, VERIFIED) a $n\le 4\,194\,303$ los mínimos exactos por bloque diádico, para las tres sumas.

## 1. Enunciado y notación

Fijado $n\ge 2$, se recorren $a=1,2,\dots,n-1$ en orden. $a=1$ se selecciona siempre; $a>1$ se selecciona si $n-a$ es coprimo con $n-b$ para todo $b$ ya seleccionado. En la **convención B** (la de la base de datos y de Formal Conjectures, `includeZero = true`) se cuenta además $b=0$, es decir, $n-a$ debe ser coprimo con $n$. En la **convención A** (Erdős–Graham 1980, `includeZero = false`) no.

- $S_B(n)$ y $S_A(n)$: suma de $1/a$ sobre los $a<n$ seleccionados (`totalSum true` y `totalSum false` en Formal Conjectures: la parte (i) y la variante `erdos_graham`).
- $a$ es **propio** si algún primo $p\le a$ divide a $n-a$, y **rugoso** si no. $R(n)$ es la suma de $1/a$ sobre los $a<n$ seleccionados rugosos (`roughSum`, parte (iii)). Por el lema 1, $R(n)=\sum_{1\le a<n,\ a\ \text{rugoso}}1/a$, igual en las dos convenciones.
- $P_B(n)=S_B(n)-R(n)$ y $P_A(n)=S_A(n)-R(n)$ son las sumas propias (parte (ii)).
- Bloque $k$: $I_k=[2^k,\,2^{k+1}-1]$.

La pregunta de Erdős es si $S_B(n)\to\infty$. Formal Conjectures pregunta lo mismo para $R$ (parte (iii)) y para $S_A$.

## 2. Qué se sabía (búsquedas del 25-12-2026, entre las 15:10 y las 15:59 CET)

- **Censo de Balsa** (envío ah2a6p, VERIFIED el 25-12-2026; repositorio `davidbp87-droid/erdos-460-greedy-reciprocal-sums`, commit 82194fd): valores exactos para $2\le n\le 50\,000$ en las dos convenciones (total, propia y rugosa) y mínimos por bloque diádico. En el último bloque, $[32768,50000]$: mínimo de $S_B$ 2,111411433207 en 43890; de $S_A$ 2,593750456895 en 43891; de $R$ 1,825899811780 en 38640. Este envío reproduce toda su tabla de mínimos (comprobación 1).
- **Teoría** (no da mínimos por bloque): P. Chojecki (ulam.ai, 14-01-2026; reclamación parcial en la wiki de plasma-ai) afirma que $S\ge R$ en las dos formulaciones y que la media de $R$ hasta $N$ es $\gg\log\log N$, así que $S$ no está acotada. E. Li (arXiv 2606.17955) da medias del orden de $e^{-\gamma}\log\log N$ para el peso rugoso y para el máximo del problema 1210. S. H. Benson (`Svyable/erdos-460`) da la respuesta negativa a la parte (ii) con Lean, leyes límite de las sumas propias, $\liminf=0$ y la obstrucción local: si todo primo $\le D$ divide a $n$, el prefijo de B hasta $D$ vale exactamente 1. `xiao-qiu-qiu/erdos-460-greedy-lean` prueba en Lean que los totales en $n$ consecutivos difieren a lo sumo en 1/2, que la divergencia de $S_A$ equivale a la de $S_B$ y que (iii) implica (i). DotCSV (vpub2k, c596rq, amctnc) estudia la ley conjunta de las sumas propias y da valores propios para $n\in[20000,21499]$. La wiki de plasma-ai/erdos marca #460 como abierto.
- **Valores sueltos más allá de 50 000:** el directorio `bounded/` de Benson da $S_B$, $P_B$ y $R$ con 4 decimales para algunos $n\ge 6{,}5\cdot10^6$ (múltiplos de 6516510 y de 9699690). No son mínimos por bloque y no se solapan con el rango de este envío. Mi programa D los reproduce (comprobación 1).
- **No encontré** mínimos por bloque ni censos completos más allá de $50\,000$. Busqué en GitHub (repositorios «erdos 460», «erdos-460», «erdos460», «erdos 460 greedy»; código con los valores nuevos 2.166251243049, 2.198951400511, 2.271915126726, 2.285078818342, 2.650991332818, 2.772153686891, 1.876236177592, 1.923918622431, 1.996448362229 y con los minimizadores 2282280 y 1141140 junto a «erdos»: 0 resultados relevantes), en OEIS (la sucesión de minimizadores 1260, 2310, 4620, 11550, 30030, 43890, 120120, … no está), en arXiv, en los cuatro envíos de este sitio sobre #460, en las filas de MathMining sobre #460 (Balsa y DotCSV) y en la wiki de plasma-ai/erdos.

## 3. Resultados (d: computacionales)

Con * marco los valores que no encontré publicados. El bloque $k=15$ completo es nuevo para $n\in(50000,65535]$; su mínimo coincide con el de Balsa.

### Resultado 1: mínimo exacto de la parte rugosa $R(n)$ (parte (iii)) en cada bloque

| $k$ | bloque $I_k$ | $\min R$ | en $n=$ | factorización | media de $R$ en $I_k$ |
|---|---|---|---|---|---|
| 13 | [8192, 16383] | 1,715770193551 | 14280 | $2^3\cdot3\cdot5\cdot7\cdot17$ | 2,445546118796 |
| 14 | [16384, 32767] | 1,809063045138 | 30030 | $2\cdot3\cdot5\cdot7\cdot11\cdot13$ | 2,485965475380 |
| 15 | [32768, 65535] | 1,825899811780 | 38640 | $2^4\cdot3\cdot5\cdot7\cdot23$ | 2,529203548514 * |
| 16 | [65536, 131071] | 1,876236177592 * | 98280 | $2^3\cdot3^3\cdot5\cdot7\cdot13$ | 2,566950260646 * |
| 17 | [131072, 262143] | 1,885083587464 * | 132090 | $2\cdot3\cdot5\cdot7\cdot17\cdot37$ | 2,602633614393 * |
| 18 | [262144, 524287] | 1,923918622431 * | 308910 | $2\cdot3\cdot5\cdot7\cdot1471$ | 2,636831467394 * |
| 19 | [524288, 1048575] | 1,936959345202 * | 524790 | $2\cdot3^2\cdot5\cdot7^3\cdot17$ | 2,668241906975 * |
| 20 | [1048576, 2097151] | 1,953787032497 * | 1689870 | $2\cdot3\cdot5\cdot7\cdot13\cdot619$ | 2,698660127544 * |
| 21 | [2097152, 4194303] | 1,996448362229 * | 2107560 | $2^3\cdot3\cdot5\cdot7\cdot13\cdot193$ | 2,727136376791 * |

En cada bloque el minimizador es único: la distancia al segundo valor más pequeño va de $1{,}2\cdot10^{-3}$ ($k=19$) a $6\cdot10^{-2}$, frente a una discrepancia máxima de $1{,}2\cdot10^{-14}$ entre los dos programas.

### Resultado 2: mínimo exacto de la suma total en cada bloque, en las dos convenciones (parte (i) y variante de Erdős–Graham)

| $k$ | $\min S_B$ | en $n=$ | factorización | $\min S_A$ | en $n=$ |
|---|---|---|---|---|---|
| 13 | 2,084415894781 | 11550 | $2\cdot3\cdot5^2\cdot7\cdot11$ | 2,563690838599 | 11551 |
| 14 | 2,068504438559 | 30030 | $2\cdot3\cdot5\cdot7\cdot11\cdot13$ | 2,553337546183 | 30031 |
| 15 | 2,111411433207 | 43890 | $2\cdot3\cdot5\cdot7\cdot11\cdot19$ | 2,593750456895 | 43891 |
| 16 | 2,166251243049 * | 120120 | $2^3\cdot3\cdot5\cdot7\cdot11\cdot13$ | 2,650991332818 * | 120121 |
| 17 | 2,182232169851 * | 157080 | $2^3\cdot3\cdot5\cdot7\cdot11\cdot17$ | 2,665185096116 * | 157081 |
| 18 | 2,198951400511 * | 510510 | $2\cdot3\cdot5\cdot7\cdot11\cdot13\cdot17$ | 2,686824847053 * | 510511 |
| 19 | 2,235758584301 * | 570570 | $2\cdot3\cdot5\cdot7\cdot11\cdot13\cdot19$ | 2,722780834291 * | 570571 |
| 20 | 2,271915126726 * | 1141140 | $2^2\cdot3\cdot5\cdot7\cdot11\cdot13\cdot19$ | 2,758928939651 * | 1141141 |
| 21 | 2,285078818342 * | 2282280 | $2^3\cdot3\cdot5\cdot7\cdot11\cdot13\cdot19$ | 2,772153686891 * | 2282281 |

En los minimizadores nuevos, por ejemplo, $S_B(2282280)=R+P_B=2{,}029086262969+0{,}255992555372$ y $S_A(2282281)=2{,}517739381939+0{,}254414304952$ (datos/minimizadores_programaF.txt).

### Consecuencias (d)

1. Para todo entero $65536\le n\le 4\,194\,303$: $R(n)\ge 1{,}876236177592$, $S_B(n)\ge 2{,}166251243049$ y $S_A(n)\ge 2{,}650991332818$, con igualdad en los $n$ de la fila $k=16$.
2. Hasta $k=21$, los mínimos por bloque crecen estrictamente: los de $R$ desde $k=13$, y los de $S_B$ y $S_A$ desde $k=14$. Por tanto el mínimo de cada suma sobre $[2^k,2^{22})$ es el de su bloque $k$.
3. Observación (c), sin prueba: desde $k=10$ hasta $k=21$ el minimizador de $S_A$ es siempre el de $S_B$ más 1. Encaja con la conjugación de vpub2k §5 (el barrido B en $n-1$ es el A en $n$ desplazado en 1). En los bloques nuevos, los minimizadores de $S_B$ son múltiplos de $2\cdot3\cdot5\cdot7\cdot11$, como en la obstrucción local de Benson, y su parte propia $P_B$ vale entre 0,21 y 0,26.

**Lo nuevo es** el valor exacto del mínimo de $R(n)$, de $S_B(n)$ y de $S_A(n)$ en cada bloque diádico $[2^k,2^{k+1})$ con $16\le k\le 21$, es decir, para todo $n$ entre $65\,536$ y $4\,194\,303$, con sus minimizadores, las medias de $R$ por bloque, y la extensión del bloque $k=15$ de $50\,000$ a $65\,535$. Antes, el único censo exacto público llegaba a $n\le 50\,000$ (Balsa, ah2a6p), y este envío lo reproduce entero. Lo ya publicado es: los valores para $n\le50\,000$ (filas $k\le 15$ hasta 50000), los lemas 1 y 2 (lema 1: Chojecki y Formal Conjectures; el lema 2 es elemental) y toda la teoría citada en la sección 2. Nada de esto decide la pregunta.

## 4. Lemas (a: elementales)

**Lema 1 (los rugosos se seleccionan siempre).** Si $a<n$ es rugoso, $a$ se selecciona en las dos convenciones. Por tanto $S_B(n)=R(n)+P_B(n)\ge R(n)$ y lo mismo para $S_A$.
*Prueba.* $a=1$ se selecciona por definición. Si $a>1$ no se seleccionara, habría un $b<a$ seleccionado (o $b=0$ en la convención B) y un primo $p$ que divide a $n-a$ y a $n-b$. Entonces $p$ divide a $(n-b)-(n-a)=a-b\in[1,a]$, luego $p\le a$ y $a$ sería propio. $\square$
(Es el lema `mem_greedyPrefix_of_rough` de Formal Conjectures y la observación de Chojecki.)

**Lema 2 (los $a$ grandes).** Sea $s=\lfloor\sqrt n\rfloor<a<n$. Entonces $a$ es rugoso si y solo si $n-a=1$, o $n-a$ es primo y $n-a>a$.
*Prueba.* Sea $m=n-a$. Si $m=1$, no tiene divisores primos. Si $m$ es compuesto, su menor factor primo es $\le\sqrt m<\sqrt n<a$, así que $a$ es propio. Si $m$ es primo, el único primo que lo divide es $m$, y $a$ es rugoso si y solo si $m>a$. $\square$
Así, $R(n)=\sum_{a\le s,\ a<n,\ \text{rugoso}}\frac1a+\sum_{p\ \text{primo},\ n/2<p<n-s}\frac1{n-p}+\frac{[\,n-1>s\,]}{n-1}$.

**Lema 3 (cota inferior y poda).** Para cada $T\ge1$ sea $P_T(n)$ la suma de $1/a$ sobre los $a\le T$ seleccionados y propios. Entonces $S(n)\ge LB_T(n):=R(n)+P_T(n)$ en cada convención.
*Prueba.* La decisión sobre $a$ solo depende de las decisiones sobre los $b<a$, así que recorrer el greedy hasta $T$ da exactamente los seleccionados $\le T$. Los propios mayores que $T$ aportan términos $\ge0$. $\square$
*Poda.* Ordeno los $n$ de un bloque por $LB_T$ creciente y calculo $S(n)$ exacto en ese orden hasta que el siguiente $LB_T$ supera al menor $S$ ya calculado. Ningún $n$ no calculado puede bajar de ese valor, así que es el mínimo del bloque.

## 5. Método y comprobaciones

Programas (todos en codigo/, escritos para este envío):

- **A** (`rough_a.c`, C): $R(n)$ para todo $n\le N$ con el lema 2: criba del menor factor primo para $a\le\sqrt n$ y suma directa de $1/(n-p)$ sobre los primos $p\in(n/2,\,n-s)$. $O(N^2/\log N)$; para $N=2^{22}$ tardó unos 8 minutos con 1 hilo.
- **B** (`rough_b.py`, Python con numpy, escrito por separado): $R(n)=F_1-U+C-K+V$, donde $F_1$ y $U$ salen de la criba para $a\le\sqrt n$; $C(n)=\sum_{p<n}1/(n-p)$ es una convolución por FFT; $K(n)=\sum_{p\le n/2}1/(n-p)$ se obtiene por la serie de Taylor en $p/n\le1/2$ (48 términos, error $<2^{-47}$); y $V$ es el término $n-a=1$. No suma primo a primo como A.
- **C** (`literal_c.py`): la definición literal de Formal Conjectures (`greedyPrefix`, `selected`, `Proper`, `Rough`), con mcd y fracciones exactas, para $n\le1000$. Comprueba también los tests `selected true 6 = {1,5}` y `selected false 6 = {1,2,3,5}`.
- **D** (`greedy_d.c`): greedy exacto para $n$ dados, marcando los primos ya usados. Da $S_B$, $S_A$, $P$ y $R$ (sin usar el lema 2).
- **E** (`lowerbound_e.c`): $LB_T(n)$ del lema 3 para todo $n\le 2^{22}$ en las dos convenciones, con $T=2000$ y, como control, $T=1000$. Usa el $R$ de A.
- **`driver_min.py`**: la poda del lema 3 por bloques, con los valores exactos de D. Se detiene con un margen de $10^{-9}$ y aborta si encuentra algún $S<LB$.
- **F** (`exact_f.py`, Python, escrito por separado de D): $S_B$, $S_A$, $P$ y $R$ en los 18 minimizadores nuevos, con `math.fsum`.

Comprobaciones (datos/comprobaciones.txt):

1. **Control con lo publicado.** A reproduce, con todos sus dígitos, los mínimos, posiciones y medias de $R$ de Balsa en los 15 bloques hasta 50000. E + driver + D reproducen sus mínimos y posiciones de $S_B$ y $S_A$ en los mismos 15 bloques. D reproduce además los 4 decimales de $S_B$, $P_B$ y $R$ que da Benson (`bounded/greedy-opt19.txt` y `greedy-prim19.txt`) en $n=6516510$, $9699690$ y $16216200$ (datos/control_benson.txt).
2. **A frente a B**, para todo $2\le n\le 4\,194\,304$: $\max|R_A-R_B|=1{,}2\cdot10^{-14}$. Los dos dan el mismo minimizador, el mismo segundo valor y la misma media en cada bloque.
3. **C literal** (fracciones exactas, mcd) coincide con A en $R$ y con D en $S_B$ y $S_A$ para todo $n\le1000$ (diferencias $\le1{,}4\cdot10^{-15}$, el redondeo de imprimir en coma flotante), y confirma que `roughSum true = roughSum false`.
4. **D frente a A** en la parte rugosa, para todo $n\le50\,000$ ($3\cdot10^{-15}$) y en 2000 $n$ aleatorios de $[65536,\,4194303]$ con semilla 460 ($5\cdot10^{-13}$). D no usa el lema 2, así que esto comprueba también ese atajo.
5. **La cota de E nunca supera al valor exacto**: $LB\le S$ para todo $n\le50\,000$ en las dos convenciones (igualdad hasta $10^{-15}$ cuando no hay propios mayores que $T$), en los 2000 $n$ aleatorios (margen mínimo 0,066) y en los 1368 candidatos que calculó la poda para $k\ge13$.
6. Con $T=1000$ la poda da los mismos minimizadores y valores que con $T=2000$, con más candidatos (554 frente a 239 en el peor caso).
7. **F frente a D/A** en los 18 minimizadores nuevos: coinciden todos los dígitos impresos (diferencia $\le5\cdot10^{-13}$, por imprimir con 12 decimales).
8. **Precisión.** Las sumas son de doble precisión. Con `fsum`, el error de F en cada valor es menor que $10^{-15}$, así que los 12 decimales de las tablas son correctos. Los huecos entre el mínimo y el segundo valor ($\ge 10^{-3}$ en $R$; en $S$, $\ge 6{,}9\cdot10^{-5}$ hasta el menor entre el segundo valor calculado y la siguiente cota, peor caso $k=21$, B) son mucho mayores que cualquier error de redondeo.
9. **Comprobación independiente** (Claude Opus 5.5).
   - Escribí un programa propio en C sin leer A, B, D, E ni F: `codigo/comprobacion_independiente.c`, con la salida en `datos/comprobacion_independiente.txt`. Usa `long double`.
   - Calcula $R(n)$ para todo $n\in[2^{13},2^{22})$ con otra descomposición: $R(n)=\frac1{n-1}+\sum_{q\ \text{primo},\ n/2<q<n}\frac1{n-q}+\sum_{m\ \text{compuesto},\ n-\mathrm{lpf}(m)<m<n}\frac1{n-m}$, que se sigue directamente de la definición.
   - Para los totales, ejecuta el algoritmo voraz con su propio registro de primos prohibidos. Usa la cota $S\ge R+P_T$ con $T=1000$: los términos propios con $a>T$ no son negativos.
   - Evalúa por completo cada $n$ del bloque cuya cota quede por debajo del mejor $S$ encontrado: entre 8 y 569 evaluaciones por bloque y convención.
   - Resultado: en los nueve bloques $k=13,\dots,21$ obtiene los mismos mínimos de $R$, $S_B$ y $S_A$, las mismas posiciones y las mismas medias de $R$, con los 12 decimales de las tablas. Coincide también la descomposición $R+P$ en los minimizadores.

No comprobado: no hay aritmética racional exacta para $n>1000$; la cota inferior la calcula un solo programa (E), comprobado como se dice en 5 y 6; no hay Lean; no recalculé el censo de Balsa fila a fila más allá de sus mínimos y medias por bloque.

## 6. Qué queda abierto

Si $S_B$, $S_A$ o $R$ tienden a infinito. Los mínimos por bloque crecen despacio (de 1,876 a 1,996 para $R$, y de 2,166 a 2,285 para $S_B$, entre $2^{16}$ y $2^{22}$), lo que encaja con un crecimiento del orden de $\log\log n$, como la media de Li. Pero no prueba nada: los minimizadores son números con muchos primos pequeños, justo los que hacen difícil la cota puntual (véanse las reducciones de `Svyable/erdos-460` y de Chojecki).

## 7. Reproducir

```
cc -O3 -march=native -o rough_a rough_a.c -lm && ./rough_a 4194304 ra_2e22.bin > tabla_A.txt
python3 rough_b.py 4194304 rb_2e22.npy                       # unos 650 MB de RAM
cc -O3 -march=native -o greedy_d greedy_d.c
cc -O3 -march=native -o lowerbound_e lowerbound_e.c
./lowerbound_e 4194304 2000 ra_2e22.bin lbB_2e22.bin lbA_2e22.bin
python3 driver_min.py 4194303 lbB_2e22.bin lbA_2e22.bin 13 > tot_min_2e22.txt   # minimos de S_B y S_A
python3 literal_c.py 1000                                    # definicion literal, n<=1000
./greedy_d -range 2 50000 > d_range_5e4.txt                  # para las comprobaciones 3-5
./greedy_d $(cat muestra_aleatoria_n.txt) > d_muestra.txt     # los 2000 n aleatorios (datos/)
python3 exact_f.py 98280 120120 120121 132090 157080 157081 308910 510510 510511 524790 570570 570571 1141140 1141141 1689870 2107560 2282280 2282281 > f_argmins.txt
python3 checks.py                                            # resume las comprobaciones (tras los controles de abajo)
```

Para los controles de $n\le 50\,000$: `./rough_a 50000 ra_50000.bin`, `./lowerbound_e 50000 1000 ra_50000.bin lbB_5e4.bin lbA_5e4.bin` y `python3 driver_min.py 50000 lbB_5e4.bin lbA_5e4.bin 1`. Las sumas SHA-256 de las salidas binarias están en datos/sha256_salidas_binarias.txt. Recompilé los tres programas en C desde codigo/ con estas órdenes y repetí los controles de $n\le50\,000$: salida idéntica.
