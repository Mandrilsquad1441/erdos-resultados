# Erdős #388: búsqueda exhaustiva hasta producto $10^{80}$; la única igualdad entre bloques disjuntos de longitudes $\ge 4$ sigue siendo $8\cdots14=63\cdots66$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos388 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide si el número de soluciones es finito. Amplía de $10^{55}$ a $10^{80}$ la cota de la búsqueda exhaustiva pública más amplia que encontré, con un método distinto (criba modular).

## 1. Enunciado y notación

$P_k(x)=x(x+1)\cdots(x+k-1)$ es el producto de $k$ enteros consecutivos que empiezan en $x\ge1$; lo llamo bloque $[x..x+k-1]$. El problema pregunta si la ecuación
$$P_{k_1}(m_1+1)=P_{k_2}(m_2+1),\qquad k_1,k_2>3,\quad m_1,m_2\ge0,\quad m_1+k_1\le m_2$$
tiene solo un número finito de soluciones (enunciado de Formal Conjectures). La condición $m_1+k_1\le m_2$ dice que los dos bloques son disjuntos y que el primero es el de números menores. La única solución conocida es $(m_1,k_1,m_2,k_2)=(7,7,62,4)$: $8\cdot9\cdots14=63\cdot64\cdot65\cdot66=17\,297\,280$.

Abajo $x=m_1+1$, $y=m_2+1$, y siempre $k_1>k_2\ge4$ (lema 1).

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío `pe4p8w` de este sitio** (backlands420, 25-12-2026, PARTIAL; revisado después de escribir esto): es la búsqueda hasta $10^{55}$ del repositorio de backlands420 citado abajo; el árbitro la reprodujo hasta $10^{38}$. Mis igualdades coinciden con las suyas hasta $10^{55}$; lo nuevo de este envío es el tramo $(10^{55},10^{80}]$.
- **Página y análisis del sitio** (/problem/388 y /day/388-consecutive-product-equality): finitud para cada par fijo de longitudes distintas (Bilu–Tichy, Beukers–Shorey–Tijdeman, Kulkarni–Sury) y para cada razón fija $k_1/k_2$; búsqueda exacta con longitudes 4–20 y términos hasta $10^7$, y longitudes 4–100 con términos hasta $10^5$.
- **Envío by69ks** (N. F. Martini, repositorio `rolottr/erdos-388-consecutive-products`): teoremas en Lean (entre ellos $k_1>k_2$ y diez pares resueltos) y una búsqueda en C de todos los bloques con $k_1\ge5$ y producto $\le10^{36}$.
- **`backlands420/erdos-388-equal-block-products-1e55`** (GitHub, 24-12-2026; no figura entre los envíos del sitio): búsqueda completa de todos los pares de bloques de longitudes $k_1>k_2\ge4$ con producto común $\le10^{55}$, por mezcla ordenada de los productos con GMP; un segundo programa la repite hasta $10^{50}$. **Es la cota pública más alta que encontré.** Su lista de igualdades hasta $10^{55}$ (50 líneas, 1 disjunta) coincide exactamente con la mía en ese tramo.
- **Yi Yu** (Zenodo 25108161 y versiones anteriores, 10/11-12-2026): excluye las razones de longitudes $3{:}2$, $4{:}3$, $5{:}3$ y $5{:}4$ y da una cota uniforme cuando $\gcd(k_1,k_2)$ es grande; su resumen cita búsquedas con $m_2\le2\cdot10^4$, $k\le80$ y con $m_2\le10^7$, $k_2\le60$. Solo leí los resúmenes. Esas regiones están acotadas por los términos, no por el producto: para $k_2=4$ llegan a productos $\approx10^{28}$.
- **Á. Pintér** (arXiv:2612.14536 y 2612.14525, diciembre de 2026): resuelve por completo los pares de longitudes $(5,4)$ y $(7,4)$. No uso estos teoremas; mi búsqueda es independiente de ellos.
- **OEIS** A163263 (productos con varias representaciones por bloques disjuntos: 210, 720, 175560, 17297280) y A064224 (ídem sin exigir disjuntos; 13 términos, el último $\approx3{,}6\cdot10^{58}$).
- **No encontré** ninguna búsqueda exhaustiva por producto por encima de $10^{55}$. Busqué en los envíos del sitio (uno solo, by69ks), en MathMining (una fila sobre #388), en la wiki de plasma-ai/erdos (#388 abierto, sin reclamaciones), en GitHub (repositorios «erdos 388», «erdos388», «equal products consecutive integers»; código con «17297280»; repositorios recientes de rolottr, backlands420, davidbp87-droid, jartox11, Aleznox, Javilop y viftode4), en los issues de teorth/erdosproblems, en arXiv, en OEIS y en un buscador web.

## 3. Resultados

**Lo nuevo es** el tramo $10^{55}<\text{producto}\le10^{80}$ de los resultados 1 y 2: veinticinco órdenes de magnitud más que la búsqueda pública de backlands420 ($10^{55}$), comprobados con dos programas escritos por separado. También es nuevo el método: una criba modular que descarta cada candidato con aritmética de 64 bits, sin calcular los productos. Todo lo que queda por debajo de $10^{55}$ ya era público y aquí solo sirve de control. Los lemas son elementales y los incluyo para que el texto se pueda comprobar; el lema 1 ya estaba en el envío by69ks.

### Resultado 1 (d)

Sean $k_1,k_2\ge4$ y dos bloques disjuntos de enteros positivos con el mismo producto $P\le10^{80}$. Entonces los bloques son $[8..14]$ y $[63..66]$, y $P=17\,297\,280$.

La búsqueda recorre **todos** los bloques de longitud $k_1\ge5$ con producto $\le10^{80}$, sin límite de longitud: $5\le k_1\le58$ (porque $58!\le10^{80}<59!$) y, para cada $k_1$, todo $x$ con $1\le x\le X_{k_1}$, donde $X_{k}$ es el mayor $x$ con $P_k(x)\le10^{80}$. Cada bloque se compara con todas las longitudes $4\le k_2<k_1$. Son 1485 pares $(k_1,k_2)$ y $10\,021\,823\,516\,510\,127$ bloques.

| $k_1$ | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|
| $X_{k_1}$ | 9 999 999 999 999 998 | 21 544 346 900 316 | 268 269 579 524 | 9 999 999 996 | 774 263 678 | 99 999 995 |

(Los demás valores, hasta $X_{58}=1$, están en los registros de `datos/`.) La búsqueda de backlands420 llegaba a $x<10^{11}$ para $k_1=5$ y a $x<1{,}47\cdot10^9$ para $k_1=6$.

### Resultado 2 (d)

Si se permite que los bloques se solapen, las igualdades $P_{k_1}(x)=P_{k_2}(y)\le10^{80}$ con $k_1>k_2\ge4$ son exactamente 67: la disjunta del resultado 1, las 54 triviales $[1..k]=[2..k]$ con $5\le k\le58$, y estas doce:

| igualdad | producto | tras cancelar la parte común (lema 4) |
|---|---|---|
| $[1..7]=[7..10]$ y $[2..7]=[7..10]$ | 5040 | $6!=8\cdot9\cdot10$ |
| $[3..11]=[5..12]$ | 19 958 400 | $3\cdot4=12$ |
| $[5..13]=[8..15]$ | 259 459 200 | $5\cdot6\cdot7=14\cdot15$ |
| $[4..19]=[6..20]$ | $\approx2{,}03\cdot10^{16}$ | $4\cdot5=20$ |
| $[1..23]=[5..24]$ y $[2..23]=[5..24]$ | $23!$ | $4!=24$ |
| $[5..29]=[7..30]$ | $\approx3{,}68\cdot10^{29}$ | $5\cdot6=30$ |
| $[6..41]=[8..42]$ | $\approx2{,}79\cdot10^{47}$ | $6\cdot7=42$ |
| $[19..54]=[23..57]$ * | $\approx3{,}61\cdot10^{58}$ | $19\cdot20\cdot21\cdot22=55\cdot56\cdot57$ |
| $[7..55]=[9..56]$ * | $\approx1{,}76\cdot10^{70}$ | $7\cdot8=56$ |
| $[3..59]=[6..60]$ * | $\approx6{,}93\cdot10^{79}$ | $3\cdot4\cdot5=60$ |

Las tres filas con * caen en el tramo nuevo. No las presento como hallazgos: son consecuencias inmediatas de igualdades cortas conocidas (la primera es además el último término listado en OEIS A064224, y la segunda sale de la familia $n(n+1)\cdots(n^2+n-1)$ que allí comenta T. D. Noe, con $n=7$). Lo nuevo es que entre $10^{55}$ y $10^{80}$ no hay ninguna otra. En las doce, el bloque mayor que queda tras cancelar tiene longitud $\le3$.

## 4. Pruebas de los lemas

**Lema 1 (a).** Si dos bloques disjuntos, de longitudes $k_1$ (el de números menores) y $k_2$, tienen el mismo producto, entonces $k_1>k_2$.
*Prueba.* Cada factor del bloque mayor supera a cada factor del menor. Si $k_2\ge k_1$, los $k_1$ primeros factores del bloque mayor ya dan un producto estrictamente mayor que el del bloque menor, y los factores restantes son $\ge1$. $\square$

Por tanto toda solución del problema tiene $k_1>k_2\ge4$, es decir $k_1\ge5$, y su bloque largo es uno de los bloques recorridos.

**Lema 2 (a) (criterio de criba).** Sea $q$ primo y $V_q(k)=\{P_k(s)\bmod q: 0\le s<q\}$. Si $P_{k_1}(x)=P_{k_2}(y)$ con $x,y$ enteros, entonces $P_{k_1}(x\bmod q)\bmod q\in V_q(k_2)$.
*Prueba.* $P_k$ es un polinomio con coeficientes enteros, así que $P_k(u)\bmod q$ solo depende de $u\bmod q$. Reduciendo la igualdad módulo $q$: $P_{k_1}(x\bmod q)\equiv P_{k_2}(y\bmod q)\pmod q$. $\square$

Así, si para algún primo $q$ el residuo $x\bmod q$ no está en $A_q=\{r: P_{k_1}(r)\bmod q\in V_q(k_2)\}$, el bloque que empieza en $x$ no es igual a ningún bloque de longitud $k_2$. El descarte es exacto; no depende de ninguna aproximación.

**Lema 3 (a) (solo lo usa el programa B).** Para $q$ primo impar, $V_q(4)=\{z^2-1 \bmod q:\ 4z+5\text{ es un cuadrado módulo }q\}$.
*Prueba.* $y(y+1)(y+2)(y+3)=(y^2+3y)(y^2+3y+2)=z^2-1$ con $z=y^2+3y+1$, y $(2y+3)^2=4z+5$. Recíprocamente, si $4z+5\equiv w^2$, sea $y\equiv(w-3)/2\pmod q$; entonces $y^2+3y+1=((2y+3)^2-5)/4\equiv z$ y $P_4(y)\equiv z^2-1$. $\square$

**Lema 4 (a) (cancelación).** Si $x<y\le x+k_1-1<y+k_2-1$, entonces $P_{k_1}(x)=P_{k_2}(y)$ equivale a $x(x+1)\cdots(y-1)=(x+k_1)\cdots(y+k_2-1)$, una igualdad entre bloques disjuntos de longitudes $y-x$ y $y+k_2-x-k_1$.
*Prueba.* Se dividen los dos lados por el producto de la parte común $[y..x+k_1-1]$. $\square$

Con él se obtiene la tercera columna de la tabla del resultado 2. Las igualdades $[1..k]=[2..k]$ quedan fuera del lema (los dos bloques acaban en el mismo número) y solo expresan que el factor $1$ no cambia el producto.

## 5. Método y comprobaciones

**Método (programa A, `codigo/sieveA.c` y `codigo/run_A.py`).** Para cada par $(k_1,k_2)$ se toman los primos $q\ge5$ «informativos» ($A_q$ no es todo $\mathbb{Z}/q$), en orden creciente. Los primeros forman una rueda de módulo $M$ (para $(5,4)$, $M=7\cdot11\cdots41\approx10^{13}$ en el tramo final): se enumeran por el teorema chino del resto todos los residuos $r$ módulo $M$ permitidos por todos ellos. Para cada $r$, la progresión $x=r+Mt$ se criba con los primos siguientes mediante máscaras de bits periódicas (64 valores de $t$ por palabra). Se usan primos hasta que el número esperado de supervivientes por azar en todo el rango es $<10^{-4}$ (el mayor primo usado, según el par y el programa, está entre 149 y 491). Cada superviviente se comprueba con enteros exactos de Python: se calcula $P_{k_1}(x)$ y se busca $y$ por bisección.

La búsqueda se hizo en dos etapas: productos $\le10^{75}$ y $10^{75}<\text{producto}\le10^{80}$ (para cada $k_1$, los $x$ con $X^{(75)}_{k_1}<x\le X^{(80)}_{k_1}$). Para $(5,4)$ la segunda etapa son $1{,}39\cdot10^{10}$ progresiones y $1{,}23\cdot10^{13}$ valores de $t$ para cubrir $9\cdot10^{15}$ valores de $x$. En total sobrevivieron a la criba 67 valores de $x$, y los 67 son igualdades exactas (resultado 2). Tiempo de A en un núcleo: 824 s la primera etapa y 2240 s la segunda.

**Comprobaciones.**

1. **Programa B** (`codigo/sieveB.c` y `codigo/run_B.py`), escrito aparte: evalúa $P_k$ módulo $q$ por Horner a partir de los coeficientes desarrollados; para $k_2=4$ obtiene $V_q(4)$ del lema 3 y no por enumeración; construye los residuos de la rueda de forma incremental ($r'=r+Mj$) y no con la base del teorema chino; lee cada máscara periódica con un desplazamiento de bits arbitrario y calcula la fase de cada primo directamente de $r$; calcula $X_k$ con raíces enteras y busca $y$ junto a la raíz $k_2$-ésima entera. Comparte con A el principio (lema 2) y la idea de rueda más criba de bits. Recorrió el rango completo hasta $10^{80}$ en las mismas dos etapas (1205 s y 2382 s): los mismos 1485 pares, los mismos tramos de $x$ y las mismas 67 igualdades que A, con una sola disjunta.
2. **Fuerza bruta** (`codigo/brute.py`): diccionario de todos los productos de $k\ge4$ consecutivos $\le10^{24}$ (1 077 935 bloques, sin criba). Da 28 igualdades con longitudes distintas; A y B dan las mismas 28 en ese tramo.
3. **Ventanas** (`codigo/wintest.py`): en diez ventanas, entre ellas $[10^{15}-2\cdot10^6,10^{15}]$ y $[10^{16}-2\cdot10^6,10^{16}]$ para $(5,4)$ con las mismas ruedas que en producción, se criba con pocos primos para que sobrevivan cientos o miles de $x$. Los conjuntos de supervivientes de A (dos configuraciones), de B y de una evaluación directa en Python de $x\bmod q$ para cada $x$ coinciden en las diez (por ejemplo 581, 301 y 13 371 supervivientes). Esto comprueba la enumeración de residuos y las fases de las máscaras lejos del origen.
4. **Controles positivos** (`datos/controles_positivos.txt`): los pares $(3,2)$, $(4,3)$, $(5,3)$, $(6,3)$, que tienen soluciones conocidas ($5\cdot6\cdot7=14\cdot15$, $19\cdots22=55\cdot56\cdot57$, $2\cdots6=8\cdot9\cdot10$, $6!=8\cdot9\cdot10$), pasan por ambas cribas y todas esas soluciones sobreviven.
5. **Comparación con lo público**: las igualdades con producto $\le10^{55}$ coinciden con las 50 del fichero `results/e388_1e55.txt` de backlands420 (comparación automática).
6. **Cobertura** (`codigo/compara.py`): a partir de los registros, comprueba que para cada uno de los 1485 pares los tramos de $x$ de las dos etapas son contiguos y cubren exactamente $[1,X_{k_1}]$, con $X_{k_1}$ recalculado aparte, en A y en B; que cada línea `HIT` es una igualdad exacta; y que las listas de A y B son idénticas.
7. **Comprobación independiente** (Claude Opus 5.5, `codigo/comprobacion_independiente.c`, escrito aparte sin ver A ni B): criba de bits con rueda CRT y primos hasta 4000, repartida en partes, y comprobación exacta de los supervivientes con enteros de Python (`comprobacion_independiente_exacta.py`). Antes la comparé con una versión lenta y con una fuerza bruta propia en $10^{24}$, $10^{40}$ y $10^{48}$ (mismos supervivientes). Hasta $10^{80}$ recorre los 1485 pares y da exactamente las mismas 67 igualdades, con la única disjunta en 17 297 280 (`datos/comprobacion_independiente.txt`). Usa la misma idea de criba que A y B, pero no su código.

**Qué no se hizo.** No hay formalización en Lean. Los tres programas (A, B y la comprobación 7) usan la misma idea de criba; la independencia es de código, de tablas y de aritmética, no de principio. La fuerza bruta sin criba solo llega a $10^{24}$. Nadie revisó los programas a mano.

## 6. Qué queda abierto

Todo el problema: la finitud, y si $(7,7,62,4)$ es la única solución. Esta búsqueda solo dice que una segunda solución tendría producto mayor que $10^{80}$. El coste lo domina el par $(5,4)$ (crece como $N^{1/5}$); si se acepta el teorema de Pintér para $(5,4)$, el cuello de botella pasa a $k_1=6$ y la misma criba llegaría más lejos, pero no lo he hecho.

## 7. Reproducir

```
cd codigo
cc -O3 -march=native -o sieveA sieveA.c
cc -O3 -march=native -o sieveB sieveB.c
python3 -I run_A.py 75         # etapa 1 (unos 15 min)
python3 -I run_A.py 80 75      # etapa 2 (unos 40 min)
python3 -I run_B.py 75
python3 -I run_B.py 80 75      # o por partes: "80 75 5 5" y "80 75 6 99"
python3 -I compara.py 80 ../datos_A_None_75.log ../datos_A_75_80.log -- ../datos_B_None_75.log ../datos_B_75_80.log   # salida mía: datos/compara_salida.txt
python3 -I brute.py 24         # fuerza bruta hasta 10^24
python3 -I wintest.py          # ventanas (varios minutos)
cc -O3 -o m388b comprobacion_independiente.c && BIN=./m388b python3 -I comprobacion_independiente_pares.py 80 s80.txt && python3 -I comprobacion_independiente_exacta.py s80.txt   # comprobación independiente
```

Los guiones escriben sus registros en la carpeta superior; los míos están en `datos/`. Las líneas `HIT` son las igualdades; solo una lleva la marca `DISJOINT`. `run_A.py 30` termina en unos 20 s. Los registros de la etapa 1 se obtuvieron con umbrales de profundidad de rueda algo distintos de los que quedan en los guiones (2000 y 1000 en lugar de 800) y, en B, antes de añadir el parámetro opcional `FRONT` (el valor por defecto reproduce aquella versión, que se conserva como `sieveB_v1.c`); eso cambia el reparto del trabajo, no el conjunto de $x$ examinados.
