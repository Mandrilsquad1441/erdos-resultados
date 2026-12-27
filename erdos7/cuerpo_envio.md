# Erdős #7: fórmula exacta $u(9q^2r)=5q^2r-9q^2-9qr-9r+7q+7$ y $u(M)$ exacto para todo $M$ impar $\le 30001$ (10497 términos nuevos de A399152), con una conjetura para $u(27q^2r)$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos7 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Un teorema nuevo con demostración elemental (los valores exactos de una familia infinita), una tabla exacta calculada y la comprobación exhaustiva de tres fórmulas publicadas sin arbitrar. **No** decide si existe un sistema de cobertura con módulos impares distintos.

## 1. Enunciado y notación

El problema pregunta si existe un sistema de cobertura de $\mathbb Z$ con módulos distintos, impares y mayores que 1. Para $M$ impar, $u(M)$ es el mínimo, sobre todas las elecciones de una clase $r_d \bmod d$ para **cada** divisor $d>1$ de $M$, del número de residuos $x \bmod M$ que no están en ninguna clase. Es OEIS A399152, con $a(n)=u(2n+1)$. Hay un sistema de cobertura impar con todos los módulos divisores de $M$ si y solo si $u(M)=0$.

Notación: $M=\prod_{i=1}^k p_i^{a_i}$, $G=(\mathbb Z/M)^\times$, y $K_d=\{x\in G:x\equiv1 \bmod d\}$ para $d\mid M$. $T(M)=\varphi(M)-\sum_{d\mid M,\ d\text{ compuesto}}\varphi(M)/\varphi(d)$. Llamo **rango exclusivo** a la condición de Fang: $p_i\ge k$ para todo $i$, con $a_i=1$ si $p_i=k$.

## 2. Qué se sabía (búsqueda del 27-12-2026, 07:30–09:00 CET; repetida a las 09:09 y a las 09:18 CET)

- **OEIS A399152** (E. Öztürk, 2026): 64 términos ($M\le129$), fórmulas para $p^k$ y $pq$, y $u(225)$, $u(441)$, $u(1225)$. **Bendkule** (`l4rp7/formal-conjectures-proofs`, aiXiv:2612.03873, sin arbitrar): $131\le M\le411$ y la fórmula de $u(3qrs)$ con $5\le q<r<s$. **Balsa** (envío **sbyabr**, VERIFIED): $413\le M\le801$ y $u(pqr)$.
- **Issue #797 de `teorth/erdosproblems`** (Nursec22b, con un asistente de IA, 24-12-2026; abierto): todos los valores hasta $M=9007$. Da explícitamente $n=65..164$ y los 398 módulos con $u>T$; el resto son $u=T$. La cota $u\ge T$ y la reducción a unidades están allí. El mínimo de $u(M)/M$ allí es $791/4725\approx0{,}1674$.
- **Fang**, *Exact covering deficits and exclusive residue classes for divisor families*, Hexagon 2611.01337 (29-11-2026; sin arbitrar, generado sobre todo por IA). El teorema 1 da $u(3^aqr)$ para $q,r\ge5$; en particular $u(9qr)=5qr-9q-9r+7$. El teorema 2 dice cuándo existe una asignación «exclusiva», en la que las clases de módulos no coprimos son disjuntas: exactamente en el rango exclusivo. La fórmula de densidad que le sigue (argumento de Shearer y expresión de Bell complementaria de McNew–Setty, *Math. Comp.* 2026, doi:10.1090/mcom/4209) da allí $u(M)$ en forma cerrada. Ese rango contiene $p^a$, $p^aq^b$, $pqr$, $3q^2r$ y $pqrs$ con primos $\ge5$, entre otros, pero **no** $9q^2r$ (el primo $3=k$ aparece al cuadrado). McNew–Setty (arXiv:2507.23041) comprueban numéricamente una conjetura con $mn<10\,000$, pero no publican valores. Tessera (GitHub, 24-12-2026) da $u(3p_1p_2p_3p_4)$ con $p_i\ge17$.
- **Positividad.** Que $u(M)>0$ en mi rango **no es nuevo**: el mcm de un sistema impar es $\ge 11\,486\,475$ (Öztürk), $\ge10^8$ (Lean, `255541002AsimGokalp/erdos7-odd-covering-lean`). `Adeel-19U/erdos-straus-lean` prueba en Lean $u(945)\ge175$, $u(1575)\ge294$ y que no hay cobertura con módulos que dividan 10395, 12285 o 17325, sin valores exactos. El otro envío del sitio (**pvkba6**) excluye módulos $\le17$. `the-omega-institute/trureturing-experiments` estudia cotas de densidad para el problema completo, sin valores de $u$.
- **Otros trabajos recientes sobre #7** (`La5u/odd-covering-systems` y `Stroudmj00/odd-coverings-315`: $315\mid Q$; `Joz739/odd-covering-systems-28-moduli`: al menos 28 módulos; `IEadCa1/erdos-7` y `MikeTheWiTness/odd-covering-systems`: condiciones necesarias sobre $Q$) estudian si existe una cobertura; no dan valores de $u(M)$.
- **No encontré** ningún valor con $M>9007$, ni una fórmula para $u(9q^2r)$, ni una comparación de las fórmulas de Fang o Bendkule con valores exactos más allá de unas decenas de casos. Busqué en este sitio (/problem/7 y sus 2 envíos), en GitHub (repositorios ordenados por actualización, código e issues: «A399152», «odd covering», «erdos 7», «u(1575)», «9q^2r», «5q^2r», «q^2 r»), en OEIS (sin b-file), en Hexagon, en la wiki de plasma-ai/erdos (#7 abierto), en MathMining (2 filas de #7) y en la web.

## 3. Resultados

**Teorema 1 (a).** Para primos distintos $q,r\ge5$,
$$u(9q^2r)=5q^2r-9q^2-9qr-9r+7q+7=T(9q^2r)+r+4q+7.$$
Por ejemplo, $u(1575)=314$, $u(2205)=480$, $u(4851)=1518$ y $u(99675)=31270$. Es el análogo de $u(9qr)=5qr-9q-9r+7$ (Fang), donde el exceso sobre $T$ es la constante 4. Aquí el exceso crece con $q$ y $r$. Comprobación (d): coincide con el cálculo exhaustivo de E y B3 en los 62 casos con $M\le30001$ y en los 315 con $30001<M\le200\,000$ (377 casos), y con D, que no usa ningún lema, en $1575$ y $2205$. También la cumplen los 17 valores públicos de esta forma con $M\le9007$ del issue #797 (de $u(1575)=314$ a $u(8379)=2902$).

**Resultado 2 (d), tabla.** Calculo $u(M)$ exacto para los 15000 impares $3\le M\le30001$; los 10497 con $9009\le M\le30001$ son nuevos. La tabla está en `datos/u_3_30001.csv`, con factorización, $T(M)$, primera fuente pública del valor y fórmula publicada aplicable. Para cada $M$ hay un testigo explícito, con una clase para **cada** divisor $d>1$, en `datos/testigos_3_30001.jsonl`. Todos los valores son positivos. De los 10497 nuevos, 9525 están en el rango exclusivo, 494 son de la forma $3^aqr$ ($a\ge2$, teorema 1 de Fang), 284 de la forma $3qrs$ (Bendkule) y **194 no los da ninguna fórmula publicada** (45 de ellos los da ahora el teorema 1). Esos 194 están en `datos/sin_formula_3_30001.csv` (con los 33 de $M\le9007$, 227 en total).

**Resultado 3 (d), comprobación de fórmulas publicadas sin arbitrar.** Mis valores coinciden con la fórmula del rango exclusivo (teorema 2 de Fang y McNew–Setty), $u(M)=M\sum_{I\subseteq[k]}b_{|I|}\prod_{i\in I}X_i$ con $X_i=\sum_{e=1}^{a_i}p_i^{-e}$ y $b_h=\sum_{\pi\vdash[h]}(-1)^{|\pi|}$, en los **13762** $M\le30001$ del rango exclusivo; con el teorema 1 de Fang ($3^aqr$, $a\ge2$) en los **666** casos; con la fórmula de Bendkule ($3qrs$) en los **345** casos; y con los valores del issue #797 en los 4503 módulos.

**Récords de $u(M)/M$ (d).** Los récords sucesivos desde $M=315$ son $74/315\approx0{,}2349$, $191/945$, $314/1575$, $539/2835$, $597/3465$ y $791/4725\approx0{,}1674$ (públicos), y los nuevos $1488/10395\approx0{,}1431$ ($3^3\cdot5\cdot7\cdot11$) y $2425/17325\approx0{,}1400$ ($3^2\cdot5^2\cdot7\cdot11$). Otros valores nuevos sin fórmula: $u(12285)=1870$, $u(15015)=3070$, $u(19305)=3666$, $u(27027)=6426$ y $u(29925)=4937$.

**Lema 4 (a), método.** Cualquier producto de automorfismos de los árboles $p$-ádicos de residuos unidad es una simetría del problema reducido a unidades. Con él, la búsqueda exacta es unas 15 veces más rápida que con la simetría multiplicativa hasta 9999, y resuelve $M=10395$ en 0,3 s, donde esa simetría no terminó en 8 min.

**Conjetura 5 (c), con evidencia (d).** Para primos distintos $q,r\ge5$,
$$u(27q^2r)=14q^2r-27q^2-27qr-27r+25q+25=T(27q^2r)+4r+16q+25.$$
Se cumple en los 19 casos con $M\le30001$ y en los 84 con $30001<M\le150\,000$ (E y B3 coinciden; los testigos pasan C): 103 casos. Con $n=3^a$ y $L=(n+1)/2$, la expresión $Lq^2r-n(q^2+qr+r)+(n-2)(q+1)$ da $u(3^aq^2r)$ para $a=1$ (rango exclusivo de Fang; 179 casos), $a=2$ (teorema 1) y $a=3$ (conjetura 5), pero no para $a=4$: en los 4 casos con $M\le30001$ el valor real es $3(q+1)$ menor. Recuerda el cambio del término $D_a$ de Fang para $3^aqr$.

**Lo nuevo es** (i) el teorema 1, con su demostración: una familia infinita de valores exactos fuera del rango exclusivo y fuera de los teoremas de Fang, Bendkule y Balsa. No lo encontré en ninguna fuente. (ii) Los 10497 valores exactos de $u(M)$ con $9009\le M\le30001$, más allá del final público (9007). Los que tienen $M<10\,000$ pudieron calcularse sin publicarse en la comprobación de McNew–Setty. De ellos, 194 no los daba ninguna fórmula publicada. Los otros 10303 podían deducirse de fórmulas publicadas, pero ninguna arbitrada: el teorema 2 de Fang junto con McNew–Setty (9525), el teorema 1 de Fang (494) y Bendkule (284). (iii) La comprobación exhaustiva de esas tres fórmulas en todos sus casos con $M\le30001$. (iv) Los dos récords nuevos de $u(M)/M$, el lema 4 y la conjetura 5. **No es nuevo:** la reducción a unidades, la cota $u\ge T$, los valores hasta 9007, las fórmulas comprobadas y la positividad. Mis fórmulas para $u(p^aq)$, $u(p^2q^2)$, $u(p^2qr)$ con $p\ge5$ y $u(pqrs)$ con primos $\ge5$ son casos particulares del teorema 2 de Fang, así que no las presento como nuevas.

## 4. Pruebas (a)

**Reducción a unidades (conocida).** Sumar el mismo $t$ a todas las clases no cambia el número de no cubiertos. Por el teorema chino del resto se puede suponer $r_p=0$ para cada primo $p\mid M$, y esas clases cubren exactamente los no-unidades. Una clase con $\gcd(r_d,d)>1$ está dentro de una de ellas y puede cambiarse por una unidad sin empeorar nada. Una clase con $r_d$ unidad corta a $G$ en $r_dK_d$, de tamaño $\varphi(M)/\varphi(d)$. Por tanto $u(M)=\varphi(M)-\max\big|\bigcup_{d\text{ compuesto}}r_dK_d\big|=T(M)+\min E$, donde el **exceso** $E=\sum_d|r_dK_d|-\big|\bigcup_d r_dK_d\big|$. Para cualquier orden $C_1,C_2,\dots$ de las clases, $E=\sum_i\big|C_i\cap(C_1\cup\dots\cup C_{i-1})\big|$, y cada sumando es $\ge$ su intersección con cualquier clase anterior.

**Prueba del teorema 1.** Sea $M=9q^2r$. Escribo $G=A\times B\times C$ con $A=(\mathbb Z/9)^\times$, $B=(\mathbb Z/q^2)^\times$, $C=(\mathbb Z/r)^\times$. $A$ tiene dos nodos $\alpha\in\{1,2\}$ módulo 3, con 3 hojas cada uno; en $B$ cada nodo $\beta$ módulo $q$ tiene $q$ hojas. La clase de $d$ es una «caja»: en cada factor, todo el factor si $p\nmid d$, o las hojas bajo el nodo $r_d \bmod p^{v_p(d)}$. Llamo rebanada a $\{a\}\times B\times C$, con $q(q-1)(r-1)$ elementos. Las clases de $q^2$, $qr$ y $q^2r$ son una «subfila» $\{a\}\times\{b_0\}\times C$, un «segmento» $\{a\}\times\beta\times\{c\}$ y un punto en **cada** rebanada. La de $9$ es una rebanada entera $a_9$. Sean $P=a_9\bmod 3$ y $P'$ el otro nodo.

*Cota inferior.* Ordeno $9,\ q^2,\ qr,\ q^2r,\ 3q,\ 3r,\ 3q^2,\ 9r$ y después el resto. Cortando con la rebanada $a_9$, los términos de $q^2$, $qr$ y $q^2r$ suman al menos $(r-1)+q+1=r+q$.
- Si $3q$ está sobre $P$, su término es $\ge|3q\cap 9|=q(r-1)$. Total $\ge r+q+q(r-1)\ge r+4q+7$, porque $q(r-4)\ge7$: si $r=5$ entonces $q\ge7$, y si $r\ge7$ entonces $q(r-4)\ge15$.
- Si $3q$ está sobre $P'$ y $3r$ sobre $P$: el término de $3r$ es $\ge|3r\cap9|=q(q-1)$ más los 2 puntos $(a,b_0,c_{3r})$ de $3r\cap q^2$ en las otras dos rebanadas de $P$. Total $\ge r+q^2+2=r+4q+7+(q-5)(q+1)$.
- Si $3q$ y $3r$ están sobre $P'$: en cada una de las 3 rebanadas de $P'$, $3r\cap3q$ tiene $q$ puntos y $3r\cap q^2$ el punto $(a,b_0,c_{3r})$, fuera de $3q$ salvo si $b_0\equiv\beta_{3q}\pmod q$. En ese caso $3q\supseteq q^2$ en esas rebanadas y el término de $3q$ es $\ge3(r-1)\ge3$. Así $3q$ y $3r$ aportan $\ge3q+3$. El término de $3q^2$ es $\ge r-1\ge3$ si está sobre $P$ (corta $a_9$), y $\ge3$ si está sobre $P'$ (corta la columna $3r$ en un punto por rebanada). El de $9r$ es $\ge1$: corta $9$ en $q(q-1)$ puntos si $a_{9r}=a_9$, corta $3q$ en $q$ puntos si $a_{9r}$ está bajo $P'$, y si no corta $q^2$ en $(a_{9r},b_0,c_{9r})$. Total $\ge r+q+3q+3+3+1=r+4q+7$.

Luego $E\ge r+4q+7$ siempre y $u\ge T+r+4q+7$.

*Construcción.* Con clases $0$ para $3,q,r$: $9{:}\,1$; $q^2{:}\,1$; $qr{:}\,(3\bmod q,\,1\bmod r)$; $q^2r{:}\,(3+q\bmod q^2,\,4)$; $3q{:}\,(2\bmod3,\,2\bmod q)$; $3r{:}\,(2,\,2\bmod r)$; $3q^2{:}\,(2,\,1+q)$; $3qr{:}\,(2,\,3,\,3)$; $3q^2r{:}\,(2,\,4\bmod q^2,\,1)$; $9q{:}\,(7\bmod9,\,2)$; $9q^2{:}\,(7,\,1+q)$; $9qr{:}\,(7,\,4\bmod q,\,1)$; $9r{:}\,(4\bmod9,\,2)$. Para $q,r\ge5$ las hojas $1,1+q,3+q,4$ de $B$, los nodos $1,2,3,4$ módulo $q$ y los residuos $1,2,3,4$ módulo $r$ son unidades distintas. Por rebanadas, $E$ vale: $r+q$ en $a=1$ (la rebanada de $9$); 1 en $a=4$ (la columna $9r$ corta la subfila $q^2$); 0 en $a=7$ (las cajas son disjuntas); y $q+2$ en cada $a\in\{2,5,8\}$ (la fila gruesa $3q$ corta la columna $3r$ en $q$ puntos, y la columna corta las subfilas $q^2$ y $3q^2$ en un punto cada una; ninguna otra pareja se corta). Total $r+4q+7$. La clase módulo $M$ se pone en una unidad no cubierta. Así $u\le T+r+4q+7$. La identidad $T+r+4q+7=5q^2r-9q^2-9qr-9r+7q+7$ es un cálculo directo con los 14 tamaños $\varphi(M)/\varphi(d)$. $\square$

**Lema 4.** Sea $\mathcal T_p$ el árbol con raíz cuyos nodos de nivel $l$ ($1\le l\le a_p$) son las unidades módulo $p^l$, con padre por reducción módulo $p^{l-1}$. La clase $r_dK_d$ es el producto de todo el factor si $p\nmid d$, o de las hojas bajo el nodo $r_d \bmod p^{v_p(d)}$ si $p\mid d$. Un automorfismo de $\mathcal T_p$ conserva niveles y descendencia, así que un producto de automorfismos lleva cada clase de $K_d$ a otra clase de $K_d$ y conserva el tamaño de las uniones. En la búsqueda, el grupo que fija los nodos usados por las clases ya elegidas y sus antepasados («tocados») fija esas clases, y basta probar una elección por órbita. Un nodo tocado es su propia órbita; uno no tocado tiene por órbita los nodos de su nivel con el mismo antepasado tocado más profundo, porque los subárboles bajo hijos no tocados se pueden permutar libremente. $\square$

## 5. Método y comprobaciones

Todos los programas son propios y están en `codigo/`.

1. **E** (C, `programa_E.c`): reducción a unidades más el lema 4. Ramificación y poda con conjuntos de bits, con la cota «lo cubierto más la mejor ganancia individual de cada divisor restante». Hace $3\le M\le30001$ en unos 50 s.
2. **B3** (C, `programa_B3.c`): parte del programa B (listas de unidades, cota por histogramas, otro orden) con el lema 4 **programado aparte**, mediante claves de órbita. **E y B3 coinciden en los 15000 valores**, en los 315 de la lista $9q^2r$ y en los 84 de la lista $27q^2r$.
3. **A** (C) usa solo la simetría multiplicativa y coincide con E en $3\le M\le10393$ (5196 valores). **B** (escrito aparte de A) coincide en $3\le M\le9999$. **B1** (B sin simetría, con tope de nodos) coincide en los 4972 que terminó. **D** (C) usa la definición original **sin** reducción a unidades ni lema 4, solo la traslación: coincide en todo $M\le1201$ y en 1575, 2205 y 2835 (603 valores).
4. **C** (Python, `programa_C_testigos.py`, sin lemas): para cada testigo comprueba que hay una clase por cada divisor $d>1$ y cuenta los no cubiertos por la definición: **15000/15000**, **315/315** y **84/84** correctos. Un control con un valor alterado falla, como debe.
5. **Controles públicos** (`datos/controles_publicos.csv`): 898 valores explícitos (OEIS 64, Bendkule 141, Balsa 195, #797 498) coinciden. Además, $u=T$ en los 4105 módulos de #797 donde ese issue lo afirma.
6. **Fórmulas**: `comprueba_formula_exclusiva.py` (aritmética racional exacta), `comprueba_formulas.py` y `comprueba_9q2r.py`. Ningún desacuerdo; para $a=4$ este último lista las 4 diferencias citadas.
7. **Teorema 1**: `teorema_9q2r.py` comprueba la identidad polinómica y cuenta por la definición, en $\mathbb Z/M$ completo, los no cubiertos de la construcción para los 240 pares de primos distintos $5\le q,r\le61$: todos dan la fórmula. `comprueba_desigualdades.py` calcula exactamente cada término de la cota inferior en 5000 elecciones aleatorias para $M=1575$ y $2205$ y comprueba la cota que la prueba le asigna en cada caso: ningún fallo.

8. **Comprobación independiente** (otra instancia, Claude Opus 5.5, con programas propios en `codigo/comprobacion_independiente/`): `c7.py` cuenta por la definición, en $\mathbb Z/M$ completo, los no cubiertos de la construcción del teorema 1 para los 182 pares de primos distintos $5\le q,r\le53$ (todos dan la fórmula), recalcula $T$ desde la definición y comprueba que la fórmula del rango exclusivo da $3(q+1)$ menos que la del teorema 1. `w7.py` comprueba los 15399 testigos (una clase por cada divisor $d>1$ y el número de no cubiertos): 0 fallos. Esa instancia también revisó a mano la cota inferior (los tres casos) y la construcción. No rehízo las búsquedas exhaustivas, así que la optimalidad de la tabla para $M>9007$ sigue dependiendo de E y B3. Salida en `datos/comprobacion_independiente.txt`.

**De qué depende cada cosa.** El teorema 1 descansa en la prueba de la sección 4; los cálculos solo la confirman. Que cada valor de la tabla se alcanza lo certifica su testigo, comprobado por C. Que no se puede mejorar descansa, para $M>10393$, en E y B3: dos búsquedas exhaustivas escritas por separado sobre la misma reducción, sin un certificado exportable. Hasta 10393 lo confirma además A, y hasta 2835 D.

## 6. Qué queda abierto

El problema #7, una prueba de la conjetura 5 y la forma de $u(3^aq^2r)$ para $a\ge4$. Otras familias vecinas: para $9q^3r$ con $q=5$ los 6 casos tienen exceso $6r+142$ sobre $T$, y para $3qrst$ con $(q,r)=(5,7)$ los 6 casos encajan con un exceso de $4(s+t)+21$; son demasiado pocos para conjeturar nada. El primer $M$ que E y B3 no resolvieron en 30 min es $31185=3^4\cdot5\cdot7\cdot11$; por eso la tabla para en 30001.

## 7. Reproducir

```
cc -O3 -o E codigo/programa_E.c   && ./E 3 30001 > E.txt         # ~50 s
cc -O3 -o B3 codigo/programa_B3.c && ./B3 3 30001 > B3.txt       # ~55 s
cc -O3 -o A codigo/programa_A.c   && ./A 3 10393 > A.txt
cc -O3 -o B codigo/programa_B.c   && ./B 3 9999 > B.txt
cc -O3 -o B1 codigo/programa_B1.c && ./B1 3 9999 300000 > B1.txt
cc -O3 -o D codigo/programa_D.c   && ./D 3 1201 20000000 > D.txt
for M in 945 1575 2205 2835; do ./D $M $M >> D.txt; done        # ~5 min
python3 -I codigo/genera_testigos.py E.txt 3 30001 testigos.jsonl
python3 -I codigo/programa_C_testigos.py testigos.jsonl
python3 -I codigo/compara.py datos/controles_publicos.csv E=E.txt B3=B3.txt A=A.txt B=B.txt B1=B1.txt D=D.txt
python3 -I codigo/comprueba_formulas.py E.txt 3 30001
python3 -I codigo/comprueba_formula_exclusiva.py datos/u_3_30001.csv
python3 -I codigo/comprueba_9q2r.py datos/u_3_30001.csv
for M in $(cat datos/lista_9q2r_30001_200000.txt); do ./E $M $M; done > E9.txt   # ~3 min; igual con ./B3
for M in $(cat datos/lista_27q2r_30001_150000.txt); do ./E $M $M; done > E27.txt  # ~1 min; igual con ./B3
python3 -I codigo/teorema_9q2r.py 61
python3 -I codigo/comprueba_desigualdades.py 5 7 3000
python3 -I codigo/comprobacion_independiente/c7.py 53
python3 -I codigo/comprobacion_independiente/w7.py datos/testigos_3_30001.jsonl datos/testigos_9q2r_30001_200000.jsonl datos/testigos_27q2r_30001_150000.jsonl
```
