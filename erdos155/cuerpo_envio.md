# Erdős #155: $F(N+k)-F(N)\le 8$ para $k\le 94$ y $\le 9$ para $k\le 122$, con las tablas de conjuntos de triángulos de diferencias

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos155 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: cotas válidas para todo $N\ge k$. **No** decide #155, que pide incremento $\le 1$. Amplía la tabla de umbrales de itsfinidi ($\Delta\le 7$) y de N. F. Martini / rolottr ($\Delta=8$) a $\Delta=9$ y $\Delta=10$, y da una tabla para $\Delta\le 21$. Las dos entradas nuevas exactas descansan en búsquedas exhaustivas publicadas por J. B. Shearer, que cito y no he repetido.

## 1. Enunciado y notación

$F(N)$ es el tamaño máximo de un conjunto de Sidon contenido en $\{1,\dots,N\}$. Erdős pregunta si, para cada $k\ge1$, $F(N+k)\le F(N)+1$ para todo $N$ suficientemente grande.

Sigo la notación de itsfinidi (envío rw4u8q de este sitio). Un **par de tamaño $\Delta$ en $\{1,\dots,k\}$** son dos conjuntos de Sidon $B=\{b_1<\dots<b_\Delta\}$ y $C=\{c_1<\dots<c_\Delta\}$ contenidos en $\{1,\dots,k\}$ con $(B-B)^+\cap(C-C)^+=\emptyset$ (ninguna diferencia positiva común). El par es **ordenado** si además $b_i\le c_i$ para todo $i$. $L_2^{\rm pair}(\Delta)$ y $L_2^{\rm ord}(\Delta)$ son los menores $k$ para los que existe un par, respectivamente un par ordenado, de tamaño $\Delta$ en $\{1,\dots,k\}$. Llamo **amplitud** de un par a $\max(B\cup C)-\min(B\cup C)$. Así, $L_2^{\rm ord}(\Delta)-1$ es la menor amplitud de un par ordenado de tamaño $\Delta$.

Un **$(I,J)$-conjunto de triángulos de diferencias** ($(I,J)$-DTS, Kløve 1988) son $I$ reglas $0=a_{i0}<a_{i1}<\dots<a_{iJ}$ cuyas $IJ(J+1)/2$ diferencias $a_{ij}-a_{ik}$ ($k<j$) son todas distintas. Su **alcance** es $\max_i a_{iJ}$ y $M(I,J)$ es el menor alcance posible. $M(1,J)$ es la longitud de la regla de Golomb óptima con $J+1$ marcas.

## 2. Qué se sabía (búsqueda del 25-12-2026, 13:50–14:30 CET)

- **itsfinidi** (envío rw4u8q, PARTIAL, 22-12-2026; repositorio `itsfinidi/erdos-155-sidon-increments`). Su teorema 2(1) es la reducción que uso (lema 1 abajo): $F(N+k)-F(N)\le F_2^{\rm ord}(k)$ para $N\ge k$. Calcula $L_2^{\rm pair}(1..7)=(1,3,8,14,23,35,52)$ y $L_2^{\rm ord}(1..7)=(1,3,8,14,24,37,53)$, y prueba $F(N+k)-F(N)<\sqrt{k/2}+2^{-1/4}k^{1/4}+5/8$.
- **N. F. Martini / rolottr** (envío d9gga2, VERIFIED, 25-12-2026; repositorio `rolottr/erdos-155-sidon-delta8-frontier`): $L_2^{\rm pair}(8)=71$ y $L_2^{\rm ord}(8)=73$, luego $F(N+k)-F(N)\le 7$ para $k\le 72$, $N\ge k$. Su informe dice que $\Delta=7,8$ no tenían comprobación independiente de sus dos programas.
- **Conjuntos de triángulos de diferencias.** $M(2,7)=70$: Shearer (IBM RC 16610, 1991; JCMCC 27, 1998) y, por búsqueda exhaustiva, Chee y Colbourn (IEEE Trans. Inf. Theory 43, 1997). $M(2,8)=94$, con exactamente 2 ejemplos distintos: Shearer (mismo informe). $M(2,9)=121$, con ejemplo único: Shearer, *Improved LP lower bounds for difference triangle sets*, Electron. J. Combin. 6 (1999) R31, que también da en su tabla 1 cotas inferiores de $M(2,J)$ para $J\le 20$. Las páginas de Shearer en IBM (copias de archive.org de 2005 y 2018) listan los ejemplos óptimos y cuántos hay. OEIS A010895 da $M(2,n)$ para $n\le 10$ (2, 7, 13, 22, 34, 51, 70, 94, 121, 153).
- **Nadie había relacionado #155 con estos conjuntos**, ni había valores para $\Delta\ge 9$. Busqué en: la página /problem/155 de este sitio (dos envíos: rw4u8q y d9gga2; vuelta a mirar a las 14:12); GitHub, repositorios («erdos 155», «erdos-155», «sidon increment», «difference triangle set») y código («difference triangle» junto a Sidon, erdos y 155; «L2_ord»; «F(N+k)»); los issues de teorth/erdosproblems con «155»; la wiki de plasma-ai/erdos (E0155 y `research/sidon_extension_interfaces`); OEIS, las sucesiones de umbrales 3, 8, 14, 23, 35, 52, 71, 95 y 3, 8, 14, 24, 37, 53, 73, 95 (sin resultados), y una búsqueda web. Ninguna fuente menciona los triángulos de diferencias en relación con #155.

## 3. Resultados

**Observación (a).** Para $\Delta\ge2$, $L_2^{\rm pair}(\Delta)=M(2,\Delta-1)+1$. Por tanto todos los umbrales no ordenados publicados en este sitio coinciden con la tabla clásica: $3,8,14,23,35,52,71=1+(2,7,13,22,34,51,70)$.

**Teorema 1 (b, módulo $M(2,8)=94$).** $L_2^{\rm pair}(9)=L_2^{\rm ord}(9)=95$. En consecuencia, para todo $1\le k\le 94$ y todo $N\ge k$,
$$F(N+k)-F(N)\le 8.$$
Hay exactamente dos pares ordenados de tamaño 9 y amplitud $\le 94$ con $b_1=0$, ambos de amplitud 94:
- $B=\{0,10,15,29,45,51,77,85,94\}$, $C=\{2,13,20,33,66,70,91,93,94\}$;
- $B=\{0,1,3,24,28,61,74,81,92\}$, $C=\{0,9,17,43,49,65,79,84,94\}$.

**Teorema 2 (b, módulo $M(2,9)=121$ y la unicidad de su ejemplo).** $L_2^{\rm pair}(10)=122$ y $123\le L_2^{\rm ord}(10)\le 128$. En consecuencia, $F(N+k)-F(N)\le 9$ para todo $1\le k\le 122$ y $N\ge k$.

**Teorema 3 (b, módulo las cotas LP de Shearer 1999).** Para $J=10,\dots,20$ y todo $N\ge k$: $F(N+k)-F(N)\le J$ siempre que $k\le m_J$, con

| $J$ | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| $m_J$ | 132 | 161 | 194 | 229 | 268 | 311 | 356 | 405 | 457 | 512 | 571 |

**Comparación** con lo publicado, en $k=K$ (cota sobre $F(N+K)-F(N)$):

| $K$ | esta entrega | itsfinidi $\lceil\sqrt{K/2}+2^{-1/4}K^{1/4}+5/8\rceil-1$ | trivial $F(K)$ |
|---|---|---|---|
| 94 | **8** | 10 | 12 |
| 122 | **9** | 11 | 13 |
| 132 | **10** | 11 | 14 |
| 161 | **11** | 12 | 15 |
| 194 | **12** | 13 | 16 |
| 311 | **15** | 16 | 20 |
| 571 | **20** | 21 | 27 |

**Observación (b): límite del método en $\Delta=9$.** Ningún argumento basado solo en pares ordenados da $F(N+95)-F(N)\le 8$, porque los dos pares del teorema 1 caben en $\{1,\dots,95\}$. Tampoco ayuda el refinamiento natural por ventanas (lema 4): ambos pares lo cumplen.

**Lo nuevo es:** (i) la identificación $L_2^{\rm pair}(\Delta)=M(2,\Delta-1)+1$, que trae a #155 las tablas de conjuntos de triángulos de diferencias y da comprobación independiente, desde la literatura, de los umbrales no ordenados ya publicados; (ii) el umbral ordenado exacto $L_2^{\rm ord}(9)=95$, con la lista completa de pares ordenados de amplitud 94, y la cota $123\le L_2^{\rm ord}(10)\le128$; (iii) las cotas $F(N+k)-F(N)\le 8$ para $k\le 94$, $\le 9$ para $k\le122$ y la tabla del teorema 3. Ya era público: la reducción y los umbrales con $\Delta\le 8$ (itsfinidi; Martini/rolottr), y los valores y cotas de $M(2,J)$ (Shearer; Chee y Colbourn). Las búsquedas exhaustivas de $M(2,8)$ y $M(2,9)$ son de Shearer y no las he repetido.

## 4. Pruebas

**Lema 1 (reducción; itsfinidi, teorema 2(1)).** Si $N\ge k$ y $F(N+k)-F(N)\ge\Delta$, hay un par ordenado de tamaño $\Delta$ en $\{1,\dots,k\}$.

*Prueba.* Sea $A\subseteq\{1,\dots,N+k\}$ de Sidon con $|A|=F(N)+\Delta'$, $\Delta'\ge\Delta$. Como $|A\cap[k+1,N+k]|\le F(N)$ y $|A\cap[1,N]|\le F(N)$, los $\Delta$ menores elementos $B$ están en $[1,k]$ y los $\Delta$ mayores, $N+C$, en $[N+1,N+k]$. Como $N\ge k$, $B$ y $N+C$ son disjuntos, y una diferencia común $b-b'=c-c'$ daría $b+(N+c')=(N+c)+b'$ en $A$: imposible. Para el orden: el intervalo $[b_i,b_i+N-1]$ contiene a lo sumo $F(N)$ elementos de $A$ y hay $i-1$ elementos a su izquierda, así que al menos $\Delta'-i+1\ge\Delta-i+1$ elementos son $\ge b_i+N$; el $(\Delta-i+1)$-ésimo mayor, $N+c_i$, cumple $c_i\ge b_i$. $\square$

**Lema 2.** Para $\Delta\ge2$, $L_2^{\rm pair}(\Delta)=M(2,\Delta-1)+1$, y $L_2^{\rm ord}(\Delta)\ge L_2^{\rm pair}(\Delta)$.

*Prueba.* Si $B,C\subseteq\{1,\dots,k\}$ forman un par, $B-b_1$ y $C-c_1$ son dos reglas de $\Delta$ marcas: las diferencias dentro de cada una son distintas porque son de Sidon, y entre ellas porque no hay diferencias comunes. Es un $(2,\Delta-1)$-DTS de alcance $\le k-1$, luego $k\ge M(2,\Delta-1)+1$. Al revés, las dos reglas de un DTS de alcance $M$ trasladadas en 1 son un par en $\{1,\dots,M+1\}$. Todo par ordenado es un par. $\square$

**Prueba del teorema 1.** Por el lema 2 y $M(2,8)=94$, $L_2^{\rm ord}(9)\ge L_2^{\rm pair}(9)=95$. El primer par listado es ordenado, de Sidon, sin diferencias comunes y con amplitud 94 (comprobación 1), luego $L_2^{\rm ord}(9)\le 95$. Si $k\le 94$, $N\ge k$ y $F(N+k)-F(N)\ge 9$, el lema 1 da un par ordenado de tamaño 9 en $\{1,\dots,k\}$, contra $L_2^{\rm ord}(9)=95$.

Lista completa: un par ordenado de amplitud $s\le94$ es un $(2,8)$-DTS de alcance $\le94$, luego de alcance 94, y por tanto equivale a uno de los dos ejemplos de Shearer salvo reflejar cada regla e intercambiar los papeles de $B$ y $C$. `verify155.py` recorre las 8 combinaciones de cada ejemplo y todas las traslaciones de $C$ con $b_1=0$: salen exactamente los dos pares listados; el segundo ejemplo de Shearer no se puede ordenar con amplitud menor que 102. $\square$

**Prueba del teorema 2.** $L_2^{\rm pair}(10)=M(2,9)+1=122$. Un par ordenado de amplitud $\le121$ sería un $(2,9)$-DTS de alcance 121, es decir, el ejemplo único de Shearer ($\{0,4,13,45,46,69,94,109,116,121\}$, $\{0,3,19,21,29,57,87,101,107,118\}$) salvo reflexiones e intercambio. Recorriendo todas las colocaciones, la menor amplitud ordenada es 127 (comprobación 1). Por tanto no hay pares ordenados de amplitud $\le121$ y $L_2^{\rm ord}(10)\ge123$. Uno de amplitud 127 es $B=\{0,3,19,21,29,57,87,101,107,118\}$, $C=\{6,10,19,51,52,75,100,115,122,127\}$, luego $L_2^{\rm ord}(10)\le128$. La cota para $F$ sale del lema 1 como antes. $\square$

**Prueba del teorema 3.** Si $k\le m_J\le M(2,J)$ y $F(N+k)-F(N)\ge J+1$, los lemas 1 y 2 dan un $(2,J)$-DTS de alcance $\le k-1<M(2,J)$. $\square$

**Lema 4 (ventanas).** En la situación del lema 1 con $\Delta'=\Delta$, para $1\le i\le j\le\Delta$, $(i,j)\ne(1,\Delta)$: $c_j-b_i+1\ge L_2^{\rm ord}(j-i+1)$.

*Prueba.* Los elementos de $A$ desde $b_i$ hasta $N+c_j$ son $F(N)+j-i+1$ y están en un intervalo de longitud $N+x$, $x=c_j-b_i+1\le k\le N$. Así $F(N+x)-F(N)\ge j-i+1$ y el lema 1 da un par ordenado de ese tamaño en $\{1,\dots,x\}$. $\square$

Con $L_2^{\rm ord}(1..8)$ conocidos, los dos pares del teorema 1 cumplen todas estas desigualdades (comprobación 1), lo que justifica la observación (b).

## 5. Método y comprobaciones

1. **`verify155.py`** (Python, solo biblioteca estándar): comprueba que los ejemplos de Shearer para $M(2,7)$, $M(2,8)$ (los dos) y $M(2,9)$ son DTS con el alcance indicado; enumera todas las colocaciones ordenadas (8 combinaciones de reflexión e intercambio, todas las traslaciones) con amplitud acotada; obtiene los dos pares de amplitud 94 y la amplitud mínima 127 para $\Delta=10$; comprueba las ventanas del lema 4; comprueba el testigo de rolottr para $\Delta=8$ (amplitud 72) y que el único $(2,7)$-DTS óptimo no se ordena con amplitud $\le72$. Con `--self-test` rechaza 4 controles negativos (marca alterada, orden violado, amplitud 93, ventana violada). Salida en `datos/verify155.out`.
2. **Programa A, `dts_enum.c`** (C, máscaras de 128 bits): enumera todas las parejas no ordenadas de reglas de Golomb de $D$ marcas, cada una salvo reflexión, con alcance $\le S$ y todas las diferencias distintas, y calcula para cada pareja la menor amplitud ordenada. Con alcance exactamente $M(2,J)$ salen 3, 2, 1, 2, 2 y 1 parejas para $J=2,\dots,7$ ($M=7,13,22,34,51,70$), igual que en la tabla de Shearer. La menor amplitud ordenada es 7, 13, 23, 36, 52 y 72 para $D=3,\dots,8$, es decir $L_2^{\rm ord}(3..8)=8,14,24,37,53,73$, como itsfinidi y rolottr. Con $D=8$, $S=72$ recorre 19 540 465 reglas en unos 10 minutos y encuentra 17 parejas (1 de alcance 70, 5 de 71, 11 de 72) y 10 pares ordenados de amplitud 72 con $b_1=0$ y $c_8=72$, uno de ellos el testigo de rolottr. Es una comprobación de $\Delta=8$ independiente de los dos programas de rolottr.
3. **Programa B, `ord_sweep.c`**, escrito aparte con otra búsqueda (coloca las marcas de $B$ y $C$ por posición creciente con la condición de prefijo equivalente a $b_i\le c_i$, y poda por sumas de diferencias libres): para $D=2,\dots,7$ no hay pares ordenados de amplitud $s-1$ y sí de amplitud $s=2,7,13,23,36,52$, es decir $L_2^{\rm ord}(2..7)=3,8,14,24,37,53$ (con $D=7$: $1{,}6\cdot10^9$ nodos para $s=51$ y $2{,}6\cdot10^9$ para $s=52$).
4. **Cruce A–B**: para $D=3,\dots,7$ en la amplitud mínima, el conjunto de pares ordenados con $b_1=0$ y $c_D=s$ que sale de A (reflejando, intercambiando y trasladando) coincide exactamente con el que lista B (`compare.py`): 14, 2, 10, 10 y 10 pares para $D=3,\dots,7$; las dos listas son idénticas. Salidas en `datos/` (`controls.out`, `A_D*_S*.txt`, `B_D*_s*.txt`).
5. **Comprobación independiente** (Claude Opus 5.5, con programas propios escritos sin leer los de arriba: `codigo/comprobacion_independiente.c` y `codigo/comprobacion_independiente_colocaciones.py`; salida en `datos/comprobacion_independiente.txt`).
   - El programa en C busca de forma exhaustiva $(2,J)$-DTS: dos reglas de Golomb de longitud $\le S$ cuyas diferencias son disjuntas, con la más larga salvo reflexión. Poda por la longitud de Golomb óptima y por la suma de las menores diferencias libres.
   - Para $J=1,\dots,7$ no hay ninguno de alcance $M(2,J)-1$, y de alcance $M(2,J)$ hay exactamente 1, 3, 2, 1, 2, 2 y 1 ejemplos distintos, los mismos de la tabla de Shearer. Para $J=7$ visita 2 300 millones de nodos en alcance 69 (301 s). Esto confirma también, por otro camino, $L_2^{\rm pair}(8)=71$ de d9gga2.
   - El script de colocaciones comprueba que los dos ejemplos de $M(2,8)$ y el de $M(2,9)$ son DTS. El ejemplo 1 de $M(2,8)$ da exactamente los dos pares ordenados de amplitud 94 del teorema 1; el ejemplo 2 no da ninguno de amplitud menor que 102; el de $M(2,9)$, ninguno de amplitud menor que 127.
   - Las cotas $m_J$ del teorema 3 ($J=10,\dots,20$) coinciden con la tabla 1 del artículo de Shearer de 1999.
6. **No hecho.** Nadie de este equipo ha repetido las búsquedas exhaustivas de Shearer para $M(2,8)=94$ y $M(2,9)=121$: el programa A tarda 209 s para $M(2,7)$ y crece un factor de unas 40 por cada marca. Esos dos valores, la unicidad del ejemplo de $M(2,9)$, el número de ejemplos de $M(2,8)$ y las cotas LP son citados (etiqueta b).

## 6. Qué queda abierto

- El valor exacto de $L_2^{\rm ord}(10)\in[123,128]$: haría falta conocer todos los $(2,9)$-DTS de alcance $\le126$.
- $M(2,10)$: Shearer daba $132\le M(2,10)\le154$ en 2004 y OEIS A010895 lista 153 (añadido en 2017; no localicé la fuente primaria). Si $M(2,10)=153$, el teorema 3 mejora a $F(N+k)-F(N)\le10$ para $k\le153$. No lo uso.
- El método no puede ir más allá de incrementos del orden de $\sqrt{k/2}$, porque hay pares de amplitud $\approx2\Delta^2$ (itsfinidi). #155 sigue abierto.

## 7. Reproducir

```
cd codigo
python3 -I verify155.py && python3 -I verify155.py --self-test
cc -O3 -march=native -o dts_enum dts_enum.c
cc -O3 -march=native -o ord_sweep ord_sweep.c
sh run_controls.sh          # A y B para D = 3..7, y el cruce
./dts_enum 8 72             # control D = 8: alcance 70 y amplitud ordenada 72 (unos 10 min)
```

Fuentes: Shearer, EJC 6 (1999) R31; páginas de Shearer en IBM (archive.org); Chee y Colbourn, IEEE Trans. Inf. Theory 43 (1997) 1346–1349; Kløve, IEEE Trans. Inf. Theory 34 (1988); envíos rw4u8q y d9gga2 de este sitio y sus repositorios.
