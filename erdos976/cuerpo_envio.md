# Erdős #976: $F_f(n)$ exacto hasta $n=10^9$ para $x^2+1$, $x^2+x+1$, $x^2+2$ y $x^3+2$, y hasta $10^7$ para $x^4+1$, con las constantes óptimas $\min F_f(n)/n^d$ en cada década

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos976 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si $F_f(n)\gg n^d$, ni si $F_f(n)\gg n^{1+c}$ para todo $f$. Amplía la tabla del informe de este sitio (29-07-2026, $x^2+1$ hasta $10^6$) a $10^9$ y a cuatro polinomios más. Añade una reducción elemental (lema 1) que hace exacto el cálculo.

**Lo nuevo es** todo lo relativo a $x^2+x+1$, $x^2+2$ y $x^3+2$ (hasta $10^9$) y a $x^4+1$ (hasta $10^7$): las excepciones del resultado 1, las constantes óptimas por década, las cotas de $\kappa_f$ y los recuentos y récords que no figuran en OEIS. **No reclamo nada sobre $x^2+1$.** **Ya era público**, y no lo reclamo: para $x^2+1$, la tabla y las constantes hasta $10^6$ (informe del sitio), hasta $10^8$ (repositorio de David Balsa) y hasta $10^9$ (repositorio de rolottr); ambos se publicaron el 25-12-2026, después de mi búsqueda, y mis valores coinciden con los suyos. También eran públicos la constante de $[10^8,10^9]$, que se deduce del récord de hueco de A308988, y las listas de valores primos de los cinco polinomios.

## 1. Enunciado y notación

Sea $f\in\mathbb Z[x]$ irreducible de grado $d\ge2$ y sea $F_f(n)$ el mayor primo que divide a $\prod_{m\le n}f(m)$, es decir, $F_f(n)=\max_{m\le n}P^+(f(m))$. Erdős pregunta por el orden de $F_f(n)$; en particular, si $F_f(n)\gg_f n^{1+c}$ y si incluso $F_f(n)\gg_f n^d$. Trato cinco polinomios irreducibles, todos crecientes y positivos en $m\ge1$:
$$x^2+1,\quad x^2+x+1,\quad x^2+2\ (d=2),\qquad x^3+2\ (d=3),\qquad x^4+1\ (d=4).$$
Escribo $m_0(n)=\max\{m\le n: f(m)\text{ es primo}\}$ y, para $A\le B$,
$$c_f(A,B)=\min_{A\le n\le B}\frac{F_f(n)}{n^d}\qquad(n\text{ entero, intervalo cerrado}).$$
Llamo *meseta* a cada intervalo $[m_i,\,m_{i+1}-1]$ entre dos $m$ consecutivos con $f(m)$ primo. $M$ es el límite del cálculo: $M=10^9$, salvo $M=10^7$ para $x^4+1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Nicolas Fernando Martini, envío `hw8gmq`** (VERIFICADO el 25-12-2026). Es el censo de $x^2+1$ hasta $10^9$ del repositorio de rolottr citado abajo. Aquí no reclamo nada sobre $x^2+1$.
- **Envíos `3hjfio` y `73g6qq` de este sitio** (David Balsa y thealex9817, VERIFIED el 25-12-2026; revisados después de escribir esto): solo $x^2+1$, hasta $10^8$ (el repositorio de Balsa que cito abajo) y hasta $10^6$. No reclamo nada de esos tramos.
- **Informe del sitio** (/report/976, 29-07-2026). Teoría: la mejor cota general es la de Tenenbaum, $F_f(x)>x\exp((\log x)^\alpha)$ para todo $\alpha<2-\log4$; hay potencias $x^{1+c}$ para familias concretas (Heath-Brown e Irving para $x^3+2$, Ermoshin para cúbicas mónicas, Pascadi y Grimmelt–Merikoski para $x^2+1$, entre otras). Cálculo: factorización exacta de $m^2+1$ para $m\le10^6$, con seis constantes exactas $c_{x^2+1}(A,B)$: en $[2,9]$ y en $[10^k,10^{k+1}]$ para $1\le k\le5$. En particular $F_{x^2+1}(n)\ge0{,}998112594359576\,n^2$ en $[10^5,10^6]$. También da 54 111 récords hasta $10^6$ y la meseta más larga, $[840904,841115]$.
- **Envíos del sitio:** ninguno sobre #976. **MathMining** (data.json de hoy, 1416 filas): ninguna fila sobre #976.
- **plasma-ai/erdos** (wiki E0976 y sus 9 páginas de reclamaciones: Heath-Brown, Irving, de la Bretèche, Dartyge–Maynard, Carella, Pascadi, Grimmelt–Merikoski, Ermoshin y Bhalla): todo es teoría; no hay ningún cálculo de $F_f(n)$.
- **GitHub:** los repositorios «erdos 976» son Ranbaixin/erdos-976-lean (Lean, teoría), su copia en PalomarArchive y una plantilla de vibemathing sin resultados. No hay issues de teorth/erdosproblems con «976». La búsqueda de código de GitHub devolvió HTTP 408 y 429 (límite de uso), así que esa vía no está completa; la búsqueda web de las constantes nuevas no encontró nada.
- **Repositorio `davidbp87-droid/erdos-976-x2plus1-census-1e8`** (David Balsa, creado el 25-12-2026 a las 00:06 UTC, después de mi búsqueda; no figura todavía como envío en este sitio): $F_{x^2+1}(n)$ exacto para $n\le10^8$ y las constantes óptimas por década hasta $[10^7,10^8]$, con mínimo $0{,}999958966995059\ldots$ en $[10^7,10^8]$. Coincide con mi casilla. Solo trata $x^2+1$.
- **Repositorio `rolottr/erdos-976-x2plus1-1e9`** (25-12-2026, 08:20 UTC, después de mi búsqueda): $F_{x^2+1}(n)$ exacto para $n\le10^9$, con el mínimo de $[10^8,10^9]$ igual a $0{,}999991539009\ldots$ en $n=104\,715\,649$ ($m=104\,715\,206$). Coincide con mi casilla. Solo trata $x^2+1$, así que toda la columna $x^2+1$ de este envío ya es pública.
- **Los valores primos de estos polinomios ya están enumerados mucho más lejos que aquí**, y no reclamo esas listas como nuevas:
  - $m^2+1$: Wolf (arXiv:0803.1456) hasta $10^{20}$ y Grantham–Graves (arXiv:2502.03513) hasta $6{,}25\cdot10^{28}$. Los recuentos están en OEIS A083844 y los récords de huecos en A293564, A308987 y A308988 (hasta $m\approx8{,}6\cdot10^{10}$).
  - $m^2+m+1$: A002384; los recuentos para $m\le10^k$ están en A319228 hasta $10^{11}$.
  - $m^4+1$: A000068; los recuentos por debajo de $10^j$ están en A214452 hasta $10^{40}$.
  - $m^2+2$ y $m^3+2$: A067201 y A067200, con b-files de 1000 términos.
- **$F_f(n)$ en OEIS:** solo A219586 ($F_{x^2+1}$, con b-file hasta $n=10^4$). Busqué por términos las sucesiones $F_f(n)$ de los otros cuatro polinomios (3,7,13,13,31,…; 3,3,11,11,11,19,…; 3,5,29,29,127,…; 2,17,41,257,…) y no están. Tampoco están, con varios desplazamientos, los recuentos de primos $m^2+2$ y $m^3+2$, ni los récords de huecos de $x^2+x+1$, $x^2+2$, $x^3+2$ y $x^4+1$.
- **No encontré**, aparte de los repositorios de Balsa y rolottr ($x^2+1$ hasta $10^8$ y $10^9$), ninguna constante $c_f(A,B)$ con $B>10^6$, ni ninguna para un polinomio distinto de $x^2+1$.

## 3. Resultados

### Resultado 1 (d): salvo para $n$ pequeños, el mayor primo es un valor primo de $f$

Para todo entero $1\le n\le M$ se cumple $F_f(n)=f(m_0(n))$, salvo en estos $n$:

| $f$ | $M$ | excepciones |
|---|---|---|
| $x^2+1$ | $10^9$ | $n=9$ |
| $x^2+x+1$ | $10^9$ | ninguna |
| $x^2+2$ | $10^9$ | $n=6,7,8$ |
| $x^3+2$ | $10^9$ | $n=2$, $8\le n\le28$, $38\le n\le44$ |
| $x^4+1$ | $10^7$ | $n=3,5$, $11\le n\le15$, $71\le n\le73$ |

Así, en esos rangos $F_f$ solo crece cuando $f(n)$ es primo.

### Resultado 2 (d): constantes óptimas por década

Cada casilla da $c_f(10^k,10^{k+1})$ redondeada a 12 decimales y, entre paréntesis, $(n;\,m)$: el $n$ donde se alcanza y el $m\le n$ con $P^+(f(m))=F_f(n)$. El valor exacto es $f(m)/n^d$, salvo en la casilla †, donde $F(12)=P^+(514)=257$. Las fracciones reducidas están en `datos/verify_min.txt`.

| intervalo | $x^2+1$ | $x^2+x+1$ | $x^2+2$ | $x^3+2$ | $x^4+1$ |
|---|---|---|---|---|---|
| $[10,10^2]$ | 0,552653061224 (35; 26) | 0,603305785124 (11; 8) | 0,423469387755 (14; 9) | 0,148726851852 (12; 8)† | 0,129700000000 (10; 6) |
| $[10^2,10^3]$ | 0,743792610050 (109; 94) | 0,845029585799 (130; 119) | 0,615331201077 (218; 171) | 0,508318338928 (104; 83) | 0,539775101938 (105; 90) |
| $[10^3,10^4]$ | 0,947608134111 (1243; 1210) | 0,964409121222 (1253; 1230) | 0,903226501952 (1310; 1245) | 0,868556603463 (1678; 1601) | 0,850985829121 (1037; 996) |
| $[10^4,10^5]$ | 0,988781768216 (10489; 10430) | 0,992659145737 (10198; 10160) | 0,969964414133 (11036; 10869) | 0,978589156859 (13772; 13673) | 0,969040941804 (12897; 12796) |
| $[10^5,10^6]$ | 0,998112594360 (109093; 108990) | 0,998656058816 (113806; 113729) | 0,995355329140 (102794; 102555) | 0,994958908646 (109910; 109725) | 0,995553541318 (108669; 108548) |
| $[10^6,10^7]$ | 0,999641461372 (1020719; 1020536) | 0,999786388657 (1034534; 1034423) | 0,999533463130 (1307354; 1307049) | 0,998867527581 (1045988; 1045593) | 0,999340516101 (1243089; 1242884) |
| $[10^7,10^8]$ | 0,999958966995 (10576743; 10576526) | 0,999970538519 (14832818; 14832599) | 0,999904188288 (10374266; 10373769) | 0,999905142906 (19196692; 19196085) | — |
| $[10^8,10^9]$ | 0,999991539009 (104715649; 104715206) | 0,999995836273 (123206810; 123206553) | 0,999984610629 (102797828; 102797037) | 0,999985310073 (103948274; 103947765) | — |

Qué ya era público:
- Las cinco primeras filas de $x^2+1$ son las del informe del sitio; aquí solo se reproducen.
- La casilla $x^2+1$, $[10^8,10^9]$ se deduce de un dato publicado: su meseta es $[104715206,104715649]$, el récord de hueco 444 que figura en A308988/A308987. En cambio, para $x^2+1$ los mínimos de $[10^6,10^7]$ y $[10^7,10^8]$ no están en mesetas récord (el cociente depende del hueco relativo $g/m$ y no solo de $g$), así que no se deducen de A308988. Para los otros cuatro polinomios no encontré publicados ni los récords de huecos.
- Las casillas $x^2+1$ de $[10^6,10^7]$ y $[10^7,10^8]$ están en el repositorio de Balsa (25-12-2026) con los mismos valores; aquí se confirman con un cálculo independiente.
- Todas las demás casillas (las de $x^2+x+1$, $x^2+2$, $x^3+2$ y $x^4+1$) son nuevas, que yo sepa.

**Consecuencias (d).** Los mínimos crecen de una década a la siguiente, así que la fila $[10^6,10^7]$ vale para todo el rango. Para todo entero $n\in[10^6,M]$:
$$\frac{F_f(n)}{n^d}\ \ge\ 0{,}99964146\ (x^2+1),\quad 0{,}99978638\ (x^2+x+1),\quad 0{,}99953346\ (x^2+2),\quad 0{,}99886752\ (x^3+2),\quad 0{,}99934051\ (x^4+1).$$
Las constantes están truncadas; el mínimo exacto sobre $[10^6,M]$ es el de la fila $[10^6,10^7]$ y se alcanza.

### Resultado 3 (d): cota uniforme del retraso

Sea $\kappa_f=\max_{100\le n\le M}(n-m_0(n))/(\ln n)^2$. Resulta $\kappa_f<1{,}300$ ($x^2+1$, máximo en $n=104715649$), $<0{,}804$ ($x^2+x+1$, en $n=14832818$), $<2{,}484$ ($x^2+2$, en $n=2941454$), $<2{,}174$ ($x^3+2$, en $n=42622$) y $<1{,}202$ ($x^4+1$, en $n=6027$). Con el resultado 1:
$$F_f(n)\ \ge\ f\bigl(\lceil n-\kappa_f(\ln n)^2\rceil\bigr)\qquad(100\le n\le M).$$

### Resultado 4 (d): recuentos $\#\{m\le10^k: f(m)\text{ primo}\}$, que sirven de control

| $k$ | $x^2+1$ | $x^2+x+1$ | $x^2+2$ | $x^3+2$ | $x^4+1$ |
|---|---|---|---|---|---|
| 6 | 54 110 | 88 118 | 27 868 | 33 795 | 52 611 |
| 7 | 456 362 | 745 582 | 236 984 | 287 956 | 445 869 |
| 8 | 3 954 181 | 6 456 835 | 2 054 021 | 2 492 536 | — |
| 9 | 34 900 213 | 56 988 601 | 18 127 692 | 22 009 949 | — |

Las columnas de $x^2+1$, $x^2+x+1$ y $x^4+1$ coinciden con A083844, A319228 y A214452. Las de $x^2+2$ y $x^3+2$ no las encontré publicadas. Los récords de huecos están en `datos/an*.txt`.

## 4. Pruebas de los lemas (a)

**Lema 1.** Sea $f\in\mathbb Z[x]$ estrictamente creciente en los enteros $m\ge1$, con $f(1)\ge2$. Sea $n\ge1$ tal que existe algún $m\le n$ con $f(m)$ primo, y sea $m_0=m_0(n)$ el mayor. Si $f(n)<2f(m_0)$, entonces $F_f(n)=f(m_0)$.

*Prueba.* El primo $f(m_0)$ divide al producto, luego $F_f(n)\ge f(m_0)$. Si $m\le m_0$, todo primo que divide a $f(m)$ es $\le f(m)\le f(m_0)$. Si $m_0<m\le n$, $f(m)$ no es primo y es $\ge2$, luego es compuesto. Así, su mayor factor primo es $\le f(m)/p$, donde $p\ge2$ es su menor factor primo, y por tanto $\le f(n)/2<f(m_0)$. $\square$

Por el lema 1, en cada meseta $F_f$ es constante, así que $F_f(n)/n^d$ alcanza su mínimo en el extremo derecho de la meseta. Por eso $c_f(A,B)$ se alcanza en el extremo derecho de alguna meseta o en $n=B$, y basta la lista de los $m$ con $f(m)$ primo para calcularlo de forma exacta.

**Lema 2 (Lucas).** Sea $N\ge3$. Supongamos que para cada primo $q\mid N-1$ existe $a_q$ con $a_q^{N-1}\equiv1$ y $a_q^{(N-1)/q}\not\equiv1\pmod N$. Entonces $N$ es primo.

*Prueba.* Por $a_q^{N-1}\equiv1$, $a_q$ es una unidad módulo $N$. Su orden divide a $N-1$ pero no a $(N-1)/q$, así que es múltiplo de $q^{v_q(N-1)}$. Entonces el exponente del grupo $(\mathbb Z/N\mathbb Z)^\times$ es múltiplo de todos los $q^{v_q(N-1)}$, es decir, de $N-1$. Ese exponente divide al orden $\varphi(N)\le N-1$. Luego $\varphi(N)=N-1$ y $N$ es primo. $\square$

**Lema 3 (criba completa).** Sea $f=x^2+bx+c$ y $L=\lfloor\sqrt{f(M)}\rfloor$. Para cada primo $p\le L$ y cada raíz $r$ de $f$ módulo $p$, se marcan los $m\le M$ con $m\equiv r\pmod p$ y $f(m)\ne p$. Entonces $m$ queda sin marcar si y solo si $f(m)$ es primo.

*Prueba.* Si $m$ está marcado, $p\mid f(m)$ y $f(m)\ne p$, luego $f(m)$ es compuesto. Si $f(m)$ es compuesto, tiene un factor primo $p\le\sqrt{f(m)}\le L$ con $p\ne f(m)$; como $m\bmod p$ es raíz de $f$ módulo $p$, $m$ queda marcado. $\square$

**Observación (a).** Si $f$ tiene coeficiente principal positivo, $F_f(n)\gg n^d$ equivale a lo siguiente: existen $\theta\in(0,1)$ y $c>0$ tales que, para todo $n$ grande, hay un $m\in[\theta n,n]$ con $P^+(f(m))\ge cn^d$. En efecto, si $F_f(n)\ge cn^d$, el $m\le n$ que da el máximo cumple $cn^d\le P^+(f(m))\le f(m)\le Cm^d$, luego $m\ge(c/C)^{1/d}n$. El recíproco es inmediato.

## 5. Método y comprobaciones

Todos los programas producen la misma salida: la lista ascendente de los $m\le M$ con $f(m)$ primo, en un fichero binario de enteros de 32 bits.

- **A** (`pa.c`, C). Precriba con los primos $p\le2^{16}$; las raíces de $f$ módulo $p$ se buscan probando todos los residuos. Después aplica Miller–Rabin fuerte con las 13 bases $2,3,\dots,41$. Esta prueba es determinista para $N<\psi_{13}=3\,317\,044\,064\,679\,887\,385\,961\,981$ (Sorenson–Webster, arXiv:1509.00864; comprobé aparte que $\psi_{13}$ es pseudoprimo fuerte para esas 13 bases y no para la base 43). La cota cubre los tres cuadráticos hasta $10^9$, $x^3+2$ hasta $m\le149\,136\,431$ y $x^4+1$ hasta $m\le1\,349\,546$. Más allá, A es solo un control probabilístico.
- **B, cuadráticos** (`pbq.c`, C, escrito por separado). Es la criba completa del lema 3, con raíces por Tonelli–Shanks y todos los primos $p\le\sqrt{f(10^9)}$ (50 847 534 primos). No usa ningún test probabilístico.
- **B, grados 3 y 4** (`pbc.c`, C). Clasifica **cada** $m\le M$ con un certificado:
  - compuesto: un factor primo $p\le997$ con $f(m)\ne p$, o un testigo de Fermat $2^{N-1}\not\equiv1$, o, para los pseudoprimos de base 2, otra base que falle;
  - primo: un certificado de Lucas (lema 2). $N-1$ se factoriza por completo con la identidad algebraica, $m^3+1=(m+1)(m^2-m+1)$ o $N-1=m^4$, más división por tentativa y rho de Pollard. Cada factor $q\ge2^{32}$ se certifica a su vez con el lema 2, y cada $q<2^{32}$ por división por tentativa. Las bases son los primos menores que 1000. El programa comprueba que el producto de las potencias de los $q$ reconstruye $N-1$.

  Por tanto, para $x^3+2$ y $x^4+1$ la lista de B es una prueba completa, también donde A ya no es determinista.
- **Análisis** (`analyze.py`, Python con numpy). Lee la lista, comprueba la hipótesis del lema 1 en **todas** las mesetas y calcula $c_f$ por décadas. Selecciona candidatos en coma flotante (con margen relativo $10^{-9}$) y decide entre ellos con fracciones exactas. Para $n\le N_s$ ($N_s=10^4$ para los cuadráticos, 3000 para $x^3+2$ y 300 para $x^4+1$) recalcula $F_f(n)$ sin la lista, factorizando cada $f(m)$ por división por tentativa.
- **Controles independientes en Python puro** (`brute.py`, `certpy.py`, `check_windows.py` y `verify_min.py`). No usan Miller–Rabin.

Comprobaciones:
1. Para los cinco polinomios, las listas de A y B son idénticas byte a byte (SHA-256 en `datos/ejecuciones.txt`).
   - Recuentos: $34\,900\,213$, $56\,988\,601$, $18\,127\,692$ y $22\,009\,949$ valores primos con $m\le10^9$, y $445\,869$ para $x^4+1$ con $m\le10^7$.
   - La primera versión de B usaba como bases de Lucas solo los primos $\le97$ y dejó un caso sin decidir: $m=685\,544\,469$ en $x^3+2$. Los 25 primos $\le97$ son restos cuadráticos módulo ese $N$, y la base 101 resuelve el factor $q=2$. Con las bases $<1000$, B se ejecutó otra vez entero: no queda ningún caso sin decidir y la lista coincide con la de A.
2. División por tentativa literal (`brute.py`) para $m\le20\,000$ (cuadráticos), $m\le3000$ ($x^3+2$) y $m\le400$ ($x^4+1$): coincide con el comienzo de cada lista.
3. `check_windows.py` reclasificó con certificados propios en Python $40\,000$ valores por cuadrático y $8000$ por cada polinomio de grado 3 y 4. Usó la ventana final $[M-W+1,M]$ y cuatro ventanas aleatorias (semilla 976). Volvió a probar la primalidad de 4811 primos listados: 0 discrepancias.
4. El cálculo independiente de $F_f(n)$ para $n\le N_s$ coincide con $f(m_0(n))$ fuera de las excepciones del resultado 1. Además, $F_{x^2+1}(n)$ coincide con los $10^4$ términos del b-file de A219586.
5. Los recuentos coinciden con A083844 (los 18 términos hasta $10^{18}$), A319228 ($k\le9$) y A214452 (los 24 términos hasta $10^{24}$ y el de $10^{28}$). Los récords de huecos de $x^2+1$ coinciden con A308988/A308987 hasta $m=104\,715\,206$.
6. Se reproduce todo el cálculo del informe del sitio: sus seis constantes con los mismos $n$ y testigos (la de $[2,9]$, $41/81$ en $n=9$, por cálculo directo), los 54 111 récords de $F$ en $[1,10^6]$ y la meseta $[840904,841115]$.
7. La hipótesis $f(e)<2f(m_0)$ del lema 1 se comprobó en todas las mesetas. Para $m_0\ge100$ basta $K(e-m_0+1)\le m_0$, con $K=4$ si $d\le3$ y $K=6$ si $d=4$, porque $(1+1/K)^d<2$. Cuando eso no se cumple (el peor caso es $x^2+2$, meseta $[171,218]$, cociente $0{,}28$) y en las mesetas con $m_0<100$, se comprobó la desigualdad exacta con enteros. Solo falla en mesetas iniciales, y esos $n$ quedan cubiertos por el cálculo directo del punto 4.
8. `verify_min.py` vuelve a comprobar, sin las listas, los 38 minimizadores de la tabla del resultado 2:
   - $n>2000$: certificado de Lucas de $f(m)$, un testigo de compuesto para cada $f(m')$ con $m<m'\le n$, y $f(n)<2f(m)$;
   - $n\le2000$: factorización completa de todos los $f(m')$ con $m'\le n$.

   Los 38 dan la fracción de la tabla.

## 6. Qué queda abierto

La pregunta de Erdős sigue abierta para todo $f$; aquí solo hay datos finitos. Interpretación (c): los datos son compatibles con $F_f(n)/n^d\to1$. En los rangos calculados, $1-F_f(n)/n^d$ es aproximadamente $d\,(n-m_0(n))/n\le d\kappa_f(\ln n)^2/n$. Por la observación del §4, demostrar $F_f(n)\gg n^d$ exige encontrar valores de $f$ con un factor primo de tamaño $\asymp n^d$ en todo intervalo $[\theta n,n]$, y para eso hoy no hay herramientas incondicionales (ni siquiera se sabe que $x^2+1$ tome infinitos valores primos).

## 7. Reproducir

Código en `codigo/` (`poly.h`, `pa.c`, `pbq.c`, `pbc.c`, `analyze.py`, `brute.py`, `certpy.py`, `check_windows.py`, `verify_min.py`) y guion `codigo/reproducir.sh`. Las órdenes principales:
```
cc -O3 -march=native -o pa pa.c; cc -O3 -march=native -o pbq pbq.c; cc -O3 -march=native -o pbc pbc.c
./pa 1 1000000000 A1.bin; ./pbq 0 1 1000000000 B1.bin; cmp A1.bin B1.bin   # x^2+1
./pa 2 1000000000 A2.bin; ./pbq 1 1 1000000000 B2.bin                       # x^2+x+1
./pa 3 1000000000 A3.bin; ./pbq 0 2 1000000000 B3.bin                       # x^2+2
./pa 4 1000000000 A4.bin; ./pbc 4 1000000000 B4.bin                         # x^3+2
./pa 5 10000000 A5.bin;   ./pbc 5 10000000 B5.bin                           # x^4+1
python3 analyze.py 1 A1.bin 1000000000      # idem 2..5
python3 verify_min.py constantes_claims.txt
```
Tiempos en un núcleo de un Mac cargado: A tardó entre 6 s y 280 s por polinomio y B entre 7 s y 1290 s (el más lento, B para $x^3+2$). La memoria máxima de B fue de 190 MB. Las listas ocupan unos 530 MB por programa y no se adjuntan; sus SHA-256 están en `datos/ejecuciones.txt`.
