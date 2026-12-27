# Erdős #902: ningún torneo con $S_4$ y a lo sumo 66 vértices tiene un automorfismo formado por dos ciclos iguales, con o sin un punto fijo

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos902 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** mejora $52\le f(4)\le67$. Descarta una familia de candidatos a $f(4)<67$ que nadie había descartado, la de los torneos «bicirculantes», y muestra que dentro de esa familia el orden mínimo con $S_4$ es exactamente 67, el de $P_{67}$.

## 1. Enunciado y notación

Un torneo $T$ tiene la propiedad $S_k$ si para cada conjunto $X$ de $k$ vértices hay un vértice fuera de $X$ que vence a todos los de $X$ (un *dominador* de $X$). $f(k)$ es el menor orden de un torneo con $S_k$. Se sabe que $f(1)=3$, $f(2)=7$ y $f(3)=19$. El primer caso abierto es $f(4)$.

Sea $m$ impar. Un **conjunto de torneo** de $\mathbb Z_m$ es un $A\subset\mathbb Z_m\setminus\{0\}$ que contiene exactamente uno de $s$ y $-s$ para cada $s\ne0$. Dados dos conjuntos de torneo $A,B$ y un $C\subseteq\mathbb Z_m$ cualquiera, $T(A,B,C)$ es el torneo con vértices $(i,0)$ y $(i,1)$, $i\in\mathbb Z_m$, y arcos:

- $(i,0)\to(j,0)$ si $j-i\in A$, y $(i,1)\to(j,1)$ si $j-i\in B$;
- $(i,0)\to(j,1)$ si $j-i\in C$, y $(j,1)\to(i,0)$ en otro caso.

$T^\infty(A,B,C)$ es $T(A,B,C)$ más un vértice $\infty$, con $\infty\to(i,0)$ y $(i,1)\to\infty$ para todo $i$. En los dos casos, $\sigma:(i,\varepsilon)\mapsto(i+1,\varepsilon)$, con $\sigma(\infty)=\infty$, es un automorfismo de tipo de ciclos $(m,m)$ o $(m,m,1)$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envío 74dage de Federico Pronesti** (25-12-2026, VERIFIED; lo vi después de escribir esto): torneos de mayoría con $S_4$ y pocos votantes (5 votantes con 380 candidatos, 7 con 196, 9 con 144; con 15 votantes, el torneo de Paley de 67 vértices). No trata automorfismos ni órdenes menores que 67, así que no toca el teorema 1.
- **Cotas.**
  - $f(4)\ge52$: envío de Mukunda en este sitio (verificado el 25-11-2026, /day/902-mukunda-schutte-f4-at-least-52-refereed).
  - Antes ya se sabía $f(4)\ge48$: Reid, McRae, Hedetniemi y Hedetniemi, Australas. J. Combin. 29 (2004), corolario 7.
  - $f(4)\le67$ por el torneo de Paley $P_{67}$ (Graham y Spencer, 1971).
- **Circulantes.**
  - Reid et al. (2004, p. 166) citan una comprobación por ordenador de D. Fisher (comunicación privada, 1996): el menor torneo rotacional con número de dominación 5, es decir con $S_4$, es $P_{67}$.
  - jaredwilder/erdos902 (2026) excluyó los circulantes de orden impar 33 a 45 y los torneos de Cayley de los dos grupos de orden 49.
- **Cayley.** arhancanli/quantavane-erdos-results (noviembre de 2026, sección 3) comprobó que ningún torneo de Cayley de orden menor que 67 tiene $S_4$. Recorrió los 16 grupos de orden impar entre 47 y 65.
- **Otros envíos sobre #902 en este sitio:** Mukunda (cotas inferiores), DiazMerino (obstrucción local), Jugosky ($\liminf$ y cotas de $f(6),\dots,f(12)$) y ToskElCalcetin (versión con multiplicidades). Ninguno busca torneos con un automorfismo prescrito.
- **No encontré** ninguna búsqueda de $S_4$ en torneos con un automorfismo de dos órbitas grandes. Esto incluye los de orden par, que nunca son de Cayley, y los de orden impar con un punto fijo.
  - Sitio: la página del problema, el informe y los cuatro envíos.
  - plasma-ai/erdos: la wiki (E0902).
  - GitHub, repositorios: los ocho que salen con «erdos 902» (Vittal-Mukunda, jaredwilder ×2, Svyable, arhancanli, yooeonwoo, vibemathing y uno de PalomarArchive sin relación).
  - GitHub, código: «bicirculant tournament S_4», sin resultados y sin errores 429.
  - Además: OEIS A362137, arXiv:2604.08790 (Jeffries) y la web.

- **Envíos posteriores** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): 2fjndm (Jugosky, 25-12-2026) prueba que todo torneo de 53 vértices con $S_4$ tiene grado de entrada mínimo $\ge24$, y cita que Castro Puertas (Hexagon 2612.06504v1, 23-12-2026, sin arbitrar) informa de $f(4)\ge53$; z9wfbp (Tony Montero Canete, 26-12-2026) prueba $\liminf f(n)/(n2^n)\ge0{,}7723$ (y su repositorio mocca95/erdos-902-variance sigue con cotas asintóticas); yoyo123-lang/erdos-902-few-voters (25-12-2026) da torneos de mayoría con $S_4$ para pocos votantes, sin cambiar las cotas de $f(4)$. Ninguno trata automorfismos de tipo $(m,m)$ o $(m,m,1)$.

## 3. Resultados

**Teorema 1 (d), con las reducciones (a) del apartado 4.** Sea $T$ un torneo con $S_4$ y $n\le66$ vértices. Ningún automorfismo de $T$ tiene tipo de ciclos $(n/2,n/2)$ ni $((n-1)/2,(n-1)/2,1)$. Por los lemas 1 y 2, esto equivale a lo siguiente:

- ningún $T(A,B,C)$ con $m\le33$, es decir con a lo sumo 66 vértices, tiene $S_4$;
- ningún $T^\infty(A,B,C)$ con $m\le31$, es decir con a lo sumo 63 vértices, tiene $S_4$.

Como $m$ es impar (lema 1), entre 52 y 66 los únicos órdenes posibles en esta familia son $n=54,58,62,66$ (dos ciclos) y $n=55,59,63$ (dos ciclos y un punto fijo). Los demás órdenes no admiten automorfismos de estos tipos.

**En esta familia el 67 es óptimo, (a) y (d).** En $P_{67}$, la multiplicación $x\mapsto4x$ fija el 0 y tiene dos ciclos de longitud 33, los restos cuadráticos y los no restos. Como $0\to$ restos y no restos $\to0$, $P_{67}\cong T^\infty(A,B,C)$ con $m=33$. Los dos programas lo encuentran (comprobación 2).

| $m$ | $n$ | forma | representantes de $C$ | pasan filtro 1 | pasan filtro 2 | pruebas completas (A / B) | con $S_4$ |
|---|---|---|---|---|---|---|---|
| 27 | 54 | $T$ | 277 534 | 77 953 | 0 | 0 / 0 | 0 |
| 29 | 58 | $T$ | 662 370 | 212 014 | 0 | 0 / 0 | 0 |
| 31 | 62 | $T$ | 2 311 470 | 800 618 | 2 | 12 / 12 | 0 |
| 33 | 66 | $T$ | 13 045 108 | 4 884 201 | 4 | 6 / 6 | 0 |
| 27 | 55 | $T^\infty$ | 277 534 | 114 371 | 27 | 0 / 0 | 0 |
| 29 | 59 | $T^\infty$ | 662 370 | 317 341 | 710 | 0 / 0 | 0 |
| 31 | 63 | $T^\infty$ | 2 311 470 | 1 163 441 | 9 363 | 0 / 0 | 0 |

Los filtros (lema 5) son estos. En $T$, el filtro 1 usa los 4-conjuntos de la órbita 0 y el 2 los de la órbita 1. En $T^\infty$, el filtro 1 usa los conjuntos $\{\infty\}\cup\{3$ vértices de la órbita $0\}$; el 2 usa los de la órbita 1 y los $\{\infty\}\cup\{3$ de la órbita $1\}$. En $T^\infty$, los dos programas aplican además un filtro exacto sobre $A$ con los conjuntos mixtos que contienen a $(0,0)$, escrito por separado en cada uno. A lo hace con tablas de bits sobre todos los $A$ a la vez; B construye la lista de conjuntos mixtos sin dominador en la órbita 1 y prueba cada $A$ contra ella. Los dos descartan todos los $A$ en cada uno de los 61, 5 093 y 246 691 pares $(B,C)$ que quedan con $m=27$, 29 y 31. En la columna de pruebas completas, B cuenta los $(A,B,C)$ que no descarta ningún filtro; con $m=31$ su lista descarta los $246\,691\cdot2^{15}=8\,083\,570\,688$ candidatos. Para $m=27$ y 29 también ejecuté B sin este filtro: probó uno a uno los 499 712 y 83 443 712 candidatos con el test literal, sin encontrar ninguno con $S_4$. Los dos programas coinciden en las columnas de representantes y de filtros, y los dos recorrieron también todos los $m$ impares de 3 a 25 en las dos formas, sin ningún caso con $S_4$, como exige $f(4)\ge52$.

**Corolario (b), módulo los resultados citados.** Si $T$ tiene $S_4$ y $n\le66$ vértices, ningún automorfismo de $T$ tiene tipo $(n)$, $(n-1,1)$, $(n/2,n/2)$ ni $((n-1)/2,(n-1)/2,1)$.
- El tipo $(n)$, circulante, sale de $f(4)\ge52$ y de arhancanli para $\mathbb Z_{53},\dots,\mathbb Z_{65}$; los $n$ pares no admiten un ciclo de longitud $n$ (lema 1).
- En el tipo $(n-1,1)$, el punto fijo vence a todos, y entonces $\{\infty\}$ no tiene dominador, o pierde con todos. En este segundo caso $T-\infty$ es un circulante de orden $n-1\le65$ con $S_4$ (como en el caso (iv) del lema 2), y eso también está excluido.

**Lo nuevo es** el teorema 1. Excluye de forma exhaustiva los torneos con $S_4$ y a lo sumo 66 vértices que tienen un automorfismo de tipo $(m,m)$ o $(m,m,1)$, con dos programas independientes, y de ahí sale que en esa familia el orden mínimo con $S_4$ es exactamente 67. **Ya era público**, y no lo reclamo: que $52\le f(4)\le67$ ($f(4)\ge53$ según Castro Puertas, sin arbitrar); que $P_{67}$ tiene $S_4$; que ningún circulante (Fisher, 1996) ni ningún torneo de Cayley (arhancanli, 2026) de orden menor que 67 tiene $S_4$; y que los automorfismos de un torneo tienen orden impar. El teorema 1 no se deduce de esas búsquedas. Los $T(A,B,C)$ tienen orden par y por tanto nunca son de Cayley, y los $T^\infty$ en general no son transitivos en vértices.

## 4. Pruebas de las reducciones (a)

**Lema 1.** Todo automorfismo de un torneo tiene orden impar. Por tanto todos sus ciclos tienen longitud impar; en particular, $m$ es impar.
*Prueba.* Supongamos que el orden es $2r$. Entonces $\tau=\sigma^r$ mueve algún $u$ a $v=\tau(u)\ne u$, con $\tau(v)=u$. El arco entre $u$ y $v$, por ejemplo $u\to v$, iría a parar a $v\to u$. $\square$

**Lema 2 (forma normal).** Sea $T$ un torneo con $S_4$ y un automorfismo $\sigma$ de tipo $(m,m)$ o $(m,m,1)$. Entonces $T$ es isomorfo a algún $T(A,B,C)$ o $T^\infty(A,B,C)$ con ese $m$. La única excepción posible es el caso $n=2m+1$ en que algún $T(A,B,C)$ con ese $m$ ya tiene $S_4$.
*Prueba.* Tomamos $x_0$ e $y_0$ en los dos ciclos de longitud $m$ y escribimos $(i,0)=\sigma^i(x_0)$, $(i,1)=\sigma^i(y_0)$. Sea $A=\{d:(0,0)\to(d,0)\}$. Como $\sigma$ es un automorfismo, $(i,0)\to(j,0)$ si y solo si $(0,0)\to(j-i,0)$. Además, $(d,0)\to(0,0)$ equivale a $(0,0)\to(-d,0)$, así que se cumple exactamente uno de $(0,0)\to(d,0)$ y $(0,0)\to(-d,0)$, y $A$ es un conjunto de torneo. Lo mismo vale para $B$, y $C=\{d:(0,0)\to(d,1)\}$ describe los arcos entre órbitas.
Si hay un punto fijo $\infty$, el automorfismo obliga a que $\infty$ venza a toda una órbita o a ninguno de sus vértices. Hay cuatro casos:
- (i) $\infty$ vence a todos: $\{\infty\}$ no tiene dominador, lo que es imposible.
- (ii) $\infty$ vence a la órbita 0 y pierde con la 1: es $T^\infty(A,B,C)$.
- (iii) $\infty$ vence a la órbita 1 y pierde con la 0: al cambiar los nombres de las órbitas queda $T^\infty(B,A,-(\mathbb Z_m\setminus C))$.
- (iv) $\infty$ pierde con todos: $\infty$ no domina ningún conjunto, así que $T-\infty\cong T(A,B,C)$ tiene $S_4$. $\square$

**Lema 3.** Todo 4-conjunto contiene un vértice de la órbita 0, uno de la órbita 1 o a $\infty$. Una potencia de $\sigma$ conserva la existencia de dominador, así que basta mirar los 4-conjuntos que contienen a $(0,0)$, a $(0,1)$ o a $\infty$.

**Lema 4 (simetrías).** Sean $u\in\mathbb Z_m^*$ y $t\in\mathbb Z_m$. La aplicación $(i,0)\mapsto(ui,0)$, $(i,1)\mapsto(ui+t,1)$, $\infty\mapsto\infty$ es un isomorfismo de $T(A,B,C)$ en $T(uA,uB,uC+t)$, y lo mismo para $T^\infty$.
*Prueba.* Las diferencias $j-i$ pasan a ser $u(j-i)$ dentro de cada órbita y $u(j-i)+t$ entre órbitas. $\square$
Por tanto basta un $C$ por órbita del grupo afín $\{x\mapsto ux+t\}$ sobre los subconjuntos de $\mathbb Z_m$, con $A$ y $B$ **arbitrarios**.

**Lema 5 (dominadores; da filtros exactos).**
- $X\times\{0\}$ tiene un dominador $(v,0)$ si y solo si $X-v\subseteq A$, y uno $(w,1)$ si y solo si $w-X\subseteq\mathbb Z_m\setminus C$.
- $Y\times\{1\}$ tiene un dominador $(w,1)$ si y solo si $Y-w\subseteq B$, y uno $(v,0)$ si y solo si $Y-v\subseteq C$.
- En $T^\infty$, $\infty$ domina todo subconjunto de la órbita 0. Solo los vértices $(w,1)$ vencen a $\infty$, así que $\{\infty\}\cup X\times\{0\}$ exige $w-X\subseteq\mathbb Z_m\setminus C$ para algún $w$. Del mismo modo, los conjuntos $\{\infty\}\cup Y\times\{1\}$ con $|Y|=3$ exigen que $B$ dé un circulante con $S_3$.
- El conjunto mixto $X\times\{0\}\cup Y\times\{1\}$ tiene por dominadores en la órbita 1 los $w\in\bigcap_{x\in X}(x+C^c)\cap\bigcap_{y\in Y}(y-B)$. En la órbita 0, sus dominadores son los $v\notin X$ con $Y-v\subseteq C$ y $X-v\subseteq A$.
Un filtro solo descarta un candidato cuando exhibe un 4-conjunto sin dominador, así que nunca descarta un torneo con $S_4$. Todo candidato que pasa los filtros se somete a la prueba completa con todos los 4-conjuntos del lema 3.

## 5. Método y comprobaciones

- **A** (`bick.c`, 1 hilo).
  - $C$ recorre los collares binarios de longitud $m$ (algoritmo FKM), y de cada órbita afín se queda con el lexicográficamente menor.
  - Hay una tabla de bits por clase de traslación de 4-subconjuntos, con un bit por cada uno de los $2^{(m-1)/2}$ conjuntos de torneo, que dice si este contiene un trasladado de la clase. Los filtros combinan esas tablas con OR.
  - En $T^\infty$, el filtro sobre $A$ hace lo mismo con los conjuntos mixtos que contienen a $(0,0)$.
  - La prueba completa usa máscaras de 128 bits.
- **B** (`alt2.c`, 1 hilo, escrito por separado).
  - Toma como representante de $C$ el **entero** mínimo de su órbita afín, comprobado directamente, sin collares.
  - Sus clases son los 4-subconjuntos que contienen al 0 y son lexicográficamente mínimos entre sus trasladados que también contienen al 0.
  - Prueba la dominación intersecando máscaras de in-vecinos.
  - En $T^\infty$, el filtro sobre $A$ es una lista: la de los conjuntos mixtos sin dominador en la órbita 1, construida una vez por $(B,C)$. Cada $A$ se prueba contra ella.
  - Para cada $(A,B,C)$ que sobrevive, construye las máscaras de in-vecinos de todos los vértices. Antes de aceptar, comprueba que hay un solo arco por par y prueba **todos** los 4-subconjuntos de todos los vértices.
- **C** (`alt.c`, literal y lento). Recorre $A$ por clases de multiplicador, luego todo $B$ y una búsqueda en profundidad sobre $C$, con matriz de adyacencia. Solo lo usé con $m$ pequeño.

Comprobaciones:
1. **$k=2$ y $k=3$.** Expandí las soluciones a ternas etiquetadas $(A,B,C)$ con `expand.py`.
   - $k=2$, $m=5,7,9,11$: A, A sin reducción de simetría (`allC`), B y C dan 160, 5 380, 116 300 y 1 969 308.
   - $k=3$: A, A sin reducción, B y C dan 0 ($m=9$, $T$), 54 ($m=9$, $T^\infty$, que contiene a $P_{19}$), 44 y 2 552 ($m=11$), y 67 912 y 357 916 ($m=13$).
2. **Controles positivos.** `paley_bic.py` escribe $P_{19}$ y $P_{67}$ en forma $T^\infty$ y comprueba arco por arco que coinciden con Paley. A y B encuentran los dos con la opción `onlyC`. `iso_paley.py` confirma que las dos soluciones de cada caso son isomorfas a $P_{19}$ y a $P_{67}$; también rechaza un control negativo.
3. **Burnside.** El número de órbitas afines sobre subconjuntos (`burnside.py`) coincide con el número de representantes de A y de B para todos los $m$ impares de 3 a 33: 4, 6, 10, 22, 30, 74, 368, 522, 1 610, 8 868, 16 770, 67 562, 277 534, 662 370, 2 311 470 y 13 045 108.
4. **Circulantes con $S_3$.** A y B cuentan 2, 0, 2, 80, 234, 816, 2 462 y 6 684 en $\mathbb Z_{19},\dots,\mathbb Z_{33}$, igual que la tabla de arhancanli de $n=21$ a $33$.
5. **Filtros sobre $A$.**
   - Con la opción `adm=`, los dos programas dan la misma lista de $A$ admitidos para todos los pares $(B,C)$ con $m=7$ y $m=9$ (`scan_adm.py`; 1 024 y 8 192 pares). En esos pares las listas son siempre vacías, y con $m=7$ la fuerza bruta confirma en cada uno de los 1 024 pares que ningún $A$ sirve.
   - También dan la misma lista para los dos pares $(B,C)$ de $P_{67}$: los dos admiten exactamente el $A$ de Paley, de entre 65 536. La fuerza bruta sobre el torneo entero (`brute_p67_adm.py`) confirma ese $A$ y rechaza cuatro $A$ no admitidos tomados al azar.
   - `check_afilter.py` compara A con la fuerza bruta en 65 pares al azar con $m=7$ y $m=9$; también ahí todas las listas son vacías.
   - Con $m=27$ y 29, B con el filtro descarta exactamente los mismos 499 712 y 83 443 712 candidatos que B sin filtro rechaza con el test literal.
6. **Variantes.** Cambiar el orden de la prueba completa en A, o reestructurar B para que construya una sola vez por $(B,C)$ la parte de las máscaras que no depende de $A$, no cambia ninguna salida de las comprobaciones 1 y 2. Tampoco cambia los recuentos de la tabla en los casos en que comparé las dos versiones.

## 6. Qué queda abierto

Sigue abierto $52\le f(4)\le67$. Quedan otras simetrías: tres o más órbitas, dos ciclos de longitudes distintas, dos o más puntos fijos. Quedan sobre todo los torneos sin simetría, que no se pueden recorrer así. Tampoco completé la búsqueda de $T^\infty$ con $m=33$ (67 vértices), así que no sé si $P_{67}$ es, salvo isomorfismo, el único miembro de la familia con $S_4$ en ese orden.

## 7. Reproducir

```
cc -O3 -o bick bick.c && cc -O3 -o alt2 alt2.c
for m in 27 29 31 33; do ./bick $m 4; ./alt2 $m 4; done
for m in 27 29 31; do ./bick $m 4 fp; ./alt2 $m 4 fp; done
./alt2 27 4 fp nolist                       # B sin el filtro de conjuntos mixtos
./bick 33 4 fp onlyC=113d32f23 > p67.txt; ./alt2 33 4 fp onlyC=113d32f23; python3 iso_paley.py 67 p67.txt
python3 paley_bic.py 67; python3 burnside.py 33; python3 check_afilter.py 7 40 ./bick 1
python3 scan_adm.py 7 ./bick ./alt2 -1; python3 brute_p67_adm.py ./bick ./alt2
```

`datos/controles.txt` recoge las comprobaciones 1 a 5 hechas con estas mismas fuentes, y `datos/pequenos_m3-25.txt` los $m$ de 3 a 25.

Tiempos de CPU en un núcleo: A tarda unos 15 min con $m=33$ en forma $T$ y 4 min con $m=31$ en forma $T^\infty$; B, unos 13 y 5 min. Los programas están en `codigo/` y las salidas en `datos/`.
