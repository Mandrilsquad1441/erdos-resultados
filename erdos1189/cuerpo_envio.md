# Erdős #1189: cotas inferiores certificadas para $m(k)$, el menor «mayor módulo» de un conjunto de recubrimiento irreducible de tamaño $k$, para $28\le k\le 36$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1189 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (parte (ii), el mínimo de $n_k$). Son **cotas inferiores** con un certificado que cualquiera comprueba en segundos: 23 sistemas de recubrimiento explícitos y un lema elemental. **No** doy el valor exacto de $m(k)$ para ningún $k\ge 28$ (ver §6) ni digo nada nuevo sobre la asintótica.

## 1. Enunciado y notación

Un conjunto finito $S$ de enteros $>1$ es *de recubrimiento* si existe una clase $a_n \bmod n$ para cada $n\in S$ tal que todo entero está en alguna. $S$ es *irreducible* si es de recubrimiento y ningún subconjunto propio lo es (con residuos elegidos de nuevo). Sea
$$m(k)=\min\{\max S:\ S \text{ irreducible},\ |S|=k\}.$$
La parte (ii) del problema (formalizada en Formal Conjectures como `erdos_1189.parts.ii`) pide el mínimo y el máximo de $n_k=\max S$. El máximo $3\cdot 2^{k-3}$ ($k\ge5$) ya está probado (construcción de Woett; teorema `sharp_maximum` en Lean en `jrusakie/erdos-1189`); el mínimo $m(k)$ sigue abierto.

Para $y\ge 2$ defino el **conjunto reducido** $W(y)$: se parte de $\{2,\dots,y\}$ y, mientras exista un primo $p$ tal que, si $p^e$ es la mayor potencia de $p$ que divide al mcm del conjunto actual, haya menos de $p$ elementos divisibles por $p^e$, se eliminan esos elementos. Llamo $c(k)$ al menor $y$ con $y\in W(y)$ y $|W(y)|\ge k$ (la cota «de conteo», ver lema 2).

## 2. Qué se sabía (búsqueda del 26-12-2026, última comprobación de la página del sitio a las 11:17 CET y de GitHub a las 11:18 CET, repetidas a las 11:50 CET sin cambios)

- **Envío 92mdeh de este sitio** (jrusakie, PARTIAL) y su repositorio `jrusakie/erdos-1189` (commit 1d0634f, 22-12-2026): tabla exacta de $m(k)$ hasta $k=27$: $m(14)=36$, $m(15)=45$, $m(16)=48$, $m(17..23)=56$, $m(24)=m(25)=60$, $m(26)=70$, $m(27)=72$; testigos en `experiments/upper.txt` y 18 recubrimientos auxiliares en `experiments/blockers.txt`. Su método de cota inferior es el mismo esquema que uso aquí (conjunto reducido, condición de potencias, subconjuntos que ya recubren) más comprobaciones directas en 4 casos (tres para $k=17$ y uno para $k=24$). Según la reseña del sitio (23-12-2026), el árbitro no comprobó las entradas de la tabla para $k\ge 9$, incluidos los mínimos hasta $k=27$, ni la cota $m(k)\le k(\log k+\log\log k-1+o(1))$.
- **teorth/erdosproblems, issue #509** (abierto el 26-10-2026): tabla de $I(k)$ y de $m(k)$ hasta $k=17$ por búsqueda completa, y comentario de MK-523 (25-12-2026) con $m(23)=56$ y $m(24)=m(25)=60$ probados en Lean. Repositorio `MK-523/erdos-sols`, carpeta 1189 (commits hasta el 26-12-2026 a las 03:20 UTC): tabla en Lean hasta $k=25$, la asintótica $m(k)\sim k/(1-\log 2)$ y un conjunto obstrucción $P(x)$ con $|P(x)|/x\to 1-\log 2$ que contiene todo conjunto irreducible de altura $\le x$. La cota de conteo que da $P(x)$ (el menor $x$ con $|P(x)|\ge k$) la calculé para $28\le k\le 36$ y coincide exactamente con $c(k)$ de la tabla.
- **Literatura citada en la wiki de plasma-ai/erdos (E1189)**: Simpson (1985), $n_k\le 2^{k-1}$; Pickhardt et al. y Snyder (2026), $k+1\le m(k)\le Ck(\log k)^2$ y el máximo exacto $3\cdot2^{k-3}$; Sun (2007), parte (iv).
- `lean4human/L4H-20261216-…IrreducibleDivisorCoveringSets` (16-12-2026) trata otra variante (los divisores $>1$ de $n$ como conjunto irreducible), no $m(k)$.
- Otros dos repositorios sobre #1189, que no tratan $m(k)$ para $k\ge28$: `chy4pro/erdos-1189-irreducible-covering-sets` (septiembre de 2026; enumeración exhaustiva para $k\le8$, con $I(5..8)=1,4,15,65$ y un lema de la misma familia que el lema 1) y `deetilya/erdos-1189-irreducible-covering-sets` (Raditya Muhyidin Wijaya, 20-12-2026; la asintótica de la parte (i) con prueba en Lean).
- **No encontré ningún valor ni cota de $m(k)$ para $k\ge 28$** salvo la trivial $m(k)\ge k+1$ y la de conteo que se deduce del conjunto obstrucción (no tabulada). Busqué: la página y los envíos de este sitio para #1189 (un solo envío), las filas de MathMining (solo 92mdeh), GitHub (repositorios «erdos 1189» e «irreducible covering» ordenados por actualización; código con «irreducible covering» y 1189), los issues de teorth/erdosproblems, la wiki de plasma-ai/erdos y OEIS (búsqueda de hoy: no están ni $1,4,15,65,318,2102$, ni $12,24,36,36,30,30,36$, ni $36,45,48,56,56,56$).

## 3. Resultados

### Teorema 1 (d, con certificado; los lemas son (a))

Para cada fila de la tabla, todo conjunto de recubrimiento irreducible de tamaño $k$ tiene elemento máximo $\ge L(k)$, es decir, $m(k)\ge L(k)$.

| $k$ | $L(k)$ (nuevo) | cota de conteo $c(k)$ | candidatos con máximo $<L(k)$ | excluidos por el lema 1 | excluidos por un subconjunto que recubre |
|---|---|---|---|---|---|
| 28 | **80** | 63 | 435 | 56 | 379 |
| 29 | **84** | 70 | 465 | 3 | 462 |
| 30 | **90** | 72 | 496 | 3 | 493 |
| 31 | **96** | 80 | 528 | 3 | 525 |
| 32 | **96** | 84 | 33 | 0 | 33 |
| 33 | **105** | 90 | 562 | 33 | 529 |
| 34 | **108** | 96 | 629 | 67 | 562 |
| 35 | **108** | 96 | 36 | 2 | 34 |
| 36 | **108** | 105 | 1 | 0 | 1 |

«Candidatos» son los $k$-subconjuntos $S\subseteq W(y)$ con $\max S=y$, para todos los $y<L(k)$ con $y\in W(y)$. Ninguno necesita una prueba de que *no* recubre: cada uno viola la condición del lema 1 o contiene, como subconjunto propio, uno de los 23 sistemas de recubrimiento de `datos/coberturas.txt` (módulo:residuo), que se comprueban sobre un periodo completo.

En particular $m(28)\ge 80$, frente a $m(27)=72$.

### Observación sobre $k=28$ (d; no forma parte del teorema)

Con $|W(80)|=31$ hay $\binom{30}{27}=4060$ conjuntos de 28 elementos de $W(80)$ que contienen 80. Con 129 recubrimientos verificados (`datos/coberturas_k28_y80.txt`, incluye los 23 del certificado), todos menos **10** quedan excluidos por el lema 1 o por un subconjunto propio que recubre; esto se comprueba con `check_lower2.py datos/coberturas_k28_y80.txt 28:81`. Los 10 que quedan son $W(80)\setminus\{2,4,6\}$ y $W(80)\setminus\{2,3,z\}$ para $z\in\{4,5,6,8,9,10,15,18,20\}$ (`datos/k28_y80_pendientes.txt`). Si alguno es irreducible, $m(28)=80$; si ninguno lo es, $m(28)\ge 84$ (porque $y\notin W(y)$ para $y=81,82,83$). No lo he decidido. Con un solo programa (A, sin repetir con B): $W(80)\setminus\{2,4,6,80\}$ no recubre (70,7 millones de nodos), así que quitar 80 del primer candidato no deja un recubrimiento, y $W(80)\setminus\{2,3,4\}$ no recubre, así que no es irreducible. No uso estos dos datos en ninguna afirmación.

**Lo nuevo es** la tabla de cotas inferiores $m(k)\ge L(k)$ para $28\le k\le 36$ ($m(28)\ge 80$, $m(29)\ge 84$, $m(30)\ge 90$, $m(31)\ge 96$, $m(32)\ge 96$, $m(33)\ge 105$, $m(34),m(35),m(36)\ge 108$), que mejoran la cota de conteo $c(k)$ en 17, 14, 18, 16, 12, 15, 12, 12 y 3 unidades respectivamente y van más allá del último valor público ($m(27)=72$, jrusakie; Lean hasta $k=25$, MK-523). Ya era público: los valores exactos hasta $k=27$, el método de exclusión (conjunto reducido + potencias + subconjuntos que recubren, usado por jrusakie para $k\le 27$), el lema 1 en su forma clásica, la asintótica $m(k)\sim k/(1-\log2)$ y 7 de los 23 sistemas de recubrimiento del certificado (tomados de `jrusakie/erdos-1189`; marcados como «publica» en `datos/coberturas_origen.txt`; los otros 16 los encontraron mis programas, y varios, como $\{2,3,4,6,8,24\}$, son clásicos).

## 4. Pruebas de los lemas

**Lema 1 (a) (potencia superior).** Sea $S$ un conjunto de recubrimiento, $L=\operatorname{mcm}(S)$, $p$ primo con $p^e\,\|\,L$, $e\ge1$, y $S_p=\{n\in S: p^e\mid n\}$. Si $|S_p|<p$, entonces $S\setminus S_p$ también recubre. Por tanto, si $S$ es irreducible, cada primo $p\mid L$ tiene al menos $p$ elementos de $S$ divisibles por $p^e$.

*Prueba.* Fijemos residuos que recubren. Sea $c$ un entero y consideremos sus $p$ «elevaciones» $c+jL/p$, $j=0,\dots,p-1$. Si $n\notin S_p$, entonces $n\mid L/p$, así que la clase de $n$ contiene a todas las elevaciones o a ninguna. Si $n\in S_p$, las elevaciones son distintas módulo $p^e$ (porque $v_p(L/p)=e-1$), luego distintas módulo $n$, y la clase de $n$ contiene como mucho una. Como $|S_p|<p$, alguna elevación no está cubierta por $S_p$; la cubre algún $n\notin S_p$, que entonces cubre $c$. Así $S\setminus S_p$ cubre todo $c$. Si $S$ es irreducible y $S_p\neq\emptyset$, $S\setminus S_p$ sería un subconjunto propio que recubre: contradicción. $\square$

**Lema 2 (a) (conjunto reducido).** Si $S$ es irreducible y $\max S=y$, entonces $S\subseteq W(y)$.

*Prueba.* Inducción sobre las eliminaciones. Supongamos $S\subseteq T$ y que en $T$ la potencia superior $p^e$ de $p$ tiene menos de $p$ múltiplos. Si algún elemento de $S$ fuera múltiplo de $p^e$, entonces $p^e$ sería también la potencia superior de $p$ en $\operatorname{mcm}(S)$ (pues $S\subseteq T$) y $S$ tendría menos de $p$ múltiplos de ella, contra el lema 1. Luego $S$ queda dentro de $T$ sin esos elementos. $\square$

**Lema 3 (a).** Si $S$ contiene como subconjunto propio un conjunto de recubrimiento, $S$ no es irreducible (definición).

*Prueba del teorema 1.* Si $S$ es irreducible, $|S|=k$ y $\max S=y<L(k)$, por el lema 2 es uno de los candidatos de la tabla. Los programas `check_lower.py` y `check_lower2.py` recorren todos los candidatos y comprueban que cada uno viola el lema 1 o contiene propiamente uno de los 23 recubrimientos (verificados sobre su periodo). Por el lema 3 ninguno es irreducible. $\square$

## 5. Método y comprobaciones

1. **Búsqueda de recubrimientos.** Los recubrimientos del certificado salieron de una búsqueda que recorre, para $k$ y $y$ crecientes, los candidatos y busca subconjuntos que recubren, con dos programas en C: `coverA.c` (búsqueda exhaustiva por periodos con ruptura de simetrías) y `coverP.c` (búsqueda guiada por puntos, solo para *encontrar* recubrimientos rápido). Ningún resultado depende de estos programas: cada recubrimiento se vuelve a comprobar punto por punto.
2. **Dos comprobadores escritos por separado.** `check_lower.py` (recorre los $k$-subconjuntos con el máximo fijado) y `check_lower2.py` (recorre los complementos, con máscaras de bits, y calcula $W(y)$ por otro bucle). Ambos verifican los 23 recubrimientos y obtienen los mismos números de candidatos (435, 465, 496, 528, 33, 562, 629, 36, 1) y cero candidatos sin excluir. Cada uno tarda unos segundos.
3. **Control con valores públicos.** Con la lista completa de 103 recubrimientos verificados de la que salen los 23 (`datos/coberturas_103.txt`), para $14\le k\le 27$ y $X=m(k)$ público, el método deja sin excluir exactamente 3 candidatos para $k=17$ y 1 para $k=24$, y ninguno en los demás; el número coincide con los cuatro casos (tres de tamaño 17 y uno de tamaño 24) que jrusakie dice tener que comprobar directamente (no comparé los conjuntos uno a uno). Para $k=25$ y $X=61$ queda sin excluir justo el testigo público de $m(25)=60$ (`experiments/upper.txt`), como debe ser (`datos/control_k14_27.txt`).
4. **Control de los programas exhaustivos.** `coverA` confirma que las 27 supresiones del testigo público de $m(27)=72$ no recubren (250,6 millones de nodos en total) y que el testigo recubre. `coverB.c`, escrito aparte (búsqueda con omisión de módulos y contadores por punto), coincide en las 3 supresiones de ese testigo que le pasé (no lo ejecuté sobre las 27). Esto respalda, con un solo programa para 24 de las 27 supresiones, la irreducibilidad del testigo público de $m(27)=72$, que el árbitro del sitio no comprobó (`datos/control_m27_supresiones_coverA.txt`). Estos programas solo intervienen en esta comprobación y en la observación de §3, no en el teorema.
5. **Prueba adversarial.** Repasé que $W(y)$ no depende del orden de eliminación para la validez (cada paso es correcto por el lema 1), que los candidatos con $y\notin W(y)$ o $|W(y)|<k$ no pueden existir, y que «subconjunto propio» se comprueba de forma estricta. Ningún recubrimiento del certificado es el propio candidato.

6. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió estos programas ni leyó los comprobadores; `codigo/comprobacion_independiente/mine1189.py`, salida en `datos/salida_comprobacion_independiente.txt`). Releí a mano las pruebas de los lemas 1 y 2. Mi programa, escrito desde la definición, verifica los 23 recubrimientos (periodo máximo 5040), calcula $W(y)$ y recorre los candidatos: da los mismos números de la tabla (candidatos, excluidos por el lema 1, excluidos por un recubrimiento) y $c(k)$, y ninguno sin excluir. Con los 103 recubrimientos reproduce el control del punto 3 (3 conjuntos en $k=17$, 1 en $k=24$, solo el testigo en $k=25$, $X=61$) y, con los 129, los 10 candidatos pendientes de $k=28$.

**Qué descansa en un solo programa:** nada del teorema 1 (certificado + dos comprobadores). Solo los dos datos de no cobertura de la observación de §3 ($W(80)\setminus\{2,4,6,80\}$ y $W(80)\setminus\{2,3,4\}$, programa A) y 24 de las 27 supresiones del control de $m(27)$; la lista de 10 candidatos pendientes se comprueba con el certificado.

## 6. Qué queda abierto

- El valor exacto de $m(k)$ para $k\ge28$. Para $k=28$ basta decidir los 10 candidatos de la observación. Hacen falta pruebas de *no* cobertura de conjuntos de 27 módulos con periodo 5040, que con mis programas tardan de segundos a más de 20 minutos cada una.
- Las cotas superiores: para $k\ge28$ no doy ningún testigo irreducible.

## 7. Reproducir

```
python3 -I codigo/check_lower.py 28 80 datos/coberturas.txt     # y lo mismo con (29,84) (30,90) (31,96) (32,96) (33,105) (34,108) (35,108) (36,108)
python3 -I codigo/check_lower2.py datos/coberturas.txt 28:80 29:84 30:90 31:96 32:96 33:105 34:108 35:108 36:108
python3 -I codigo/comprobacion_independiente/mine1189.py datos/coberturas.txt 28:80 29:84 30:90 31:96 32:96 33:105 34:108 35:108 36:108
```
Solo usan la biblioteca estándar de Python 3. Salidas en `datos/salida_check_lower.txt` y `datos/salida_check_lower2.txt`. Los programas de búsqueda (`coverA.c`, `coverB.c`, `coverP.c`, en C, se compilan con `cc -O3`; `driver.py` y `worker2.py` los orquestan y llevan rutas de mi carpeta de trabajo) no hacen falta para comprobar el teorema.
