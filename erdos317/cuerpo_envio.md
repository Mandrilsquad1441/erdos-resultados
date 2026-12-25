# Erdős #317: $B(n)=\operatorname{mcm}(1,\dots,n)\,M(n)$ exacto para todo $n\le 172$, con un certificado por congruencias locales

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos317 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (d), apoyado en tres lemas elementales (a). **No** decide ninguna de las dos preguntas del problema. Amplía las tablas exactas públicas, que llegaban a $n=55$, hasta $n=172$.

## 1. Enunciado y notación

Para $\delta=(\delta_1,\dots,\delta_n)\in\{-1,0,1\}^n$ sea $S(\delta)=\sum_{k\le n}\delta_k/k$. Sean $L_n=\operatorname{mcm}(1,\dots,n)$ y $M(n)=\min\{|S(\delta)|:S(\delta)\ne0\}$. Como $L_nS(\delta)=\sum_k\delta_kL_n/k$ es entero,
$$B(n):=L_n\,M(n)=\min\Bigl\{|N|>0:\ N=\sum_{k\le n}\delta_k\frac{L_n}{k},\ \delta_k\in\{-1,0,1\}\Bigr\}$$
es un entero $\ge1$. Las dos preguntas de #317 son: (1) ¿existe $c>0$ con $M(n)<c\,2^{-n}$ para todo $n$? (2) ¿es $B(n)\ge2$, es decir $M(n)>1/L_n$, para todo $n$ grande? Llamo *alcanzable* a todo $N$ de la forma $\sum_k\delta_kL_n/k$. Como $N$ es alcanzable si y solo si $-N$ lo es, basta mirar $N>0$.

## 2. Qué se sabía (búsqueda del 25-12-2026, de 13:45 a 14:05 CET, repetida de 14:18 a 14:25 CET)

- **Informe de este sitio** (/report/317, 26-07-2026): el lema de obstrucción con un primo $p\in(n/2,n]$, $B(n)\ge2$ para $5\le n\le200\,000$ y, con $P_n=\prod_{n/2<p\le n}p$, la cota $B(n)\ge\min(P_n,R_n)$, donde $R_n$ es el menor representante centrado no nulo de las $3^{|\mathcal P_n|}$ clases módulo $P_n$. Es el caso $p>n/2$ del lema 1 de abajo, y la enumeración del programa A parte de esas mismas clases. El informe estima que calcular $R_n$ exige $3^{|\mathcal P_n|/2}$ estados y no da valores de $B(n)$.
- **Pregunta (2) en rangos finitos.** Un registro de Zenodo del 9-12-2026 (citado en el envío 7qwxqv) excluye $B(n)=1$ para $5\le n\le10^8$. El repositorio rolottr/erdos-317-signed-harmonic-frontier (24-12-2026) afirma $B(n)\ge2$ hasta $10^{10}$. AOZHIER/erdos-317-part2 y shravanpahune3/erdos317-supplement tratan también la pregunta (2). Aquí no hay nada nuevo sobre la pregunta (2).
- **Valores exactos de $B(n)$ o $M(n)$.** El hilo de erdosproblems.com del 25-08-2025, según el resumen de la wiki de plasma-ai/erdos (no consulté erdosproblems.com), daba algunos valores pequeños: $F(19)=874$, $F(29)=F(30)=13340$ «y otros». TWildberger/erdos-317-389-301-sweeps: $M(n)$ para $n\le24$. **David Balsa** (davidbp87-droid/erdos-317-signed-reciprocal-table; envío 7qwxqv, VERIFIED, 25-12-2026): $B(n)$ para $n\le34$. **rolottr** (erdos-317-signed-harmonic-frontier, 24-12-2026; no vi envío suyo en este sitio): $B(n)$ para $n\le55$, con dos programas.
- **Teoría.** Juan Rusakiewicz (envío mu4e7y, VERIFIED): todo $[X,3X/2]$ grande contiene un intervalo $[t,(1+1/2000)t]$ en el que $M(n)>e^{-0{,}873n}$, y la densidad superior de los $n$ con $B(n)\le e^{\alpha n}$ es como mucho $6\alpha$. Se apoya en el manuscrito de Deliev (1-12-2026) citado allí. El informe cita además trabajos que solo tratan signos $\pm1$ (por ejemplo arXiv:2605.04694).
- **No encontré** ningún valor exacto de $B(n)$ con $n\ge56$, ni la observación del resultado 2. El lema 1 extiende el del informe a todos los primos y sus potencias; es elemental y puede que esté escrito en algún sitio, pero no lo encontré. Otros repositorios de la búsqueda (lean4human, vibemathing) solo tienen plantillas y enunciados. Busqué en GitHub (repositorios «erdos 317» y «erdos-317»; código con los valores nuevos $B(57)$, $B(59)$, $B(61)$, $B(64)$, $B(69)$, $B(100)$, $B(142)$, $B(151)$, $B(157)$ y $B(172)$, a las 14:59: ninguna coincidencia relacionada), en los issues de teorth/erdosproblems, en la wiki de plasma-ai/erdos (E0317 figura abierto y sin reclamaciones), en OEIS (por términos de $B(n)$ y de los denominadores de $M(n)$, con varias ventanas: sin resultados), en Zenodo («Problem 317», «Erdos 317»), en las filas de MathMining de #317 (solo mu4e7y y 7qwxqv) y en los envíos y el informe de este sitio.

**Lo nuevo es:** (i) los valores exactos de $B(n)$, y por tanto de $M(n)$, para $56\le n\le172$, cada uno con un testigo explícito y una prueba de que es mínimo; (ii) la observación (resultado 2) de que en todo el rango $n\le172$ el mínimo $B(n)$ es el menor $N\ge1$ que cumple unas congruencias locales, lo que da un certificado corto de la cota inferior. Los valores para $n\le55$ ya eran públicos (Balsa hasta 34, rolottr hasta 55). Aquí solo sirven de control, y coinciden todos.

## 3. Resultados

### Resultado 1 (d): tabla exacta para $56\le n\le172$

Agrupo los $n$ consecutivos con el mismo valor. Ninguno de estos valores lo encontré publicado.

| $n$ | $B(n)$ |
|---|---|
| 56 | 1565081019 (igual que $B(55)$, ya público) |
| 57–58 | 162490421 |
| 59–60 | 2914088491 |
| 61–63 | 55887619020 |
| 64–66 | 41467236941 |
| 67–68 | 2776241531485 |
| 69–70 | 313289702168 |
| 71–72 | 14807605822625 |
| 73 | 712272852190305 |
| 74–78 | 86304732772068 |
| 79–80 | 4514397430493165 |
| 81 | 1204833700734224 |
| 82 | 534042515416395 |
| 83–86 | 7679281409198868 |
| 87–88 | 393398239875143 |
| 89–92 | 35012443348887727 |
| 93 | 30945777438695436 |
| 94–96 | 13809607291122683 |
| 97–100 | 71076075622334494 |
| 101–102 | 7178683637855783894 |
| 103–106 | 36733519713686227781 |
| 107–108 | 2780835954728396289587 |
| 109–110 | 303111119065395195564983 |
| 111–112 | 38655365684936830877771 |
| 113–117 | 2028080290424227054331740 |
| 118–120 | 227994372895728349159347 |
| 121 | 2507938101853011840752817 |
| 122 | 659040481860292533242564 |
| 123–124 | 253090792638330417849753 |
| 125–126 | 823566369912728337922926 |
| 127 | 16256297340743191820998348 |
| 128 | 32512594681486383641996696 |
| 129–130 | 4395757312919909974635369 |
| 131–133 | 52203774825595606627478746 |
| 134–136 | 12571782777729323444014061 |
| 137–138 | 1722334240548917311829926357 |
| 139–140 | 239404459436299506344359763623 |
| 141 | 31606581943577853314172326597 |
| 142–145 | 16786670999610258862107062308 |
| 146–148 | 11015733914742471592036080190 |
| 149–150 | 1633449006000918781620137089247 |
| 151–156 | 2809473517770728414704402493910 |
| 157 | 441087342290004361108591191543870 |
| 158 | 113264734221847366147951664027655 |
| 159–162 | 89080670329458839810165859858434 |
| 163 | 12239865027718673094275346492219240 |
| 164–165 | 1610598963299602174767660247247558 |
| 166 | 148553717006365289699126811973615 |
| 167–168 | 24808470740063003379754177599593705 |
| 169–172 | 88967333765311438534799707052648953 |

`datos/tabla_B.csv` da, para cada $1\le n\le172$, $B(n)$, la fracción reducida $M(n)=B(n)/L_n$, $2^nM(n)$ y $\log_2(1/M(n))/n$. Los testigos (qué $k$ llevan $\delta_k=+1$ y cuáles $-1$) están en `datos/A_4_120.txt`, `datos/C_121_142.txt` y `datos/E_143_172.txt`. Por ejemplo, $M(172)=35156199969153257/16454767456209060378120416507384719928964961099937616000$.

Datos derivados (d), sin valor de prueba: el mínimo de $2^nM(n)$ para $n\le172$ es $0{,}0612$ en $n=31$, como ya notó Balsa. Después crece: vale $343{,}3$ en $n=55$, $1{,}29\cdot10^6$ en $n=100$, $2{,}81\cdot10^9$ en $n=142$ y $1{,}28\cdot10^{13}$ en $n=172$. Para $60\le n\le172$, $\log_2(1/M(n))/n$ está entre $0{,}738$ (en $n=163$) y $0{,}873$ (en $n=61$); en base $e$, $-\ln M(n)/n$ está entre $0{,}51$ y $0{,}61$. La pregunta (1) pediría que no bajara de $1-o(1)$.

### Resultado 2 (d, con el lema 1 (a)): las congruencias locales bastan en todo el rango

Para cada primo $p\le n$ sean $e_p=v_p(L_n)$, $q=p^{e_p}$ y
$$R_q(n)=\Bigl\{\textstyle\sum_{k\le n,\ p\mid k}\delta_k\,\frac{L_n}{k}\bmod q:\ \delta_k\in\{-1,0,1\}\Bigr\}.$$
Por el lema 1, todo $N$ alcanzable cumple $N\bmod q\in R_q(n)$ para todo primo $p\le n$. **Para cada $1\le n\le172$, $B(n)$ es el menor entero $N\ge1$ que cumple todas esas congruencias.** Dicho de otro modo: ningún entero de $[1,B(n))$ las cumple todas. Esta es la cota inferior. La superior es el testigo.

Esto no es automático. Para $n\le142$, las congruencias de los primos grandes solos (las del lema 2) dejan candidatos menores no alcanzables en 36 valores de $n$: $n=26$, $46\le n\le50$, $53\le n\le73$ y $125\le n\le133$. Por ejemplo, para $n=125$ quedan tres. Los programas A y C los descartan por búsqueda exacta. Las congruencias de los primos pequeños también los descartan: para $125\le n\le249$, por ejemplo, solo $k=125$ tiene $v_5(k)=3$, así que $N\bmod5\in\{0,\pm L_n/125\bmod5\}$.

## 4. Lemas y pruebas (a)

**Lema 1 (congruencias locales).** Si $N=\sum_{k\le n}\delta_kL_n/k$ y $q=p^{e_p}$, entonces $N\equiv\sum_{p\mid k}\delta_kL_n/k\pmod q$.
*Prueba.* Si $p\nmid k$, entonces $v_p(L_n/k)=e_p$, luego $L_n/k\equiv0\pmod q$. $\square$

Para $p>n/2$ la suma tiene un solo término y queda el lema del informe del sitio: $N\equiv\delta_pL_n/p\pmod p$. Como en el informe, el lema 1 da una cota inferior y nada más; el resultado 2 dice que, en el rango calculado, esa cota inferior ya es exacta.

**Lema 2 (descomposición por grupos).** Sea $Y$ un conjunto de primos, $S=\{k\le n:\text{todos los factores primos de }k\text{ están en }Y\}$ y $D=\operatorname{mcm}(S)$. Supongamos que $pp'>n$ para cada par de primos distintos $p,p'\le n$ fuera de $Y$. Para cada primo $p\le n$ fuera de $Y$ sean $m_p=\lfloor n/p\rfloor$, $l_p=\operatorname{mcm}(1,\dots,m_p)$, $G_p=\{jp:1\le j\le m_p\}$ y $K_p=L_n/(p\,l_p)$, que es entero. Entonces:

(i) $\{1,\dots,n\}$ es la unión disjunta de $S$ y de los $G_p$, y
$$N=\frac{L_n}{D}\,a+\sum_{p\notin Y}c_pK_p,\qquad a=\sum_{k\in S}\delta_k\frac Dk,\qquad c_p=\sum_{j\le m_p}\delta_{jp}\frac{l_p}{j}.$$
(ii) $N\equiv c_pK_p\pmod{p^{e_p}}$, y $K_p$ es invertible módulo $p$.

(iii) Por tanto, $N$ es alcanzable si y solo si hay valores $c_p\in C_p$ (los alcanzables por el grupo $G_p$) con $c_pK_p\equiv N\pmod{p^{e_p}}$ para cada $p\notin Y$, tales que $a=(N-\sum_pc_pK_p)/(L_n/D)$ es entero y pertenece al conjunto $A$ de valores alcanzables por $S$.

*Prueba.* (i) Si $k\notin S$, tiene un factor primo $p\notin Y$, y es el único primo fuera de $Y$ que lo divide, porque $pp'>n$. Entonces $k=jp$ con $j=k/p\le m_p$, así que $k\in G_p$. Recíprocamente, los elementos de $G_p$ no están en $S$, y un $jp\in G_p$ no puede estar en otro $G_{p'}$, porque entonces $pp'\mid jp$ con $pp'>n\ge jp$. La identidad es la suma por bloques, porque $L_n/(jp)=K_p\,l_p/j$ y $L_n/k=(L_n/D)(D/k)$ para $k\in S$. (ii) Fijemos $p\notin Y$. Por un lado, $v_p(L_n/D)=e_p$. Por otro, para $p'\ne p$ fuera de $Y$, $m_{p'}<p$ (pues $pp'>n$), así que $v_p(l_{p'})=0$ y $v_p(K_{p'})=e_p$. Todos los términos salvo $c_pK_p$ son, pues, múltiplos de $p^{e_p}$. Además, $v_p(l_p)=\lfloor\log_p\lfloor n/p\rfloor\rfloor=e_p-1$, luego $v_p(K_p)=e_p-1-v_p(l_p)=0$. (iii) La ida es (i) y (ii). La vuelta: se eligen los $\delta$ de cada grupo que dan los $c_p$ y los de $S$ que dan $a$, y la identidad de (i) da $N$. $\square$

El programa A usa $Y=\{p:p^2\le n\}$. El programa C usa $Y=\{p\le7\}$, que cumple la hipótesis para $49\le n\le142$ porque $11\cdot13=143$; cuando $n\ge121$, $G_{11}$ contiene $121=11\cdot11$ y $e_{11}=2$. C comprueba además, para cada $n$, que $S$ y los $G_p$ forman una partición de $\{1,\dots,n\}$. En A la hipótesis se cumple siempre: si $p,p'\notin Y$ son distintos, entonces $pp'>\sqrt n\cdot\sqrt n=n$.

**Lema 3 (el caso $143\le n\le186$).** Sea $Y=\{2,3,5,7\}$. Para $143\le n\le186$, el único $k\le n$ divisible por dos primos distintos $\ge11$ es $143=11\cdot13$, porque $11\cdot17=187$. Sean $G'_{11}=G_{11}\setminus\{143\}$ y $G'_{13}=G_{13}\setminus\{143\}$, con $l'_p$ el mínimo común múltiplo de los $j$ que quedan, y los demás grupos como en el lema 2. Entonces $N$ es alcanzable si y solo si, para algún $\delta_{143}\in\{-1,0,1\}$, $N-\delta_{143}L_n/143$ es alcanzable por el sistema $S\cup\bigcup_pG'_p$, y para ese sistema valen (i)–(iii) del lema 2.
*Prueba.* La equivalencia es separar el término $k=143$. Para (i)–(iii) basta repetir la prueba del lema 2 con los dos hechos que usa. Primero, $v_p(l'_{p'})=0$ si $p\ne p'$: en $G'_{11}$ los $j\le16$ distintos de $13$ no son múltiplos de $13$, en $G'_{13}$ los $j\le14$ distintos de $11$ no son múltiplos de $11$, y para $p'\ge17$ se tiene $m_{p'}\le10$. Segundo, $v_p(l'_p)=e_p-1$: para $p=11$, $m_{11}\ge13$ y $j=11$ sigue en el grupo; para $p=13$, $e_{13}=1$ si $n<169$, y si $n\ge169$, $j=13$ sigue en el grupo. Por último, $L_n/143\equiv0\pmod{p^{e_p}}$ para $p\ne11,13$, así que el desplazamiento solo cambia las congruencias de $11^2$ y $13^{e_{13}}$. $\square$

## 5. Método y comprobaciones

- **A** (`b317a.c`, $4\le n\le120$). Usa el lema 2. Calcula $A$ con un bitset por programación dinámica y los $C_p$ por enumeración de $3^{m_p}$ signos. Recorre en orden creciente los $N>0$ de las $3^r$ clases módulo $\prod_{p>n/2}p$ (aritmética de 128 bits). Los filtra con las congruencias de los demás primos fuera de $Y$. Para cada superviviente busca en profundidad sobre los $c_p$ compatibles y comprueba si $a\in A$. El valor de $a$ se calcula módulo $2^{64}$; el programa comprueba antes que $|a|<2^{62}$, así que el resultado es exacto. El primer $N$ alcanzable es $B(n)$. Por último reconstruye el testigo.
- **C** (`b317c.c`, $49\le n\le142$). Generaliza A al caso $Y=\{2,3,5,7\}$, con módulo $121$ para $p=11$ cuando $n\ge121$. Usa un solo bitset y reconstruye el testigo de $S$ por encuentro en el medio recursivo.
- **B** (`b317b.py`, $4\le n\le120$, escrito aparte y en otro lenguaje). Python con enteros exactos. Los residuos de cada grupo se calculan directamente con $L_n/(jp)$, sin la fórmula de $K_p$. Enumera todos los $N\le X$ que cumplen las congruencias con una búsqueda recursiva por el teorema chino del resto, en vez de una tabla ordenada. Para cada uno decide de forma exacta si es alcanzable, con el conjunto $A$ calculado por un DP booleano de numpy. Prueba que el menor alcanzable es $X$, el valor de A.
- **E** (`b317e.c`, $143\le n\le172$). Es C con el lema 3: prueba las tres ramas $\delta_{143}\in\{0,1,-1\}$ y quita $143$ de $G_{11}$ y $G_{13}$. Además, antes de la búsqueda en profundidad, filtra cada $N$ con las congruencias del lema 1 para $2^7$, $3^4$, $5^3$ y $7^2$. Sin ese filtro, $n=146$ no terminaba en 5 minutos. Con él, todos los $n$ de este rango terminan con el primer candidato. Para $n\ge173$ las $3^{17}$ clases no caben en la memoria asignada.
- **D** (`b317d.py`, $1\le n\le172$). Solo usa el lema 1. Calcula cada $R_q(n)$ por DP módulo $q$ para todo primo $p\le n$ y lista por búsqueda recursiva los $N\in[1,X]$ que cumplen todas las congruencias.
- **Fuerza bruta** (`brute317.py`, $n\le18$). Construye el conjunto de todos los $\sum_k\delta_kL_n/k$ como array booleano y toma su menor elemento positivo. No usa ningún lema.
- **Testigos** (`verify_witness.py`). Comprueba con `fractions.Fraction` que $\sum_{k\in P}1/k-\sum_{k\in Q}1/k=\pm B(n)/L_n$, con $P,Q\subseteq\{1,\dots,n\}$ disjuntos.

Comprobaciones:
1. A, B, C, D y E dan el mismo $B(n)$ en todos los $n$ que comparten: A, B y D para $4\le n\le120$, C y A para $49\le n\le120$, C y D para $121\le n\le142$, y E y D para $143\le n\le172$. E comparte código con C; para $n\ge121$ la comprobación independiente es D, junto con el testigo.
2. En cada $n\le172$, D lista exactamente un entero, $X=B(n)$ (resultado 2). Con el testigo, esto prueba $B(n)=X$ solo con el lema 1, sin el lema 2 ni el conjunto $A$.
3. El número de candidatos que B lista coincide, para cada $n\le120$, con el de candidatos que en A pasan los filtros de congruencia.
4. Controles: la fuerza bruta reproduce $B(1..18)=1,1,1,1,2,2,4,7,4,3,12,12,9,9,9,18,46,46$. A reproduce los 34 valores de Balsa y los 55 de rolottr, y C los de rolottr para $49\le n\le55$.
5. Se verificaron de forma exacta los 169 testigos ($4\le n\le172$), sin ningún fallo. E da $B(143)=B(142)$, compatible con $L_{143}=L_{142}$ y $M(143)\le M(142)$.
6. Tiempos con un hilo: A, 9 s para los 117 valores $4\le n\le120$; C, 52 s para $121\le n\le142$ (pico de 0,43 GB); B, 28 s para los 117 valores $4\le n\le120$ en una sola ejecución (pico de 0,67 GB; menos de 0,14 GB por valor); E, 17 min para $143\le n\le172$ (pico de 0,8 GB); D, 136 s para $4\le n\le142$ y 33 min para $143\le n\le172$ (13 MB); fuerza bruta, 0,5 s.
7. **Comprobación independiente** (Claude Opus 5.5).
   - Escribí un programa propio en Python sin leer los de la carpeta: `codigo/comprobacion_independiente.py`, con la salida en `datos/comprobacion_independiente.txt`.
   - Para cada $4\le n\le172$ lee $X=B(n)$ de `tabla_B.csv` y los testigos (listas pos/neg de las salidas de A, C y E). Comprueba que las listas son disjuntas y están en $[1,n]$, y que $\left|\sum_{\rm pos}L_n/k-\sum_{\rm neg}L_n/k\right|=X$ exactamente.
   - Después calcula por su cuenta, con un bitset, los conjuntos $R_q$ del lema 1, con $q=p^{v_p(L_n)}$ para todo primo $p\le n$. Lista con un árbol del teorema chino del resto todos los $N\in[1,X]$ que cumplen todas las congruencias.
   - En los 169 valores de $n$ lista exactamente un entero, $X$. Así queda probado de nuevo que $B(n)=X$ solo con el lema 1, y también el resultado 2.
   - El caso más caro, $n=172$, recorre $3{,}7\cdot10^8$ nodos en unos 200 s.


No comprobado: no hay prueba en Lean, y todo el trabajo (programas y revisión) lo ha hecho un único sistema de IA en una sola sesión. B y la fuerza bruta usan numpy; D y el verificador, solo Python estándar. No ejecuté ningún programa de otros autores; las tablas de Balsa y rolottr solo las comparé.

## 6. Qué queda abierto

Las dos preguntas siguen abiertas. Observación (c): en la tabla, $2^nM(n)$ crece desde $n=31$ y $\log_2(1/M(n))/n$ ronda $0{,}74$–$0{,}87$, lejos del $1$ que pediría la pregunta (1). Encaja con la heurística del hilo citada en la wiki de plasma-ai/erdos, según la cual la cota débil conocida podría ser la verdadera, pero una tabla finita no decide nada.

Tampoco sé si el resultado 2 vale para todo $n$; aquí solo está comprobado para $n\le172$. Para ir más allá hay dos obstáculos prácticos. En $n=173$ hay 17 primos en $(n/2,n]$, y la tabla de $3^{17}$ clases ocupa unos 2 GB. A partir de $187=11\cdot17$ hay más solapamientos entre grupos. El programa D seguiría dando la cota inferior, y para el testigo bastaría ramificar también en los nuevos $k$ con dos primos grandes.

## 7. Reproducir

`codigo/reproducir.sh` compila los programas y recalcula todos los ficheros de `datos/` con un solo hilo. Cada línea de A, C y E da `n`, `B`, contadores y el testigo (`pos=…`, `neg=…`).

La cota inferior del resultado 2 la da `codigo/b317d.py` (unas 50 líneas de Python sin dependencias). Lee líneas «n X», calcula los $R_q(n)$ y escribe `EXACT` si el único $N\in[1,X]$ que cumple todas las congruencias es $X$. El testigo lo comprueba `codigo/verify_witness.py` con fracciones exactas.
