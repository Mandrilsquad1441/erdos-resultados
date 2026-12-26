# Erdős #276: todo recubrimiento finito de la sucesión de Ismailescu–Son necesita un módulo con un factor primo mayor que $10^8$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos276 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: un lema elemental nuevo (índices negativos) y un certificado computacional sobre el rango de aparición de los primos de cualquier recubrimiento. **No** decide el problema.

## 1. Enunciado y notación

El problema pregunta si existe una sucesión con $a_{n+2}=a_{n+1}+a_n$, todos sus términos compuestos, y tal que ningún entero $m>1$ tenga un factor común con todos los términos. En Formal Conjectures: $\exists a$ de Lucas, $\forall k$, $a_k$ compuesto, y $\forall m>1\ \exists k$ con $\gcd(m,a_k)=1$. La última condición equivale a que **ningún conjunto finito $P$ de primos recubra la sucesión** (cada término divisible por algún primo de $P$; tómese $P$ = los primos de $m$).

- $q=129511502555081082458723990740612592095319437933512025195406541068\,394745828231264515958532145970461367703231950382110924410768870$ (129 cifras, el de Ismailescu–Son, tal como lo reconstruye el informe del sitio), $x_0=1+q^2$, $x_1=q^2+2q$, $x_{n+2}=x_{n+1}+x_n$. Extiendo a todo $n\in\mathbb Z$ con $x_n=x_{n+2}-x_{n+1}$; son enteros.
- $F_n$, $L_n$: Fibonacci y Lucas, extendidas a $\mathbb Z$ ($F_{-m}=(-1)^{m+1}F_m$, $L_{-m}=(-1)^mL_m$). $u_k=F_k+qF_{k+1}$, $v_k=L_k+qL_{k+1}$.
- $z(p)$: rango de aparición de $p$, el menor $m\ge1$ con $p\mid F_m$. Se sabe que $p\mid F_n\iff z(p)\mid n$.
- Un entero es **$Y$-liso** si todos sus factores primos son $\le Y$.
- Para $w\ge2$ e $Y\ge2$: $S(w,Y)=\prod_{r\le Y\text{ primo}}r^{e_r}$, con $e_r$ el mayor exponente tal que $r^{e_r}\le w+1$.

## 2. Qué se sabía (búsqueda del 26-12-2026, terminada a las 21:56 CET; página del problema, MathMining y GitHub vueltos a mirar a las 22:21 CET, sin cambios)

- **Ismailescu y Son** (JIS 17 (2014), art. 14.8.2): todos los $x_n$ son compuestos. Los de índice par, por un recubrimiento con 30 primos cuyos módulos dividen a 5040; los de índice impar, porque $x_{2k+1}=u_kv_k$. Según el informe del sitio, dicen haber hallado 803 términos primos entre sí dos a dos sin primos $\le2\cdot10^6$ hasta el índice 200000, y que la ausencia de recubrimiento finito queda sin probar.
- **Informe del sitio** (/report/276): reconstruye $q$; prueba que los ceros de $x_n$ módulo $\ell$ forman una clase módulo $z(\ell)$; da 59 términos primos entre sí sin primos $\le10^7$, de donde todo recubrimiento tiene al menos 59 primos $>10^7$. Señala como lema que falta que el menor factor primo de $u_kv_k$ no esté acotado.
- **Envío jhq8yu** (Nicolás Fernando Martini, repositorio `rolottr/erdos-276-ismailescu-son-frontier`): 375 términos impares, $n\le200000$, primos entre sí y sin primos $\le10^9$; todo recubrimiento tiene al menos 375 primos $>10^9$ y producto $>10^{3375}$.
- **plasma-ai/erdos**: #276 abierto y sin reclamaciones; solo la equivalencia con factores primos mínimos no acotados.
- **GitHub** (repositorios por fecha de actualización, y código: «Ismailescu» con «smooth» y con «negative index»): solo lo anterior, una plantilla vacía y `thatnealpatel/proofs` (enunciado en Lean y el recubrimiento de Vsemirnov, módulos que dividen a 1440).
- **No encontré** ningún uso de los índices negativos, ni ninguna cota sobre los **módulos** $z(p)$ de un recubrimiento. Las cotas publicadas cuentan primos o acotan su tamaño. No excluyen, por ejemplo, un recubrimiento con todos los módulos divisores de $5040^j$: $F_{5040^j}$ tiene primos grandes de sobra.

## 3. Resultados

**Lema de transferencia (a).** Sea $P$ un conjunto finito de primos tal que cada $x_n$ con $n\ge1$ impar es divisible por algún primo de $P$. Entonces, para **todo** $n_0\in\mathbb Z$ impar, también negativo, algún $p\in P$ divide a $x_{n_0}$.

**Teorema 1 (d; el criterio que traduce el cálculo es el lema C, (a)+(b)).** Ningún factor primo de
$$x_{-61}=u_{-31}\,v_{-31},\qquad |u_{-31}|,\ |v_{-31}|\ \text{de 135 cifras},$$
tiene rango de aparición $10^8$-liso. El criterio no es vacío: para $x_{123}=u_{61}v_{61}$, que ya figura entre los 59 términos del informe del sitio (sin primos $\le10^7$), el mismo cálculo encuentra el factor primo $439\,243\,801\mid u_{61}$, de rango $43\,924\,380=2^2\cdot3\cdot5\cdot732\,073$.

**Corolario 2 (a + d).** Sea $P$ un conjunto finito de primos que recubre los términos de índice impar de la sucesión (en particular, cualquier $P$ que recubra toda la sucesión). Entonces:
1. $P$ contiene un primo $p\mid x_{-61}$ tal que $z(p)$ tiene un factor primo $r>10^8$. Por eso $p\equiv\pm1\pmod r$ y $p>2\cdot10^8$ (por tamaño, esto es más débil que los primos $>10^9$ de jhq8yu; lo nuevo es la condición sobre el rango). Con los 14 términos del resultado 3, $P$ contiene además otros 13 primos distintos cuyo rango tiene un factor primo $>10^5$.
2. $\operatorname{mcm}\{z(p):p\in P\}$ tiene un factor primo $>10^8$. Ningún recubrimiento de los términos impares tiene módulos $10^8$-lisos, sea cual sea su tamaño. Los recubrimientos que he comprobado, el de Vsemirnov (módulos que dividen a 1440) y el de Ismailescu–Son para los términos pares (a 5040), usan módulos 7-lisos.
3. En la forma de Formal Conjectures: para todo $m>1$ cuyos factores primos tengan rango $10^8$-liso (por ejemplo, todo divisor de una potencia de $F_N$ con $N$ $10^8$-liso) existe $k$ con $\gcd(m,x_k)=1$.

**Resultado 3 (a + d).** Los 14 términos de índices $-61,123,-661,719,-721,735,987,1143,1383,-1585,1799,1815,1827,1887$ son primos entre sí dos a dos y ninguno tiene un factor primo de rango $10^5$-liso. Así, por el lema de transferencia y el lema C, todo recubrimiento de los términos impares contiene 14 primos distintos cuyos rangos tienen un factor primo $>10^5$. Por número de primos esto es más débil que los 375 primos $>10^9$ del envío jhq8yu; lo distinto es que habla de los rangos.

**Lo nuevo es** (i) el lema de transferencia: un recubrimiento de la parte $n\ge1$ recubre también los índices negativos, lo que dobla los términos utilizables de cada tamaño y añade alguno pequeño como $x_{-1}=2q-1$, de 129 cifras; $x_{-61}$, de 269 cifras, es el término impar más pequeño, de cualquier signo, sin primos $\le10^6$. Es el análogo, para esta recurrencia, de un argumento habitual con números de Sierpiński ($k2^{-m}+1\equiv0\iff k+2^m\equiv0$), pero no lo encontré aplicado a #276; (ii) un criterio tipo $p+1$ de Williams, $\gcd(F_{S(w,Y)},w)=1$, que acota la lisura del rango de **todos** los factores primos de $w$ sin factorizar $w$; (iii) el teorema 1, el corolario 2 y el resultado 3, que salen de juntarlos; el teorema 1 lo comprueban con $Y=10^8$ dos programas en C escritos por separado, y un tercero en Python con $Y=10^7$. Lo ya público son la sucesión, su composición, la periodicidad módulo $z(\ell)$ en los índices $n\ge0$ y las cotas sobre el número y el tamaño de los primos (59, 375, 803 términos).

## 4. Pruebas

**Lema A (a).** $x_{2k+1}=u_kv_k$ para todo $k\in\mathbb Z$. *Prueba.* $x_n=x_0F_{n-1}+x_1F_n$ en todo $\mathbb Z$, porque ambos lados cumplen la recurrencia y coinciden en $n=0,1$. Como funciones de $k$, $x_{2k+1}$ y $u_kv_k$ son combinaciones de $\varphi^{2k},\psi^{2k},(\varphi\psi)^k=(-1)^k$, y cumplen la recurrencia de polinomio $(t^2-3t+1)(t+1)$. Para $k\ge0$ la identidad es la de Ismailescu–Son, y una recurrencia de orden 3 invertible la propaga a $k<0$. Comprobado además con enteros exactos para $-200\le k<200$. $\square$

**Lema B (a).** Sea $p$ primo y $z=z(p)$. Para todo $n\in\mathbb Z$, $x_{n+z}\equiv F_{z+1}x_n\pmod p$ con $p\nmid F_{z+1}$. Por tanto $p\mid x_n$ depende solo de $n\bmod z$, y por inducción $x_{n+jz}\equiv F_{z+1}^{\,j}x_n$ para todo $j\ge0$. *Prueba.* Con $M=\begin{pmatrix}0&1\\1&1\end{pmatrix}$, $(x_{n+1},x_{n+2})^T=M(x_n,x_{n+1})^T$ en todo $\mathbb Z$ ($\det M=-1$), y $M^z=\begin{pmatrix}F_{z-1}&F_z\\F_z&F_{z+1}\end{pmatrix}\equiv F_{z+1}I$, pues $F_z\equiv0$ y $F_{z-1}=F_{z+1}-F_z$. Además $\gcd(F_z,F_{z+1})=1$. $\square$

**Prueba del lema de transferencia (a).** Sea $\Lambda=\operatorname{mcm}\{z(p):p\in P\}$ y $n=n_0+2j\Lambda$ con $j$ grande: $n\ge1$ es impar, así que algún $p\in P$ divide a $x_n$. Como $z(p)\mid n-n_0$, el lema B da $p\mid x_{n_0}$. $\square$

**Lema C (a + b).** Si un primo $p\mid w$ tiene $z(p)$ $Y$-liso, entonces $p\mid\gcd(F_{S(w,Y)},w)$. *Prueba.* (b) Lucas (1878): $z(p)\mid p-\left(\frac5p\right)$ si $p\ne2,5$; además $z(2)=3$ y $z(5)=5$. Así $z(p)\le p+1\le w+1$. (a) Si $r^a$ es la potencia exacta de $r$ en $z(p)$, entonces $r\le Y$ y $r^a\le w+1$, luego $a\le e_r$. Por tanto $z(p)\mid S$ y $p\mid F_S$. $\square$

**Prueba del corolario 2.** Por el lema de transferencia con $n_0=-61$, algún $p\in P$ divide a $u_{-31}$ o a $v_{-31}$. Por el lema C y el certificado ($\gcd=1$ para $Y=10^8$), $z(p)$ tiene un factor primo $r>10^8$. Como $r\mid z(p)\mid p\mp1$ y $p$, $r$ son impares, $p\ge2r-1>2\cdot10^8$. El punto 3 es el contrarrecíproco con $P=$ los primos de $m$. $\square$

## 5. Método y comprobaciones

Tres programas para la cantidad $\gcd(F_S,w)$:

- **A** (Python, literal): recorre los primos $r\le Y$, calcula $r^{e_r}$ exactamente con enteros, y multiplica el índice del par $(F_m,F_{m+1})\bmod w$ por $r^{e_r}$ con las fórmulas de duplicación y suma. Devuelve $\gcd(F_S,w)$.
- **B** (C, 64 bits, Montgomery CIOS): cadena de Lucas $V_n(3,1)=L_{2n}$ con $V_{mr}=V_r(V_m,1)$ (escalera de Montgomery), por cada primo $r\le Y$ repetido $e_r$ veces (exponente por logaritmos con un bit de margen). Devuelve $\gcd(V_S^2-4,w)$. Como $V_S^2-4=5F_{2S}^2$ y $F_S\mid F_{2S}$, $\gcd=1$ implica $\gcd(F_S,w)=1$.
- **C** (C, escrito por separado de B): pares $(F_m,F_{m+1})$ como A, pero con reducción de Montgomery por separado (producto completo y luego reducción) y criba propia. Devuelve $F_S\bmod w$.

Un exponente mayor que $e_r$ solo agranda $S$ a un múltiplo, y la conclusión sigue valiendo.

Comprobaciones:
1. Lema A con enteros exactos para $-200\le k<200$.
2. **Control positivo**: $x_{-1}=2q-1$ es divisible por $379$, con $z(379)=378=2\cdot3^3\cdot7$. A, B y C dan $\gcd=379$ para $Y=7,100,1000$ y $\gcd=1$ para $Y=3,5$.
3. **Controles sembrados**: en 6 pruebas, $w=|u_{-31}|$ multiplicado por 4 primos aleatorios en $[10^5,10^7]$, dos con rango 1000-liso y dos no, con rangos calculados aparte. A, B y C devuelven exactamente el producto de los dos primos de rango liso (6/6).
4. A y C dan el mismo valor de $F_S\bmod w$ en 52 casos aleatorios (módulos de 100 a 1100 bits, $Y\le50$).
5. **$Y=10^8$**, $x_{-61}$: B y C dan $\gcd=1$ en los dos factores (5 761 455 primos, $\log_2S\approx2{,}5\cdot10^9$). B tardó 332 s y 319 s; C, 938 s y 925 s. A da $\gcd=1$ en los dos factores con $Y=10^7$ (572 s y 566 s).
6. $x_{123}$: B da $\gcd=439\,243\,801$ para $u_{61}$ con $Y=10^8$ (394 s). Es primo, y su rango, calculado aparte factorizando $p-1$, es $2^2\cdot3\cdot5\cdot732\,073$. Con $Y=10^5$, A, B y C dan $\gcd=1$, como debe ser, pues $732\,073>10^5$.
7. **Resultado 3**: los 28 factores de los 14 términos dan $\gcd=1$ con $Y=10^5$ en A, B y C (de 1 s a 22 s por factor en B y C, hasta unos 90 s en A). Los 91 $\gcd$ de pares de términos son 1, y $\gcd(u_k,v_k)=1$ en los 14.
8. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A, B ni C ni leyó su código; `codigo/comprobacion_independiente/c276.py`, salida en `datos/salida_comprobacion_independiente.txt`). Usa otro certificado: con $V_n=V_n(3,1)=L_{2n}$ y $S$ par, $V_S-2=5F_S^2$, así que $\gcd(V_S-2,w)=1$ implica que ningún primo de $w$ divide a $F_S$. Da $\gcd=1$ para $u_{-31}$ y $v_{-31}$ con $Y=10^6$ y con $Y=10^7$, y para los 14 términos del resultado 3 con $Y=10^5$, que además salen primos entre sí dos a dos. Reproduce el control positivo ($379\mid x_{-1}$ aparece con $Y=7$ y no con $Y=5$), que $439\,243\,801\mid u_{61}$ con rango $2^2\cdot3\cdot5\cdot732\,073$, y el lema A para $-40\le k<40$. No repite $Y=10^8$: esa cota descansa en B y C.
9. Preselección (solo orienta, no se usa en ninguna prueba): entre los impares $|n|\le2001$, 25 términos no tienen primos $\le10^6$. Los otros 11 de esos 25 tienen algún factor de rango $10^5$-liso; por ejemplo, $5797481\mid v_{-983}$.

## 6. Qué queda abierto

El problema. Con estos lemas, para que la sucesión de Ismailescu–Son lo resuelva bastaría que, para todo $Y$, algún término de índice impar (de cualquier signo) no tuviera factores primos de rango $Y$-liso. El cálculo lo da para un $Y$ concreto; no veo cómo darlo para todo $Y$. Tampoco hay una salida barata por los índices negativos. Un término $x_{2k+1}=\pm1$ resolvería el problema por el lema de transferencia, pero (a) para $q\notin\{-1,0,1,2\}$ no existe: si $u_k=\pm1$ y $v_k=\pm1$, como $v_k=u_{k-1}+u_{k+1}=2u_{k-1}+u_k$, sale $u_{k-1}\in\{0,\pm1\}$. Entonces $u$ es $\pm$ una traslación de $F$, y $(u_{-1},u_0)=(1,q)$ es un par consecutivo de $\pm F$, lo que obliga a $q\in\{-1,0,1,2\}$. Tampoco vale cualquier término pequeño: $x_{-1}=2q-1$ tiene el factor $379$, de rango $378$.

## 7. Reproducir

```
cc -O3 -o lucasv lucasv.c -lm && cc -O3 -o fibpair64 fibpair64.c -lm
python3 identidad.py                             # 1
python3 controles.py                             # 2 y 3
python3 acuerdo_AC.py                            # 4
python3 terminos_rango.py 100000000 B -61 123    # 5 y 6 (B, unos 6 min por factor)
python3 terminos_rango.py 100000000 C -61        # 5 (C, unos 16 min por factor)
python3 terminos_rango.py 10000000 A -61         # 5 (A)
for P in A B C; do python3 terminos_rango.py 100000 $P -61 123 -661 719 -721 735 987 1143 1383 -1585 1799 1815 1827 1887; done   # 7
python3 coprimos.py                              # 7
python3 preseleccion.py 2001 1000000             # 9 (necesita numpy)
python3 comprobacion_independiente/c276.py control; python3 comprobacion_independiente/c276.py x61 10000000; python3 comprobacion_independiente/c276.py terms 100000   # 8
```

`codigo/` tiene los programas; `datos/` tiene sus salidas.
