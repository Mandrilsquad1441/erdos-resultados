# Erdős #161: la función $F^{(t)}(t+3,\alpha)$ para todo $t$, y la función completa para $t\ge4$, $n\le11$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos161 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: valores finitos exactos (lectura literal «para $n,t$ fijos»). No dice nada del orden de crecimiento cuando $n\to\infty$ ni del salto en $\alpha=0$ para $t=3$, que es la pregunta de fondo.

## 1. Enunciado y notación

Uso la definición de Formal Conjectures (`Hypergraph.balancedColoringThreshold`): $F^{(t)}(n,\alpha)$ es el menor $m$ tal que alguna 2-coloración de los $t$-subconjuntos de $[n]$ da a todo $X\subseteq[n]$ con $|X|\ge m$ al menos $\alpha\binom{|X|}{t}$ y al menos un $t$-subconjunto de cada color ($m=n+1$, condición vacía, está permitido). Tomo $0\le\alpha<1/2$.

- $a_t(n,m)$: el mayor $a$ tal que alguna coloración da a **todo** $m$-conjunto al menos $a$ subconjuntos de cada color.
- Coloración $x:\binom{[n]}{t}\to\{\pm1\}$ (rojo $=+1$), $S(X)=\sum_{T\subseteq X}x(T)$ y, para $|J|\le t$, $x(J)=\sum_{T\supseteq J}x(T)$.

**Lema A (promedio; ya lo usan backlands420 y jartox11).** Si todo $m$-conjunto tiene al menos $\alpha\binom mt$ de cada color, también lo tiene todo conjunto mayor. Con $r_m=a_t(n,m)/\binom mt$ (no decreciente):
$$F^{(t)}(n,\alpha)=m\iff \alpha\in(r_{m-1},r_m]\ \ (\text{y }[0,r_{t+1}]\text{ si }m=t+1),\qquad F=n+1\text{ si }\alpha>r_n,$$
siempre que $a_t(n,t+1)\ge1$, lo que ocurre en todos los casos de abajo. Con la versión estricta de Erdős («más de») los intervalos son $[r_{m-1},r_m)$. La función queda fijada por los números $a_t(n,m)$, $t<m\le n$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío suupaf de Bitmatico** (24-12-2026, VERIFIED el 25-12; lo vi después de escribir esto): el penúltimo salto de $F(n,\alpha)$ por debajo de $1/2$ para triples ($t=3$), en varias familias de $n$, y $F(14,\alpha)=11$ para $29/60<\alpha\le82/165$. Es $t=3$ con $n$ grande, así que no toca nada de lo que reclamo aquí.
- **Informe de este sitio** (26-07-2026): la función entera para $n=t+2$, pasando a complementos (grafos).
- **backlands420** (fq74c6, VERIFIED): la función entera para $t=3$, $7\le n\le11$.
- **jartox11** (7whgfz, VERIFIED): **Teorema 1**: el último escalón (junto a $1/2$), exacto para $t=2,3$; **Teorema 2**: $a_t(n,n)=E=\lfloor\binom nt/2\rfloor$ y $a_t(n,n-1)=E-\lceil tE/n\rceil$ para todo $n,t$; **Teorema 3**: identidad de segundo momento ($n\ge2t$); **Lema 1**: $S=0$ en todos los $m$-conjuntos $\iff x(J)=0$ para $|J|\le n-m$; **Lema 3**: para $n\equiv2\pmod4$ hay una coloración de las ternas de $[n]$ con todas las sumas de pares nulas; y una partición de los 4-subconjuntos de $[11]$ con $x(J)=0$ para $|J|\le3$, que da $a_4(n,7)=17$ y $a_4(n,8)=35$ para $n\le11$. Cita a Ajoodani-Namini (1998) sobre mitades de 2-diseños.
- **Bitmatico** (a69xy8): $t=3$ junto a $1/2$. Crecimiento asintótico: Conlon–Fox–Sudakov, Mubayi (arXiv:2611.33108), dos repositorios Lean. Ninguno da valores finitos.
- **Fuentes revisadas:** /problem/161, /report/161 y sus 3 envíos (vuelto a mirar a las 11:39 CET: siguen siendo 3); filas de MathMining (3 para #161); wiki de plasma-ai/erdos (E0161); GitHub (búsqueda «erdos 161»: 9 resultados, 6 sobre #161, ninguno con tablas para $t\ge4$; leí jartox11/erdos-mining/problems/161 y backlands420/erdos-161-triples); Zenodo 25582571 y 24771800; 161.lean de Formal Conjectures. **No encontré** la fila $n=t+3$ para $t$ general ni tablas para $t\ge4$, $n\ge t+3$, salvo lo citado.

## 3. Resultados

### Teorema 1 (a), con el Lema 3 y el Teorema 2 de jartox11 (b): la fila $n=t+3$

Para todo $t\ge2$:
$$a_t(t+3,t+1)=\Big\lfloor\frac{t+1}{2}\Big\rfloor-[\,t\equiv1\pmod4\,].$$
Con $a_t(t+3,t+2)$ y $a_t(t+3,t+3)$ del Teorema 2 de jartox11, esto da la función entera $F^{(t)}(t+3,\cdot)$. Sea $r_2=a_t(t+3,t+2)/\binom{t+2}{2}$:

| $t \bmod 4$ | $F^{(t)}(t+3,\alpha)$ |
|---|---|
| $3$ | $t+1$ para todo $\alpha\in[0,\frac12)$ |
| $2$ | $t+1$ en $[0,\frac{t}{2t+2}]$; $t+2$ en $(\frac{t}{2t+2},\frac12)$ |
| $0$ | $t+1$ en $[0,\frac{t}{2t+2}]$; $t+2$ hasta $r_2$; $t+3$ hasta $\frac{\binom{t+3}3-1}{2\binom{t+3}3}$; $t+4$ hasta $\frac12$ |
| $1$ | $t+1$ en $[0,\frac{t-1}{2t+2}]$; $t+2$ hasta $r_2$; $t+3$ en $(r_2,\frac12)$ |

Ejemplos: $t=9$: 10 en $[0,\frac25]$, 11 en $(\frac25,\frac{27}{55}]$, 12 en $(\frac{27}{55},\frac12)$. $t=12$: 13, 14, 15, 16 con saltos en $\frac6{13},\frac{45}{91},\frac{227}{455}$.

### Teorema 2 (d), con cotas superiores (a)/(b): todos los $a_t(n,m)$ para $t\ge4$, $n\le11$

En **negrita**, los valores que no estaban publicados ni se siguen directamente de lo publicado (la columna $m=t+1$ de las filas $n=t+3$ es el Teorema 1). «T2» = Teorema 2 de jartox11; «M» = mitad trivial con $m=n$; «jx» = partición de jartox11; «c» = esa partición por complementación (Observación); «AN» = se sigue del teorema de Ajoodani-Namini citado por jartox11 (mitades en 2-diseños) y del Lema 1.

| $t$ | $n$ | $m=t+1$ | $t+2$ | $t+3$ | $t+4$ | $t+5$ | $t+6$ | $t+7$ | $t+8$ |
|---|---|---|---|---|---|---|---|---|---|
| 4 | 7 | **2** | 7 T2 | 17 M | | | | | |
| 4 | 8 | **2** | **7** | 17 jx | 35 M | | | | |
| 4 | 9 | **1** | **7** | 17 jx | 35 jx | 63 M | | | |
| 4 | 10 | **1** | **6** | 17 jx | 35 jx | 63 T2 | 105 M | | |
| 4 | 11 | **1** | **6** | 17 jx | 35 jx | 63 jx | 105 T2 | 165 M | |
| 4 | 12 | **1** | **6** | **16** | **33 ó 34** | **62** | **104** | 164 T2 | 247 M |
| 5 | 8 | **2** | 10 T2 | 28 M | | | | | |
| 5 | 9 | **2** | **10** | 28 T2 | 63 M | | | | |
| 5 | 10 | **2** | **10** | 28 AN | 63 T2 | 126 M | | | |
| 5 | 11 | **2** | **10** | **28** | 63 AN | 126 T2 | 231 M | | |
| 6 | 9 | **3** | 14 T2 | 42 M | | | | | |
| 6 | 10 | **3** | 14 c | 42 T2 | 105 M | | | | |
| 6 | 11 | **3** | **14** | 42 AN | 105 T2 | 231 M | | | |
| 7 | 10 | 4 c | 18 T2 | 60 M | | | | | |
| 7 | 11 | 4 c | 18 c | 60 T2 | 165 M | | | | |
| 8 | 11 | **4** | 22 T2 | 82 M | | | | | |

**Observación (c).** Si $y(U)=x([n]\setminus U)$, entonces $S_y(X)=x([n]\setminus X)$. La partición de jartox11 tiene $x(J)=0$ para $|J|\le3$ en $[11]$, y para $|J|\le2$ al restringirla a $[10]$. Su complementaria da $S=0$ en los 8- y 9-subconjuntos de $[11]$ para $t=7$ (luego también $a_7(10,8)=4$ al restringir) y en los 8-subconjuntos de $[10]$ para $t=6$. No lo encontré escrito, pero lo cuento como consecuencia de lo publicado.

### Teorema 3 (d): la función $F^{(t)}(n,\cdot)$ (intervalos de la versión «al menos»)

| $(t,n)$ | $F^{(t)}(n,\alpha)$ |
|---|---|
| $(4,7)$, $(4,8)$ | 5 en $[0,\frac25]$; 6 en $(\frac25,\frac7{15}]$; 7 en $(\frac7{15},\frac{17}{35}]$; 8 en $(\frac{17}{35},\frac12)$ |
| $(4,9)$ | 5 en $[0,\frac15]$; 6 en $(\frac15,\frac7{15}]$; 7 en $(\frac7{15},\frac{17}{35}]$; 8 en $(\frac{17}{35},\frac12)$ |
| $(4,10)$, $(4,11)$ | 5 en $[0,\frac15]$; 6 en $(\frac15,\frac25]$; 7 en $(\frac25,\frac{17}{35}]$; 8 en $(\frac{17}{35},\frac12)$ |
| $(4,12)$ | 5 en $[0,\frac15]$; 6 hasta $\frac25$; 7 hasta $\frac{16}{35}$; 8 hasta $\rho$; 9 hasta $\frac{31}{63}$; 10 hasta $\frac{52}{105}$; 11 hasta $\frac{82}{165}$; 12 hasta $\frac{247}{495}$; 13 en $(\frac{247}{495},\frac12)$, con $\rho\in\{\frac{33}{70},\frac{17}{35}\}$ |
| $(5,n)$, $8\le n\le11$ | 6 en $[0,\frac13]$; 7 en $(\frac13,\frac{10}{21}]$; 8 en $(\frac{10}{21},\frac12)$ |
| $(6,n)$, $9\le n\le11$ | 7 en $[0,\frac37]$; 8 en $(\frac37,\frac12)$ |
| $(7,10)$, $(7,11)$ | 8 en todo $[0,\frac12)$ |
| $(8,11)$ | 9 en $[0,\frac49]$; 10 en $(\frac49,\frac{22}{45}]$; 11 en $(\frac{22}{45},\frac{82}{165}]$; 12 en $(\frac{82}{165},\frac12)$ |

Para $(4,12)$ la función toma los nueve valores $5,\dots,13$; solo falta decidir si vale 8 ó 9 en $(\frac{33}{70},\frac{17}{35}]$.

### Proposición 4 (a): nueve puntos fuerzan un 5-conjunto desequilibrado

Toda 2-coloración de los 4-subconjuntos de un conjunto de 9 puntos tiene un 5-conjunto en el que un color aparece a lo sumo una vez. Con 8 puntos no es así: hay coloraciones de los 4-subconjuntos de $[8]$ en las que todo 5-conjunto tiene 2 ó 3 rojos. Es decir, $a_4(8,5)=2$ y $a_4(9,5)=1$.

**Lo nuevo es** el Teorema 1 (la fila $n=t+3$ para todo $t$; antes estaba $n=t+2$ y, para $t$ general, solo las columnas $m\ge n-1$ y el último escalón para $t\le3$), los valores en negrita del Teorema 2 (entre ellos $a_4(n,5)$, $a_4(n,6)$, $a_5(n,7)$ y la fila $(4,12)$ con $33\le a_4(12,8)\le34$), las funciones completas del Teorema 3 para $(t,n)\in\{4\}\times[7,11]\cup\{5\}\times[8,11]\cup\{6\}\times[9,11]\cup\{(8,11)\}$, casi completa para $(4,12)$, y la Proposición 4. Ya estaba publicado: $n=t+2$, $t=3$ hasta $n=11$, las columnas $m\ge n-1$, $a_4(n,7)$ y $a_4(n,8)$ para $n\le11$, y las herramientas de las cotas (Teorema 3 y Lemas 1 y 3 de jartox11).

## 4. Pruebas

**Teorema 1.** Sea $n=t+3$. Para una coloración $x$ de los $t$-subconjuntos, $y(R)=x([n]\setminus R)$ colorea las ternas. Los $t$-subconjuntos del $(t+1)$-conjunto $[n]\setminus P$ ($P$ un par) son los complementos de las ternas que contienen $P$. Así, $a_t(n,t+1)=A(n):=\max_y\min_P\min(d_r(P),d_a(P))$, con $d_r,d_a$ el número de ternas rojas y azules que contienen $P$ ($d_r+d_a=n-2$). La fórmula dice $A(n)=\lfloor\frac{n-2}2\rfloor-[n\equiv0\ (4)]$.

*Cota superior.* $A(n)\le\lfloor\frac{n-2}2\rfloor$ es trivial. Si $n=4k$ y $A(n)=\frac{n-2}2$, todo par está en exactamente $\lambda=\frac{n-2}2$ ternas rojas: las rojas forman un diseño 2-$(n,3,\lambda)$. Por cada punto pasan $\lambda(n-1)/2=(2k-1)(4k-1)/2$ ternas rojas, que no es entero. (a)

*Construcciones.* (i) $n\equiv2\ (4)$: el Lema 3 de jartox11 da $d_r(P)=d_a(P)=\frac{n-2}2$ para todo par. (b)
(ii) $n\equiv3\ (4)$: tomo (i) en $[n-1]$ y añado un punto $v$. $K_{n-1}$ ($n-1$ par) tiene $n-2$ emparejamientos perfectos disjuntos; pinto de rojo $\{a,b,v\}$ si $ab$ está en uno de los $\frac{n-3}2$ primeros. Un par antiguo tenía $\frac{n-3}2$ de cada color y gana una terna; un par $\{a,v\}$ tiene $\frac{n-3}2$ rojas y $\frac{n-1}2$ azules. Mínimo: $\frac{n-3}2$. (a)
(iii) $n\equiv1\ (4)$: tomo (i) en $[n+1]$ y borro un punto; cada par pierde una terna y queda con $\frac{n-1}2$ y $\frac{n-3}2$. (a)
(iv) $n\equiv0\ (4)$: tomo (ii) en $[n-1]$ (pares con $\frac{n-4}2$ y $\frac{n-2}2$) y añado $v$. $K_{n-1}$ ($n-1$ impar) se descompone en $\frac{n-2}2$ ciclos hamiltonianos (Walecki); pinto de rojo $\{a,b,v\}$ si $ab$ está en uno de los $\frac{n-4}4$ primeros. Los pares $\{a,v\}$ quedan con $\frac{n-4}2$ rojas y $\frac n2$ azules; los antiguos ganan una terna y quedan entre $\frac{n-4}2$ y $\frac n2$. Mínimo: $\frac{n-4}2$. (a)

La tabla sale del Lema A con $r_1=A/(t+1)$ y los $r$ del Teorema 2 de jartox11. Según $t\bmod4$, $\binom{t+3}3$ y $\binom{t+2}2$ son pares o impares; cuando son pares, el $r$ correspondiente vale $\frac12$ (Teorema 2, y la prueba de su Teorema 1(b) para $a(n,n-1)$) y ese escalón no aparece. $\square$

**Cotas superiores del Teorema 2.** $a_t(n,m)$ es a lo sumo el mínimo de: **B1** (a) $\lfloor\binom mt/2\rfloor$; **B2** (a) $a_t(n-1,m)$ (restringir); **B3** (b) segundo momento (Teorema 3 de jartox11, $n\ge2t$): $\sum_{|X|=m}S(X)^2=\sum_i\binom{n-2t}{m-2t+i}\sum_{|J|=i}x(J)^2$, con $x(J)^2\ge1$ si $\binom{n-i}{t-i}$ es impar; como $S(X)\equiv\binom mt\pmod2$, algún $m$-conjunto tiene $|S|\ge s$, el menor entero de esa paridad con $s^2\binom nm\ge$ la suma; **B4** (b) Lema 1 de jartox11; **B5** (b) Teorema 2 de jartox11; **B6** el Teorema 1 y la Proposición 4. Por debajo de B1 quedan solo: $a_4(n,5)$ con $n\ge9$ (Proposición 4 y B2); $a_4(10,6)=a_4(11,6)=6$ (B3: $\binom{10}3\cdot2+\binom{10}4=450>420=2\binom{10}6$, luego $|S|\ge3$); $n=12$ (B3; para $m=8$: $1+4\cdot12+6\cdot66+4\cdot220+495=1820>495$, $|S|\ge2$, $a\le34$; para $m=7$: $3576>792$, $|S|\ge3$, $a\le16$); y $a_5(n,6)=2$ (Teorema 1 con $n=8$, luego B2).

**Proposición 4.** Si todo 5-conjunto de $[9]$ tiene 2 ó 3 rojos, $S(X)=\pm1$ en los 126 5-conjuntos. Con $n=9$, $t=4$, $m=5$, la identidad de B3 solo tiene los términos $i=3,4$, de coeficiente 1:
$$126=\sum_{|X|=5}S(X)^2=\sum_{|J|=3}x(J)^2+126 .$$
Luego $x(J)=0$ para toda terna. Para un par $P$, $\sum_{J\supset P,|J|=3}x(J)=2x(P)$, así que $x(P)=0$. Pero $x(P)$ es suma de $\binom72=21$ signos, impar. Contradicción. (Equivale a que los 4-subconjuntos de $[9]$ no se parten en dos diseños 3-(9,4,3): $\lambda_2=21/2$.) El testigo con $a=1$ está en `datos/testigos.txt`, y también el de $[8]$ con 2 ó 3 rojos en cada 5-conjunto. $\square$

**Cotas inferiores del Teorema 2 (d).** Coloraciones explícitas en `datos/testigos.txt` (línea `t n m a` y los $t$-conjuntos rojos como máscaras de bits), halladas por búsqueda local, a veces invariante por un grupo cíclico.

## 5. Método y comprobaciones

1. **Búsqueda** (`codigo/ls.c`, `codigo/ols.c`). Solo produce testigos; no se usa para ninguna cota.
2. **Comprobador B** (`codigo/checkB.py`, definición literal de Formal Conjectures): para cada testigo recorre todos los $X$ con $|X|\ge m$, exige al menos uno de cada color, compara $c\binom mt\ge a\binom{|X|}t$ en enteros y comprueba que el mínimo sobre los $m$-conjuntos es exactamente $a$. Las 73 líneas: OK.
3. **Comprobador C** (`codigo/checkC.c`, escrito aparte, rango colex y enteros de 128 bits): repite la comprobación y recalcula las cotas. 72 entradas EXACT (testigo = cota) y $(4,12,8)$ con testigo 33 y cota 34.
4. **Teorema 1** (`codigo/check_t3.py`): construye (i)–(iv) tal como están escritas (la (i) con la recursión del Lema 3 de jartox11, que así queda comprobada), comprueba los emparejamientos y los ciclos de Walecki, y verifica que la construcción alcanza la fórmula para $5\le n\le29$ ($t=2,\dots,26$); para $n\le14$ reconstruye la coloración de $t$-subconjuntos y recuenta los $(t+1)$-conjuntos directamente. ALL OK. Coincide con lo hallado por búsqueda para $t=4,\dots,8$.
5. **Fuerza bruta** (`codigo/brute.c`): todas las coloraciones para $(t,n)\in\{(1,8),(2,5),(2,6),(2,7),(3,5),(3,6),(4,6),(5,7),(6,8)\}$. Las cotas son válidas en los 30 casos y exactas en 29; reproduce el informe del sitio para $n=t+2$.
6. **Contraste** (`codigo/compare_brute.py`): para $t=3$, $7\le n\le11$, las cotas dan la tabla de backlands420, salvo $a_3(11,8)$ (cota 27; su valor 26 viene de un SAT).
7. **Identidades** (`codigo/check_identity.py`): la de B3 y $\sum_{J'\supset J}x(J')=(t-|J|)x(J)$, en coloraciones aleatorias para ocho pares $(t,n)$: OK.
8. **Pasada adversarial.** Releí la definición (cláusula de positividad, $m$ sin tope, $\alpha=0$); B3 solo se aplica con $n\ge2t$; $r_m$ no decrece en ninguna fila; repasé a qué coloración (de 4-, 5- o 6-subconjuntos) corresponde cada «c».
9. Para $a_4(12,8)=34$ probé búsqueda local con 18 grupos y sin simetría: el mejor estado dejó 2 conjuntos de 8 sin equilibrar.
10. **Comprobación independiente** (Claude Opus 5.5, `codigo/comprobacion_independiente.py`, escrito aparte): releí las pruebas del Teorema 1 (cota de divisibilidad y construcciones (ii)–(iv)) y de la Proposición 4; el programa comprueba los 73 testigos contra la definición (todo $m$-conjunto con al menos $a$ de cada color: 0 fallos), que los valores del Teorema 1 en el fichero coinciden con la fórmula para $t=4,\dots,8$, y la identidad de B3 en 10 coloraciones aleatorias de cinco pares $(t,n,m)$ (`datos/comprobacion_independiente.log`).

## 6. Qué queda abierto

- $a_4(12,8)\in\{33,34\}$, es decir, si $F^{(4)}(12,\alpha)$ vale 8 ó 9 en $(\frac{33}{70},\frac{17}{35}]$.
- La fila $n=t+4$ para $t$ general (por complementación, un problema sobre 4-uniformes y ternas) y $n=12$ para $t\ge5$.
- La pregunta de fondo (orden de crecimiento, salto en $\alpha=0$ para $t=3$) queda intacta.

## 7. Reproducir

```
python3 codigo/check_t3.py                                       # Teorema 1: ALL OK
cc -O3 -o checkC codigo/checkC.c && ./checkC datos/testigos.txt  # 72 EXACT + 1 VALID
python3 codigo/checkB.py datos/testigos.txt                      # ALL OK
cc -O3 -o brute codigo/brute.c && ./brute 4 6                    # y los demás (t,n) del punto 5
python3 codigo/compare_brute.py datos/brute.txt                  # BOUNDS VALID
python3 codigo/check_identity.py                                 # IDENTITIES OK
python3 codigo/table.py datos/testigos.txt                       # tabla del Teorema 3
python3 codigo/comprobacion_independiente.py datos/testigos.txt  # comprobación independiente
```

Registros en `datos/` (check_t3.log, checkB.log, checkC.log, compare_brute.log, check_identity.log, tabla_F.txt).
