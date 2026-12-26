# Erdős #124 (forma de Burr–Erdős–Graham–Li, exponentes $\ge k$): umbrales exactos de los 91 conjuntos minimales de cuatro bases para $k=2$ y $k=3$, y clasificación con umbral uniforme óptimo de los 13 592 conjuntos minimales de cinco bases para $k=1$ y $k=2$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos124 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (valores exactos con prueba; casos finitos). **No** resuelve la conjetura general de BEGL para todo $D$ y todo $k$.

## 1. Enunciado y notación

Sea $D$ un conjunto finito de enteros $\ge 3$ y $k\ge 1$. $P_k(D)$ es el **multiconjunto** de las potencias $d^e$ con $d\in D$, $e\ge k$ (si dos bases dan el mismo valor, cuenta dos veces: es la convención de `erdos124.ne_zero` en Formal Conjectures, donde $n\in\sum_{d\in D}\{\text{sumas de potencias distintas de } d \text{ con exponente}\ge k\}$). Un entero es *representable* si es suma de un subconjunto de $P_k(D)$. $T_k(D)$ es el mayor entero no representable. $\sigma(D)=\sum_{d\in D}\frac1{d-1}$ y $C_k(D)=\sum_{d\in D}\frac{d^k}{d-1}$. La conjetura (BEGL 1996): si $\sigma(D)\ge 1$ y $\gcd(D)=1$, entonces $T_k(D)<\infty$ para todo $k\ge1$.

$D$ es *minimal* si $\sigma(D)\ge1$ y $\sigma(D')<1$ para todo $D'\subsetneq D$. Todo $D$ admisible contiene uno minimal.

## 2. Qué se sabía (búsqueda del 26-12-2026, última comprobación del sitio y de GitHub a las 23:35 CET, repetida a las 23:50 CET sin cambios)

- **Tres bases** ($\{3,4,5\},\{3,4,6\},\{3,4,7\}$): $T_k$ para $k\le4$ (backlands420, envío `pfzbym`, verificado; el valor $T_2(\{3,4,7\})=3\,982\,888$ ya estaba en `kavanaghpatrick/aristotle-math-problems`, junio de 2026).
- **Cuatro bases, $k=1$**: los 91 conjuntos minimales, con $T_1\le 879$ y único extremo $\{3,4,9,12\}$ (Iban Ameztoy, envío `va8fx0`, verificado el 26-12-2026, con prueba en Lean). Su nota dice que deja abiertos «otros exponentes iniciales».
- **Cuatro bases, $k=2,3,4$**: solo para 19 de los 91 (los que no contienen la base 4 y son multiplicativamente independientes dos a dos; repositorio `rolottr/erdos-124-4base-thresholds`, 24-12-2026). Además, el fichero `analysis/e124q2/team/CLAIMS.md` de `kavanaghpatrick/aristotle-math-problems` (junio de 2026) da, como cálculo sin prueba de la cola, los valores para $k=1,2,3$ de $\{3,4,8,9\}$, $\{3,4,8,27\}$ y $\{3,4,9,16\}$ (entre ellos $3\,948\,300$ y $388\,072\,079$). En la tabla de abajo esos 22 conjuntos llevan †; mis valores coinciden con todos ellos.
- **Cinco bases**: no encontré ni la clasificación de los minimales ni sus umbrales. Valores sueltos: BEGL96 imprime 16 para $\{3,6,7,13,21\}$, $k=1$ (el valor correcto, 17, está en el fichero citado de kavanaghpatrick).
- **Cualitativo**: `erdos124.variants.ne_zero_of_power_block` (Palomar, Lean) y el manuscrito no arbitrado de Howe–Huffman–Kohlmeyer–Kruer (`Ghuffy1/erdos-124`, 12-12-2026) afirman finitud de $T_k(D)$ sin dar umbrales. Nada de lo que sigue los usa.
- Busqué en: el sitio (/problem/124 y sus dos envíos), MathMining, GitHub (repositorios «erdos 124» por fecha, y búsqueda de código de los valores $3948300$, $1587613$, $1044464$, $1065329$, $388072079$, $129219432$, $1107980746$; y, a las 23:35, $1156630105$ y $1473914231$: solo coincidencias casuales en ficheros de datos ajenos), la wiki de plasma-ai/erdos y los issues de teorth/erdosproblems. No hallé los demás valores.

**Lo nuevo es**: (i) $T_2(D)$ y $T_3(D)$, con prueba, para los 69 conjuntos minimales de cuatro bases que no estaban en ninguna tabla pública, y la prueba de la cola para los 3 que solo figuraban como cálculo; con ello, los umbrales uniformes óptimos $3\,948\,301$ ($k=2$) y $1\,156\,630\,106$ ($k=3$) para los 91 y la identificación del conjunto extremo en cada caso (el valor $3\,948\,300$ de $\{3,4,9,16\}$ ya era público como cálculo; que sea el máximo de los 91, no); (ii) la clasificación de los minimales de cinco bases (13 592; 72 con $\sigma=1$; base máxima 1807) y $T_1(D)$ y $T_2(D)$ para todos, con los umbrales uniformes óptimos 713 y $1\,473\,914\,232$. Lo que no es nuevo: el método (bitset + inducción de Graham + cota de separación), que es el de BEGL96, backlands420, rolottr y Ameztoy.

## 3. Resultados

**Teorema 1 ($k=2$, cuatro bases).** Para cada uno de los 91 conjuntos minimales de cuatro bases, $T_2(D)$ es el valor de la tabla. En particular todo $n\ge 3\,948\,301$ es representable con exponentes $\ge2$ para los 91, y $3\,948\,300$ falla solo para $\{3,4,9,16\}$ (el segundo mayor es $T_2(\{3,4,8,32\})=1\,587\,613$; el menor, $T_2(\{3,5,6,7\})=2318$).

**Teorema 2 ($k=3$, cuatro bases).** Ídem con $T_3(D)$. Todo $n\ge 1\,156\,630\,106$ es representable con exponentes $\ge3$ para los 91; $1\,156\,630\,105$ falla solo para $\{3,4,8,32\}$ (segundo: $T_3(\{3,4,8,34\})=1\,107\,980\,746$; menor: $T_3(\{3,5,6,7\})=242\,741$).

El conjunto extremo cambia con $k$: $\{3,4,9,12\}$ ($k=1$, Ameztoy), $\{3,4,9,16\}$ ($k=2$), $\{3,4,8,32\}$ ($k=3$).

**Teorema 3 ($k=1$, cinco bases).** Hay exactamente 13 592 conjuntos minimales de cinco bases; 72 tienen $\sigma=1$; la mayor base que aparece es 1807 (en $\{3,4,8,44,1807\}$); todos tienen $\gcd=1$. Para todos ellos, todo $n\ge 713$ es representable con exponentes $\ge1$, y 712 falla solo para $\{3,5,9,10,71\}$. El menor umbral es $T_1(\{4,5,6,7,8\})=3$. Lista completa: `datos/cinco_bases_k1.txt`.

**Teorema 4 ($k=2$, cinco bases).** Para los 13 592, todo $n\ge1\,473\,914\,232$ es representable con exponentes $\ge2$, y $1\,473\,914\,231$ falla solo para $\{3,6,9,10,12\}$ (segundo: $T_2(\{3,6,9,10,15\})=1\,111\,111\,964$; menor: $T_2(\{4,5,6,7,9\})=1679$; mayor con $\sigma=1$: $493\,984$, en $\{3,4,8,79,92\}$). Los diez mayores valores (todos $>10^8$) son de conjuntos con $3,6$ y dos de $8,9,10,12$. Lista: `datos/cinco_bases_k2.txt`.

Grado de cada afirmación: (d)+(a) [cálculo exacto más lemas elementales] para los conjuntos con $\sigma>1$ y para los de $\sigma=1$ de tipo E (abajo); (b) módulo el teorema de Ellison (1971) para los de $\sigma=1$ que contienen 3 y una potencia de 2; (b) módulo el teorema de Baker–Wüstholz (1993) para los de $\sigma=1$ de tipo B ($\{3,5,7,13\}$ y cinco conjuntos de cinco bases). Los conjuntos extremos de los cuatro teoremas tienen $\sigma>1$: para ellos todo es (d)+(a).

**Tabla (cuatro bases).** ° indica $\sigma=1$; † indica que $T_2,T_3$ ya eran públicos (rolottr o kavanaghpatrick). `datos/tabla_k1_k2_k3.csv` añade $\sigma$ y $T_1$.

| $D$ | $T_2$ | $T_3$ | $D$ | $T_2$ | $T_3$ | $D$ | $T_2$ | $T_3$ |
|---|---|---|---|---|---|---|---|---|
| 3 4 8 9† | 21349 | 4754963 | 3 4 8 40 | 61402 | 35332849 | 3 4 11 14 | 17679 | 1810408 |
| 3 4 8 10 | 7351 | 1078689 | 3 4 8 41 | 69772 | 35564866 | 3 4 11 15 | 17911 | 11383188 |
| 3 4 8 11 | 15984 | 1628817 | 3 4 8 42 | 74244 | 35880760 | 3 4 11 16° | 141803 | 34404838 |
| 3 4 8 12 | 22662 | 15577359 | 3 4 8 43° | 79346 | 35592755 | 3 4 12 13 | 21419 | 4618764 |
| 3 4 8 13 | 19431 | 1819308 | 3 4 9 10 | 65009 | 9816598 | 3 4 12 14 | 57662 | 7605628 |
| 3 4 8 14 | 22018 | 4724121 | 3 4 9 11 | 70465 | 5407274 | 3 5 6 7† | 2318 | 242741 |
| 3 4 8 15 | 23450 | 2567518 | 3 4 9 12 | 63989 | 5233049 | 3 5 6 8† | 5740 | 1713938 |
| 3 4 8 16 | 183387 | 49919882 | 3 4 9 13 | 61105 | 57917473 | 3 5 6 9 | 51882 | 43015680 |
| 3 4 8 17 | 24000 | 15665963 | 3 4 9 14 | 54188 | 9668455 | 3 5 6 10† | 9354 | 570832 |
| 3 4 8 18 | 49443 | 33108153 | 3 4 9 15 | 64183 | 56780658 | 3 5 6 11† | 15207 | 1903231 |
| 3 4 8 19 | 23463 | 33259088 | 3 4 9 16† | 3948300 | 388072079 | 3 5 6 12† | 17565 | 3972315 |
| 3 4 8 20 | 26174 | 15414227 | 3 4 9 17 | 73191 | 19330386 | 3 5 6 13† | 9246 | 3626171 |
| 3 4 8 21 | 22911 | 15848449 | 3 4 9 18 | 1065329 | 387125557 | 3 5 6 14† | 18049 | 1999001 |
| 3 4 8 22 | 17207 | 16399528 | 3 4 9 19 | 189870 | 46539774 | 3 5 6 15† | 47742 | 6438647 |
| 3 4 8 23 | 33341 | 6489723 | 3 4 9 20 | 132566 | 61271892 | 3 5 6 16† | 8334 | 1829785 |
| 3 4 8 24 | 243221 | 6849293 | 3 4 9 21 | 193398 | 62445898 | 3 5 6 17† | 45672 | 9721396 |
| 3 4 8 25 | 36517 | 5145463 | 3 4 9 22 | 236456 | 62741867 | 3 5 6 18† | 62897 | 37639004 |
| 3 4 8 26 | 39214 | 14430170 | 3 4 9 23 | 254261 | 64486431 | 3 5 6 19† | 44772 | 3827126 |
| 3 4 8 27† | 1044464 | 129219432 | 3 4 9 24 | 266854 | 66395232 | 3 5 6 20† | 61175 | 42558247 |
| 3 4 8 28 | 481526 | 33242384 | 3 4 9 25° | 452099 | 71821378 | 3 5 6 21° | 52566 | 48542114 |
| 3 4 8 29 | 47422 | 32312102 | 3 4 10 11 | 15602 | 1040631 | 3 5 7 8† | 3044 | 463661 |
| 3 4 8 30 | 42363 | 17744707 | 3 4 10 12 | 6766 | 1307377 | 3 5 7 9 | 77373 | 41354321 |
| 3 4 8 31 | 44123 | 31728110 | 3 4 10 13 | 19627 | 4543110 | 3 5 7 10† | 15411 | 1069188 |
| 3 4 8 32 | 1587613 | 1156630105 | 3 4 10 14 | 9975 | 4730629 | 3 5 7 11† | 17012 | 1903161 |
| 3 4 8 33 | 50383 | 35308935 | 3 4 10 15 | 50006 | 9792923 | 3 5 7 12† | 75679 | 2117151 |
| 3 4 8 34 | 1027607 | 1107980746 | 3 4 10 16 | 74767 | 15472017 | 3 5 7 13° | 18583 | 4796646 |
| 3 4 8 35 | 58882 | 48197894 | 3 4 10 17 | 69861 | 1655721 | 3 5 8 9 | 61691 | 11449557 |
| 3 4 8 36 | 50338 | 58432705 | 3 4 10 18 | 68666 | 4528457 | 3 5 8 10† | 16215 | 1637088 |
| 3 4 8 37 | 52659 | 61611399 | 3 4 10 19° | 66091 | 4138541 | 3 6 7 8† | 20544 | 2010083 |
| 3 4 8 38 | 60570 | 61595837 | 3 4 11 12 | 16896 | 2954748 |  | |  |
| 3 4 8 39 | 60058 | 35555520 | 3 4 11 13 | 18919 | 4588541 |  | |  |

## 4. Pruebas de los lemas

Ordeno $P_k(D)$: $a_1\le a_2\le\cdots$, y $S_r=a_1+\dots+a_r$.

**Lema 1 (a).** Para todo real $X>0$, la suma de los elementos de $P_k(D)$ menores que $X$ es $\ge \sigma X-C_k$. Más aún, es igual a $\sum_d \frac{N_d(X)-d^k}{d-1}$, donde $N_d(X)$ es la menor potencia $d^e$ ($e\ge k$) que es $\ge X$.
*Prueba.* Las potencias de $d$ menores que $X$ son $d^k,\dots,d^{j}$ con $d^{j+1}=N_d(X)$ y suman $(N_d(X)-d^k)/(d-1)$ (cero si $X\le d^k$). Como $N_d(X)\ge X$, la suma es $\ge (X-d^k)/(d-1)$. ∎

**Lema 2 (criterio, a).** Sean $M\ge1$ y $m$ tales que: (i) $M-1$ no es suma de un subconjunto de $\{a_1,\dots,a_m\}$ y $a_{m+1}\ge M$; (ii) todo $n\in[M,S_m-M]$ es suma de un subconjunto de $\{a_1,\dots,a_m\}$; (iii) $a_{r+1}\le S_r-2M+1$ para todo $r\ge m$. Entonces $T_k(D)=M-1$.
*Prueba.* $M-1$ no es representable porque los elementos posteriores son $\ge M$. Por inducción, todo $n\in[M,S_r-M]$ es suma de un subconjunto de $\{a_1,\dots,a_r\}$: si $S_r-M<n\le S_{r+1}-M$, entonces $n-a_{r+1}\le S_r-M$ y $n-a_{r+1}\ge S_r-M+1-a_{r+1}\ge M$ por (iii). Como $S_r\to\infty$, todo $n\ge M$ es representable. ∎

**Lema 3 (cola, $\sigma>1$; a).** (iii) se cumple para todo $r$ con $a_{r+1}\ge (C_k+2M-1)/(\sigma-1)$.
*Prueba.* $S_r$ es al menos la suma de los elementos menores que $X=a_{r+1}$, que por el lema 1 es $\ge\sigma X-C_k\ge X+2M-1$. ∎

**Lema 4 (cola, $\sigma=1$; a).** Sea $Q=C_k+2M-1$. Si para $X=a_{r+1}$ hay dos bases $d_1,d_2\in D$ con $|N_{d_1}(X)-N_{d_2}(X)|\ge(\max(d_1,d_2)-1)\,Q$, entonces (iii) se cumple en ese paso.
*Prueba.* Por el lema 1 y $\sigma=1$, $S_r-X\ge\sum_d\frac{N_d(X)-X}{d-1}-C_k$, con todos los sumandos $\ge0$. Si $d'$ es la base de las dos con $N_{d'}$ mayor, $N_{d'}(X)-X\ge|N_{d_1}-N_{d_2}|\ge(d'-1)Q$, luego $S_r-X\ge Q-C_k=2M-1$. ∎

Para $X\ge10^{300}$ aplico el lema 4 con una de estas tres cotas de separación (para $X<10^{300}$ el paso (iii) se comprueba elemento a elemento con enteros exactos):

- **Tipo L (b, Ellison).** $3\in D$ y $2^j\in D$. Ellison (1971; citado en Waldschmidt, arXiv:0908.4031, §«Pillai's Diophantine equation»): $|2^a-3^b|>2^ae^{-a/10}$ para $a\ge12$, $a\notin\{13,14,16,19,27\}$. Si $2^a\ge10^{300}$ entonces $a\ge997$ y $|2^a-3^b|>e^{997(\ln2-0{,}1)}>10^{256}$.
- **Tipo E (a).** $d_1,d_2\in D$ multiplicativamente independientes con un primo común $p$. Entonces $d_1^x\neq d_2^y$ y $p^{\min(x,y)}$ divide a la diferencia, así que $|d_1^x-d_2^y|\ge p^{\min(x,y)}$. Los pares usados son $(3,6),(3,15),(3,21),(4,6),(5,10),(7,14)$; con ambas potencias $\ge10^{300}$ los exponentes son $\ge227$ y la cota es $\ge2^{227}>10^{68}$.
- **Tipo B (b, Baker–Wüstholz).** $3,5\in D$. **Lema 5.** Si $\max(3^x,5^y)\ge10^{300}$, entonces $|3^x-5^y|>10^{200}$. *Prueba.* Sea $\Lambda=x\ln3-y\ln5\ne0$; $|3^x-5^y|\ge\max(3^x,5^y)\min(|\Lambda|,1)/2$. Sea $\theta=\ln5/\ln3=[1;2,6,1,1,1,3,7,3,1,1,11,\dots]$, con reducidas consecutivas de denominadores $q_{N-1}=77\,510\,663\,440\,450\,260\,599$ y $q_N=1\,024\,785\,634\,639\,235\,420\,224>10^{20}$, y $\eta=|q_{N-1}\theta-p_{N-1}|=9{,}53\ldots\cdot10^{-22}$. Si $y<q_N$, la propiedad de mejor aproximación de las reducidas da $|y\theta-x|\ge\eta$, luego $|\Lambda|\ge\eta\ln3$ y $|3^x-5^y|\ge10^{300}\eta\ln3/2>10^{278}$. Si $y\ge q_N$ y $|\Lambda|<1$, entonces $\max(x,y)\le2y$ y el teorema de Baker–Wüstholz (J. reine angew. Math. 442, 1993: $\ln|\Lambda|>-C(n,d)\,h'(\alpha_1)\cdots h'(\alpha_n)\,h'(L)$ con $C(n,d)=18(n+1)!\,n^{n+1}(32d)^{n+2}\ln(2nd)$; aquí $n=2$, $d=1$, $h'(3)=\ln3$, $h'(5)=\ln5$, $h'(L)\le\ln(2y)$) da $\ln|\Lambda|>-C'\ln(2y)$ con $C'=2{,}2207\cdot10^{9}$; así $|3^x-5^y|>\exp(y\ln5-C'\ln(2y)-\ln2)$, creciente para $y>C'/\ln5$ y enorme en $y=q_N$. ∎ La conclusión no cambia con cualquier constante $C'\le10^{18}$ en lugar de $2{,}22\cdot10^9$, así que no depende de la forma exacta de la constante (`sep35.py` comprueba los números con 150 cifras).

En todos los casos la cota supera a $(\max(d_1,d_2)-1)Q$, porque $Q<3\cdot10^{9}$ y las bases de los pares son $\le21$. `sep_class.py` lo comprueba caso a caso: los 162 casos con $\sigma=1$ (6 conjuntos de cuatro bases con $k=1,2,3$ y 72 de cinco bases con $k=1,2$) son 112 de tipo L, 37 de tipo E y 13 de tipo B.

## 5. Método y comprobaciones

1. **Enumeración** de los minimales (`enum_min.py`, fracciones exactas): 91 para $r=4$ (6 con $\sigma=1$, como en Ameztoy) y 13 592 para $r=5$.
2. **Programa A** (`solve.c`): toma los $m$ menores elementos con $\lceil S_m/2\rceil\le L$, calcula por desplazamiento-OR todas las sumas $\le L$ y usa la simetría $n\mapsto S_m-n$; da el mayor no-suma $T\le S_m/2$.
3. **Programa B** (`full.c`, escrito aparte, sin simetría): para $M=T+1$ y un prefijo $m$ dado calcula **todas** las sumas de $a_1..a_m$ y comprueba directamente (i) y (ii) del lema 2.
4. **Programa C** (`batch_check.py`/`tail_check.py`, Python, enteros exactos): calcula $m^*$, el menor $m$ con $a_{m+1}\ge M$ tal que (iii) vale para todo $r\ge m$ hasta el primer elemento mayor que $(C_k+2M-1)/(\sigma-1)$ (si $\sigma>1$) o que $10^{300}$ (si $\sigma=1$); repite (i)–(ii) con enteros grandes de Python para $m=m^*,m^*+1,\dots$ hasta que no hay huecos; y exige que A use un prefijo $\ge m^*$.
5. **Acuerdo.** A, B y C coinciden (también en el número de no-sumas menores que $M$) en los 91 conjuntos de cuatro bases para $k=1,2$ y en los 13 592 de cinco bases para $k=1$. En 10 conjuntos de cuatro bases con $k=3$ y en 7 de cinco bases con $k=2$ (los de $S_m>6\cdot10^8$, entre ellos los extremos $\{3,4,8,32\}$ y $\{3,6,9,10,12\}$) el bitset de Python no se ejecutó por tamaño: ahí (i)–(ii) descansan en los dos programas en C y Python comprueba solo (iii); llevan la marca `sin_bitset_Python`. En los demás (81 y 13 585) coinciden los tres. Los programas los escribió el mismo autor (un modelo), con algoritmos distintos. Una segunda enumeración escrita de otro modo (`enum_alt.py`) da la misma lista de 13 592.
6. **Controles con valores públicos.** $k=1$, cuatro bases: máximo 879, solo en $\{3,4,9,12\}$; $\{3,5,7,13\}\to112$. Los 19 conjuntos de rolottr para $k=1,2,3$ y los 3 de kavanaghpatrick: coinciden todos. Tres bases: 581, 79, 77 613, 3 982 888. $\{3,6,7,13,21\}\to17$.
7. **Fuerza bruta literal** (`brute.py`, enumerando subconjuntos con itertools, sin bitsets): $\{3,4,7\}$, $\{3,4,9,12\}$, $\{3,5,9,10,71\}$, $\{3,4,8,44,1807\}$ con $k=1$ y $\{3,5,6,7\}$, $\{3,5,7,13\}$, $\{4,5,6,7,9\}$ con $k=2$ dan el mismo mayor no-suma y el mismo número de no-sumas.
8. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A, B ni C ni leyó su código; `codigo/comprobacion_independiente/c124.py`, salida en `datos/salida_comprobacion_independiente.txt`). Enumera de nuevo los minimales (91 para $r=4$ con 6 de $\sigma=1$; 13 592 para $r=5$ con 72 de $\sigma=1$ y base máxima 1807; la lista coincide con `sets5.txt`) y, para cada valor de la tabla, comprueba con un bitset propio que $T$ no es suma y que todo $n>T$ lo es: cubre $[M,\lceil S_m/2\rceil]$ con $a_1,\dots,a_m$, usa la simetría, sigue la inducción del lema 2 elemento a elemento y la cierra con el lema 3 cuando $\sigma>1$ (si un paso falla, vuelve a empezar con un prefijo más largo). Resultado: coinciden los 91 valores de $T_1$, los 91 de $T_2$, los 91 de $T_3$ (los cuatro mayores, $\{3,4,8,32\}$, $\{3,4,8,34\}$, $\{3,4,9,16\}$ y $\{3,4,9,18\}$, también con bitset), los 13 592 de $T_1$ de cinco bases, los extremos $T_2(\{3,6,9,10,12\})=1\,473\,914\,231$ y $T_2(\{3,6,9,10,15\})=1\,111\,111\,964$, y una muestra aleatoria de 400 valores de $T_2$ de cinco bases con $T\le10^7$; y $T+1$ es suma en todos los casos extremos. En los conjuntos con $\sigma=1$ esta comprobación sigue la inducción solo hasta $10^{40}$: el resto de la cola descansa en el lema 4. No comprobé los otros 13 192 valores de $T_2$ de cinco bases.
9. **Controles negativos.** B rechaza $M\pm1$ (p. ej. $\{3,4,8,32\}$, $k=3$, con $M=1\,156\,630\,105$: «FAIL firstbad=1156630105»; ídem $\{3,6,9,10,12\}$, $k=2$). Tomar el prefijo más corto que cumple solo el primer paso de (iii) no basta ($\{3,4,9,16\}$, $k=2$: falla después, en $3^{15}$); por eso C mira todos los pasos.

No comprobado: no hay formalización en Lean; los teoremas de Ellison y de Baker–Wüstholz se usan como están publicados (el primero lo leí en la cita de Waldschmidt; el segundo lo cito de memoria de su enunciado estándar, y solo afecta a $\{3,5,7,13\}$ y a cinco conjuntos de cinco bases).

## 6. Qué queda abierto

La conjetura general (todo $D$, todo $k$). Dentro de lo finito: $k\ge4$ para cuatro bases (los umbrales pasan de $10^{10}$), $k\ge3$ para cinco bases, y una explicación de por qué el umbral uniforme baja con el número de bases para $k=1$ (986, 879, 712 para $r=3,4,5$).

## 7. Reproducir

```
cc -O3 -march=native -o solve solve.c ; cc -O3 -march=native -o full full.c
python3 -I enum_min.py 4 > sets.txt ; python3 -I enum_min.py 5 > sets5.txt
while read a b c d s; do ./solve 2 400000000 $a $b $c $d; done < sets.txt > k2_c.txt      # 30 s
while read a b c d s; do ./solve 3 6400000000 $a $b $c $d; done < sets.txt > k3_c.txt     # 15 min, 800 MB
while read a b c d e s; do ./solve 1 20000000 $a $b $c $d $e; done < sets5.txt > r5_c.txt # 8 min
while read a b c d e s; do ./solve 2 100000000 $a $b $c $d $e; done < sets5.txt > r5k2_c.txt # 50 min
python3 -I batch_check.py 2 k2_c.txt > k2_batch.txt     # A+B+C; igual con 3 k3_c.txt y 1 r5_c.txt
python3 -I sep35.py ; python3 -I sep_class.py k1_batch.txt k2_batch.txt k3_batch.txt r5_batch.txt r5k2_batch.txt
python3 -I brute.py 1 "3 5 9 10 71" 4000
python3 -I comprobacion_independiente/c124.py enum ; python3 -I comprobacion_independiente/c124.py table4 2 10000000 tabla_k1_k2_k3.csv   # 8 (y heavy.sh)
```
En `r5k2_c.txt` diez líneas salen con `ok_next_gt_T=0` (bitset corto): se repiten con `./solve 2 6400000000 ...` (`datos/hard10_c.txt`) y el conjunto va a `r5k2_final_c.txt`, que pasa por `batch_check.py 2` (1,3 GB). Cada línea de las tablas `*_batch.txt` debe acabar en `ALLOK`. Las salidas están en `datos/`.
