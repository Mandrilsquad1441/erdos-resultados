# Erdős #1059: recuento exacto de los primos de Erdős hasta $10^{11}$ y un primo de Erdős certificado en cada intervalo $(2\,m!,\,3\,m!]$ para $6\le m\le 319$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1059 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional y con certificados. **No** decide si hay infinitos primos así. Amplía de $10^{10}$ a $10^{11}$ el recuento público y da, para cada $m$ entre 6 y 319, un primo explícito del intervalo $(2\,m!,3\,m!]$ con certificado de primalidad y certificados de que todas las diferencias $p-k!$ son compuestas. Ese es exactamente el enunciado del Corolario 1 de la prueba propuesta de J. Land (5-09-2026), que solo lo afirma para $m$ suficientemente grande y sin umbral explícito.

## 1. Enunciado y notación

Erdős pregunta si hay infinitos primos $p$ tales que $p-k!$ es compuesto para todo $k$ con $1\le k!<p$. Llamo a estos primos **primos de Erdős** y escribo $E(x)$ para el número de ellos $\le x$.

"Compuesto" es aquí estricto: el 1 no es compuesto. La sucesión OEIS A064152 solo pide que $p-k!$ no sea primo, y por eso incluye $p=2$ (pues $2-1!=1$). Escribo $E_{\rm OEIS}(x)$ para ese recuento. Hasta $10^{11}$ las dos convenciones solo difieren en $p=2$ (punto 4 de §5), así que $E_{\rm OEIS}(x)=E(x)+1$ para todo $x\ge2$ de la tabla.

## 2. Qué se sabía (búsqueda del 26-12-2026; última comprobación del sitio y de GitHub a las 11:54 CET, repetida a las 12:05 CET sin cambios)

- **OEIS A064152**: el b-file da los 10 000 primeros términos (hasta 1 279 123) y un comentario da $E_{\rm OEIS}(10^j)$ para $j\le9$.
- **Informe de este sitio** (/report/1059, 27-07-2026): recuentos estrictos hasta $10^9$, la cota $p-k!\ge r(k)^2$ ($r(k)$ = menor primo $>k$) y dos casos de igualdad, $769=6!+7^2$ y $6\,227\,021\,089=13!+17^2$.
- **Envío de thealex9817** (24-12-2026, VERIFIED, /submission/xzsgnm; repositorio TheAlex9817/erdos-mining): $E_{\rm OEIS}$ en $2\cdot10^9$, $5\cdot10^9$ y $10^{10}$ ($54\,634\,653$). La revisión del sitio dio el recuento estricto, $54\,634\,652$.
- **J. Land, «A proposed solution to Erdős Problem 1059: Prime avoidance for a sparse set of shifts»** (5-09-2026), con formalización en Lean en github.com/beetree/math_erdos_1059. Propone una prueba de que la respuesta es **sí**. Su Corolario 1 dice: *para todo $m$ suficientemente grande hay un primo $p\in(2\,m!,3\,m!]$ con $p-k!$ compuesto para todo $k!<p$*. El propio texto dice que es una prueba propuesta, sin revisión externa, y que no da un valor numérico del umbral. Su comprobación numérica llega a $10^8$. La wiki de plasma-ai/erdos marca el problema como resuelto por ese trabajo. La página de este sitio y la base de datos de teorth (estado «open», con 3 reclamaciones de prueba en el foro) lo siguen marcando abierto. **No** he revisado esa prueba.
- **W. Hoare, «On Erdős Problem 1059»** (marzo de 2026; scripts de Lean en github.com/wilkiehoare66/on-erdos-problem-1059). Según esos scripts, trata una variante más débil (enteros cuyos factores primos superan $l$, en lugar de primos, y solo parte de los $k$), con axiomas que dependen del teorema de los números primos. No da recuentos ni ejemplos.
- **No encontré** $E(x)$ para ningún $x>10^{10}$, ni ningún primo de Erdős explícito mayor que $13!+17^2\approx6{,}2\cdot10^9$ (el b-file llega a 1 279 123; la lista de thealex9817 hasta $10^{10}$ no está publicada, solo su SHA-256), ni una comprobación del Corolario 1 para valores concretos de $m$. Busqué en los envíos de este sitio sobre #1059, en MathMining (una sola fila, la de thealex9817), en GitHub (repositorios «erdos 1059» ordenados por actualización, y código: «A064152» y los recuentos), en la wiki de plasma-ai/erdos, en OEIS (los recuentos no forman una sucesión propia: solo aparecen en un comentario de A064152) y en el texto de Land.

**Lo nuevo es** (1) los valores exactos $E(2\cdot10^{10})$, $E(5\cdot10^{10})$ y $E(10^{11})=518\,251\,491$, obtenidos con dos programas escritos por separado; y (2) un primo de Erdős explícito y certificado en cada intervalo $(2\,m!,3\,m!]$ para todo $m$ con $6\le m\le 319$, junto con la comprobación de que en esos intervalos no hay ninguno para $m\le5$. Es decir, la conclusión del Corolario 1 de Land se cumple para todo $m\in[6,319]$ y falla para todo $m\in[1,5]$. El mayor de estos primos tiene 663 cifras. Lo ya público es: los recuentos hasta $10^{10}$, el b-file, la cota y los ejemplos del informe del sitio, y el enunciado asintótico de Land.

## 3. Resultados

### Resultado 1 (d): recuento exacto

| $x$ | $E(x)$ (estricto) | $E_{\rm OEIS}(x)$ | $\pi(x)$ | $E(x)/\pi(x)$ |
|---|---|---|---|---|
| $10^{9}$ (público) | 5 901 408 | 5 901 409 | 50 847 534 | 0,11606 |
| $10^{10}$ (público) | 54 634 652 | 54 634 653 | 455 052 511 | 0,12006 |
| $2\cdot10^{10}$ * | 104 395 093 | 104 395 094 | 882 206 716 | 0,11833 |
| $5\cdot10^{10}$ * | 261 651 730 | 261 651 731 | 2 119 654 578 | 0,12344 |
| $10^{11}$ * | 518 251 491 | 518 251 492 | 4 118 054 813 | 0,12585 |

Con * marco los valores que no encontré publicados. Como suma de control, para la lista estricta hasta $10^{11}$: $\sum p\equiv 7\,066\,117\,996\,934\,407\,713$ y $\sum p^2\equiv 677\,966\,822\,845\,288\,995 \pmod{2^{64}}$.

### Resultado 2 (a)+(d): un primo de Erdős en cada intervalo $(2\,m!,3\,m!]$, $6\le m\le 319$

**Proposición.** Para cada entero $m$ con $6\le m\le 319$ hay enteros $j_m\in\{1,2,3\}$ y $c_m$ tales que
$$p_m=c_m\,(m-j_m)!+1\quad\text{cumple}\quad 2\,m!<p_m\le 3\,m!,$$
$p_m$ es primo y $p_m-k!$ es compuesto para todo $k$ con $k!<p_m$. Para $1\le m\le5$ no hay ningún primo de Erdős en $(2\,m!,3\,m!]$.

Los pares $(j_m,c_m)$ y los certificados están en `datos/testigos.jsonl`. Los primeros son:

| $m$ | $j_m$ | $c_m$ | $m$ | $j_m$ | $c_m$ | $m$ | $j_m$ | $c_m$ |
|---|---|---|---|---|---|---|---|---|
| 6 | 3 | 305 | 16 | 2 | 486 | 26 | 2 | 1326 |
| 7 | 2 | 116 | 17 | 2 | 606 | 27 | 1 | 66 |
| 8 | 3 | 675 | 18 | 2 | 615 | 28 | 1 | 80 |
| 9 | 1 | 21 | 19 | 2 | 715 | 29 | 1 | 85 |
| 10 | 2 | 192 | 20 | 1 | 52 | 30 | 2 | 1764 |
| 11 | 2 | 224 | 21 | 2 | 841 | 31 | 1 | 77 |
| 12 | 2 | 272 | 22 | 2 | 972 | 32 | 2 | 1990 |
| 13 | 2 | 445 | 23 | 1 | 54 | 33 | 2 | 2159 |
| 14 | 2 | 374 | 24 | 1 | 61 | 34 | 2 | 2360 |
| 15 | 1 | 31 | 25 | 2 | 1228 | 35 | 2 | 2440 |

Por ejemplo, $p_6=305\cdot3!+1=1831$: $1831-1=2\cdot915$, $1831-2=31\cdot59$, $1831-6=5^2\cdot73$, $1831-24=13\cdot139$, $1831-120=29\cdot59$ y $1831-720=11\cdot101$; y 1831 es primo.

Para $m\le5$: por el recuento exacto (y por el b-file), los primos de Erdős $\le500$ son $101,211,367,409,419,461$, y ninguno está en $(2,3]$, $(4,6]$, $(12,18]$, $(48,72]$ o $(240,360]$.

**El certificado de cada $p_m$** consta de:
- la factorización completa de $p_m-1=c_m\,(m-j_m)!$ y, para cada primo $q\mid p_m-1$, una base $a_q$ con $a_q^{p_m-1}\equiv1$ y $a_q^{(p_m-1)/q}\not\equiv1\pmod{p_m}$ (lema 2);
- para cada $k=1,\dots,m$, un divisor $q$ de $d=p_m-k!$ con $1<q<d$ o, si no hay ninguno menor que $30\,000$, una base $b$ con $b^{d-1}\not\equiv1\pmod d$ (lema 3).

En total hay 33 654 diferencias certificadas por un divisor y 17 371 por un testigo de Fermat. El verificador comprueba todos los certificados, más los controles extra del punto 6 de §5, en unos 11 minutos de CPU con Python puro.

## 4. Lemas y pruebas

**Lema 1 (a).** Si $m\ge2$ y $2\,m!<p\le3\,m!$, los $k\ge1$ con $k!<p$ son exactamente $k=1,\dots,m$. ($k=0$ repite $0!=1!$.)
*Prueba.* Si $k\le m$, $k!\le m!<p$. Y $(m+1)!=(m+1)\,m!\ge3\,m!\ge p$. $\square$

**Lema 2 (a) (Lucas, en la forma de Brillhart–Lehmer–Selfridge, 1975).** Sea $N>1$. Si para cada primo $q\mid N-1$ hay un $a_q$ con $a_q^{N-1}\equiv1$ y $a_q^{(N-1)/q}\not\equiv1\pmod N$, entonces $N$ es primo.
*Prueba.* Cada $a_q$ es invertible módulo $N$. Si $q^e\,\|\,N-1$, el orden de $a_q$ divide a $N-1$ pero no a $(N-1)/q$, así que es múltiplo de $q^e$. Ese orden divide a $\varphi(N)$, luego $q^e\mid\varphi(N)$ para todo $q$, es decir $N-1\mid\varphi(N)$. Como $\varphi(N)\le N-1$, se tiene $\varphi(N)=N-1$ y $N$ es primo. $\square$

**Lema 3 (a) (Fermat).** Si $d>2$, $d\nmid b$ y $b^{d-1}\not\equiv1\pmod d$, entonces $d$ es compuesto.
*Prueba.* Si $d$ fuera primo, el pequeño teorema de Fermat daría $b^{d-1}\equiv1$. Y $d>1$ no primo es compuesto. $\square$

**Observación (a).** La forma $p=c\,(m-j)!+1$ hace que $p-1$ esté factorizado (lema 2) y que $p\equiv1\pmod q$ para todo primo $q\le m-j$. Por eso, para $k<q\le m-j$, $q\mid p-k!$ solo si $k!\equiv1\pmod q$ (por ejemplo $k=q-2$, por Wilson). Las diferencias tienen pocos factores pequeños, así que muchas necesitan el testigo de Fermat.

## 5. Método y comprobaciones

- **A** (C, 1 hilo): criba segmentada de Eratóstenes sobre impares, en bits, con segmentos de $2^{24}$. Para cada primo $p$ del segmento consulta si $p-k!$ es primo: para $k\le9$ en una ventana ampliada $[L-9!,L+S)$, y para $10\le k\le14$ en una ventana cribada aparte $[L-k!,L+S-k!)$. Tardó unos 12 minutos hasta $10^{11}$.
- **B** (C, 1 hilo, escrito aparte): un byte por impar, segmentos de $2^{23}$ y ventana ampliada para $k\le10$. En vez de consultar, recorre los **primos** $q$ de cada ventana y marca como malo $p=q+k!$. Cuenta los primos no marcados. Tardó unos 10 minutos.
- **C** (Python, fuerza bruta literal): criba hasta $X$ y comprueba cada primo contra todos los $k!<p$. Solo para $X\le10^7$.
- **Buscador** (Python): recorre $c$ en orden creciente para $j=1,2,3$, descarta con una criba los $c$ con $c\,(m-j)!+1$ divisible por un primo $<30\,000$, y para cada probable primo calcula los certificados. Que el buscador sea correcto no importa: lo que cuenta es el verificador.
- **Verificador** (Python, escrito aparte y sin importar nada del buscador): recalcula $p_m$ a partir de $(m,j_m,c_m)$ y comprueba el lema 1, todas las condiciones del lema 2 y todos los certificados del lema 3.

Nota: después de las ejecuciones hasta $10^{11}$ limpié dos líneas sin efecto en el código (la expresión que genera los puntos de control en A y una condición muerta en B) y comprobé que las salidas hasta $10^8$ no cambian. El buscador se corrigió a mitad de ejecución (buscaba las bases $a_q$ solo hasta 199, y como $p\equiv1$ módulo todo primo $\le m-j$, para $q=2$ no encontraba ninguna cuando $m-j\ge199$). Eso solo descartaba candidatos válidos; no afecta a los certificados, que comprueba el verificador.

Comprobaciones:
1. A y B dan exactamente la misma salida en los 31 puntos $x\in\{1,2,5\}\cdot10^j$ con $10\le x\le10^{11}$: $E$, $E_{\rm OEIS}$, $\pi$ y las dos sumas de control.
2. Los dos reproducen $\pi(x)$ en todos esos puntos (por ejemplo $\pi(10^{11})=4\,118\,054\,813$).
3. Los dos reproducen los recuentos de OEIS hasta $10^9$, los estrictos del informe del sitio hasta $10^9$ y los de thealex9817 en $2\cdot10^9$ ($11\,524\,389$), $5\cdot10^9$ ($29\,374\,713$) y $10^{10}$. También reproducen su suma de los primos de Erdős $\le10^{10}$ con la convención de OEIS: nuestra suma estricta más $p=2$ da $260\,543\,273\,985\,643\,296$, igual que la suya.
4. $E_{\rm OEIS}-E=1$ en todos los puntos. La única diferencia posible es un primo $p=k!+1$ (pues $p-k!=1$), y la de $p=2$ ya da 1.
5. C reproduce los 10 000 términos del b-file de A064152 y da $E(10^7)=71\,139$, igual que A y B.
6. El verificador acepta los 314 testigos, con $m$ consecutivos de 6 a 319. Además, como control que no usa los certificados: (i) para $m\le24$ ($p_m\le3\cdot24!<3{,}3\cdot10^{24}$) vuelve a decidir la primalidad de $p_m$ y de cada $p_m-k!$ con Miller–Rabin determinista (bases los 13 primeros primos, Sorenson–Webster 2015); (ii) a cada diferencia certificada por Fermat le pasa Miller–Rabin en bases 3 y 5, que también la declaran compuesta.
7. Los testigos con $p_m\le10^7$ ($m=6,\dots,10$) están en la lista de C.
8. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A, B, C ni el verificador ni leyó su código; `codigo/comprobacion_independiente/`, salida en `datos/salida_comprobacion_independiente.txt`). (i) Un tercer contador en C, con otra organización: bloques de $2^{22}$ impares en bytes, una ventana ampliada $[L-10!,L+2B)$ para $k\le10$ y una ventana cribada aparte para cada $k\ge11$. Da los mismos $E$, $\pi$ y sumas de control que A y B en los 16 puntos de $10^6$ a $10^{11}$. (ii) Un verificador de certificados propio, que recalcula a partir de $(m,j_m,c_m)$ el intervalo, la lista de $k$ con $k!<p_m$, la factorización de $p_m-1$ (factores primos por división), las bases del lema 2 y cada divisor o testigo de Fermat del lema 3. Acepta los 314 certificados (33 654 diferencias por divisor, 17 371 por testigo) y comprueba por fuerza bruta que no hay primos de Erdős en $(2m!,3m!]$ para $m\le5$. También releí a mano la prueba del lema 2.

**Qué descansa en un solo programa.** Los recuentos descansan en A y B, que coinciden, y en el contador del punto 8; los tres usan la criba de Eratóstenes. Los dos los escribí yo y los dos usan la criba de Eratóstenes, aunque con estructura distinta. Los testigos del resultado 2 no dependen de ningún programa: cada certificado se comprueba con las operaciones de los lemas 2 y 3. Yo los he comprobado con un único verificador.

## 6. Qué queda abierto

- La pregunta de Erdős. Si la prueba de Land es correcta, la respuesta es sí; no la he revisado.
- Un umbral explícito para el Corolario 1. Si se probara con un umbral $M\le320$, el resultado 2 daría el corolario para todo $m\ge6$, y 6 sería el mejor umbral posible.
- Observación (d), sin valor de prueba: $E(x)/\pi(x)$ no es monótono (0,1250 en $5\cdot10^9$, 0,1201 en $10^{10}$, 0,1183 en $2\cdot10^{10}$, 0,1234 en $5\cdot10^{10}$, 0,1259 en $10^{11}$). La bajada entre $5\cdot10^9$ y $2\cdot10^{10}$ sigue a $13!\approx6{,}2\cdot10^9$, donde se añade una diferencia más que vigilar (interpretación (c), no comprobada).

## 7. Reproducir

```
cc -O3 -o conteo_a codigo/conteo_a.c -lm && ./conteo_a 0 100000000000      # ~12 min
cc -O3 -o conteo_b codigo/conteo_b.c && ./conteo_b 0 100000000000          # ~10 min
python3 codigo/control_python.py 10000000 b064152.txt datos/testigos.jsonl   # control pequeño (b064152.txt: b-file de OEIS)
python3 codigo/verificar_testigos.py datos/testigos.jsonl                  # certificados, ~11 min
cc -O3 -o e1059 codigo/comprobacion_independiente/e1059.c && ./e1059 100000000000   # tercer contador, ~10 min
python3 -I codigo/comprobacion_independiente/ver1059.py datos/testigos.jsonl  # segundo verificador, ~5 min
python3 codigo/buscar_testigos.py 6 319 salida.jsonl                       # búsqueda (opcional)
```

Las salidas completas están en `datos/` (`conteo_a_1e11.txt`, `conteo_b_1e11.txt`, `control_python.txt`, `testigos.jsonl`, `verificacion.txt`).
