# Erdős #681: ocho excepciones nuevas entre $2\cdot10^{13}$ y $4{,}14\cdot10^{13}$, con certificado completo, y recuentos exhaustivos en tres ventanas nuevas

**Tipo:** resultado parcial y computacional. **No** decide el problema. Da elementos nuevos del conjunto excepcional, mayores que el mayor publicado ($10\,018\,368\,102\,876$, Jarosz, noviembre de 2026). Por tanto, da una cota inferior nueva, $N_0>41\,328\,471\,104\,466$, para cualquier umbral a partir del cual la respuesta fuese «sí».

## 1. Enunciado y notación

$p(m)$ es el menor factor primo de $m$. Llamo **excepción** a un $n\ge1$ para el que **no** existe $k\ge1$ con $n+k$ compuesto y $p(n+k)>k^2$. Es la negación del enunciado interior de Formal Conjectures: `∃ k > 0, (n + k).Composite ∧ ∀ p, IsLPF p (n + k) → p > k ^ 2`. $E$ es el conjunto de excepciones. Erdős pregunta si todo $n$ suficientemente grande no es excepción, es decir, si $E$ es finito. Un primo $q$ es **malo** si $q-1\in E$. Por el lema 1, todo elemento de $E$ es de la forma $q-1$ con $q$ primo malo.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Este sitio:** el informe de #681 está marcado SKIPPED (julio de 2026) y no hay envíos. MathMining no tiene filas sobre #681.
- **OEIS A389680** (Kalogeropoulos, octubre de 2025): la variante con $k>1$, con 68 términos, hasta 73. No encontré en OEIS la lista de $E$, la de primos malos, la de primos buenos ni los recuentos por década (busqué varias ventanas de cada una).
- **plasma-ai/erdos** (wiki E0681, octubre de 2026): la reducción a $n=q-1$, la cota $k<n^{1/4}+1$, y que con $k$ acotado se falla infinitas veces (por Dirichlet). No tiene reclamaciones.
- **Wilder**, GitHub `jaredwilder/erdos681-large-prime-shifts` (septiembre de 2026): cuenta los primos malos de $[10^{11},10^{12}]$ por bloques de $10^{10}$. El mayor primo malo por debajo de $10^{12}$ es $999\,997\,304\,513$, y comprueba en Lean que $999\,997\,304\,512\in E$. Da también los récords del menor testigo hasta $q=2\,872\,981$.
- **Jarosz**, isitsolved iis:2611.00180v3 (29-11-2026, aceptado por un revisor): calcula todo $E\cap[1,10^{11}]$ ($7\,486\,107$ elementos; el mayor es $99\,999\,696\,150$) y cuatro ventanas: $[10^{12},10^{12}+10^9)$ con 118, $[10^{13},10^{13}+2\cdot10^{10})$ con 6, y $[10^{14},10^{14}+5\cdot10^7)$ y $[10^{15},10^{15}+5\cdot10^7)$ con 0. **El mayor elemento de $E$ publicado es $10\,018\,368\,102\,876$.** Su «modelo de relojes», que es heurístico, espera 890 excepciones en $[10^{13},2\cdot10^{13})$, 82 en $[2\cdot10^{13},5\cdot10^{13})$, 0,98 en $[5\cdot10^{13},10^{14})$ y 0,012 en $[10^{14},2\cdot10^{14})$.
- **Ranbaixin**, GitHub `Ranbaixin/exceptional-rough-composite-shifts` (diciembre de 2026, preprint sin revisión): $|E\cap[1,X]|=O(X^{2195/2496+\varepsilon})$. No decide la finitud.
- **No encontré** ningún elemento de $E$ mayor que $10\,018\,368\,102\,876$, ni recuentos entre $1{,}002\cdot10^{13}$ y $10^{14}$ (más arriba solo están las dos ventanas de $5\cdot10^7$ de Jarosz, sin excepciones). Busqué en GitHub (repositorios «erdos 681» y «erdos 680 681»; código: $10018368102876$ y $10018368102877$ dan 0 resultados; tres de los valores nuevos, $20005654554359$, $30480266705851$ y $41328471104467$, también dan 0), en los issues de teorth/erdosproblems y en el issue #1952 de grandchallenge/MATH-PROGRAMME (sin cálculos), en arXiv, en OEIS, en isitsolved (etiqueta erdos-681: solo las tres versiones de Jarosz) y en la web.

## 3. Resultados

### Resultado 1 (d): ocho elementos nuevos de $E$

| $n\in E$ | $q=n+1$ | desplazamientos $k$ impares | de ellos con $n+k$ primo |
|---|---|---|---|
| 20 005 654 554 358 | 20 005 654 554 359 | 1056 | 94 |
| 20 070 693 660 168 | 20 070 693 660 169 | 1057 | 71 |
| 30 370 091 943 318 | 30 370 091 943 319 | 1173 | 85 |
| 30 370 091 943 342 | 30 370 091 943 343 | 1173 | 85 |
| 30 370 091 943 348 | 30 370 091 943 349 | 1173 | 84 |
| 30 480 266 705 848 | 30 480 266 705 849 | 1174 | 84 |
| 30 480 266 705 850 | 30 480 266 705 851 | 1174 | 83 |
| **41 328 471 104 466** | 41 328 471 104 467 | 1267 | 89 |

«Desplazamientos» cuenta los $k$ impares con $3\le k$ y $k^4<n+k$, que son los únicos que hay que mirar (lema 4). Para cada $n$ hay un certificado completo en `datos/certificados/`: una prueba de que $q=n+1$ es primo y, para **cada** uno de esos $k$, o bien el menor factor primo de $n+k$ (que resulta ser $\le k^2$), o bien una prueba de que $n+k$ es primo.

Los primos malos vienen en grupos: $30\,370\,091\,943\,319$, $\dots343$ y $\dots349$ están a distancia 30, y $30\,480\,266\,705\,849$, $\dots851$ son primos gemelos (Jarosz ya tenía un par gemelo, $10\,002\,925\,621\,397$ y $\dots399$, y Wilder observó la misma agrupación).

**Consecuencia (a, dado el resultado 1).** Si existe $N_0$ tal que todo $n\ge N_0$ tiene un $k$ válido, entonces $N_0>41\,328\,471\,104\,466$. Antes, la mayor cota publicada era $N_0>10\,018\,368\,102\,876$ (Jarosz), y la comprobada en Lean era $N_0>999\,997\,304\,512$ (Wilder).

### Resultado 2 (d): recuentos exhaustivos en ventanas nuevas

| ventana de $q$ | primos $q$ en la ventana | primos malos |
|---|---|---|
| $[2\cdot10^{13},\ 2\cdot10^{13}+2\cdot10^{11})$ | 6 529 140 014 | 2 |
| $[3\cdot10^{13},\ 3\cdot10^{13}+5\cdot10^{11})$ | 16 108 031 602 | 5 |
| $[4\cdot10^{13},\ 4\cdot10^{13}+1{,}4\cdot10^{12})$ | 44 675 324 314 | 1 |

Los primos malos de estas ventanas son exactamente los de la tabla del resultado 1. Los recuentos por bloques de $10^{11}$ (o $5\cdot10^{10}$) están en `datos/bloques/`.

### Resultado 3 (d, control): reproducción de lo publicado

El programa A reproduce exactamente los datos de Jarosz: los recuentos por década hasta $10^8$ ($21, 124, 794, 4660, 25681, 126060, 502514$; total $659\,858$ contando $n=1$), y sus dos ventanas. En $[10^{12},10^{12}+10^9)$ hay $36\,190\,991$ primos y 118 malos. En $[10^{13},10^{13}+2\cdot10^{10})$ hay $668\,108\,404$ primos y 6 malos, el mayor $10\,018\,368\,102\,877$. También reproduce el bloque $[9{,}9\cdot10^{11},10^{12})$ de Wilder ($361\,977\,421$ primos, 1203 malos, el mayor $999\,997\,304\,513$) y el total de Jarosz hasta $10^{11}$: $|E\cap[1,10^{11}]|=7\,486\,107$, de ellos $6\,826\,249$ en $(10^8,10^{11}]$, con máximo $99\,999\,696\,150$.

### Resultado 4 (d, menor): récords del menor testigo hasta $10^{10}$

Para $n\notin E$ sea $k(n)$ el menor $k$ válido ($k(n)=1$ si $n+1$ es compuesto). Hasta $n=10^{10}$, los valores récord de $k(n)$ mayores que 1 son **exactamente** los impares $3,5,7,\dots,313$, cada uno una vez, y el último es $k=313$ en $n=9\,650\,703\,370$. La tabla completa (156 filas, el menor $n$ con $k(n)=k$ para cada impar $k\le313$) está en `datos/records_menor_testigo_1e10.txt`. Las 20 primeras filas, hasta $k=41$ en $q=2\,872\,981$, ya las había publicado Wilder. Como $k(n)<n^{1/4}+1$ (lema 3), los récords van pegados a esa cota.

## 4. Lemas y pruebas (a)

**Lema 1.** Si $n+1$ es compuesto, $k=1$ vale. *Prueba.* $p(n+1)\ge2>1=k^2$. $\square$

**Lema 2.** Si $q=n+1$ es un primo impar, todo $k$ par falla. *Prueba.* $n$ es par, luego $2\mid n+k$ y $p(n+k)=2\le k^2$. $\square$

**Lema 3.** Si $k$ vale para $n$, entonces $k^4<n+k$. *Prueba.* $n+k$ es compuesto, así que $k^2<p(n+k)\le\sqrt{n+k}$. $\square$

**Lema 4 (certificado).** Sea $q=n+1$ un primo impar. Supongamos que para cada $k$ impar con $3\le k$ y $k^4<n+k$, el número $n+k$ es primo o tiene un divisor primo $d\le k^2$. Entonces $n\in E$. *Prueba.* $k=1$ falla porque $n+1$ es primo. Los $k$ pares fallan por el lema 2, y los impares con $k^4\ge n+k$, por el lema 3. Los demás fallan porque $n+k$ no es compuesto o porque $p(n+k)\le d\le k^2$. $\square$

**Lema 5 (codificación de A).** Para $m$ compuesto y $k\ge1$ entero, $p(m)>k^2\iff\lceil\sqrt{p(m)}\,\rceil>k$. *Prueba.* $p(m)>k^2\iff\sqrt{p(m)}>k\iff\lceil\sqrt{p(m)}\,\rceil>k$, porque $k$ es entero. $\square$

**Primalidad.** Uso el teorema de Lucas: si hay un $a$ con $a^{q-1}\equiv1\pmod q$ y $a^{(q-1)/r}\not\equiv1\pmod q$ para cada primo $r\mid q-1$, entonces $q$ es primo. La factorización de $q-1$ se hace por división por tentativa completa, que prueba a la vez que sus factores son primos. Aplico esta prueba a cada $q$ y a cada $n+k$ primo de los certificados (opción `--lucas`). Además paso Miller–Rabin con las 13 primeras bases primas (determinista por debajo de $3{,}3\cdot10^{24}$, Sorenson y Webster, 2017), pero no hace falta. Con eso todo el certificado es elemental: (a) junto con (d).

## 5. Método y comprobaciones

- **A** (C, `sieve681.c`, 1 hilo): criba segmentada de los impares $m$ de $[\mathrm{lo},\mathrm{hi}+K]$, con $K\approx\mathrm{hi}^{1/4}$. Guarda $S[m]=\lceil\sqrt{p(m)}\,\rceil$ (16 bits), o 0 si $m$ es primo. Recorre los primos $r\le\sqrt{\mathrm{hi}+K}$ en orden decreciente y escribe sin condición en los múltiplos impares de $r$ desde $r^2$, así que el último valor escrito es el del menor primo. Después, para cada primo $q$ de la ventana, recorre $k=3,5,7,\dots$ mientras $k^4<n+k$ y para en el primer testigo ($S\ne0$ y $S>k$, lema 5). Si no hay ninguno, $q$ es malo. Procesa unos $6\cdot10^8$ enteros por segundo cerca de $3\cdot10^{13}$. La ventana de $2\cdot10^{13}$ la corrí con segmentos de $2^{20}$ impares y el resto con $2^{22}$ (es la única diferencia), y las dos versiones dan salidas idénticas en las pruebas.
- **B** (C, `check681b.c`, escrito aparte): usa una criba de bits solo para saber si $q$ es primo. Para cada $k$ divide $n+k$ por los primos $\le k^2$ y, si ninguno lo divide, aplica Miller–Rabin determinista (12 bases, aritmética de 128 bits). Es unas 80 veces más lento que A.
- **C** (Python, `verify681.py`): comprueba certificados (lema 4 y primalidad). Divide por $3,5,7,9,\dots$, de modo que el primer divisor hallado es primo, y usa Miller–Rabin y Lucas. No comparte código con A ni con B.
- **D** (Python, `brute.py`): la definición literal, sin los lemas 2 a 5. Para cada $n$ prueba todos los $k$ con $k^2<n+k$ (si $k^2\ge n+k$, entonces $p(n+k)\le n+k\le k^2$) y calcula $p(n+k)$ dividiendo por todos los $d\ge2$.

Comprobaciones:
1. A y D dan la misma lista de excepciones para $n\le20\,000$: 1609 elementos, contando $n=1$.
2. A y B dan la misma lista de primos malos $q\le10^6+1$ (31 283) y los mismos recuentos y listas en una ventana de $10^8$ que empieza $5\cdot10^7$ antes de cada grupo del resultado 1 (por ejemplo, $[20\,005\,604\,554\,359,\ 20\,005\,704\,554\,359)$: $3\,265\,246$ primos y 1 malo).
3. A reproduce los datos publicados (resultado 3). C confirma que $999\,997\,304\,513$ (Wilder) y $10\,018\,368\,102\,877$ (Jarosz) son malos. Para el primero obtiene 499 desplazamientos impares, 39 de ellos primos, como en el fichero `bigbad_endpoints.json` de Wilder. Los récords del menor testigo de A coinciden con los 20 de Wilder hasta $q=2\,872\,981$.
4. C certifica con `--lucas` cada primo malo nuevo del resultado 1. Los certificados están en `datos/certificados/`, y un quinto programa corto (`readcert.py`) los relee sin buscar factores: comprueba que las filas son exactamente los $k$ impares con $k^4<n+k$, que cada $d$ cumple $1<d\le k^2$ y $d\mid n+k$, y que las filas P y $q$ son primos probables fuertes en las bases $2,\dots,41$.
5. C rechaza primos buenos conocidos (167 con $k=3$, pues $169=13^2$; 1069 con $k=5$, pues $1073=29\cdot37$) y números compuestos.

## 6. Qué queda abierto

- La pregunta misma: si $E$ es finito. Nada de lo anterior la decide. Solo dice que, si $E$ es finito, su máximo es al menos $41\,328\,471\,104\,466$.
- (c) El modelo de Jarosz espera 82 excepciones en $[2\cdot10^{13},5\cdot10^{13})$ y casi ninguna por encima de $10^{14}$. Las ventanas del resultado 2 (2, 5 y 1 primos malos, que forman 2, 2 y 1 grupos) no contradicen ese orden de magnitud, pero son pocas observaciones, y no he recalculado su modelo.
- Hallar el mayor elemento de $E$ exigiría recorrer de forma exhaustiva al menos $[10^{13},2\cdot10^{14}]$. Con A, a $6\cdot10^8$ enteros por segundo, serían unas 90 horas de un núcleo. Aquí usé unas 0,9 horas de un núcleo para las tres ventanas nuevas y unos 10 minutos para los controles.

## 7. Reproducir

```
cc -O3 -march=native -o sieve681 sieve681.c -lm
cc -O3 -march=native -o check681b check681b.c -lm
./sieve681 20000000000000 20200000000000          # imprime "BAD q" y un resumen en stderr
mkdir -p runs && ./runchunks.sh 30000000000000 100000000000 5   # bloques de 1e11
./check681b 20005604554359 20005704554359         # control B alrededor de un primo malo
python3 verify681.py 30480266705851 --lucas --out=.   # certificado completo
python3 brute.py 20000 out.txt                    # definición literal, n <= 20000
python3 readcert.py ../datos/certificados/cert_p*.txt   # relee los certificados
```

Los programas están en `codigo/`: A tiene 76 líneas, B 53, C 91, D 22 y `readcert.py` 26. Las salidas de cada bloque, los certificados y las comprobaciones están en `datos/`.
