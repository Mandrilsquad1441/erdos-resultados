# Erdős #162: $F(n,\alpha)\ge 1+\big\lfloor(\lfloor\log_2 n\rfloor+1)/\gamma(\alpha)\big\rfloor$ con $\gamma(\alpha)=1-\sqrt\alpha+\sqrt{1-\alpha}$, con un lema de cadenas que es óptimo

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos162 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (una cota inferior explícita, con prueba elemental completa). **No** decide si existe $\lim F(n,\alpha)/\log n$. Da $\liminf F(n,\alpha)/\ln n\ge 1/(\gamma(\alpha)\ln 2)$ para todo $0\le\alpha<1/2$. Además prueba que el lema de cadenas en que se apoya es óptimo, así que la versión no adaptativa del método de Erdős–Szekeres (una cadena de longitud $\lfloor\log_2n\rfloor+1$) no puede dar más.

## 1. Enunciado y notación

Uso la definición de Formal Conjectures que muestra /problem/162 (la misma que la de #563): $F(n,\alpha)$ es el **menor** $k$ tal que alguna 2-coloración de las aristas de $K_n$ cumple que todo conjunto $H$ de vértices con $|H|\ge k$ contiene **más** de $\alpha\binom{|H|}{2}$ aristas de cada color. La pregunta es si $F(n,\alpha)\sim c_\alpha\log n$ para cada $0\le\alpha<1/2$ fijo. (La lectura literal «mayor $k$» está mal planteada; véase /report/162.)

Un conjunto $H$ es **$\alpha$-pobre** si algún color tiene $\le\alpha\binom{|H|}{2}$ aristas dentro de $H$. Como en /report/563, $R_\alpha(k)$ es el menor $n$ tal que toda coloración de $K_n$ tiene un conjunto $\alpha$-pobre de tamaño $k$.

Una **cadena** es $c=c_1\cdots c_t\in\{R,B\}^t$ (rojo, azul). Le asocio la coloración de $K_t$ en la que la arista $\{i<j\}$ tiene el color $c_i$. El último símbolo no colorea ninguna arista. $m_\alpha(t)$ es el mínimo, sobre las cadenas de longitud $t$, del tamaño del mayor conjunto $\alpha$-pobre. Escribo
$$\delta=\sqrt{1-\alpha}-\sqrt\alpha\in(0,1],\qquad \gamma=\gamma(\alpha)=1+\delta=1-\sqrt\alpha+\sqrt{1-\alpha}.$$

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Erdős** (1990, p. 21, según la ficha de la biblioteca de plasma-ai/erdos): afirma $c'(\alpha)\log n<F(n,\alpha)<c''(\alpha)\log n$ «por el método probabilístico» y que $c'(\alpha)\to\infty$ cuando $\alpha\to1/2$. No da pruebas ni constantes.
- **Formal Conjectures**: la variante `erdos_162.variants.bounds` (existen $c_1,c_2$) figura con prueba formal en Palomar (PALOMAR-2026-11-28-000062). No consulté qué constantes usa.
- **Informes del sitio.** /report/162 (26-07-2026): el enunciado literal está mal planteado. /report/563 (27-07-2026): el lema de promedios, $F(n,\alpha)=\min\{k:R_\alpha(k)>n\}$, la equivalencia del problema con la existencia de $\lim\log R_\alpha(k)/k$, $R_\alpha(3)$, $R_\alpha(4)$, la tabla para $n\le7$ y la cota aleatoria $F(n,\alpha)\le\frac{2}{\ln2-h(\alpha)}(\log n-\log\log n)+O(1)$.
- **Envíos sobre #563** (no hay ninguno sobre #162). je3m83 y ghq7yp (rolottr, Lean): $\log n/\log4<F(n,\alpha)$ y las cotas de ventana $F(n,\alpha)\ge2\lfloor(1-\alpha)/(1-2\alpha)\rfloor+1$, que no crecen con $n$. wp6psw: valor exacto cuando $\alpha$ está a $O(1/n^2)$ de $1/2$. uedkya, kxvz8u y bk5szu: tablas exactas para $n\le14$. El README de rolottr dice explícitamente que allí no hay «ninguna cota inferior con una dependencia general de $F$ en $\alpha$» más allá de la ventana. Ese README y la revisión de ghq7yp citan la teoría clásica de discrepancia (Erdős–Spencer 1971; Erdős–Goldberg–Pach–Spencer 1988) como asintóticamente más fuerte cuando $\alpha\to1/2$, con constantes no especificadas. No la he comprobado.
- **Ramsey**: con $R(k,k)\le3{,}8^{k+o(k)}$ (Gupta–Ndiaye–Norin–Wei, arXiv:2407.19026, citado en /report/563) sale $F(n,0)\ge(0{,}5192-o(1))\log_2n$, y por monotonía en $\alpha$ lo mismo para todo $\alpha$.
- **No encontré** ninguna cota inferior de la forma $c(\alpha)\log n$ con $c(\alpha)$ explícita y mayor que la de Ramsey, ni el lema de cadenas de abajo. Busqué en los envíos y en la base MathMining (0 filas para #162 y 6 para #563, las de arriba); en la wiki de plasma-ai/erdos (#162 y #563 abiertos y sin reclamaciones); en los repositorios de GitHub sobre «erdos 563» y «erdos 162», con lectura de sus README; en la búsqueda de código de GitHub (la única solución candidata que apareció, `neelsomani/gpt-erdos`, `data/solutions/563`, solo da la cota universal $(1/(2\ln2)+o(1))\ln n$); en arXiv y en la web («density Ramsey», «almost monochromatic», «ε-homogeneous», «quasi-clique»). Esto no es una búsqueda bibliográfica completa.

## 3. Resultados

**Teorema 1 (a), lema de cadenas.** Sean $0\le\alpha<1/2$ y $s\ge1$, $t$ enteros con $t\ge\gamma s$. Toda cadena de longitud $t$ tiene un conjunto $\alpha$-pobre de tamaño $\ge s$. En otras palabras, $m_\alpha(t)\ge\lfloor t/\gamma\rfloor$. Además el conjunto es uno de estos cuatro: los rojos, los azules, $X_1$ = los rojos más los $s-\rho$ últimos azules, o $X_2$ = los azules más los $s-\beta$ últimos rojos.

**Proposición 2 (a), optimalidad para cadenas.** Sea $a=\lfloor(1-\sqrt\alpha)t/\gamma\rfloor$. La cadena $B^aR^{t-a}$ no tiene ningún conjunto $\alpha$-pobre de tamaño $\ge t/\gamma+1/(1-\sqrt\alpha)+1$. Por tanto $m_\alpha(t)=t/\gamma+O(1)$: el teorema 1 es óptimo, y el método no adaptativo (una cadena de longitud $\lfloor\log_2n\rfloor+1$ seguida del teorema 1) no puede dar una constante mayor que $1/\gamma$. La recursión adaptativa de la observación 5 también usa cadenas y podría dar más (véase §6).

**Teorema 3 (a).** Para todo $n\ge1$ y todo $0\le\alpha<1/2$:
$$F(n,\alpha)\ \ge\ 1+\Big\lfloor\frac{\lfloor\log_2n\rfloor+1}{1-\sqrt\alpha+\sqrt{1-\alpha}}\Big\rfloor,\qquad\text{equivalentemente}\qquad R_\alpha(k)\le2^{\lceil\gamma(\alpha)k\rceil-1}.$$
En particular $\liminf_n F(n,\alpha)/\ln n\ge1/(\gamma(\alpha)\ln2)$.

| $\alpha$ | $\gamma(\alpha)$ | base $2^{\gamma}$ | constante en $\log_2n$ | en $\ln n$ | cota superior aleatoria en $\ln n$ |
|---|---|---|---|---|---|
| 0 | 2 | 4 | 0,5 | 0,721 | 2,885 |
| 0,01 | 1,8950 | 3,719 | 0,5277 | 0,761 | 3,139 |
| 1/9 | 1,6095 | 3,051 | 0,6213 | 0,896 | 5,809 |
| 1/4 | 1,3660 | 2,578 | 0,7321 | 1,056 | 15,29 |
| 0,4 | 1,1421 | 2,207 | 0,8755 | 1,263 | 99,33 |
| 0,49 | 1,0141 | 2,020 | 0,9861 | 1,423 | 9999 |

La última columna es $2/(\ln2-h(\alpha))$, de /report/563. En $\alpha=0$ el teorema 3 da $R(k,k)\le2^{2k-1}$, la forma de cadena de Erdős–Szekeres (la binomial $\binom{2k-2}{k-1}$ sale de la observación 5). Mejora $\log n/\log4$ para todo $\alpha>0$, y mejora la cota que sale de $3{,}8^k$ para $\alpha>0{,}0051$. **No** da $c'(\alpha)\to\infty$ cuando $\alpha\to1/2$: ahí la discrepancia es más fuerte asintóticamente, aunque sin constantes explícitas. Lo nuevo es una constante explícita para cada $\alpha$, válida para todo $n$, y el hecho de que es exactamente el límite del método no adaptativo de una sola cadena.

**Resultado 4 (d), valores exactos de $m_\alpha(t)$.** Lo calculé para $2\le t\le22$ y $\alpha\in\{0,\frac1{100},\frac1{16},\frac19,\frac14,\frac9{25},\frac25,\frac9{20},\frac{49}{100}\}$. En los 189 casos $\lfloor t/\gamma\rfloor\le m_\alpha(t)\le\lfloor t/\gamma\rfloor+1$ ($m=\lfloor t/\gamma\rfloor$ en 94 casos y $\lfloor t/\gamma\rfloor+1$ en 95). Para $t=22$, $m=12,12,13,14,16,18,19,20,21$ en ese orden de $\alpha$. Para $\alpha=1/4$ hay 6432 cadenas extremas con el último símbolo fijo, y una de ellas es $B^8R^{14}$, la cadena de la proposición 2.

**Observación 5 (d), refinamiento por recursión.** Defino $N(h)=1$ si $hx$ (con cualquier último símbolo $x$) tiene un conjunto $\alpha$-pobre de tamaño $\ge s$, y $N(h)=N(hR)+N(hB)$ en otro caso. La recursión de Erdős–Szekeres da $R_\alpha(s)\le N_s(\alpha):=N(\varnothing)\le2^{\lceil\gamma s\rceil-1}$. Algunos valores exactos: $N_{18}(1/4)=1\,990\,126$ (frente a $2^{24}$), $N_{21}(2/5)=2\,407\,908$ (frente a $2^{23}$), $N_{17}(1/9)=9\,962\,522$ y $N_{16}(1/16)=12\,126\,712$. Para $\alpha=0$, y para $\alpha=1/100$ con $s\le14$, reproduce $\binom{2s-2}{s-1}$. No he comparado estos números con las cotas tabuladas de $R(s,s)$, que para $s$ pequeño pueden ser mejores. Tampoco sé si el exponente de $N_s(\alpha)$ es menor que $\gamma$ (c).

## 4. Pruebas (a)

**Lema 0.** $F(n,\alpha)=1+\min_c M(c)$, donde $M(c)$ es el mayor tamaño de un conjunto $\alpha$-pobre para la coloración $c$.
*Prueba.* $k$ es admisible para $c$ si y solo si ningún $H$ con $|H|\ge k$ es $\alpha$-pobre, es decir, si $k>M(c)$. $\square$

**Lema de inmersión.** Si $n\ge2^{t-1}$, toda coloración de $K_n$ contiene vértices $v_1,\dots,v_t$ y una cadena $c$ tales que la arista $v_iv_j$ ($i<j$) tiene el color $c_i$.
*Prueba.* Sea $S_0=V$. Dado $S_{i-1}$ con $|S_{i-1}|\ge2^{t-i}$, tomo $v_i\in S_{i-1}$. Los demás vértices de $S_{i-1}$, que son al menos $2^{t-i}-1$, son vecinos rojos o azules de $v_i$. Para $i\le t-1$, elijo $c_i$ de modo que la clase $S_i$ tenga $|S_i|\ge\lceil(2^{t-i}-1)/2\rceil=2^{t-i-1}$. Al final $v_t\in S_{t-1}\neq\varnothing$, y $c_t$ es arbitrario. Para $i<j$, $v_j\in S_i$, que está contenido en la vecindad de color $c_i$ de $v_i$. $\square$

**Prueba del teorema 1.** Sean $\rho$ y $\beta$ los números de rojos y azules ($\rho+\beta=t$). Una arista $\{i<j\}$ es azul solo si $c_i$ es azul, así que si $\rho\ge s$ los rojos forman un conjunto sin aristas azules. Lo mismo pasa si $\beta\ge s$. Supongo entonces $\rho,\beta\le s-1$ y pongo $k=s-\rho$, $k'=s-\beta$. Como $t\ge s$, se tiene $1\le k\le\beta$ y $1\le k'\le\rho$, y $|X_1|=|X_2|=s$. Sea $p_B$ la posición del $k$-ésimo azul contando desde el final («cola azul»: los azules en posiciones $\ge p_B$), y $p_R$ la del $k'$-ésimo rojo desde el final. Intercambiar los colores intercambia $X_1$ y $X_2$, así que basta tratar $p_B<p_R$.

*Conteos.* Las aristas azules de $X_1$ son $\binom k2+P$, donde $P=\sum_b\#\{\text{rojos después de }b\}$ y $b$ recorre la cola azul. Las aristas rojas de $X_2$ son $\binom{k'}2+Q$, donde $Q=\sum_r\#\{\text{azules después de }r\}$ y $r$ recorre la cola roja. Sean $\mu$ el número de azules de la cola situados después de $p_R$ y $\lambda=k-\mu$. Como $p_B<p_R$, todo azul posterior a $p_R$ está en la cola, y todo rojo posterior a uno de esos azules es de la cola roja. Así: (i) $Q\le\mu k'$; (ii) cada uno de los $\mu$ azules aporta a $P+Q$ exactamente $k'$ (sus pares con los rojos de la cola), y cada uno de los otros $\lambda$ aporta a $P$ como mucho $\rho$ y nada a $Q$. Luego $P+Q\le\lambda\rho+\mu k'=k\rho-\mu(t-s)$, porque $\rho-k'=t-s$.

Pongo $\sigma^2=s(s-1)$, $A=\alpha\sigma^2$, $R_2=\rho(\rho-1)$ y $K_2=k'(k'-1)$. Supongo que ni $X_1$ ni $X_2$ son $\alpha$-pobres. Entonces $k(k-1)+2P>A$ y $K_2+2Q>A$. Sumando, y usando $k(k-1)+2k\rho=(s-\rho)(s+\rho-1)=\sigma^2-R_2$:
$$\text{(1)}\quad \sigma^2-R_2+K_2-2A-2\mu(t-s)>0,\qquad \text{(2)}\quad 2\mu k'>A-K_2\ \ \text{(por (i))}.$$

*Caso $K_2\ge A$.* Por (1) y $\mu(t-s)\ge0$, $(1-2\alpha)\sigma^2>R_2-K_2=(t-s)(\rho+k'-1)$. Pero $K_2\ge A$ da $(k'-\tfrac12)^2\ge\alpha\sigma^2+\tfrac14$, luego $k'-\tfrac12>\sqrt\alpha\,\sigma$. Además $\rho=k'+(t-s)$ y $t-s\ge\delta s\ge\delta\sigma$. Por tanto $\rho+k'-1=2k'-1+(t-s)>(\sqrt\alpha+\sqrt{1-\alpha})\sigma$, y $(t-s)(\rho+k'-1)>\delta(\sqrt\alpha+\sqrt{1-\alpha})\sigma^2=(1-2\alpha)\sigma^2$. Contradicción. Si $s=1$ entonces $\sigma=0$, y la desigualdad $0>(t-s)(\rho+k'-1)\ge0$ es imposible.

*Caso $K_2<A$.* Por (2), $\mu>(A-K_2)/(2k')$. Lo llevo a (1) (con $t-s\ge0$) y multiplico por $k'$. Con $t-s=\rho-k'$ y desarrollando queda $\Psi(k')>0$, donde
$$\Psi(x)=x\big[(1-\alpha)\sigma^2-\rho^2+\rho x\big]-\alpha\sigma^2\rho .$$
Usando $1-2\alpha+\delta^2=2\delta\sqrt{1-\alpha}$ se obtiene $\Psi(\rho-\delta\sigma)=-\delta\sigma\,(\rho-\sqrt{1-\alpha}\,\sigma)^2\le0$. Ahora bien, $k'=s-t+\rho\le\rho-\delta s\le\rho-\delta\sigma$. Sea $g(x)=x[(1-\alpha)\sigma^2-\rho^2+\rho x]$. De $g(k')>\alpha\sigma^2\rho\ge0$ y $k'>0$ sale $(1-\alpha)\sigma^2-\rho^2+\rho k'>0$, así que $g'(x)=(1-\alpha)\sigma^2-\rho^2+2\rho x>0$ para $x\ge k'$. Entonces $g$ crece en $[k',\rho-\delta\sigma]$ y $\Psi(\rho-\delta\sigma)\ge\Psi(k')>0$. Contradicción.

Por tanto $X_1$ o $X_2$ es $\alpha$-pobre. $\square$

**Prueba de la proposición 2.** Sea $X$ un conjunto con $x$ azules (todos antes que los rojos) e $y$ rojos, y sea $s=x+y$. Tiene $\binom s2-\binom y2$ aristas azules y $\binom y2$ rojas. Si las rojas son pocas y $y\ge1$: $(y-1)^2\le y(y-1)\le\alpha s(s-1)\le\alpha s^2$, luego $y\le\sqrt\alpha s+1$ y $s\le a+\sqrt\alpha s+1$, es decir, $s\le(a+1)/(1-\sqrt\alpha)\le t/\gamma+1/(1-\sqrt\alpha)$ (si $y=0$, $s\le a$). Si las azules son pocas y $y\ge1$: $(1-\alpha)(s-1)^2\le(1-\alpha)s(s-1)\le y(y-1)\le y^2$, luego $s\le y/\sqrt{1-\alpha}+1\le(t-a)/\sqrt{1-\alpha}+1$. Como $t-a<\sqrt{1-\alpha}\,t/\gamma+1$, queda $s<t/\gamma+1/\sqrt{1-\alpha}+1$ (si $y=0$, $(1-\alpha)s(s-1)\le0$ y $s\le1$). Por último, $1/\sqrt{1-\alpha}\le1/(1-\sqrt\alpha)$. $\square$

**Prueba del teorema 3.** Sea $t=\lfloor\log_2n\rfloor+1$, de modo que $n\ge2^{t-1}$. El lema de inmersión da $v_1,\dots,v_t$ y una cadena. Por el teorema 1 hay un $X\subseteq[t]$ $\alpha$-pobre con $|X|\ge\lfloor t/\gamma\rfloor$, y $\{v_i:i\in X\}$ tiene los mismos recuentos de colores. El lema 0 da la cota. Si $n\ge2^{\lceil\gamma k\rceil-1}$, entonces $t\ge\gamma k$, así que hay un conjunto pobre de tamaño $\ge k$, y por el lema de promedios de /report/563 uno de tamaño exactamente $k$. $\square$

**Observación 5.** Sea $S$ el conjunto de vértices unidos a $v_1,\dots,v_i$ con los colores $c_1,\dots,c_i$ de $h$. Por inducción, si $|S|\ge N(h)$ se llega a una cadena con éxito. Si $N(h)=1$, cualquier $v\in S$ cierra la cadena. Si no, al quitar $v$ quedan $|S|-1\ge N(hR)+N(hB)-1$ vértices repartidos entre las dos vecindades, así que una de ellas tiene al menos $N(hR)$ o $N(hB)$ vértices. La cota $N_s\le2^{\lceil\gamma s\rceil-1}$ sale del teorema 1. $\square$

## 5. Método y comprobaciones

1. **famcheck.c** comprueba la conclusión de la prueba (uno de los cuatro conjuntos sirve) en $s=\lfloor t/\gamma\rfloor$, con $s$ calculado en `long double` y tolerancia $10^{-12}$. Para **todas** las cadenas de longitud $2\le t\le26$ y 16 valores de $\alpha$ (0, 1/1000, 1/100, 1/25, 1/16, 1/9, 1/5, 1/4, 9/25, 3/10, 1/3, 2/5, 9/20, 12/25, 49/100, 499/1000), alguno de los cuatro conjuntos explícitos es $\alpha$-pobre. Son 400 ejecuciones (hasta $2^{26}$ cadenas cada una), todas con 0 fallos. Incluye los casos de igualdad $\gamma s=t$ ($\alpha=0$; y $\alpha=9/25$, $\gamma=6/5$). La pobreza se decide en enteros.
2. **gmin.c** (C) calcula $m_\alpha(t)$ exacto para $t\le22$ mediante una programación dinámica del mínimo de aristas de cada color sobre los subconjuntos de cada tamaño.
3. **brute_b.py** (Python, escrito por separado) recorre literalmente todos los subconjuntos de todas las cadenas para $t\le11$, con racionales exactos, y calcula $\lfloor t/\gamma\rfloor$ de forma exacta (elevando al cuadrado dos veces). Coincide con gmin.c en los 90 casos comunes. Comprueba $m\ge\lfloor t/\gamma\rfloor$ y la cota de la proposición 2 para $B^aR^{t-a}$: todo correcto.
4. **estree.c** (C) y **es_b.py** (Python, con prueba literal de éxito) dan los mismos $N_s(\alpha)$ para $s\le8$ y siete valores de $\alpha$ (49 comparaciones, 0 discrepancias). Con $\alpha=0$ salen los números centrales $\binom{2s-2}{s-1}$.
5. **identities.py** evalúa en 200 000 puntos aleatorios las cinco identidades algebraicas de la prueba (residuo relativo máximo $7\cdot10^{-16}$). Esto es solo un control: las identidades se verifican a mano desarrollando.
6. **Revisión adversarial independiente.** Un subagente de Claude que solo recibió este texto y el código revisó las pruebas línea a línea. Encontró una afirmación excesiva sobre «cualquier argumento con cadenas» y un paso no estricto en la proposición 2 en $\alpha=0$; ambos están corregidos aquí. Escribió además sus propios programas (`codigo/revision/`), todos con test exacto en enteros de $\gamma s\le t$: una programación dinámica distinta para $m_\alpha(t)$ ($t\le27$, 20 valores de $\alpha$; coincide en los 189 casos comunes); la comprobación de los cuatro conjuntos y de las desigualdades intermedias (i), (ii) y $P+Q\le k\rho-\mu(t-s)$ para **todo** $s$ con $\gamma s\le t$ ($t\le22$, 18 valores de $\alpha$, $1{,}15\cdot10^9$ pares); la infactibilidad del sistema entero (1)–(2) para $s\le400$; la proposición 2 hasta $t=3000$; otra implementación de $N_s(\alpha)$, que reproduce los 97 valores; y $F(n,\alpha)$ exacto desde la definición de Formal Conjectures para $n\le8$, que nunca queda por debajo de la cota del teorema 3.

## 6. Qué queda abierto

La existencia de $\lim F(n,\alpha)/\log n$, que en $\alpha=0$ es la existencia del límite de $R(k,k)^{1/k}$. Entre $1/(\gamma\ln2)$ y $2/(\ln2-h(\alpha))$ queda mucho hueco. Por la proposición 2, para mejorar $1/\gamma$ hay que usar las cadenas de forma adaptativa (observación 5) o salir de ellas. Preguntas concretas: (c) si el exponente de $N_s(\alpha)$ es estrictamente menor que $\gamma(\alpha)$; el revisor observó que las cadenas aleatorias tienen conjuntos pobres mayores (unos $0{,}780\,t$ frente a $t/\gamma=0{,}732\,t$ con $\alpha=1/4$ y $t=3000$), lo que lo hace plausible. Y una versión explícita de la cota de discrepancia cerca de $1/2$.

## 7. Reproducir

```
cc -O3 -o famcheck famcheck.c -lm && ./run_fam.sh      # ./famcheck t num den
cc -O3 -o gmin gmin.c && ./run_gmin.sh                  # ./gmin t num den
python3 brute_b.py 11
cc -O3 -o estree estree.c -lm && ./estree 1 4 18        # num den smax
python3 es_b.py 8 ; python3 identities.py
```
Salidas en `datos/`.
