# Erdős #536: cota inferior $f(N)\gg N/(\log N)^{c}$ para todo $c>c^*=0{,}22282\ldots$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos536 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: una cota inferior nueva, con exponente explícito y prueba elemental completa, para el tamaño máximo de un conjunto sin triángulos de mcm. **No** resuelve el problema: la pregunta del enunciado ($f(N)=o(N)$) ya la respondió Shouqiao Wang (§2), y esta cota es **más débil** que un exponente que Sam Korsky ha anunciado sin publicar (§2).

## 1. Enunciado y notación

$[a,b]$ es el mínimo común múltiplo. Un **triángulo** es un trío de enteros distintos $a,b,c$ con $[a,b]=[b,c]=[a,c]$. $f(N)$ es el mayor tamaño de un $A\subseteq\{1,\dots,N\}$ sin triángulos (OEIS A401118). El problema #536 pregunta si todo $A\subseteq\{1,\dots,N\}$ con $|A|\ge\varepsilon N$ contiene un triángulo cuando $N$ es grande, es decir, si $f(N)=o(N)$. $P$ y $p$ denotan siempre primos, $v_q$ la valoración $q$-ádica, $\pi(x)$ el número de primos $\le x$, y

$$I(c)=\int_{1/2}^{1}\frac{(1-t)^{-c}}{t}\,dt\qquad(0\le c<1).$$

Etiquetas: (a) elemental y demostrado aquí; (b) módulo un teorema citado; (c) plausible, no demostrado; (d) computacional.

## 2. Qué se sabía (búsqueda del 26-12-2026, entre las 21:25 y las 21:27 CET; repetida a las 21:30 CET, ver §5)

- **La pregunta está respondida.** Shouqiao Wang (julio de 2026, github.com/ShouqiaoW/erdos, carpeta `536`, manuscrito de 33 páginas) demuestra $f(N)=o(N)$; la wiki de plasma-ai/erdos (página E0536) lo recoge como demostración. El repositorio La5u/erdos-536 da la forma cuantitativa $f(N)\ll N/(\log\log N)^{c}$ y deetilya/erdos-536-equal-lcm una prueba en Lean. Cotas superiores anteriores del foro bajan hasta $(0{,}7845+o(1))N$ (según la wiki). Este sitio aún muestra #536 como OPEN.
- **Valores exactos.** OEIS A401118 (Mark Ma, 15-10-2026) lista $f(N)$ para $N\le 656$. El envío `8pcnlt` de David Balsa en este sitio (VERIFIED, «no nuevo») recalcula parte de ellos.
- **Cotas inferiores**, todas leídas en la página E0536 de la wiki de plasma-ai/erdos:
  - Abbott y Gardner (Canad. Math. Bull. 10 (1967), 173–177): $f(N)>(1-\varepsilon)N\log\log N/\log N$.
  - Construcción del foro del 19-08-2025 (Desmond Weisenberg): $f(N)\gg_t N(\log\log N)^t/\log N$ para todo $t$.
  - **Sam Korsky**, comentario del 15-06-2026: esbozo de $f(N)\ge N/(\log N)^{1-1/e+o(1)}$ (enteros libres de cuadrados de $(N/2,N]$ con $k=\lfloor\log\log N/e\rfloor$ factores primos que reciben los $k$ colores de una coloración aleatoria de los primos). $1-1/e=0{,}632\ldots$ La wiki añade que su autor **anuncia una nota con un exponente menor**. La wiki no da la cifra; el exponente anunciado es $0{,}059\ldots$, dato que conozco solo por una copia de terceros del comentario (no leí erdosproblems.com) y que no he podido contrastar con una fuente primaria. Esa nota **no es pública** a la hora de la búsqueda: el listado de arXiv del autor (consultado a las 21:26 CET) no la contiene.
- **Comparación honesta:** el exponente de este envío, $0{,}2228$, es mejor que el del esbozo público ($0{,}632$) y **peor** que el $0{,}059$ anunciado. Si la nota de Korsky aparece, este resultado queda superado.
- **Una afirmación pública errónea.** El repositorio rajveersinh-is-dev/erdos-problem-536-lcm-sets afirma $f(N)\ge N/2+\log_2N-1$ alegando que $\{\lfloor N/2\rfloor+1,\dots,N\}$ no tiene triángulos. Es falso: $\{870,899,930\}\subset(500,1000]$ es un triángulo (los tres mcm valen $29\cdot30\cdot31=26970$), y contradice el teorema de Wang. No lo cuento como cota.
- **No encontré** ninguna cota inferior demostrada de la forma $N/(\log N)^{c}$ con $c\le 0{,}2228$, ni la recursión del lema 2. Dónde busqué: §5.

## 3. Resultados

**Lema 1 (a).** Sea $\mathcal Q$ un conjunto de primos y $B$ un conjunto de enteros positivos tal que cada $n\in B$ cumple $\sum_{q\in\mathcal Q}v_q(n)=1$. Si $a,b,c\in B$ forman un triángulo, entonces los tres son divisibles por un mismo $P\in\mathcal Q$, y $a/P,\ b/P,\ c/P$ forman un triángulo.

**Lema 2 (a).** Para todo $N\ge1$,
$$f(N)\ \ge\ \sum_{\sqrt N<P\le N} f\big(\lfloor N/P\rfloor\big).$$

**Lema 3 (a).** $I$ es continua y estrictamente creciente en $[0,1)$, $I(0)=\log 2<1$ e $I(c)\to\infty$ cuando $c\to1$. Hay por tanto un único $c^*\in(0,1)$ con $I(c^*)=1$. Además $I(c)=\sum_{k\ge0}\dfrac{2^{-(k+1-c)}}{k+1-c}$.

**Valor numérico (d).** $I(0{,}22282)=0{,}9999988\ldots<1<1{,}0000166\ldots=I(0{,}22283)$, luego $0{,}22282<c^*<0{,}22283$; $c^*=0{,}2228207\ldots$ (`codigo/exponente.py`).

**Teorema 4 (a, usando el teorema de Mertens y la cota de Chebyshev; ver §4.4).** Para cada $c>c^*$ existe $\kappa=\kappa(c)>0$ tal que
$$f(N)\ \ge\ \kappa\,\frac{N}{(\log N)^{c}}\qquad\text{para todo }N\ge3.$$
La constante $\kappa$ no es explícita (depende de las constantes de Mertens y Chebyshev).

**Construcción explícita (a) y sus tamaños (d).** Sea $U(M)=\{1,\dots,M\}$ si $M\le5$ y $U(M)=\bigcup_{\sqrt M<P\le M}P\cdot U(\lfloor M/P\rfloor)$ si $M\ge6$. $U(N)\subseteq\{1,\dots,N\}$ no tiene triángulos (lema 2 e inducción), así que $f(N)\ge E(N):=|U(N)|$.

| $N$ | $10^3$ | $10^4$ | $10^5$ | $10^6$ | $10^7$ | $10^8$ | $10^9$ |
|---|---|---|---|---|---|---|---|
| $E(N)$ | 380 | 3719 | 35235 | 338464 | 3275946 | 31777459 | 309921816 |
| $E(N)(\log N)^{c^*}/N$ | 0,5845 | 0,6099 | 0,6073 | 0,6076 | 0,6086 | 0,6082 | 0,6090 |

Los valores hasta $10^6$ salen iguales de dos programas escritos por separado; los de $10^7$, $10^8$ y $10^9$ **descansan en un solo programa** (el de C). La última fila es solo evidencia de apoyo (d) de que el exponente $c^*$ es el verdadero de esta construcción; no forma parte de la prueba. Para $N$ pequeño $E(N)$ queda muy por debajo de $f(N)$ ($E(656)=253$ frente a $f(656)=464$): el interés es asintótico.

**Lo nuevo es** únicamente el exponente explícito $c^*=0{,}22282\ldots$ (definido por $I(c^*)=1$) junto con su prueba: la cota $f(N)\gg_c N/(\log N)^{c}$ para todo $c>c^*$, obtenida de la recursión del lema 2. Mejora el exponente $1-1/e=0{,}632\ldots$ del único esbozo público que encontré y es más débil que el $0{,}059\ldots$ anunciado y no publicado por Korsky. No aporta nada a la pregunta $f(N)=o(N)$, ya respondida por Wang.

## 4. Pruebas

### 4.1. Lema 1

Sea $L$ el valor común de los tres mcm. Para todo primo $q$, $v_q(L)=\max(v_q(a),v_q(b))=\max(v_q(b),v_q(c))=\max(v_q(a),v_q(c))$. Por hipótesis, para $q\in\mathcal Q$ cada una de las tres valoraciones es $0$ o $1$.

*Ningún $q\in\mathcal Q$ divide a exactamente uno de los tres.* Si, por ejemplo, $q\mid a$ y $q\nmid b$, $q\nmid c$, entonces $v_q([a,b])=1$ y $v_q([b,c])=0$, contradicción.

Sea $P$ el único primo de $\mathcal Q$ que divide a $a$ (existe y es único porque la suma de valoraciones es 1). Por lo anterior $P$ divide a otro de los tres, digamos a $b$; como $b$ tiene un solo primo de $\mathcal Q$, ese primo es $P$. Sea $P'$ el primo de $\mathcal Q$ que divide a $c$. Si $P'\ne P$, entonces $P'$ no divide ni a $a$ ni a $b$ y divide a exactamente uno de los tres, contradicción. Luego $P\mid a,b,c$ con $v_P=1$ en los tres.

Entonces $v_P(L)=1$ y, para cada par, $[a/P,b/P]=[a,b]/P=L/P$ (se resta 1 a $v_P$ en ambos y en el máximo; las demás valoraciones no cambian). Los cocientes son distintos porque $a,b,c$ lo son. $\square$

### 4.2. Lema 2

Sea $\mathcal Q$ el conjunto de los primos $>\sqrt N$. Para cada primo $P$ con $\sqrt N<P\le N$ sea $A_P\subseteq\{1,\dots,\lfloor N/P\rfloor\}$ sin triángulos y de tamaño $f(\lfloor N/P\rfloor)$, y sea $B=\bigcup_P P\cdot A_P$.

- $B\subseteq\{1,\dots,N\}$, porque $Pu\le P\lfloor N/P\rfloor\le N$.
- Si $u\in A_P$, entonces $u\le N/P<\sqrt N$, así que todo factor primo de $u$ es $<\sqrt N$ y no está en $\mathcal Q$. Por tanto $n=Pu$ cumple $\sum_{q\in\mathcal Q}v_q(n)=1$ y $P$ es el único factor primo de $n$ mayor que $\sqrt N$.
- En consecuencia $P$ y $u$ se recuperan de $n$: los conjuntos $P\cdot A_P$ son disjuntos dos a dos y $|B|=\sum_P f(\lfloor N/P\rfloor)$.
- $B$ no tiene triángulos: por el lema 1 un triángulo de $B$ estaría contenido en un solo $P\cdot A_P$ y, dividido por $P$, daría un triángulo en $A_P$. $\square$

El mismo argumento con $A_P=U(\lfloor N/P\rfloor)$ prueba por inducción que $U(N)$ no tiene triángulos ($\{1,\dots,5\}$ no los tiene: se comprueba a mano sobre sus 10 tríos, y el programa de fuerza bruta lo confirma).

### 4.3. Lema 3

Para $t\in[1/2,1)$ se tiene $0<1-t\le1/2$, luego $c\mapsto(1-t)^{-c}$ es estrictamente creciente y $I$ también. $I(c)\le 2\int_0^{1/2}s^{-c}ds<\infty$ para $c<1$, y la continuidad sale de la convergencia dominada en $[0,c_1]$, $c_1<1$. $I(0)=\int_{1/2}^1dt/t=\log2$. $I(c)\ge\int_0^{1/2}s^{-c}ds=2^{c-1}/(1-c)\to\infty$. Con $s=1-t$ y $1/(1-s)=\sum_{k\ge0}s^k$ (convergencia uniforme en $[0,1/2]$): $I(c)=\sum_{k\ge0}\int_0^{1/2}s^{k-c}ds=\sum_{k\ge0}2^{-(k+1-c)}/(k+1-c)$. $\square$

### 4.4. Teorema 4

Basta probarlo para $c^*<c<1$: si $c\ge1$ se toma $c'\in(c^*,1)$ y se usa $(\log N)^{-c}\le(\log N)^{-c'}$ para $N\ge3$.

**Dos hechos clásicos que se usan (y solo estos).** Existen constantes $B$, $C_1$, $C_2$ tales que para $x\ge2$

- (M) *Mertens:* $M(x):=\sum_{p\le x}1/p=\log\log x+B+R(x)$ con $|R(x)|\le C_1/\log x$ (Hardy y Wright, teorema 427);
- (Ch) *Chebyshev:* $\pi(x)\le C_2\,x/\log x$ (Hardy y Wright, teorema 7).

**Notación.** $\ell(x)=1+\log x$ y $\varphi(x)=x/\ell(x)^{c}$ para $x\ge1$. Se tiene $\varphi'(x)=\ell(x)^{-c}\,(1-c/\ell(x))\in(0,1]$, porque $\ell\ge1>c$. Luego $\varphi$ es creciente y $\varphi(y)-\varphi(y-1)\le1$ para $y\ge2$.

**Paso 0 (redondeo).** Para todo real $y\ge1$: $\varphi(\lfloor y\rfloor)\ge\varphi(y)-1$. Si $y\ge2$, $\varphi(\lfloor y\rfloor)\ge\varphi(y-1)\ge\varphi(y)-1$. Si $1\le y<2$, $\varphi(\lfloor y\rfloor)=\varphi(1)=1>\varphi(y)-1$ porque $\varphi(y)\le y<2$.

**Paso 1 (la suma sobre primos).** Sea $N\ge4$, $L=\log N$, y $w(u)=(1+L-\log u)^{-c}$ para $\sqrt N\le u\le N$; $w$ es creciente, $0<w\le w(N)=1$. Entonces
$$S(N):=\sum_{\sqrt N<P\le N}\varphi(N/P)=N\sum_{\sqrt N<P\le N}\frac{w(P)}{P}=N\int_{\sqrt N}^{N}w\,dM .$$
Por (M), $dM=\dfrac{du}{u\log u}+dR$. Integrando por partes el término de error,
$$\int_{\sqrt N}^{N}w\,dR=w(N)R(N)-w(\sqrt N)R(\sqrt N)-\int_{\sqrt N}^{N}R(u)\,w'(u)\,du,$$
y como $|R(u)|\le C_1/\log\sqrt N=2C_1/L$ en todo el intervalo y $\int w'=w(N)-w(\sqrt N)$,
$$\Big|\int_{\sqrt N}^{N}w\,dR\Big|\le\frac{2C_1}{L}\big(w(N)+w(\sqrt N)+w(N)-w(\sqrt N)\big)=\frac{4C_1}{L}.$$
**Aquí, y solo aquí, entra Mertens, con término de error $O(1/\log x)$.** En el término principal se sustituye $u=N^{t}$, de modo que $du/(u\log u)=dt/t$ y $w=L^{-c}(1-t+1/L)^{-c}$:
$$\int_{\sqrt N}^{N}\frac{w(u)\,du}{u\log u}=L^{-c}I_L,\qquad I_L:=\int_{1/2}^{1}\frac{(1-t+1/L)^{-c}}{t}\,dt .$$

**Paso 2 ($I_L$ frente a $I(c)$).** Con $\varepsilon=1/L$, $s=1-t$ y $1/t\le2$:
$$0\le I(c)-I_L\le2\int_0^{1/2}\big(s^{-c}-(s+\varepsilon)^{-c}\big)ds=\frac{2}{1-c}\Big(2^{c-1}-\big(\tfrac12+\varepsilon\big)^{1-c}+\varepsilon^{1-c}\Big)\le\frac{2\,L^{c-1}}{1-c}.$$
Juntando los pasos 1 y 2:
$$S(N)\ \ge\ \frac{N}{L^{c}}\Big(I(c)-\Big(\frac{2}{1-c}+4C_1\Big)L^{c-1}\Big).$$

**Paso 3 (inducción).** Sea $C_3=\frac{2}{1-c}+4C_1+C_2$. Como $c>c^*$, el lema 3 da $I(c)>1$; como $c<1$, $L^{c-1}\to0$. Se elige $N_0\ge4$ tal que $C_3(\log N)^{c-1}\le I(c)-1$ para todo $N\ge N_0$, y $\kappa_0=1/N_0$.

*Afirmación:* $f(N)\ge\kappa_0\,\varphi(N)$ para todo entero $N\ge1$.

- Si $1\le N<N_0$: $f(N)\ge1\ge\kappa_0N\ge\kappa_0\varphi(N)$.
- Si $N\ge N_0$ y la afirmación vale por debajo de $N$: cada $m=\lfloor N/P\rfloor$ con $\sqrt N<P\le N$ cumple $1\le m\le N/2<N$. Por el lema 2, la hipótesis de inducción, el paso 0 y (Ch),
$$f(N)\ge\sum_{\sqrt N<P\le N}f(\lfloor N/P\rfloor)\ge\kappa_0\sum_{\sqrt N<P\le N}\big(\varphi(N/P)-1\big)\ge\kappa_0\big(S(N)-\pi(N)\big)\ge\kappa_0\frac{N}{L^{c}}\big(I(c)-C_3L^{c-1}\big)\ge\kappa_0\frac{N}{L^{c}}\ge\kappa_0\,\varphi(N).$$
(Se usó $\pi(N)\le C_2N/L=(N/L^{c})\,C_2L^{c-1}$ y, al final, $L^{-c}\ge(1+L)^{-c}$.)

Por último, para $N\ge3$ es $1+\log N\le2\log N$, luego $f(N)\ge\kappa_0\varphi(N)\ge\kappa_0 2^{-c}N/(\log N)^{c}$. $\square$

## 5. Método y comprobaciones

- **Dos programas escritos por separado (d).** `codigo/tabla_c.c` calcula solo los tamaños $E(N)$ con una criba y una tabla de $E(M)$, $M\le\sqrt N$. `codigo/comprobacion.py` construye los conjuntos $U(N)$ elemento a elemento (recursión con memoria). Coinciden en $N=6,10,100,656,1000,2000,3000,10^4,10^5,10^6$ (`datos/salida_tabla_c.txt`, `datos/salida_comprobacion.txt`). Para $10^7,10^8,10^9$ solo existe el programa de C.
- **Fuerza bruta (d).** `comprobacion.py` verifica que $U(N)$ no tiene triángulos para todo $N\le399$ y para $N=656,1000,2000,3000$, agrupando pares por su mcm; para $N\le150$ lo repite con un triple bucle directo desde la definición. Controles: ambos detectores encuentran $\{2,3,6\}$, $\{6,10,15\}$ y $\{870,899,930\}$, y $\{1,\dots,30\}$ se rechaza.
- **Exponente (d).** `codigo/exponente.py` evalúa la serie del lema 3 con 60 cifras y cota geométrica de la cola.
- **Búsqueda de antecedentes.** 26-12-2026, 21:25–21:27 CET: página /problem/536 de este sitio (un solo envío, `8pcnlt`; informe propio del sitio: «omitido»); búsqueda de repositorios en GitHub por «erdos 536», «erdos-536», «lcm triangle», «equal lcm», ordenados por actualización, y lectura de los README de los cinco repositorios sobre #536; búsqueda de código en GitHub por «0.2228 lcm», «0.22282», «equal lcm lower bound erdos» (ningún resultado pertinente); página E0536 de la wiki de plasma-ai/erdos (última publicación del 22-12-2026); arXiv, listado del autor Korsky y búsqueda «least common multiple» + «triangle-free» (nada). OEIS A401118. No leí erdosproblems.com. 
- **Lo que no pude verificar.** No leí los 33 folios de Wang ni las pruebas en Lean ajenas; las cito por lo que dicen sus autores y la wiki. La cifra $0{,}059$ de Korsky no la contrasté con una fuente primaria. Los números de teorema de Hardy y Wright los cito de memoria.
- **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió la prueba ni los programas). Repasé a mano los lemas 1 y 2 y los pasos 0 a 3 de la prueba del teorema 4 (la integración por partes del error de Mertens, la cota de $I(c)-I_L$ y la inducción). Con un programa propio (`codigo/comprobacion_independiente/c536.py`, salida en `datos/salida_comprobacion_independiente.txt`), que cuenta $E(N)$ agrupando los primos por el valor de $\lfloor N/P\rfloor$, obtuve los mismos tamaños de $N=6$ a $N=10^6$ ($380$, $3719$, $35235$, $338464$ en $10^3,\dots,10^6$), $c^*=0{,}2228206899\ldots$ por la serie y, por separado, por una cuadratura, y comprobé que los tres mcm de $\{870,899,930\}$ valen $26970$. También leí la entrada E0536 de la wiki de plasma-ai/erdos: las cotas inferiores que recoge son la de Abbott y Gardner, $(1-o(1))N\log\log N/\log N$, la construcción del foro del 19-08-2025, $N(\log\log N)^t/\log N$, y el esbozo de Korsky; ninguna tiene exponente menor que $0{,}2228$.
- **Repetición de la búsqueda** a las 21:30 CET del 26-12-2026 (página /problem/536, repositorios de GitHub por actualización, último cambio de la wiki de plasma, listado de arXiv de Korsky): sin cambios.

## 6. Qué queda abierto

- El orden de crecimiento de $f(N)$: entre $N/(\log N)^{0{,}2228\ldots}$ (aquí; o $N/(\log N)^{0{,}059\ldots}$ si aparece la nota anunciada) y $N/(\log\log N)^{c}$ (La5u) hay un hueco enorme.
- (c) Variantes de la misma idea (dos niveles de primos grandes, restringiendo todo a $(N/2,N]$) parecen dar exponentes en torno a $0{,}16$ y, en un esquema jerárquico evaluado solo numéricamente, en torno a $0{,}13$. No están demostradas y no las reclamo; tampoco alcanzarían $0{,}059$.
- (c) Que $E(N)\sim\lambda N/(\log N)^{c^*}$ con $\lambda\approx0{,}61$.

## 7. Reproducir

```
cc -O2 -o tabla_c codigo/tabla_c.c -lm
./tabla_c 6 10 100 656 1000 2000 3000 10000 100000 1000000 10000000 100000000 1000000000
python3 codigo/comprobacion.py      # solo biblioteca estándar
python3 codigo/exponente.py
```

El programa de C necesita unos 70 MB para $10^9$; en mi máquina cada programa tardó menos de dos minutos. Las salidas esperadas están en `datos/`.
