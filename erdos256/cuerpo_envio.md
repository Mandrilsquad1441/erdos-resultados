# Erdős #256: el valor exacto de $f(6)$ y su único minimizador

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos256 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, con una demostración asistida por ordenador. Calcula $f(6)$ (y $f^*(6)$) exactamente y prueba que el minimizador es único. No dice nada nuevo sobre el crecimiento de $f(n)$.

## 1. Enunciado y notación

Para enteros positivos $a=(a_1,\dots,a_n)$ sea $P_a(z)=\prod_i(1-z^{a_i})$ y $M(a)=\max_{|z|=1}|P_a(z)|$. Erdős y Szekeres definen $f(n)=\inf M(a)$ sobre todas las $n$-uplas $1\le a_1\le\dots\le a_n$; $f^*(n)$ es lo mismo con exponentes distintos. El problema pide estimar $f(n)$ y pregunta si $\log f(n)\gg n^c$ (la respuesta a esto último es no: Belov y Konyagin, $\log f(n)\ll(\log n)^4$).

Escribo $\mathbb T=\mathbb R/\mathbb Z$ y $F(x)=\prod_{i=1}^n|1-e^{2\pi i x_i}|^2=\prod_i 4\sin^2(\pi x_i)$ en $\mathbb T^n$, de modo que $M(a)^2=\max_{s\in\mathbb T}F(sa)$. Como $M(ga)=M(a)$ y $|1-z^{-k}|=|1-z^k|$ en $|z|=1$, basta tratar $a\in\mathbb Z^n$ primitivo con todos los $a_i\neq0$, salvo signos y orden. Sea $a^*=(1,4,5,9,13,14)$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **$f(2),\dots,f(5)$ exactos.** Envío `tvs2we` de jartox11 (22-12-2026, VERIFIED; repositorio jartox11/erdos-mining, carpeta problems/256) y envío `ffcxdj` de backlands420 (23-12-2026, VERIFIED) para $n\le4$. Los minimizadores son $(1,2)$, $(1,2,3)$, $(1,3,4,7)$ y $(1,3,4,5,7)$, con $f(5)=7{,}95138759\ldots$
- **$f(6)$: solo la cota superior.** El mismo envío `tvs2we` (corolario 3) prueba $f(6)\le M(a^*)<7{,}58383<f(5)$, así que $f$ no es monótona. La upla salió de una búsqueda local aleatoria, y el texto dice expresamente que no afirma que sea óptima ni que fije $f(6)$. **La upla $a^*$, la cota superior, la no monotonía y el método del árbol de toros (su lema 4) ya eran públicos.**
- **Cotas inferiores generales:** $f(n)>\sqrt{2n}$ (Erdős–Szekeres 1959) y $f(n)\ge2\sqrt n$ (Q. Tang, Proc. AMS 154 (2026), arXiv:2509.14182). Para $n=6$ dan $4{,}899$. Según Billsborough, Freedman, Hart, Kowalsky, Lubinsky, Pomeranz y Sammel, Maltby solo mejora $\sqrt{2n}$ para $n=7,9,10,11$. Sus tablas (Acta Arith. 81 (1997), tabla 2) son de la norma $\ell^1$ de los coeficientes, no de la norma del supremo. Los preprints de J. Olev en Zenodo (20–22-12-2026) dan cotas inferiores para clases estructuradas de exponentes, no valores exactos.
- **Después de mi búsqueda** (25-12-2026, 15:16 UTC), David Balsa publicó github.com/davidbp87-droid/erdos-256-product-upper-bounds: cotas superiores explícitas para $f(7),\dots,f(12)$ (por ejemplo, $f(7)\le10{,}297419$). No tocan $f(6)$ ni la cota inferior de este envío.
- **Dónde busqué:** los envíos de este sitio sobre #256 (solo `tvs2we` y `ffcxdj`); los datos de MathMining (los mismos dos); el repositorio de jartox11 (último cambio en problems/256: 22-12-2026); los repositorios de rolottr, backlands420 y otros competidores; la wiki de plasma-ai/erdos (#256 solo tiene la reclamación de Belov–Konyagin y una nota sobre $f^*$); los issues de teorth/erdosproblems; GitHub (repositorios «erdos 256» y «Erdos-Szekeres product»; código con la upla y con los valores $57{,}5143$, $57{,}514369$, $7{,}58382$ y $7{,}583822$: solo ruido); el fichero 256.lean de Formal Conjectures; Zenodo; la reseña de Lubinsky (2023), el artículo de Billsborough et al. y el de Maltby. En una de las búsquedas de código, GitHub respondió HTTP 429 y la repetí más tarde.

**Lo nuevo es** la cota inferior que faltaba: toda 6-upla primitiva distinta de $a^*$ (salvo orden) cumple $M(a)^2>57{,}515$. De ahí salen el valor exacto de $f(6)$ con 30 cifras, la unicidad del minimizador, $f^*(6)=f(6)$ y el segundo valor más pequeño de $M$ entre las 6-uplas. Ya eran públicos la upla $a^*$, la cota $f(6)<7{,}58383$, los valores $f(n)$ con $n\le5$ y el método de momentos (lema 2, de jartox11).

## 3. Resultados

**Teorema 1 (d, asistido por ordenador).** $f(6)=M(1,4,5,9,13,14)$. Con más precisión,
$$57{,}514369023624003089239434712677\le f(6)^2<57{,}514369023624003089239434712679,$$
$$f(6)=7{,}58382285022692253348\ldots$$
Además $a^*$ es el **único** minimizador salvo orden y factor común: toda 6-upla de enteros positivos que no sea múltiplo de una permutación de $a^*$ cumple $M(a)^2>57{,}515$.

**Corolario (a, dado el teorema 1).** $f^*(6)=f(6)$, porque $a^*$ tiene exponentes distintos.

**Teorema 2 (d, asistido por ordenador).** Las únicas 6-uplas primitivas (salvo orden) con $M(a)^2\le57{,}75$ son $a^*$ y $b=(3,7,10,13,16,23)$, y
$$57{,}70329454750974972061\le M(b)^2<57{,}70329454750974972063,\qquad M(b)=7{,}59626846204830689\ldots$$
Así, el segundo valor más pequeño de $M$ sobre las 6-uplas es $M(b)$.

**Contexto (d, coma flotante; búsqueda exhaustiva con entradas $\le40$).** Los siguientes valores son $(1,3,4,7,10,11)$ con $M^2\approx57{,}8250$ y $(4,5,9,13,17,22)$ con $M^2\approx58{,}0158$.

**Observación (a; el valor numérico es d).** $a^*$ y $b$ son de la familia $a(p,q)=(|p|,|q|,|p+q|,|p-q|,|2p+q|,|p+2q|)$, con $a^*=a(4,5)$ y $b=a(3,10)$. Esas seis formas lineales son las raíces positivas del sistema $G_2$: las cortas $p,q,p+q$ y las largas $p-q,2p+q,p+2q$. Es la construcción de Maltby (1997) con sistemas de raíces. Del mismo modo, $(1,2,3)=(p,q,p+q)$ viene de $A_2$ y $(1,3,4,7)=(p,q,p+q,2p+q)$ con $(p,q)=(3,1)$ viene de $B_2$. El 2-toro de esta familia es el del valor $R=1150$ de §5, y el máximo de $F$ en él es $\approx59{,}71968$ (coincide con $2^8 3^6/5^5$ hasta $10^{-13}$; que sea igual es (c)). Las rectas $a(p,q)$ se vuelven densas en ese toro, así que $M(a(p,q))^2\to59{,}71968\ldots$ cuando $|(p,q)|\to\infty$. Por tanto los valores de $M^2$ en dimensión 6 se acumulan ahí.

## 4. Lemas y pruebas

Para $V\in\mathbb Z^{n\times d}$ de rango $d$ sea $T_V=\{Vt:t\in\mathbb T^d\}$ y $W=V\mathbb R^d$. Uso siempre matrices **saturadas**, es decir, con $V\mathbb Z^d=W\cap\mathbb Z^n$. Entonces los $a\in W\cap\mathbb Z^n$ primitivos son exactamente los $Vu$ con $u\in\mathbb Z^d$ primitivo, y la órbita $\{sVu\}$ es la imagen de la recta cerrada $\{su\}\subset\mathbb T^d$.

**Lema 1 (a).** $S_j(V):=\int_{\mathbb T^d}F(Vt)^j\,dt=\sum_{m\in B_j,\ mV=0}\ \prod_i c_j(m_i)$, con $B_j=[-j,j]^n$ y $c_j(m)=(-1)^m\binom{2j}{j+m}$.
*Prueba.* $|1-e^{2\pi ix}|^{2j}=\sum_m c_j(m)e^{2\pi imx}$, y $\int e^{2\pi i\,mVt}dt$ vale 1 si $mV=0$ y 0 si no. $\square$

**Lema 2 (a; es el lema 4 de jartox11).** Si $S_{k+1}(V)>r\,S_k(V)$ y $u$ es primitivo con $M(Vu)^2\le r$, entonces $w\cdot u=0$ para algún $w\in\{mV:\ m\in B_{k+1}\}\setminus\{0\}$.
*Prueba.* $G=F^k(F-r)$ es un polinomio trigonométrico con frecuencias en $B_{k+1}$. Si ningún $w$ sirve, todo $m\in B_{k+1}$ con $m\cdot Vu=0$ cumple $mV=0$. Por tanto la media de $G$ sobre la órbita de $Vu$ coincide con la media sobre $T_V$, que es $S_{k+1}-rS_k>0$. Entonces $F>r$ en algún punto de la órbita, contra $M(Vu)^2\le r$. $\square$

Si $w'=w/\gcd(w)$ y $B$ es una base entera de $\{u:w'\cdot u=0\}$, la matriz $VB$ es saturada y sus rectas primitivas son las $Vu$ con $w'\cdot u=0$.

**Lema 3 (a; final en dimensión 2).** Sea $d=2$, y sean $t^*\in\mathbb R^2$ y $\rho>0$ tales que $F(Vt)>r$ si $|t-t^*|\le\rho$. Si $u=(p,q)$ es primitivo y $\|q\,t^*_1-p\,t^*_2\|\le\rho\,|u|$ (con $\|\cdot\|$ la distancia al entero más próximo), entonces $M(Vu)^2>r$. Esto vale para todo $u$ con $|u|\ge1/(2\rho)$.
*Prueba.* La recta cerrada $\{su\}$ es la imagen en $\mathbb T^2$ de $\{x:\ qx_1-px_2\in\mathbb Z\}$, rectas paralelas separadas $1/|u|$. La más cercana a $t^*$ está a distancia $\|qt^*_1-pt^*_2\|/|u|\le\rho$, y esa distancia nunca pasa de $1/(2|u|)$. $\square$

**Lema 4 (a; bola certificada).** Sean $s_i=|\sin(\pi V_i\cdot t^*)|$. Si $s_i>\pi|V_i|\rho$ para todo $i$ y $\prod_i4(s_i-\pi|V_i|\rho)^2>r$, entonces $F(Vt)>r$ para $|t-t^*|\le\rho$. Se debe a que $|\sin\pi x|$ es $\pi$-lipschitziana y a que $|V_i\cdot(t-t^*)|\le|V_i|\rho$.

**Lema 5 (a; simetría).** $F$ es invariante por permutaciones de coordenadas con signo, y todo lo anterior depende solo del subespacio $W$. Por tanto basta un representante de cada clase de subespacios bajo ese grupo. $W$ queda determinado por su proyección ortogonal $P_W=V(V^TV)^{-1}V^T$, que es racional y no depende de la base. La clase la determina una forma canónica exacta de $P_W$: entero $DP_W$ reducido por el mcd, coordenadas ordenadas por la diagonal probando todas las permutaciones dentro de bloques de diagonal igual, signos elegidos por un procedimiento determinista, y mínimo lexicográfico.

**Lema 6 (a; cotas exactas para una upla).** Con $x=\cos\theta$, $|1-e^{ia\theta}|^2=2-2T_a(x)$, así que $M(a)^2=\max_{[-1,1]}g$ con $g=\prod_i(2-2T_{a_i})\in\mathbb Z[x]$. Si $g(x_0)\ge\ell$ para un racional $x_0$, la sucesión de Sturm de $h-g$ no tiene raíces en $(-1,1]$ y $h-g(-1)>0$, entonces $\ell\le M(a)^2<h$. Todo se calcula con racionales exactos.

**Prueba del teorema 1.** Fijo $r=57{,}515$. La raíz es $V=I_6$. En cada nodo de dimensión $d\ge3$ busco el menor $k$ con $S_{k+1}>rS_k$ (lema 1 y lema 2, en enteros de 128 bits), y para cada dirección $w'$ genero el hijo $VB$. Descarto los hijos con una fila nula (todas sus rectas tienen algún $a_i=0$) y los repetidos según el lema 5. Así, toda 6-upla primitiva con $M^2\le r$ es, salvo signos y orden, una recta de alguno de los 2-toros finales.

En cada 2-toro busco máximos locales de $F$ en las rejillas $(j_1/G,j_2/G)$ con $G=64$ y $G=61$ (y, si hiciera falta, 59, 53 y 127). A cada uno con $F>r(1+10^{-9})$ le asigno el mayor $\rho$ que permite el lema 4. Sea $R=1/(2\rho_{\max})$. Por el lema 3, solo quedan los $u$ primitivos con $|u|<R$ que no cumplen el criterio del lema 3 para ningún centro. Para cada uno evalúo $F$ en el punto de la recta más cercano a cada centro y, si ninguno supera $r(1+10^{-7})$, en los racionales $p/q$ con $q\le60$ y en una rejilla fina de la recta. Si en ningún punto se cumple $F>r(1+10^{-9})$, la recta se anota como «mala».

Resultado: ningún 2-toro queda sin resolver, y **todas** las rectas malas son, salvo signos y orden, $a^*$. Por el lema 6, $M(a^*)^2<57{,}5144<r$. Luego toda otra 6-upla cumple $M^2>r>M(a^*)^2$, y la cota inferior del teorema es el valor $\ell$ del lema 6. $\square$

**Prueba del teorema 2.** Es la misma ejecución con $r=57{,}75$: las únicas rectas malas son $a^*$ y $b$. Las cotas de $M(b)^2$ salen del lema 6. $\square$

## 5. Método y comprobaciones

| dimensión $d$ | toros | $k$ usados (núm. de toros) | direcciones $w'$ generadas |
|---|---|---|---|
| 6 | 1 | $k=0$ (1) | 364 |
| 5 | 5 | $k=0$ (4), $k=1$ (1) | 4 641 |
| 4 | 91 | $k=0$ (21), $k=1$ (70) | 169 609 |
| 3 | 19 028 | $k=0$ (449), $k=1$ (18 579) | 28 627 920 |
| 2 | 5 517 412 | (paso geométrico) | — |

Las cifras son de $r=57{,}515$. Los 2-toros se reparten en 8 pasadas según un hash de su forma canónica, y cada pasada tarda unos 3 minutos en un hilo. $R$ llega a 1150 en un único toro (cuyo máximo de $F$ es $\approx59{,}72$, muy cerca de $r$); en los demás no pasa de 501. En total se trataron unos $1{,}4\cdot10^{10}$ pares (toro, recta) con $|u|<R$, y $4{,}0\cdot10^8$ de ellos necesitaron evaluar $F$ sobre la propia recta. Hubo 3039 rectas malas, todas iguales a $a^*$ salvo signos y orden.

**Programas.** `tree2.c` (C) construye el árbol con aritmética entera exacta y hace el paso final de dos formas. **A** usa el paso geométrico de los lemas 3 y 4. **B** (`LEAFMOM=1`) aplica también en dimensión 2 el lema 2: busca $k$ con $S_{k+1}>rS_k$ y comprueba solo las rectas cuyas direcciones salen de $B_{k+1}$, como hace jartox11. `srch.c` y `srch2.c` buscan por fuerza bruta, sin el árbol. `sturm_bound.py` y `refine_max.py` (Python, solo biblioteca estándar) dan las cotas exactas del lema 6. `g2check.py` (Python con numpy) trata por separado el toro de la familia $G_2$.

Comprobaciones:
1. **Validación con lo publicado.** Para $n=3,4,5$, A y B recorren el árbol con $r$ justo por debajo de $f(n)^2$ ($r=19{,}27$; $32{,}41$; $63{,}22$) y no hay rectas malas. Con $r$ justo por encima ($19{,}28$; $32{,}411$; $63{,}23$), las únicas malas son $(1,2,3)$, $(1,3,4,7)$ y $(1,3,4,5,7)$. Los números de toros por dimensión (1, 5; 1, 9, 141; 1, 14, 671, 57 404) coinciden con la tabla de jartox11.
2. **Paso final independiente.** B recorre el mismo árbol y cierra por momentos 5 517 411 de los 5 517 412 2-toros, todos con $k\le1$. Comprueba $3{,}97\cdot10^9$ rectas, y sus 3033 rectas malas son todas $a^*$. Las 6 que faltan respecto de A están en el toro que sigue. El único toro que B no cierra con $k\le9$ es el de la familia $G_2$ (observación de §3), que necesita $k=26$. Lo trata aparte `g2check.py` (Python, momentos con enteros exactos): $S_{27}>rS_{26}$, y de las 31 962 rectas que deja el lema 2 solo fallan las de $a^*$. Con $r=57{,}75$ hace falta $k=30$, y fallan $a^*$ y $b$.
3. **Control positivo.** La ejecución con $r=57{,}75$ (teorema 2) recorre el mismo árbol (los mismos 5 517 412 2-toros), no deja ningún toro sin resolver y da 3045 rectas malas: las 3039 de $a^*$ y 6 de $b$. Esto confirma que el programa sí detecta uplas con $M^2\le r$ distintas de $a^*$.
4. **Memoria.** Una compilación con AddressSanitizer y UBSan da los mismos números y ningún error para $n=4$ y $n=5$ completos y para los niveles $d\ge3$ de $n=6$. Al recompilar, la protección de pila del compilador reveló que una primera versión tenía un vector de pila demasiado pequeño, usado solo en el nodo raíz de $n=6$. Corregido el error, la ejecución completa con $r=57{,}515$ dio exactamente la misma salida que la anterior en las 8 pasadas, y todas las cifras de este texto son de la versión corregida.
5. **Búsqueda directa (d, coma flotante).** `srch` recorrió las 851 520 930 6-uplas primitivas ordenadas con entradas $\le90$, y su mínimo es $a^*$. `srch2` lista todas las uplas con entradas $\le40$ y $M^2\le62$ (80 uplas). Las dos primeras son $a^*$ y $b$, y la tercera tiene $M^2\approx57{,}825>57{,}75$. Ambas búsquedas coinciden con el árbol, que no limita el tamaño de las entradas.
6. **Cotas exactas.** El lema 6 se aplicó a $a^*$ (grado de $g$: 46) y a $b$. Como control negativo, con $h=57{,}514369023$, algo por debajo de $M(a^*)^2$, la sucesión de Sturm encuentra 2 raíces y el certificado falla, como debe. Para $(1,3,4,5,7)$ confirma $f(5)^2<63{,}22456468$, de acuerdo con el valor publicado.
7. **Coma flotante.** El árbol (lemas 1, 2 y 5) es exacto. Las evaluaciones de $F$ en las hojas usan doble precisión, con márgenes relativos de al menos $10^{-9}$ frente a errores del orden de $10^{-13}$. Los argumentos de los senos se reducen módulo 1 en enteros siempre que el punto es racional (rejillas y probas $p/q$). No es aritmética de intervalos; jartox11 hizo lo mismo para $n\le5$.
8. **Comprobación independiente** (Claude Opus 5.5, `codigo/comprobacion_independiente.c`, escrito aparte y sin el árbol): releí los lemas 1 a 4 y la lógica del árbol. El programa recorre las 4 599 515 642 6-uplas primitivas ordenadas con entradas $\le120$ y descarta una upla solo si encuentra un punto de la circunferencia con $|P_a|^2>r$. Con $r=57{,}75$ quedan exactamente $a^*$ y $b$; con entradas $\le40$ y $r=62$ da las mismas 80 uplas que `srch2`, con diferencias de $M^2$ menores que $10^{-9}$ (`datos/comprobacion_independiente.log`). Esto confirma el teorema 2 para entradas $\le120$ con un programa distinto; la parte sin cota en las entradas sigue dependiendo del árbol.

## 6. Qué queda abierto

- **$f(7)$ y siguientes.** El método llega a $n=6$ en unos 25 minutos de un hilo. De $n=5$ a $n=6$ el número de 2-toros se multiplicó por 96; (c) para $n=7$ cabe esperar un salto parecido, así que haría falta más trabajo de ingeniería. Como referencia (d, cotas superiores exactas por el lema 6; no afirmo que sean óptimas), $M(1,5,6,7,8,11,13)=10{,}29685126718\ldots$ y $M(2,3,5,8,11,13,14,18)=10{,}51608549605\ldots$ Son los mínimos de una búsqueda exhaustiva en coma flotante con entradas $\le24$.
- **Rigor total.** Sustituir la doble precisión de las hojas por aritmética de intervalos (o por racionales y el lema 6, upla a upla) daría una prueba sin coma flotante.
- **Asintótica.** Entre $2\sqrt n$ y $\exp(O((\log n)^4))$ sigue todo abierto.

## 7. Reproducir

```
cc -O3 -DMAXN=6 -o tree2_6 codigo/tree2.c -lm
for p in 0 1 2 3 4 5 6 7; do NPASS=8 PASS=$p KCAP3=2097152 ./tree2_6 6 57515 1000 12 bad_p$p.txt; done   # A, teorema 1
for p in 0 1 2 3 4 5 6 7; do LEAFMOM=1 NPASS=8 PASS=$p KCAP3=2097152 ./tree2_6 6 57515 1000 9 badB_p$p.txt; done   # B
for p in 0 1 2 3 4 5 6 7; do NPASS=8 PASS=$p KCAP3=2097152 ./tree2_6 6 5775 100 12 badC_p$p.txt; done   # teorema 2
./tree2_6 5 6322 100 9 bad5.txt     # validación n=5: 0 rectas malas
python3 codigo/g2check.py 57515 1000      # el toro G2 para B; con 5775 100, control
python3 codigo/refine_max.py 1,4,5,9,13,14 45/100 47/100 30
python3 codigo/refine_max.py 3,7,10,13,16,23 7650/10000 7670/10000 20
cc -O3 -o srch codigo/srch.c -lm && ./srch 6 90 57.52      # imprime el mínimo
cc -O3 -o srch2 codigo/srch2.c -lm && ./srch2 6 40 62       # lista M^2 <= 62
cc -O3 -o comp codigo/comprobacion_independiente.c -lm && ./comp 120 57.75   # comprobación independiente (unos 3 min)
```

En `datos/` están los registros de cada pasada (`A_p*.log`, `B_p*.log`, `C_p*.log`) y sus ficheros de rectas malas, más `g2check_r*.txt`, `cotas_exactas.txt`, `validacion_n3_n4_n5.txt`, `asan_n6_niveles.log` y la lista de `srch2`.
