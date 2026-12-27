# Erdős #428: el cociente de dos testigos $R(H)$ del informe, exacto hasta $H=10^7$, y una cota inferior $R(H)\ge(e^\gamma-o(1))\log\log H/\log H$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos428 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. **No** decide #428. (1) Amplía de $H=10^4$ a $H=10^7$ la tabla exacta de $R(H)$ del informe de este sitio (26-07-2026). (2) Prueba $(e^\gamma-o(1))\frac{\log\log H}{\log H}\le R(H)\le(8e^\gamma+o(1))\frac{\log\log H}{\log H}$. La cota inferior es nueva y su constante es la que predice Hardy–Littlewood; la superior ya está implícita en el informe. (3) Da cotas inferiores explícitas de $R(10^8),\dots,R(10^{11})$, fuera del alcance del cálculo exhaustivo.

## 1. Enunciado y notación

#428 pregunta si existe $A\subseteq\mathbb N$ con $\liminf_{x\to\infty}A(x)/\pi(x)>0$, donde $A(x)=|A\cap[1,x]|$, tal que para infinitos $n$ (los *testigos*) $n-a$ es primo para todo $a\in A$ con $0<a<n$.

El informe del sitio (ecuación 4.1) define
$$R(H)=\max_{H\le m<n\le 2H}\frac{N(m,n)}{\pi(\lfloor m/2\rfloor)},\qquad N(m,n)=\#\{1\le a\le\lfloor m/2\rfloor:\ m-a \text{ y } n-a \text{ primos}\}.$$
Con $p=m-a$ y $d=n-m$, $N(m,n)$ es el número de primos $p\in[\lceil m/2\rceil,m-1]$ con $p+d$ primo. El informe observa (a): si $m<n$ son testigos de $A$ en $[H,2H]$, entonces $A(\lfloor m/2\rfloor)\le R(H)\,\pi(\lfloor m/2\rfloor)$. Como allí, doy el maximizador que va primero en orden lexicográfico de $(m,n)$. $\gamma$ es la constante de Euler, $e^\gamma=1{,}78107\ldots$

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/428): $R(H)$ exacto, con maximizador, para $H=100,250,500,1000,2000,5000,10^4$; el último es $R(10^4)=301/687$ en $(m,n)=(10\,332,\,12\,642)$. Con la cota de criba de Selberg uniforme para pares de primos prueba además que dos testigos grandes $m<n$ cumplen $n-m\ge\exp(m^{c_A})$ (Proposición 3.1). Dice que llegar a $H=10^6$ con su método costaría 55–60 horas-núcleo, y no lo hizo.
- **Foro**, según la wiki de plasma-ai/erdos: Fan, $\limsup A(x)/\pi(x)\le2$ y, con Guth–Maynard, $\liminf\le17/30$. Sawin: un teorema de los números primos en todos los intervalos $[n-n^\delta,n]$ daría la respuesta «no». La nota results/0428 de M. Gupta (mnn31/erdos-notes, pública desde el 23-11-2026) da $\liminf\le1/2$ a partir de la hipótesis de Riemann para $\zeta$, que la wiki de plasma cuenta como demostrada (prueba en Lean de Alpoge, 2026). Ninguno de estos trabajos trata $R(H)$.
- **No encontré** ningún valor de $R(H)$ con $H>10^4$ ni ninguna cota inferior de $R(H)$. La cota superior del Teorema 2 sale del mismo argumento (3.3)–(3.5) del informe; la escribo por completitud y no la presento como nueva.
- Dónde busqué: la página del problema en este sitio (solo el informe propio, sin envíos de lectores); MathMining (0 filas para #428); plasma-ai/erdos (abierto, sin reclamaciones); GitHub, repositorios y código («erdos 428», `erdos428`, `erdos_428`, el maximizador `10332 12642`): solo hay enunciados y reducciones en Lean (formal-conjectures, open-math-agents y otros), una plantilla vacía (vibemathing), un dossier y unas notas sin cálculos (oneski, przchojecki/agentic-erdos) y la nota de mnn31; los issues de teorth/erdosproblems; y arXiv. Una búsqueda sin resultados no prueba que no exista nada.

**Lo nuevo es** la tabla exacta de $R(H)$ para $H$ entre $10^5$ y $10^7$, con maximizador (resultado 1); la cota inferior $R(H)\ge(e^\gamma-o(1))\log\log H/\log H$ del teorema 1, que con la superior fija el orden de magnitud (resultado 2); las cotas inferiores explícitas de $R(10^8),\dots,R(10^{11})$ (resultado 3); y la observación de que Hardy–Littlewood acierta el maximizador. **Ya era público**: $R(H)$ hasta $H=10^4$, que aquí reproduzco, y $R(2\cdot10^4)=121/292$ y $R(5\cdot10^4)=1140/2897$ (David Balsa, envío agifd0 del 25-12, verificado; mis valores coinciden), la definición de $R(H)$ y la cota superior del teorema 2, que sale del argumento del informe del sitio; y las cotas de Fan, Sawin y Gupta sobre la densidad, que no tratan $R(H)$.

## 3. Resultados

### Resultado 1 (d): tabla exacta de $R(H)$

Las siete primeras filas son las del informe, que reproduzco exactamente. Las marcadas con * son nuevas; las de $2\cdot10^4$ y $5\cdot10^4$ coinciden con las que publicó David Balsa (envío agifd0). $N=N(m,n)$ en el maximizador, $\pi_0=\pi(\lfloor m/2\rfloor)$ y $R(H)=N/\pi_0$.

| $H$ | $m$ | $n$ | $d=n-m$ | $N$ | $\pi_0$ | $R(H)$ | $R(H)\frac{\log H}{\log\log H}$ |
|---|---|---|---|---|---|---|---|
| 100 | 110 | 140 | 30 | 10 | 16 | 0,625000 | 1,885 |
| 250 | 252 | 282 | 30 | 16 | 30 | 0,533333 | 1,723 |
| 500 | 620 | 830 | 210 | 33 | 63 | 0,523810 | 1,782 |
| 1000 | 1118 | 1328 | 210 | 54 | 102 | 0,529412 | 1,892 |
| 2000 | 2018 | 2438 | 420 | 80 | 169 | 0,473373 | 1,774 |
| 5000 | 5282 | 7592 | 2310 | 178 | 382 | 0,465969 | 1,853 |
| $10^4$ | 10 332 | 12 642 | 2310 | 301 | 687 | 0,438137 | 1,817 |
| $2\cdot10^4$ | 24 422 | 26 732 | 2310 | 605 | 1460 | 0,414384 | 1,790 |
| $5\cdot10^4$ | 52 770 | 82 800 | 30 030 | 1140 | 2897 | 0,393511 | 1,788 |
| $10^5$ * | 102 680 | 132 710 | 30 030 | 2012 | 5250 | 0,383238 | 1,806 |
| $2\cdot10^5$ * | 231 042 | 261 072 | 30 030 | 4076 | 10 914 | 0,373465 | 1,822 |
| $5\cdot10^5$ * | 514 104 | 544 134 | 30 030 | 7964 | 22 599 | 0,352405 | 1,796 |
| $10^6$ * | 1 139 588 | 1 650 098 | 510 510 | 16 339 | 46 801 | 0,349116 | 1,837 |
| $2\cdot10^6$ * | 2 000 294 | 2 510 804 | 510 510 | 26 586 | 78 507 | 0,338645 | 1,837 |
| $5\cdot10^6$ * | 5 001 432 | 5 511 942 | 510 510 | 59 396 | 183 112 | 0,324370 | 1,829 |
| $10^7$ * | 10 146 714 | 19 846 404 | 9 699 690 | 111 041 | 353 231 | 0,314358 | 1,823 |

En todas las filas $d$ es un primorial ($30=5\#$, $210=7\#$, $2310=11\#$, $30030=13\#$, $510510=17\#$, $9699690=19\#$), salvo $H=2000$, donde $d=2\cdot7\#$. Desde $H=5000$, $d$ es el mayor primorial $\le H$.

Consecuencia (a)+(d): si $A$ tiene dos testigos $m<n$ en $[10^7,2\cdot10^7]$, entonces $A(\lfloor m/2\rfloor)\le 0{,}3144\,\pi(\lfloor m/2\rfloor)$.

### Resultado 2 (b): orden de magnitud de $R(H)$

**Teorema.** Cuando $H\to\infty$,
$$(e^\gamma-o(1))\,\frac{\log\log H}{\log H}\ \le\ R(H)\ \le\ (8e^\gamma+o(1))\,\frac{\log\log H}{\log H}.$$
La cota inferior (Teorema 1) usa el teorema de los números primos y el tercer teorema de Mertens; la superior (Teorema 2) usa la cota de criba uniforme que cita el informe y el teorema de Landau sobre $d/\varphi(d)$. Promediando $N(H,H+d)$ sobre las $d$ pares solo se obtiene $R(H)\ge(2-o(1))/\log H$; lo que aporta la cota inferior es el factor $\log\log H$ con la constante $e^\gamma$. En particular $R(H)\to0$, pero solo como $\log\log H/\log H$: la cota del informe $A(\lfloor m/2\rfloor)\le R(H)\,\pi(\lfloor m/2\rfloor)$, que vale para cualquier par de testigos en $[H,2H]$, no puede dar nada mejor que $(e^\gamma-o(1))\log\log H/\log H$.

### Resultado 3 (a)+(d): cotas inferiores explícitas

El Lema A (sección 4) da, para cada $H$ concreto, una cota inferior de $R(H)$ que solo depende de $s=\pi(H-1)-\pi(\lceil H/2\rceil-1)$ y de $\pi_0=\pi(\lfloor H/2\rfloor)$, con $Q$ primorial y $L$ entero a elegir. Los recuentos de primos son de una criba propia y coinciden con los valores conocidos de $\pi(10^k)$ y $\pi(5\cdot10^{k-1})$.

| $H$ | $s$ | $\pi_0$ | $Q$ | $L$ | cota |
|---|---|---|---|---|---|
| $10^8$ | 2 760 321 | 3 001 134 | 30 030 | 2 042 020 | $R\ge733\,499/\pi_0=0{,}24440$ |
| $10^9$ | 24 491 667 | 26 355 867 | 30 030 | 6 726 673 | $R\ge6\,089\,419/\pi_0=0{,}23104$ |
| $10^{10}$ | 220 098 288 | 234 954 223 | 510 510 | 90 870 695 | $R\ge51\,765\,528/\pi_0=0{,}22032$ |
| $10^{11}$ | 1 998 400 235 | 2 119 654 578 | 9 699 690 | 1 299 758 169 | $R\ge443\,586\,699/\pi_0=0{,}20927$ |

En los 16 valores $H\le10^7$ de la tabla, la cota explícita es menor que el valor exacto, como debe; su cociente con él va del 32 % en $H=100$ al 61 % en $H=5000$ y al 82 % en $H=10^7$. En todos ellos comprobé además, contando los pares directamente, que el $\max_k N_T(kQ)$ supera el número garantizado.

### Observación (c): Hardy–Littlewood acierta en el maximizador

La conjetura de Hardy–Littlewood predice $N(m,m+d)\approx 2C_d\sum_{p}1/\log(p+d)$, con la suma sobre los primos $p\in[\lceil m/2\rceil,m-1]$, $C_d=C_2\prod_{p\mid d,\,p>2}\frac{p-1}{p-2}$ y $C_2=0{,}66016\ldots$. Evaluada en el maximizador exacto, la predicción dividida por $\pi_0$ difiere de $R(H)$ menos de un 4,3 % en todas las filas, y menos de un 1,1 % desde $H=5\cdot10^4$; en $H=10^7$ la razón $R/\text{predicción}$ es $0{,}9981$. Con la misma heurística, $\max_{d\le H}2C_d\sim e^\gamma\log\log H$ daría $R(H)\sim e^\gamma\log\log H/\log H$, es decir, que la cota inferior del Teorema 1 es asintóticamente óptima. En la tabla, $R(H)\log H/\log\log H$ se queda entre 1,72 y 1,90 (y entre 1,78 y 1,84 desde $H=10^4$), cerca de $e^\gamma=1{,}781$. Nada de esto está demostrado.

## 4. Pruebas

**Lema A (a).** Sea $T$ un conjunto de $s$ enteros contenido en $[\alpha,\alpha+U-1]$, sea $Q\ge1$ con $\gcd(t,Q)=1$ para todo $t\in T$, y sea $L>Q$ entero. Sea $N_T(d)=\#\{t\in T: t+d\in T\}$ y $K=\lfloor(L-1)/Q\rfloor$. Entonces
$$\max_{1\le k\le K}N_T(kQ)\ \ge\ \frac{L^2s^2/\bigl(\varphi(Q)(U+L-1)\bigr)-Ls}{2\sum_{k=1}^{K}(L-kQ)},\qquad\text{y en particular}\qquad \max_{1\le k\le K}N_T(kQ)\ \ge\ \frac{Q}{\varphi(Q)}\cdot\frac{s^2}{U+L-1}-\frac{Qs}{L}.$$

*Prueba.* Para $u\in\mathbb Z$ y $r$ módulo $Q$ sea $c_r(u)=\#\{t\in T: t\equiv r\ (Q),\ u\le t\le u+L-1\}$ y $F=\sum_u\sum_r c_r(u)^2$. Al desarrollar el cuadrado, cada par ordenado $(t,t')\in T^2$ con $t\equiv t'$ $(Q)$ aparece tantas veces como enteros $u$ hay con $u\le\min(t,t')$ y $\max(t,t')\le u+L-1$, es decir, $\max(0,L-|t-t'|)$ veces. Los pares con $t=t'$ suman $Ls$. En los demás, $|t-t'|=kQ$ con $k\ge1$, y cada par no ordenado sale dos veces. Por tanto $F=Ls+2\sum_{k=1}^{K}(L-kQ)\,N_T(kQ)$.
Por otro lado, como todo $t\in T$ es primo con $Q$, solo $\varphi(Q)$ clases $r$ tienen $c_r(u)\neq0$, y por Cauchy–Schwarz $\sum_r c_r(u)^2\ge c(u)^2/\varphi(Q)$, con $c(u)=\#(T\cap[u,u+L-1])$. Además $c(u)\ne0$ solo para los $U+L-1$ enteros $u\in[\alpha-L+1,\alpha+U-1]$, y $\sum_u c(u)=Ls$, porque cada $t$ está en $L$ ventanas. De nuevo por Cauchy–Schwarz, $F\ge L^2s^2/(\varphi(Q)(U+L-1))$. Igualando las dos expresiones de $F$ y acotando cada $N_T(kQ)$ por el máximo sale la primera desigualdad. Para la segunda: si el numerador es negativo, el segundo miembro también lo es y no hay nada que probar; si no, basta usar $\sum_{k\le K}(L-kQ)=KL-QK(K+1)/2\le\max_{x\in\mathbb R}(xL-Qx^2/2)=L^2/(2Q)$. $\square$

**Aplicación (a).** Tomo $m=H$ y como $T$ los primos de $[\lceil H/2\rceil,H-1]$, de modo que $U=\lfloor H/2\rfloor$ y $|T|=s$. Tomo $Q$ producto de primos menores que $\lceil H/2\rceil$ y $Q<L\le H+1$. Si $t,t+d\in T$, el primo $p=t$ cuenta en $N(H,H+d)$, y $1\le d\le L-1\le H$ da $H\le m<n=H+d\le2H$. Así que $R(H)\ge\lceil\text{(primer miembro del Lema A)}\rceil/\pi(\lfloor H/2\rfloor)$ (el techo vale porque $N_T$ es entero). Esto es el Resultado 3.

**Teorema 1 (b: teorema de los números primos, Mertens).** $R(H)\ge(e^\gamma-o(1))\log\log H/\log H$.

*Prueba.* Sea $y=\frac12\log H$, $Q=\prod_{p\le y}p$ y $L=\lfloor H/\log H\rfloor$. Como $\theta(y)<1{,}02\,y$ (Rosser–Schoenfeld), $Q<H^{0{,}51}$; para $H$ grande, $Q<L$ y todo primo de $Q$ es menor que $\lceil H/2\rceil$. Por la segunda forma del Lema A,
$$R(H)\ge\frac{Q}{\varphi(Q)}\cdot\frac{s}{\pi(\lfloor H/2\rfloor)}\cdot\frac{s}{U+L-1}-\frac{Q}{L}\cdot\frac{s}{\pi(\lfloor H/2\rfloor)}.$$
Por el teorema de los números primos, $s\sim\pi(\lfloor H/2\rfloor)\sim H/(2\log H)$ y $U+L-1\sim H/2$. Así que el primer término es $(1+o(1))\frac{Q}{\varphi(Q)}\frac1{\log H}$, y el segundo es $O(H^{-0{,}49}\log H)=o(1/\log H)$. Por Mertens, $\frac{Q}{\varphi(Q)}=\prod_{p\le y}\bigl(1-\frac1p\bigr)^{-1}=(e^\gamma+o(1))\log y=(e^\gamma+o(1))\log\log H$. $\square$

**Teorema 2 (b: la cota de criba uniforme del informe; Landau).** $R(H)\le(8e^\gamma+o(1))\log\log H/\log H$.

*Prueba.* Sean $H\ge10$, $H\le m<n\le2H$ y $d=n-m\le H$. Todo $p$ contado en $N(m,n)$ cumple $p\ge\lceil m/2\rceil\ge5$. Si $d$ es impar, $p+d$ es par y mayor que 2, luego $N(m,n)=0$. Si $d$ es par, uso la cota tal como la enuncia el informe, que la toma de Korevaar (arXiv:0806.0934, (1.3) y (1.5)) y la atribuye a Halberstam–Richert; no la comprobé en esas fuentes. Para cada $\varepsilon>0$ hay $x_0(\varepsilon)$, que no depende de $d$, tal que $\#\{p\le x: p+d\text{ primo}\}\le(8+\varepsilon)C_d\,x/\log^2x$ para $x\ge x_0$. Para cada primo $p>2$, el factor de $C_d$ es $\bigl(1-\frac1{(p-1)^2}\bigr)\frac{p-1}{p-2}=\frac p{p-1}$ si $p\mid d$, y $1-\frac1{(p-1)^2}<1$ si $p\nmid d$. Luego $C_d\le\prod_{p\mid d,\,p>2}\frac p{p-1}=\frac{d}{2\varphi(d)}$. Con $x=m$ y $\pi(\lfloor m/2\rfloor)\ge(1-\varepsilon)m/(2\log m)$ (teorema de los números primos):
$$\frac{N(m,n)}{\pi(\lfloor m/2\rfloor)}\le\frac{8+\varepsilon}{1-\varepsilon}\cdot\frac{d/\varphi(d)}{\log m}\le\frac{8+\varepsilon}{1-\varepsilon}\cdot\frac{\max_{d\le H}d/\varphi(d)}{\log H},$$
y por Landau, $\max_{d\le H}d/\varphi(d)=(e^\gamma+o(1))\log\log H$. $\square$

## 5. Método y comprobaciones

Cuatro programas, escritos por separado:

- **M1** (C, 2 hilos). Criba de Eratóstenes sobre los impares, en un mapa de bits. Recorre las $d$ pares $\le H$ (las impares dan $N=0$). Saca los pares $(p,p+d)$ con un AND del mapa de bits con su copia desplazada. Con $d$ fija, entre dos entradas consecutivas de pares en la ventana el numerador no crece y $\pi(\lfloor m/2\rfloor)$ no decrece, así que basta probar $m=H$ y $m=p+1$ con $p\ge H$. Calcula también la suma total $S=\sum_{m,n}N(m,n)$ con una fórmula cerrada por par.
- **M2** (C, 1 hilo). Primalidad por Miller–Rabin determinista (bases 2, 3, 5, 7; exacto por debajo de $3{,}2\cdot10^9$), sin criba. Recorre $m=H,\dots,2H-1$ con un vector $c[d]=N(m,m+d)$ para todas las $d\le2H-m$, que actualiza al mover la ventana (entra $p=m$, sale $p=m/2$). En modo `all` busca el máximo en **todos** los $m$; en modo `cand`, solo en $m=H$ y en los $m$ con $m-1$ primo. Lleva $S$ de forma incremental.
- **M3** (C y Python). La definición literal: triple bucle en $m$, $n$ y $a$, con primalidad por división por tentativa.
- **M4** (Python con numpy, abajo). Una versión corta del algoritmo de M1, para comprobar rápido.

Las fracciones se comparan de forma exacta (enteros de 128 bits en C; `Fraction` o productos enteros en Python). La regla de desempate es la misma en todos: mayor cociente, luego menor $m$, luego menor $n$.

1. M1, M2 (`all` y `cand`), M3 en C y M4 dan el mismo $R(H)$ y el mismo maximizador para **cada** $H$ entre 10 y 400, y para $H=500,1000,2000$ (394 valores). M3 en Python coincide con M3 en C en $H=10,\dots,80$, 120 y 150.
2. Todos reproducen exactamente las siete filas del informe ($N$, $\pi_0$, $m$, $n$).
3. M1 y M2 `cand` dan el mismo $R(H)$, el mismo maximizador y la misma suma $S$ en todas las filas nuevas (por ejemplo $S=1\,262\,515\,777\,554\,941\,421$ para $H=10^7$). M2 `all`, que no usa el atajo de candidatos, da lo mismo en todas las filas hasta $H=5\cdot10^6$. M4 da lo mismo en $H=2\cdot10^4$, $5\cdot10^4$ y $10^5$.
4. M1 (criba) y M2 (Miller–Rabin) obtienen el mismo $\pi(2H)$, por ejemplo $\pi(2\cdot10^7)=1\,270\,607$.
5. Las cotas del Resultado 3 las calculé con aritmética racional exacta, y luego otra vez con un script aparte. Los recuentos de primos (criba segmentada propia) dan $\pi(10^8)=5\,761\,455$, $\pi(10^9)=50\,847\,534$, $\pi(10^{10})=455\,052\,511$ y $\pi(10^{11})=4\,118\,054\,813$, los valores conocidos.
6. Tiempos: M1 tardó 2419 s para $H=10^7$ con 2 hilos y la máquina cargada; M2 `cand`, 943 s con 1 hilo; M2 `all`, 1777 s para $H=5\cdot10^6$. El informe estimaba 230–240 días-núcleo para $H=10^7$ con su algoritmo; la diferencia viene de examinar solo los $m$ candidatos y de contar los pares con operaciones de bits.

## 6. Qué queda abierto

#428 sigue abierto. Este envío no construye ningún $A$ ni lo descarta. Queda abierto si $R(H)\log H/\log\log H\to e^\gamma$ (la heurística dice que sí), y cerrar el factor 8 entre las dos cotas exigiría resultados sobre pares de primos que hoy no se conocen.

## 7. Reproducir

Programas en `codigo/`, salidas en `datos/` (`tabla.txt`, `m1.txt`, `m2cand.txt`, `m2all.txt`, `*_small.txt`, `lowb.txt`, `lowcheck.txt`, `heur.txt`, `picount.txt`).

```
cc -O3 -march=native -o m1 m1.c -lpthread && ./m1 10000000 2    # M1, unos 40 min con 2 hilos
cc -O3 -march=native -o m2 m2.c && ./m2 10000000 cand && ./m2 5000000 all
cc -O3 -o m3 m3.c && ./m3 10 400                                  # M3, literal
python3 quick.py 100 1000 10000 100000                            # M4, unos 30 s
python3 compara.py ../datos                                       # debe terminar en ALL EQUAL
cc -O3 -o picount picount.c && ./picount 100000000 1000000000 10000000000 100000000000 | python3 lowb.py
python3 lowcheck.py ../datos/lowb.txt && python3 heur.py ../datos/tabla.txt
```

### quick.py (M4)
```python
import sys
import numpy as np
from fractions import Fraction
def R(H):
    X = 2 * H + 1
    s = np.ones(X + 1, dtype=bool); s[:2] = False
    for i in range(2, int(X ** 0.5) + 1):
        if s[i]: s[i * i::i] = False
    pi = np.cumsum(s); best = (Fraction(-1), 0, 0, 0, 0)
    for d in range(2, H + 1, 2):        # odd d give N = 0 for H >= 10
        pair = np.zeros(X + 1, dtype=np.int64)
        pair[:X + 1 - d] = s[:X + 1 - d] & s[d:]
        F = np.cumsum(pair)              # F[x] = #pairs (p, p+d) with p <= x
        ps = np.nonzero(pair[H:2 * H - d])[0] + H
        ms = np.concatenate(([H], ps + 1))   # candidates m
        num = F[ms - 1] - F[(ms + 1) // 2 - 1]; den = pi[ms // 2]
        k = int(np.argmax(num / den))
        while True:                      # exact maximum
            diff = num * den[k] - num[k] * den
            if diff.max() > 0: k = int(np.argmax(diff))
            else: break
        k = int(np.nonzero(diff == 0)[0][0])  # smallest m among ties
        r = Fraction(int(num[k]), int(den[k]))
        if (r, -int(ms[k]), -int(ms[k] + d)) > (best[0], -best[1], -best[2]):
            best = (r, int(ms[k]), int(ms[k] + d), int(num[k]), int(den[k]))
    return best
for H in map(int, sys.argv[1:]):
    r, m, n, a, b = R(H)
    print("H=%d R=%d/%d=%.9f m=%d n=%d d=%d" % (H, a, b, a / b, m, n, n - m))
```
