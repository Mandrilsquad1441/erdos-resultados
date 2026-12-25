# Erdős #382: infinitos intervalos de anchura 2, sin hipótesis, a partir de la ecuación de Pell $x^2-2y^2=\pm1$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos382 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, con una prueba elemental y una tabla calculada. **No** responde a ninguna de las dos preguntas de #382 (si $v-u=v^{o(1)}$ y si $v-u$ puede ser arbitrariamente grande): la anchura que alcanza es 2 (y 3 en diez casos calculados), muy por debajo de la anchura 20 ya pública. Lo que aporta es una familia infinita explícita de anchura 2 cuya infinitud se demuestra sin suponer nada sobre primos.

## 1. Enunciado y notación

Sea $P^+(m)$ el mayor factor primo de $m$ ($P^+(1)=1$). Un intervalo $[u,v]$ es *malo* si $q=P^+\big(\prod_{u\le m\le v}m\big)$ cumple $q^2\mid\prod_{u\le m\le v}m$; es la condición `LargestPrimeRepeated u v` de Formal Conjectures. Su anchura es $v-u$.

Números de Pell: $P_0=0$, $P_1=1$, $P_{n+1}=2P_n+P_{n-1}$; y $x_n=P_n+P_{n-1}$, de modo que $(1+\sqrt2)^n=x_n+P_n\sqrt2$. Escribo $s=(-1)^n$, $G(n)=P^+(P_{2n})$ y

- $T_n=[x_n^2-1,\;x_n^2+1]$ (tres enteros, anchura 2);
- $I_n=T_n\cup\{x_n^2-2s\}$ (cuatro enteros, anchura 3): $[x_n^2-2,x_n^2+1]$ si $n$ es par, $[x_n^2-1,x_n^2+2]$ si $n$ es impar.

Digo que $n$ es un *récord* si $G(n)>G(m)$ para todo $1\le m<n$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Anchuras grandes**: OEIS A388850 (menores comienzos, exactos hasta anchura 15, Leandre Jack) y el comentario de Roberto Cababie (05-12-2026) con cotas hasta anchura 20, $[p^2-20,p^2]$ con $p=3\,752\,843\,851$. El repositorio `rolottr/erdos-382-prime-rich-intervals` da un certificado Lean de ese intervalo (filas t2r92k y n8ubc2 de este sitio, VERIFIED). Gupta (FC PR #8241) y Palomar: anchura 17.
- **Familias**: el mismo repositorio de rolottr demuestra en Lean que $[p^2-1,p^2]$ es malo para todo primo $p\ge3$ (anchura 1, familia infinita) y una familia cuadrática de anchura 2, $[p^2-1,p^2+1]$ **cuando $p=4s^2+2s+1$ es primo** (testigos $(48,50)$ y $(1848,1850)$). Que haya infinitos primos de esa forma es un caso abierto de la conjetura de Bunyakovsky, así que esa familia no prueba que haya infinitos intervalos de anchura 2.
- **T. Tao, «Products of consecutive integers with unusual anatomy» (arXiv:2603.27990)**: observa que $\{p^2-1,p^2\}$ es malo para $p$ primo impar; recuerda la observación de Mahler de que las soluciones de $x^2-8y^2=1$ dan pares $\{x^2-1,x^2\}$ de números potentes consecutivos; y dice de forma expresa que no avanza en la conjetura de Erdős–Graham de que hay intervalos malos arbitrariamente largos. No encontré ahí ninguna familia infinita de intervalos malos de longitud 3.
- **No encontré** la familia $T_n$ ni una prueba incondicional de que haya infinitos intervalos malos de anchura $\ge2$. Busqué en: las páginas /problem/382 y /report/382 y las tres filas de este sitio; la wiki de plasma-ai/erdos (E0382: abierto, sin reclamación); el fichero 382.lean de Formal Conjectures; los README de los cuatro repositorios de GitHub que salen al buscar «erdos 382» (rolottr, mnn31, PalomarArchive, vibemathing); los issues de teorth/erdosproblems; el texto completo del artículo de Tao; y OEIS con los comienzos 48, 1680, 57120, 332928 (sin resultados). No busqué en MathSciNet ni en la bibliografía anterior a 1980 más allá de lo que citan esas fuentes; es posible que el argumento, que es corto, figure en algún sitio que no vi.

**Lo nuevo es** el teorema A (hay infinitos $n$ con $T_n$ malo, sin ninguna hipótesis: cada récord $n$ de $G$ da que $T_n$ o $T_{n+1}$ es malo), el criterio exacto de la proposición 1, y la tabla de los 15 intervalos $T_n$ y los 10 intervalos $I_n$ malos con $n\le30$ (hasta $4\cdot10^{21}$). Ya eran públicos: la familia de anchura 1, la familia cuadrática condicional de anchura 2 de rolottr, los testigos $(48,50)$ y todas las anchuras de 4 a 20. Las identidades de Pell que uso son clásicas.

## 3. Resultados

**Proposición 1 (a).** Para $n\ge2$, $\prod_{m\in T_n}m=P_{2n}^2\,P_{n-1}P_{n+1}$. Por tanto, si $G(n)>\max\big(P^+(P_{n-1}),P^+(P_{n+1})\big)$, entonces $T_n$ es malo y su mayor primo es $G(n)$. En caso contrario, $T_n$ es malo solo si el mayor primo $q$ de $P_{n-1}P_{n+1}$ cumple $q^2\mid P_{n-1}$ o $q^2\mid P_{n+1}$.

**Teorema A (a).** Si $n\ge2$ es un récord, entonces $T_n$ es malo o $T_{n+1}$ es malo. Como $G$ no está acotada, hay infinitos récords y, por tanto, **infinitos intervalos malos de anchura 2**. No se usa ninguna conjetura.

**Proposición 2 (a).** Para $n\ge2$, $\prod_{m\in I_n}m=x_n^2P_n^2\,P_{2n-2}P_{2n+2}$. Si $G(n)>\max(G(n-1),G(n+1))$, entonces $I_n$ es malo (anchura 3). En consecuencia, hay infinitos $n$ con $I_n$ malo **salvo que** $G$ sea estrictamente creciente a partir de algún punto; no sé demostrar que no lo es (c), aunque en la tabla $G(n+1)<G(n)$ ocurre 13 veces para $2\le n\le29$.

**Resultado 3 (d): tabla para $2\le n\le30$.** $T_n$ es malo exactamente para $n\in\{3,5,7,8,9,11,13,16,17,19,21,23,25,27,29\}$, e $I_n$ exactamente para $n\in\{5,8,11,13,16,19,21,23,25,29\}$. En los 29 casos la decisión coincide con el criterio de las proposiciones 1 y 2 (no aparece el caso excepcional $q^2\mid P_{n\pm1}$). Los récords con $n\le30$ son $2,3,4,5,7,8,11,13,16,19,25,28,29$.

| $n$ | $x_n$ | $T_n=[x_n^2-1,\,x_n^2+1]$ | mayor primo de $T_n$ | ¿$I_n$ malo? |
|---|---|---|---|---|
| 3 | 7 | [48, 50] | 7 | no |
| 5 | 41 | [1680, 1682] | 41 | sí: [1680, 1683] |
| 7 | 239 | [57120, 57122] | 239 | no |
| 8 | 577 | [332928, 332930] | 577 | sí: [332927, 332930] |
| 9 | 1393 | [1940448, 1940450] | 199 | no |
| 11 | 8119 | [65918160, 65918162] | 5741 | sí |
| 13 | 47321 | [2239277040, 2239277042] | 33461 | sí |
| 16 | 665857 | [443365544448, 443365544450] | 665857 | sí |
| 17 | 1607521 | [2584123765440, 2584123765442] | 15607 | no |
| 19 | 9369319 | [87784138523760, 87784138523762] | 9369319 | sí |
| 21 | 54608393 | [2982076586042448, 2982076586042450] | 45697 | sí |
| 23 | 318281039 | [101302819786919520, 101302819786919522] | 6771937 | sí |
| 25 | 1855077841 | [3441313796169221280, 3441313796169221282] | 45245801 | sí |
| 27 | 10812186007 | [116903366249966604048, 116903366249966604050] | 7761799 | no |
| 29 | 63018038201 | [3971273138702695316400, 3971273138702695316402] | 63018038201 | sí |

El mayor es $I_{29}=[p^2-1,\,p^2+2]$ con $p=x_{29}=63\,018\,038\,201$ primo: $p^2+1=2P_{29}^2$ con $P_{29}=44\,560\,482\,149$ primo, $p^2-1=2P_{28}P_{30}$ y $p^2+2=x_{28}x_{30}$, todos $p$-lisos. El caso $n=28$ ilustra la segunda rama del teorema A: $28$ es récord ($G(28)=1\,535\,466\,241$), $T_{28}$ no es malo porque $P_{29}$ es un primo mayor, y $T_{29}$ sí lo es.

**Resultado 4 (d): contexto.** Por búsqueda exhaustiva con la definición, hay 740 intervalos malos de tres enteros consecutivos y 166 de cuatro con primer elemento $u<2\cdot10^7$; el primero de cuatro es $[1680,1683]=I_5$. Los intervalos malos de anchura 2 son, pues, frecuentes; lo que da la familia de Pell es una prueba de que no se acaban.

## 4. Pruebas (a)

Identidades clásicas, para $n\ge1$ y $s=(-1)^n$ (todas por inducción; el programa 1 las comprueba para $n\le2000$): (i) $x_n^2-2P_n^2=s$; (ii) $P_{n+1}P_{n-1}-P_n^2=s$; (iii) $x_{n+1}x_{n-1}-x_n^2=-2s$; (iv) $P_{2n}=2P_nx_n$; (v) $\gcd(P_a,P_b)=P_{\gcd(a,b)}$ (divisibilidad fuerte de la sucesión de Lucas $U_n(2,-1)$), en particular $P_a\mid P_b$ si $a\mid b$.

*Proposición 1.* Por (i), $x_n^2-s=2P_n^2$. Por (i) y (ii), $x_n^2+s=2(P_n^2+s)=2P_{n-1}P_{n+1}$. Luego $(x_n^2-1)x_n^2(x_n^2+1)=4x_n^2P_n^2P_{n-1}P_{n+1}=P_{2n}^2P_{n-1}P_{n+1}$ por (iv). Si $G(n)$ supera a los primos de $P_{n-1}P_{n+1}$, es el mayor primo del producto y aparece con exponente $\ge2$. Si no, el mayor primo $q$ del producto es el de $P_{n-1}P_{n+1}$ y no divide a $P_{2n}$ (si $q$ dividiera a $P_{2n}$ sería $q\le G(n)$; y la igualdad $q=G(n)$ es imposible porque $\gcd(P_{n\pm1},P_{2n})=P_{\gcd(n\pm1,2n)}\in\{P_1,P_2\}=\{1,2\}$ y $q$ es impar para $n\ge2$). Como $\gcd(P_{n-1},P_{n+1})\in\{1,2\}$, $q$ divide a uno solo de los dos, y el exponente de $q$ en el producto es $\ge2$ solo si $q^2$ divide a ese factor. $\square$

*$G$ no está acotada.* Para primos distintos $\ell,\ell'$, $\gcd(P_\ell,P_{\ell'})=P_1=1$ y $P_\ell>1$ es impar, así que los $P_\ell$ tienen factores primos distintos dos a dos; y $P_\ell\mid P_{2\ell}$, luego $G(\ell)\ge P^+(P_\ell)\to\infty$. $\square$

*Teorema A.* Sea $n\ge2$ un récord. Como $P_{n-1}\mid P_{2(n-1)}$, $P^+(P_{n-1})\le G(n-1)<G(n)$.

- Si $n$ es impar, $P_{n+1}=P_{2k}$ con $k=(n+1)/2<n$, así que $P^+(P_{n+1})=G(k)<G(n)$, y $T_n$ es malo por la proposición 1.
- Si $n$ es par y $P^+(P_{n+1})<G(n)$, $T_n$ es malo por la proposición 1.
- Si $n$ es par y $P^+(P_{n+1})>G(n)$ (la igualdad es imposible: $\gcd(P_{n+1},P_{2n})=P_1=1$), entonces $G(n+1)\ge P^+(P_{n+1})>G(n)\ge P^+(P_n)$, porque $P_{n+1}\mid P_{2n+2}$ y $P_n\mid P_{2n}$. Además $P_{n+2}=P_{2k}$ con $k=(n+2)/2\le n$, luego $P^+(P_{n+2})=G(k)\le G(n)<G(n+1)$. La proposición 1 aplicada a $n+1$ da que $T_{n+1}$ es malo.

Hay infinitos récords porque $G$ no está acotada. Dos récords distintos pueden dar el mismo intervalo solo si son consecutivos, así que salen infinitos intervalos distintos. $\square$

*Proposición 2.* Por (iii), $x_n^2-2s=x_{n-1}x_{n+1}$. Multiplicando por el producto de $T_n$: $4x_n^2P_n^2\,(P_{n-1}x_{n-1})(P_{n+1}x_{n+1})=x_n^2P_n^2P_{2n-2}P_{2n+2}$ por (iv). Para $n\ge2$, $G(n)$ es impar y divide a $x_nP_n$, luego aparece con exponente $\ge2$ en $x_n^2P_n^2$; los primos de $P_{2n\pm2}$ son $\le G(n\pm1)$. Así, si $G(n)>\max(G(n-1),G(n+1))$, el mayor primo del producto es $G(n)$ e $I_n$ es malo. Para la consecuencia: si $n$ es récord y $G(n+1)<G(n)$, $I_n$ es malo; si eso solo pasa un número finito de veces, a partir de un récord $n_0$ todo récord $n$ cumple $G(n+1)>G(n)$, con lo que $n+1$ también es récord y $G$ es estrictamente creciente desde $n_0$. (La igualdad $G(n)=G(n+1)$ no se da para $n\ge2$: $\gcd(P_{2n},P_{2n+2})=P_2=2$.) $\square$

## 5. Método y comprobaciones

Dos programas escritos por separado, en Python, sin bibliotecas de teoría de números, y una comprobación independiente (punto 5).

1. **`pell382.py`** (usa la estructura de Pell): comprueba (i)–(iv) y las dos fórmulas de producto para $n\le2000$ y (v) para $a,b\le200$; factoriza $P_m$ para $m\le62$ (división por primos pequeños, rho de Pollard–Brent y Miller–Rabin con las bases primas $\le41$, determinista por debajo de $3{,}3\cdot10^{24}$; todos los números tratados son menores); recompone cada factorización; decide si $T_n$ e $I_n$ son malos contando el exponente del mayor primo en las fórmulas de producto; y comprueba el teorema A en cada récord $n<30$.
2. **`check382.py`** (no usa ninguna identidad de Pell): genera $(x,y)\mapsto(x+2y,x+y)$, factoriza directamente cada uno de los enteros de $T_n$ e $I_n$ (división hasta $2\cdot10^5$, rho de Floyd y su propio Miller–Rabin) y aplica la definición. **Coincide con el programa 1 en los 29 valores de $n$**, tanto en la decisión como en el mayor primo.
3. **Búsqueda exhaustiva** (mismo `check382.py`): criba del mayor factor primo hasta $2\cdot10^7$ y lista de todos los intervalos malos de 3 y de 4 enteros consecutivos. Los $T_n$ e $I_n$ con $n\le10$ (los que caben) aparecen en la lista exactamente cuando los programas dicen que son malos; en particular $T_2,T_4,T_6,T_{10}$ no están.
4. Controles a mano: $48\cdot49\cdot50=2^5\cdot3\cdot5^2\cdot7^2$; $1680\cdot1681\cdot1682\cdot1683=2^5\cdot3^3\cdot5\cdot7\cdot11\cdot17\cdot29^2\cdot41^2$; $T_2=[8,10]$ no es malo ($720=2^4\cdot3^2\cdot5$).
5. **Comprobación independiente** (Claude Opus 5.5, escrita aparte): releí las pruebas de la proposición 1 y del teorema A paso a paso; `codigo/comprobacion_independiente.py` (factorización propia por Pollard–Brent y Miller–Rabin, sin identidades de Pell) decide con la definición qué $T_n$ e $I_n$ son malos para $2\le n\le30$, y `codigo/comprobacion_independiente_criba.c` (criba del mayor factor primo, en C) cuenta los intervalos malos con $u<2\cdot10^7$. Resultados idénticos: las mismas dos listas de $n$, 740 intervalos malos de 3 enteros, 166 de 4 y el primero de 4 en $[1680,1683]$ (`datos/comprobacion_independiente.log`).

Tiempo total: unos 5 segundos en un hilo. No se comprobó nada en Lean.

## 6. Qué queda abierto

- Las dos preguntas de #382. Esta familia no pasa de anchura 3.
- Si $I_n$ es malo para infinitos $n$: equivale, por la proposición 2 y salvo el caso excepcional, a que $G(n)=P^+(P_{2n})$ tenga infinitos máximos locales, cosa que no sé probar (c).
- Si el caso excepcional de la proposición 1 ($q^2\mid P_{n\pm1}$ con $q$ el mayor primo) ocurre alguna vez; $P_7=13^2$ no lo produce.
- Una cota inferior del número de $n\le N$ con $T_n$ malo. En la tabla son 15 de 29.

## 7. Reproducir

```
cd datos
python3 ../codigo/pell382.py 30  > pell382_N30.log      # escribe pell382_N30.json
python3 ../codigo/check382.py 20000000 30 pell382_N30.json > check382.log   # necesita numpy
python3 ../codigo/comprobacion_independiente.py ; cc -O2 -o criba ../codigo/comprobacion_independiente_criba.c && ./criba 20000000
```

`datos/pell382_N30.json` contiene, para cada $n$, $x_n$, los intervalos, los mayores primos y las factorizaciones de $P_m$ ($m\le62$); `datos/exhaustive_L20000000.json`, las listas completas de intervalos malos de 3 y 4 enteros con $u<2\cdot10^7$.
