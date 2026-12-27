# Erdős #712, caso finito $T(27,5,3)$: un grafo de 27 vértices que diera 644 ternas no puede tener una partición modular con a lo sumo 13 partes ni automorfismos de orden primo $\ge 11$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos712 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial. Son restricciones estructurales demostradas (a mano y con dos programas escritos de forma independiente) sobre el único caso que Bluskov, de Heer y Sidorenko dejaron abierto en su artículo de 2023. **No** se determina $T(27,5,3)$, **no** se mejora ninguna cota de $T(27,5,3)$ y **no** se dice nada sobre la densidad de Turán que pide el problema.

## 1. Contexto y crédito

El problema #712 pide $\lim_{n\to\infty}\mathrm{ex}_r(n,K_k^r)/\binom nr$ para $k>r>2$. Para $r=3$, $k=5$ y $n$ finito, $\mathrm{ex}_3(n,K_5^3)=\binom n3-T(n,5,3)$, donde $T(n,5,3)$ es el menor número de ternas de un $n$-conjunto tal que todo 5-subconjunto contiene alguna.

**[BdHS]** I. Bluskov, J. de Heer, A. Sidorenko, *Turán numbers $T(n,5,3)$ and graphs without induced 5-cycles*, J. Graph Theory 104 (2023) 451–460, arXiv:2205.13905. De ellos son: la observación de que los triángulos y antitriángulos de un grafo sin $C_5$ inducido forman un sistema de Turán $(n,5,3)$ (lemas 1 y 2 de abajo; el recuento es el clásico de Goodman); la cota $T(n,5,3)\le M(n)$ para todo $n$ impar $\ge 17$ **salvo $n=27$**; y $T(27,5,3)\le 645=M(27)+1$. Escriben que el caso $n=27$ queda sin resolver y que es demasiado grande para una búsqueda exhaustiva.

**Aviso sobre el 644.** No afirmo $T(27,5,3)\ge 644$. La cota inferior $M(n)$ de [BdHS] para $n$ impar está condicionada a la conjetura de Turán para $n$ par, y esa conjetura es falsa para $n$ grande: J. Ma y Z. Zhao, arXiv:2612.29241 (17 dic 2026), prueban $\pi(K_k^3)>1-4/(k-1)^2$ para todo $k\ge5$. Para $n=26$ sigue abierta. Además, un sistema de 644 ternas no tiene por qué venir de un grafo. Por tanto, aunque no existiera ningún grafo como los de abajo, **no** se seguiría $T(27,5,3)=645$: solo quedaría cerrada la vía de [BdHS] hacia 644.

## 2. Definiciones

«Sin $C_5$» significa sin ciclo inducido de longitud 5. Un **27-grafo** es un grafo $G$ sin $C_5$ con 27 vértices, 26 de grado 13 y uno, $v_0$, de grado 12 o 14. El complementario de un 27-grafo es un 27-grafo ($C_5$ es autocomplementario y $d\mapsto26-d$), así que para cuestiones de existencia se puede suponer $\deg v_0=12$.

Una **partición modular** es una partición $V=V_1\cup\dots\cup V_h$ en partes no vacías tal que, para $i\ne j$, o todos los vértices de $V_i$ son adyacentes a todos los de $V_j$ o ninguno lo es. Su **cociente** $A$ es el grafo sobre $\{1,\dots,h\}$ con $i\sim j$ si $V_i$ y $V_j$ están unidas. $n_i=|V_i|$.

## 3. Por qué importan los 27-grafos (conocido, [BdHS])

**Lema 1.** Si $G$ no tiene $C_5$, sus triángulos y antitriángulos forman un sistema de Turán $(n,5,3)$. *Prueba.* Un grafo de 5 vértices sin triángulo ni antitriángulo es $C_5$: cada vértice tiene exactamente dos vecinos (tres vecinos o tres no vecinos darían una terna monocromática). ∎

**Lema 2 (Goodman).** El número de ternas monocromáticas es $\binom n3-\frac12\sum_v d(v)(n-1-d(v))$. Para $n=27$ vale 644 si y solo si los grados son 13 (26 veces) y 12 o 14 (una vez); en otro caso es $\ge645$. *Prueba.* Una terna no monocromática tiene exactamente dos vértices que ven en ella una arista y una no arista. $d(26-d)\le169$, con igualdad solo si $d=13$, y vale 168 solo si $d\in\{12,14\}$. La suma de grados es par, luego no todos son 13, y el máximo de la suma es $26\cdot169+168=4562$: $2925-2281=644$. ∎

**Corolario 3.** Si existe un 27-grafo, $T(27,5,3)\le644$. La existencia está abierta.

## 4. Teorema B: no hay partición modular con $2\le h\le$ 13 partes

**Lema 4.** Sea $G$ un 27-grafo con una partición modular de $h$ partes, y $s_i=\sum_{j\sim i}n_j$, $d_i=13-s_i$. Entonces: (a) $\sum n_i=27$; (b) $A$ no tiene $C_5$; (c) si $v_0\notin V_i$: $0\le d_i\le n_i-1$ y $n_id_i$ es par; (d) si $v_0\in V_i$: o bien $n_i=1$ y $d_i=\pm1$, o bien $n_i\ge3$ impar, $d_i$ impar y $1\le d_i\le n_i-1$.
*Prueba.* (b) $A$ es isomorfo al subgrafo inducido por un transversal. Un vértice de $V_i$ tiene $s_i$ vecinos fuera de $V_i$, luego su grado dentro de $G[V_i]$ es $\deg-s_i$. Si $v_0\notin V_i$, $G[V_i]$ es $d_i$-regular: (c). Si $V_i=\{v_0\}$, $s_i\in\{12,14\}$. Si $v_0\in V_i$ y $n_i\ge2$, los demás vértices tienen grado interno $d_i$ y $v_0$ tiene $d_i\pm1$; la suma $n_id_i\pm1$ es par, así que $n_i$ y $d_i$ son impares. ∎
El lema 4 no usa ningún dato sobre existencia de grafos más pequeños.

**Lema 5 (gemelos).** Si en una partición modular con $h\ge3$ partes dos partes $i\ne j$ tienen en $A$ los mismos vecinos fuera de $\{i,j\}$, entonces $V_i\cup V_j$ es un módulo y al fundirlas queda una partición modular con $h-1\ge2$ partes. Luego basta ver que el sistema (a)–(d) no tiene solución para $h=2$ ni, para $3\le h\le H$, solución con $A$ sin gemelos (se toma $h$ mínimo).

**Lema 6 (simetría).** Reetiquetar las partes lleva soluciones a soluciones. (6a) Se puede ordenar con $n_1\ge\dots\ge n_h$ y, a igual tamaño, $s_i$ no creciente. (6b) Alternativamente, entre los etiquetados con tamaños no crecientes se toma uno que maximice lexicográficamente la sucesión de columnas $c_x=(A_{0x},\dots,A_{x-1,x})$; si $n_{x-1}=n_x$, intercambiar $x-1$ y $x$ no cambia las columnas anteriores y pone $N(x)\cap[0,x-1)$ en la columna $x-1$, de modo que $N(x-1)\cap[0,x-1)\ge_{\rm lex}N(x)\cap[0,x-1)$. Las dos reglas no se combinan.

**Cómputo.** Tres programas enumeran todas las $(n,A)$ con (a)–(d), $A$ sin gemelos ($h=2$ con gemelos): `codigo/solver/mod3_relaxed.c` (regla 6a), `codigo/solver/mod4_relaxed.c` (regla 6b) y, escrito por el revisor sin leer los anteriores, `codigo/reviewer/rv_quot.c` y `rv_quot2.c`. Soluciones para $n=27$:

| $h$ | solver 6a | solver 6b | revisor |
|---|---|---|---|
| 2–9 | 0 | 0 | 0 |
| 10 | 0 (1 875 611 861 nodos) | 0 (51 175 419) | 0 |
| 11 | 0 (68 209 854 887) | 0 (477 302 902) | 0 |
| 12 | no ejecutado | 0 (5 952 261 001) | 0 (1 376 285 940) |
| 13 | no ejecutado | 0 (117 844 915 985) | 0 (21 018 738 380) |

Para $h\ge12$ los programas del solver y del revisor usan la misma forma normal (6b), que es un lema demostrado; cada uno validó su implementación por fuerza bruta. La independencia ahí es de implementación, no de la regla de simetría.

Validación: (i) recuentos por fuerza bruta en Python de las mismas definiciones sin la condición (b), para $h=5,6$, coinciden con los de los programas en C; (ii) los recuentos sin (b) del solver y del revisor coinciden para $h=5,\dots,9$ (diez números; `datos/solver_counts_noC5.txt`); (iii) calibración: para $n=19$ y $23$ (solver) y $n=17,19,21,23,25$ (revisor) los programas encuentran soluciones con $h=9$ (el cociente $K_3\times K_3$ de [BdHS], lema 9) y ninguna con $h\le8$, como debe ser.

**Teorema B.** Ningún 27-grafo tiene una partición modular con $2\le h\le$ 13 partes. *Prueba.* Lemas 4, 5, 6 y el cómputo. ∎

**Corolario C1.** Un 27-grafo es conexo y coconexo, y no tiene ningún módulo $M$ con 15 $\le|M|\le26$ ($M$ más los vértices sueltos es una partición modular con $28-|M|$ partes).

Comentario: 27 es el único impar $\ge17$ donde falla la construcción de [BdHS], y para $n=17,\dots,25$ el menor $h$ con solución es 9. El teorema B dice que para 27 tampoco sirve ningún otro cociente con hasta 13 partes: si existe, o es primo o toda partición modular suya tiene al menos 14 partes (todo módulo no trivial tiene $\le$ 14 vértices).

## 5. Teorema C: automorfismos

Todo automorfismo $\sigma$ de un 27-grafo fija $v_0$. Sea $\sigma$ de orden primo impar $p$, con $a$ órbitas $O_1,\dots,O_a$ de tamaño $p$ fuera de $v_0$ y conjunto de puntos fijos $F\ni v_0$, $|F|=27-ap$. Supongo $\deg v_0=12$ (el complementario es un 27-grafo con los mismos automorfismos).

**Lema 7.** (i) Un vértice fijo es adyacente a toda una órbita o a nada de ella. (ii) $c_i=|N(x)\cap O_i|$ es par para $x\in O_i$ (circulante sobre $\mathbb Z_p$, $p$ impar). (iii) Para $i\ne j$, $\beta_{ij}=|N(x)\cap O_j|$ no depende de $x\in O_i$ y $\beta_{ij}=\beta_{ji}$. (iv) Si $f_i$ es el número de vértices fijos adyacentes a $O_i$, entonces $\sum_if_i\equiv a\pmod2$.
*Prueba de (iv).* $13=c_i+\sum_{j\ne i}\beta_{ij}+f_i$; sumando, $13a=\sum c_i+2\sum_{i<j}\beta_{ij}+\sum f_i$. ∎
Para $w$ fijo, $\deg w=p\,a_w+\deg_F(w)$, con $a_w$ el número de órbitas adyacentes a $w$.

**C2 ($p\ge17$).** Hay una sola órbita $O$ y $|F|\le10$. Un vértice fijo adyacente a $O$ tendría grado $\ge17$. Luego $\deg v_0\le9$. Imposible.

**C3 ($p=13$).** Dos órbitas: $\deg v_0\in\{0,13,26\}$. Una órbita $O$, $|F|=14$: $G[O]$ es $d$-regular, $S=\{w\in F:w\sim O\}$, $|S|=13-d$, $R=F\setminus S$, $t=|R|$. Los vértices de $S\setminus\{v_0\}$ no tienen vecinos fuera de $O$; un $w\in R\setminus\{v_0\}$ tiene sus 13 vecinos en $(R\setminus\{w\})\cup(\{v_0\}\cap S)$. Si $v_0\in R$: o $R=\{v_0\}$ y $\deg v_0=0$, o $t=14$, $S=\emptyset$, $d=13>12$. Si $v_0\in S$: $\deg v_0\ge13>12$. Imposible.

**Lema 8 ($p=11$; prueba a mano del revisor).** $a=2$, $|F|=5$: para $w\ne v_0$ fijo, $13=11a_w+\deg_F(w)$ con $\deg_F\le4$ da $a_w=1$; para $v_0$, $12=11a_{v_0}+\deg_F$ da $a_{v_0}=1$. Entonces $\sum f_i=5$, impar, con $a=2$: contradice (iv).
$a=1$, $|F|=16$: $G[O]$ es $d$-regular, $d$ par, $|S|=13-d$ impar entre 3 y 13. Un vértice de $S'=S\setminus\{v_0\}$ tiene exactamente 2 vecinos en $F$; uno de $R'=R\setminus\{v_0\}$ tiene 13 vecinos entre los otros 15 de $F$, o sea a lo sumo 2 no vecinos. Con $\sigma'=|S'|$, $\rho=|R'|=15-\sigma'$, contando aristas $R'$–$S'$: $\rho(\sigma'-2)\le2\sigma'$.
Si $v_0\in S$: $\sigma'\in\{2,4,\dots,12\}$ y la desigualdad falla para $\sigma'\ge4$ ($22>8$, $36>12$, $42>16$, $40>20$, $30>24$). Con $\sigma'=2$: $|R|=13$ y cada vértice de $R$ necesita un vecino en $S$, pero de $S$ salen hacia $F$ a lo sumo $1+2+2=5$ aristas.
Si $v_0\in R$: $\sigma'\in\{3,5,\dots,13\}$ y falla para $\sigma'\le11$ ($12>6$, $30>10$, $40>14$, $42>18$, $36>22$). Con $\sigma'=13$: $R=\{v_0,r_1,r_2\}$; $r_1,r_2$ necesitan $\ge11$ vecinos en $S$ y $v_0$ $\ge10$, total $32>26$. ∎

**Lema 9 ($p=7$, $a\ge2$; del revisor).** $a=3$, $|F|=6$: $13=7a_w+\deg_F(w)$ con $\deg_F\le5$ no tiene solución. $a=2$, $|F|=13$: para $w\ne v_0$, $a_w=1$ y $\deg_F(w)=6$; para $v_0$, $(a_{v_0},\deg_F)=(0,12)$ o $(1,5)$, y por (iv) $12+a_{v_0}$ es par: $a_{v_0}=0$, $v_0$ es adyacente a todo $F$ y a ninguna órbita. Sea $F_i$ el conjunto de fijos $\ne v_0$ adyacentes a $O_i$; $|F_1|+|F_2|=12$. Si $x\in O_1$, $y\in O_2$ son adyacentes y $w\in F_1$, $w'\in F_2$ no lo son, $x,w,v_0,w',y$ inducen un $C_5$. Así que: o $\beta_{12}=0$, y entonces $f_1,f_2\ge13-6=7$, suma $>12$; o $F_1=\emptyset$, y entonces $\beta_{12}=7$ y un $y\in O_2$ tiene grado $\ge7+12$; o $F_1$ y $F_2$ están completamente unidos, y $\deg_F=6\ge1+|F_2|$ da $|F_1|,|F_2|\le5$. Imposible. ∎

**Lema 10 ($p=5$, $a=5$).** $F=\{v_0,w\}$ y $\deg v_0\equiv0$ o $1\pmod5$, pero $12\equiv2$. ∎

**Cómputo C ($p=5$, $a=4$, $|F|=7$).** Incógnitas: 2 bits por órbita (diferencias $\pm1,\pm2$), 5 por par de órbitas, 1 por par (fijo, órbita), 1 por par de fijos: 87 bits. Restricciones: grados 13 y $\deg v_0=12$, sin $C_5$. `codigo/solver/sym.c` (búsqueda en profundidad con poda por grados y por $C_5$ ya decidido): 0 soluciones, búsqueda agotada, 188 861 483 nodos. El revisor lo repitió con un programa propio (`codigo/reviewer/rv_orbit.c`, otro orden de decisión y otras podas): 0 soluciones, agotada, 13 524 736 nodos, las mismas 87 incógnitas.

**Teorema C.** Si $\sigma$ es un automorfismo de orden primo $p$ de un 27-grafo, entonces $p\le7$; si $p=7$, $\sigma$ tiene una sola órbita de tamaño 7; si $p=5$, a lo sumo tres órbitas de tamaño 5. ∎

No resuelto: $p=7$ con una órbita, $p=5$ con $\le3$ órbitas, $p=3$, $p=2$ (mi búsqueda no se agotó; no afirmo nada).

## 6. Búsqueda de un 27-grafo o de 644 ternas: nada

Todo heurístico y negativo, sin valor de prueba: recocido sobre grafos con los grados correctos (mínimo 84 $C_5$ inducidos); grafos de permutación; automorfismos prescritos de orden 7, 5, 3, 2 con límite de nodos; grafos modulares casi regulares con hasta 647 ternas monocromáticas y $h\le9$ (solo aparecen con $h=9$; quitar ternas redundantes nunca baja de 645; el sistema de 645 de [BdHS] es minimal por inclusión); la plantilla de 13 clases de Ma–Zhao con $n=27$ (mejor: 650); recocido directo sobre sistemas de 644 ternas (se atasca en 29 quíntuplas sin cubrir).

**Lo nuevo es** lo siguiente, y nada más: (1) el teorema B, que un grafo de 27 vértices sin $C_5$ inducido y con grados $13^{26},12$ o $13^{26},14$ (lo único que daría 644 ternas por la vía de Bluskov, de Heer y Sidorenko) no admite ninguna partición modular con entre 2 y 13 partes, comprobado con programas independientes del solver y del revisor; y (2) el teorema C sobre sus automorfismos de orden primo (ninguno de orden $\ge11$, y restricciones para 7 y 5), con pruebas a mano salvo un caso por ordenador. No se demuestra que tal grafo no exista, no se construye ninguno, no se obtiene ninguna cota nueva de $T(27,5,3)$ (sigue siendo $\le645$, de [BdHS]) y no se avanza en la densidad de Turán. La reducción a grafos sin $C_5$ y el recuento son de [BdHS] y de Goodman; el contraejemplo a la conjetura de Turán es de Ma y Zhao. No he encontrado estas restricciones en la web, arXiv ni GitHub (comprobado el 27 dic 2026, 19:55 CET).
