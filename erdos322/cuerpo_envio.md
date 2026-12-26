# Erdős #322 ($k=4$): censo exacto de las representaciones como suma de cuatro bicuadrados positivos hasta $10^{13}$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos322 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide ninguna de las dos preguntas (el orden de crecimiento, y si $1_A^{(4)}(n)>n^c$ para infinitos $n$). Amplía el censo exacto publicado para $k=4$ de $10^{11}$ (envío v4aysq de thealex9817) a $10^{13}$, con dos programas independientes que coinciden.

## 1. Enunciado y notación

Para $k\ge3$, $A$ es el conjunto de las potencias $k$-ésimas y $1_A^{(k)}(n)$ cuenta las representaciones de $n$ como suma de $k$ potencias $k$-ésimas. Erdős pregunta por su orden de crecimiento y si existe $c>0$ con $1_A^{(k)}(n)>n^c$ para infinitos $n$. Aquí $k=4$ y sigo la formalización de Formal Conjectures (enteros positivos, representaciones ordenadas):

- $r(n)=\#\{(x_1,x_2,x_3,x_4)\in\mathbb Z_{>0}^4:\ x_1^4+x_2^4+x_3^4+x_4^4=n\}$, que es $1_A^{(4)}(n)$;
- $u(n)=\#\{(a,b,c,d):\ 1\le a\le b\le c\le d,\ a^4+b^4+c^4+d^4=n\}$ (representaciones no ordenadas).

Siempre $u(n)\le r(n)\le 24\,u(n)$. Escribo $M_u(X)=\max_{n\le X}u(n)$, $M_r(X)=\max_{n\le X}r(n)$ y $f(m)=\min\{n:\ u(n)=m\}$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío `zbiwts` de este sitio** (D. Balsa, 24-12-2026, VERIFIED el 25-12-2026; revisado después de escribir esto): es el censo hasta $10^{10}$ del repositorio de Balsa citado abajo. Mis valores coinciden en ese tramo.
- **Envío `v4aysq` de este sitio** (thealex9817, PARTIAL, revisado el 26-12-2026; lo vi a las 23:55 CET, después de escribir esto): censo exacto hasta $10^{11}$, con 2 830 709 150 cuádruplas, 2 445 622 285 sumas distintas, máximo $u=18$ solo en $n=75\,916\,436\,274$ ($r=432$), y primeras apariciones de 16 y 17 en $11\,726\,851\,059$ y $86\,353\,064\,658$. **Mi fila de $10^{11}$ coincide exactamente con la suya**, así que la confirma de forma independiente; pero todo lo que se refiere a $n\le10^{11}$ es suyo y lo nuevo de este envío empieza por encima de $10^{11}$.
- **Este sitio:** un solo envío sobre #322 (qb4529, F. L. Villarreal Villón, PARTIAL), sobre ternas polinómicas para $k=3$; el informe /report/322 está marcado SKIPPED. MathMining solo tiene esa fila.
- **Resultados teóricos:** para $k=3$, Mahler (1936) da $\gg n^{1/12}$ representaciones para infinitos $n$; para todo $k\ge3$, Erdős y Chowla dan $1_A^{(k)}(n)>\exp(c_k\log n/\log\log n)$ para infinitos $n$. Para $k\ge4$ las dos preguntas siguen abiertas (wiki de plasma-ai/erdos, E0322).
- **David Balsa**, repositorio `davidbp87-droid/erdos-322-r4-census-1e10` (24-12-2026): censo exacto de $u$ y $r$ para $n\le10^{10}$, con totales, histograma de $u$, $f(m)$ para $m\le15$ (ningún $n\le10^{10}$ con $u(n)=14$), $M_u(10^{10})=15$, $M_r(10^{10})=360$ en $n=9\,237\,977\,154$ y la lista de todos los $n\le10^{10}$ con $u(n)\ge8$. Lo reproduzco entero (comprobación 2).
- **OEIS** (D. Consiglio Jr., 2021; b-files de Consiglio y de S. A. Irvine): A344189, A344193, A344242, A344353, A344357, A344921, A344923, A344925, A344927, A344929 («exactamente $m$ maneras», $m=1,\dots,10$) y A344904, A344922, A344924, A344926, A344928 («$m$ o más»). Sus primeros términos son $f(1),\dots,f(10)$. El b-file de A344928 da los 2061 enteros $n\le62\,449\,563\,138$ con $u(n)\ge10$; recalculando $u$ sobre ellos se obtendrían $f(14)$, $f(16)$ y $M_u$, $M_r$ hasta esa cota, aunque esos valores no aparecen escritos. A374696 trata la variante con bases distintas.
- **Cotas superiores sin arbitrar:** Balsa cita una nota de Kuosa (diciembre de 2026, sin arbitrar) que afirma $r_k(n)\ll_{k,\varepsilon}n^{\varepsilon}$ para $k\ge4$ con $k+1$ primo, lo que incluye $k=4$. El repositorio `flost21/erdos-322-review` (15-12-2026) es un borrador generado con IA sobre cuatro bicuadrados y desigualdades de Vojta truncadas, abierto a revisión, sin tablas. No he leído ni comprobado ninguno de los dos.
- **No encontré**, aparte de v4aysq, ningún censo de $u$ o $r$ por encima de $10^{10}$; ninguno por encima de $10^{11}$, ni ningún valor de $f(m)$ con $m\ge19$, ni $M_u$ o $M_r$ por encima de $10^{11}$. Busqué en los envíos de este sitio, en MathMining, en la wiki de plasma-ai/erdos, en los issues de teorth/erdosproblems (#123 y #169 solo enlazan A025456 y A025418, que son de $k=3$), en GitHub (repositorios «erdos 322», las cuentas rolottr, backlands420, davidbp87-droid, jartox11, Aleznox, Javilop y viftode4, y búsqueda de código con los valores nuevos), en OEIS (por nombre y por valores), en arXiv y en la web.

**Lo nuevo es** el censo exacto de $u(n)$ y $r(n)$ para $10^{11}<n\le10^{13}$: los máximos $M_u$ y $M_r$ en $10^{12}$ y $10^{13}$ (resultado 1); los primeros valores $f(m)$ para $m=19,\dots,25$ (resultado 2); los récords de $r(n)$ a partir de $n=268\,197\,661\,683$ (resultado 3); el histograma de $u$ entre $10^{11}$ y $10^{13}$ (resultado 4); y la observación de que la mayoría de las representaciones de los $n$ con muchas representaciones salen de la identidad de Candido: el 82 % en los $n\le10^{13}$ con $u(n)\ge20$, frente a menos del 0,4 % de todas las cuádruplas (observación 5). **Ya era público:** todo lo que se refiere a $n\le10^{10}$ (Balsa) y a $n\le10^{11}$ (thealex9817, v4aysq: totales, máximo, histograma, $f(17)$ y $f(18)$), y $f(1),\dots,f(10)$ (OEIS). $f(14)=12\,135\,621\,603$, $f(16)=11\,726\,851\,059$ y el récord $r=384$ no los vi escritos en ningún sitio, pero se deducen del b-file de A344928; no los cuento como nuevos. La identidad de Candido es clásica.

## 3. Resultados

### Resultado 1 (d): totales y máximos por década

| $X$ | $\sum_{n\le X}u(n)$ | $\sum_{n\le X}r(n)$ | $\#\{n\le X: u(n)>0\}$ | $M_u(X)$, en $n=$ | $M_r(X)$, en $n=$ |
|---|---|---|---|---|---|
| $10^{10}$ (Balsa) | 284 502 727 | 6 698 777 949 | 245 812 188 | 15, 5 645 172 978 | 360, 9 237 977 154 |
| $10^{11}$ (coincide con v4aysq) | 2 830 709 150 | 67 210 007 619 | 2 445 622 285 | 18, 75 916 436 274 | 432, 75 916 436 274 |
| $10^{12}$ | 28 226 341 202 | 673 344 225 463 | 24 398 414 075 | 23, 857 035 074 819 | 540, 857 035 074 819 |
| $10^{13}$ | 281 816 190 444 | 6 740 599 336 021 | 243 739 702 548 | 25, 3 574 238 899 539 | 600, 3 574 238 899 539 |

En $10^{11}$, $10^{12}$ y $10^{13}$ el máximo de $u$ y el de $r$ se alcanzan en un solo $n$. En particular, para todo $n\le10^{13}$ se cumple $r(n)\le600$ y $u(n)\le25$, con igualdad solo en $n=3\,574\,238\,899\,539$. Las dos primeras columnas son simples recuentos de puntos y solo sirven de control (comprobación 5).

### Resultado 2 (d): primer $n$ con exactamente $m$ representaciones no ordenadas

| $m$ | $f(m)$ | | $m$ | $f(m)$ |
|---|---|---|---|---|
| 11 | 677 125 218 (Balsa) | | 19 | 268 197 661 683 |
| 12 | 1 701 067 683 (Balsa) | | 20 | 283 015 363 554 |
| 13 | 803 898 018 (Balsa) | | 21 | 303 510 225 123 |
| 14 | 12 135 621 603 (deducible) | | 22 | 676 952 965 458 |
| 15 | 5 645 172 978 (Balsa) | | 23 | 857 035 074 819 |
| 16 | 11 726 851 059 (deducible) | | 24 | 5 187 268 152 738 |
| 17 | 86 353 064 658 (v4aysq) | | 25 | 3 574 238 899 539 |
| 18 | 75 916 436 274 (v4aysq) | | $\ge26$ | ninguno $\le10^{13}$ |

$f$ no es creciente: $f(13)<f(12)$, $f(15)<f(14)$, $f(18)<f(17)$ y $f(25)<f(24)$.

### Resultado 3 (d): récords de $r(n)$ por encima de $10^{10}$

Los $n$ con $r(n)>r(n')$ para todo $n'<n$, por encima del máximo de Balsa ($r(9\,237\,977\,154)=360$):

11 726 851 059 ($r=384$, deducible), 75 916 436 274 (432, v4aysq), **268 197 661 683 (456)**, **283 015 363 554 (480)**, **303 510 225 123 (504)**, **676 952 965 458 (528)**, **857 035 074 819 (540)**, **1 930 159 141 218 (552)**, **3 574 238 899 539 (600)**.

La lista completa de los 31 récords desde $n=4$ está en `datos/tablas.txt`.

### Resultado 4 (d): histograma de $u$ para $n\le10^{13}$

$\#\{n\le10^{13}: u(n)=m\}$ para $m=1,\dots,25$: 211 140 828 478; 28 008 174 913; 3 873 289 599; 590 820 828; 97 907 194; 20 409 668; 4 580 150; 2 343 110; 865 588; 268 570; 77 018; 82 542; 35 676; 11 942; 3 742; 1 947; 910; 365; 159; 75; 37; 23; 10; 3; 1.

Hay más $n$ con $u(n)=12$ que con $u(n)=11$: el histograma no es decreciente. Los histogramas en $10^{11}$ y $10^{12}$ están en `datos/A_1e13.txt`.

### Observación 5 (a) y (d): la identidad de Candido explica los récords

**Lema 3 (a).** $x^4+y^4+(x+y)^4=2(x^2+xy+y^2)^2$. Por tanto, si $T(s)=\#\{(x,y): 1\le x\le y,\ x^2+xy+y^2=s\}$, para todo $w\ge1$ se cumple $u(2s^2+w^4)\ge T(s)$.

En los números récord la mayoría de las representaciones son de esta forma (d): $3\,574\,238\,899\,539=2\cdot969\,367^2+1141^4=2\cdot1\,319\,227^2+553^4=2\cdot1\,327\,753^2+469^4$, y estas tres descomposiciones dan 6, 12 y 6 de sus 25 representaciones; solo $(253,277,1058,1233)$ no es de la forma $\{x,y,x+y,w\}$. Los tres valores de $s$ son $7^2\cdot73\cdot271$, $7^2\cdot13\cdot19\cdot109$ y $7^5\cdot79$, productos de primos $\equiv1\pmod 3$, que son los que tienen muchas representaciones por $x^2+xy+y^2$. En $f(18),\dots,f(25)$ y en el récord $1\,930\,159\,141\,218$, la proporción de representaciones de esta forma es 9/18, 15/19, 15/20, 18/21, 12/22, 21/23, 21/24 y 24/25, y 20/23 respectivamente (`datos/candido.txt`). En los 149 $n\le10^{13}$ con $u(n)\ge20$ son de esta forma 2560 de sus 3110 representaciones (82 %), y al menos la mitad en 144 de los 149 (`datos/candido_big20.txt`). En cambio, entre todas las cuádruplas con suma $\le10^{13}$ hay como mucho 1 049 760 660 de esta forma, el 0,37 % de 281 816 190 444 (`candido_base.py`).

(c) Por la fórmula clásica del número de representaciones por la forma $x^2+xy+y^2$, $T(s)$ puede ser del orden de $\exp(c\log s/\log\log s)$. El lema 3 da así otra vía hacia la cota conocida de Erdős y Chowla para $k=4$, **no** una mejora: nada aquí produce $n^c$.

### Observación 6 (c): el crecimiento observado

$\log M_r(X)/\log X$ vale 0,2556, 0,2396, 0,2277 y 0,2137 en $X=10^{10},\dots,10^{13}$, y $\log M_r(X)\cdot\log\log X/\log X$ vale 0,802, 0,774, 0,756 y 0,726. Las dos series bajan despacio. Con estos cuatro valores no se puede distinguir entre $n^{o(1)}$ y $n^c$ con $c$ pequeño; no saco ninguna conclusión.

## 4. Pruebas de los lemas (a)

**Lema 1 (división canónica).** Sean $P$ la lista de pares $\{x,y\}$ con $1\le x\le y$ y $s(P)=x^4+y^4$. (i) Cada cuádrupla $a\le b\le c\le d$ se obtiene exactamente de un par no ordenado $\{P,Q\}$ con $\max P\le\min Q$, a saber $P=\{a,b\}$, $Q=\{c,d\}$. (ii) También se obtiene exactamente de un $\{P,Q\}$ en el que uno de los dos pares contiene un mínimo y un máximo de las cuatro bases: $\{a,d\}$ y $\{b,c\}$.
*Prueba.* Una división es una partición del multiconjunto $\{a,b,c,d\}$ en dos pares. (i) Si $\max P\le\min Q$, todo elemento de $P$ es $\le$ todo elemento de $Q$, así que $P$ son los dos menores: $P=\{a,b\}$ y $Q=\{c,d\}$ como multiconjuntos. (ii) Si uno de los pares contiene un mínimo y un máximo, ese par es $\{a,d\}$ y el otro es $\{b,c\}$. En los dos casos la partición queda determinada. En los programas cada partición $\{P,Q\}$ aparece una sola vez: como $(i,j)$ con $i<j$ en la lista ordenada si $P\ne Q$, y como $(i,i)$ si $P=Q$. $\square$

**Lema 2.** El número de órdenes de $(a,b,c,d)$ es $24/\prod_v m_v!$, con $m_v$ la multiplicidad de cada valor, es decir 24, 12, 6, 4 o 1. Así $r(n)=\sum 24/\prod m_v!$ sobre las cuádruplas no ordenadas. Además $r(n)=\sum_{(P,Q)} w(P)w(Q)$ sobre los pares ordenados $(P,Q)$ con $s(P)+s(Q)=n$, con $w(\{x,y\})=2$ si $x\ne y$ y $1$ si $x=y$, porque cada $(x_1,x_2,x_3,x_4)$ se parte de forma única en $(x_1,x_2)$ y $(x_3,x_4)$. $\square$

**Lema 3.** $(x+y)^4=x^4+4x^3y+6x^2y^2+4xy^3+y^4$, así que $x^4+y^4+(x+y)^4=2(x^4+2x^3y+3x^2y^2+2xy^3+y^4)=2(x^2+xy+y^2)^2$. Para $s$ y $w$ fijos, pares distintos $x\le y$ dan ternas $\{x,y,x+y\}$ distintas, luego cuádruplas $\{x,y,x+y,w\}$ distintas. $\square$

## 5. Método y comprobaciones

- **A** (`census4a.c`): lista ordenada de las sumas $x^4+y^4$, $x\le y$ (1 465 691 pares para $10^{13}$). Recorre $n$ en ventanas de $2^{27}$ y, para cada par $P$, un puntero monótono da los $Q$ con $s(Q)\ge s(P)$ y $s(P)+s(Q)$ en la ventana. Guarda solo las divisiones canónicas del lema 1 (i), con su número de órdenes (lema 2). Cuenta con claves de 32 bits agrupadas por bloques de $2^{16}$ en una tabla pequeña. 3 038 s de CPU hasta $10^{13}$.
- **B** (`census4b.c`, escrito por separado): división canónica del lema 1 (ii), órdenes calculados con las rachas de la cuádrupla ordenada, claves de 64 bits y ordenación radix por desplazamiento. Con la opción `allhits` guarda **todas** las divisiones y calcula $r$ con los pesos $w(P)w(Q)$ del lema 2, sin usar la división canónica. Con `big=T` lista todos los $n$ con $u(n)\ge T$. 3 827 s de CPU hasta $10^{13}$.
- **C** (`totals4c.c`): $\sum_{n\le X}u(n)$ y $\sum_{n\le X}r(n)$ por bucles directos sobre las tres primeras bases, sin sumas de pares.
- **Fuerza bruta** (`brute.py`): recorre literalmente todas las 4-uplas ordenadas.
- **Verificador** (`verify_n.py`, Python, enteros exactos): para un $n$ dado lista todas sus representaciones y calcula $u(n)$ y $r(n)$.

Comprobaciones:
1. Para todo $n\le10^8$, la fuerza bruta, A y B (en los dos modos) dan exactamente los mismos pares $(u(n),r(n))$ (2 534 796 líneas idénticas; SHA-256 del fichero `7b7a17e6…860a`).
2. A y B reproducen todo el censo de Balsa hasta $10^{10}$: totales, número de $n$ representados, histograma de $u$, $f(m)$ para $m\le15$ y $M_r=360$.
3. La lista de B de los $n\le62\,449\,563\,138$ con $u(n)\ge6$ coincide término a término con los b-files de A344904 y A344921–A344929 en sus rangos (por ejemplo, los 2061 términos de A344928 y los 1446 de A344929).
4. A y B dan exactamente lo mismo hasta $10^{13}$: en cada $10^j$ ($j=1,\dots,13$), $\sum u$, $\sum r$, el número de $n$ representados y el histograma completo de $u$; y para $n\le10^{13}$, la primera aparición de cada valor de $u$ y de $r$ y el histograma completo de $r$ (`tables.py`: «ALL AGREE»).
5. C da los mismos $\sum u$ y $\sum r$ que A y B en cada $10^j$, $j\le13$.
6. B en modo `allhits` (con $r$ calculado sin la división canónica) coincide con A hasta $10^{11}$: totales, histogramas de $u$ y de $r$, y primeras apariciones de todos los valores de $u$ y de $r$.
7. El verificador recalcula $u(n)$ y $r(n)$ para los 36 números que son algún $f(m)$ ($m\le25$) o algún récord de $r$, y para los 149 $n\le10^{13}$ con $u(n)\ge20$ que lista B (`datos/verify_big20.txt`). Todos coinciden; el verificador comprueba además cada representación que lista. `candido.py` comprueba con enteros exactos cada descomposición $n=2s^2+w^4$ de la observación 5.
8. **Comprobación independiente** (Claude Opus 5.5, `codigo/comprobacion_independiente.c`, escrito aparte y **sin regla canónica**). Calcula por convolución $V(n)$, el número de pares no ordenados de pares $\{x,y\}$ con suma $n$, que cuenta cada representación tantas veces como formas tiene de partirse en dos pares (3, 2, 2, 1 y 1 para los tipos $abcd$, $xxyz$, $xxyy$, $xxxy$, $xxxx$). Con los recuentos dispersos $F(n)=\#\{(x,\{y,z\}):2x^4+y^4+z^4=n\}$, $A_2(n)=\#\{x<y:2x^4+2y^4=n\}$, $A_1(n)=\#\{x\ne y:3x^4+y^4=n\}$ y $A_0(n)=[n=4x^4]$ obtiene $3u=V+F-A_2+A_1+A_0$, el número de representaciones de cada tipo y $r=24u_{abcd}+12u_{xxyz}+6A_2+4A_1+A_0$. En cada $n$ comprueba que $3$ divide a $V+F-A_2+A_1+A_0$ y que ningún tipo sale negativo, y en cada ventana que ningún contador se desborda. Coincide con la fuerza bruta literal para todo $n\le3\cdot10^6$ y, hasta $10^{13}$ (843 532 577 645 pares de pares), con A y B en los 45 controles: $\sum u$, $\sum r$, número de $n$ representados, histograma de $u$ y máximos en cada $10^j$; histograma de $r$; primera aparición de cada valor de $u$ y de $r$; récords de $u$ y de $r$; y la lista de los 149 $n$ con $u(n)\ge20$, con sus $u$ y $r$. Registro en `datos/comprobacion_independiente.txt`.

## 6. Qué queda abierto

Las dos preguntas de #322 para $k\ge4$. Este envío solo da datos exactos hasta $10^{13}$ para $k=4$ y una explicación (la identidad de Candido) de dónde vienen los números con muchas representaciones. Una búsqueda dirigida de números $2s^2+w^4$ con $s$ muy compuesto, y varios $w$ a la vez, daría cotas inferiores de $M_u(X)$ mucho más allá de $10^{13}$; no la he hecho.

## 7. Reproducir

```
cc -O3 -march=native -o census4a census4a.c && ./census4a 10000000000000 > A_1e13.txt
cc -O3 -march=native -o census4b census4b.c && ./census4b 10000000000000 big=20 > B_1e13.txt
./census4b 100000000000 allhits > Ball_1e11.txt
./census4b 62449563138 big=6 > B_big6.txt && python3 compare_oeis.py B_big6.txt <carpeta de b-files>
cc -O3 -o totals4c totals4c.c && ./totals4c 13 > C_1e13.txt
python3 brute.py 100000000 bf.txt ; ./census4a 100000000 a.txt   (y comparar tras ordenar)
python3 tables.py A_1e13.txt B_1e13.txt C_1e13.txt
cc -O3 -o ci comprobacion_independiente.c && ./ci 10000000000000 0 10000000000001 ci.txt   # comprobación 8 (puede repartirse en rangos)
python3 verify_n.py 3574238899539 857035074819 ...   (y la lista BIG de B_1e13.txt)
python3 candido.py verify_big20.txt ; python3 candido_base.py 10000000000000
```
