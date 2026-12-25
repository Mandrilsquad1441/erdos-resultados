# Erdős #357: $A364132(32)=89$, es decir $f(87)=f(88)=31$ y $f(89)=32$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos357 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (un valor exacto nuevo). **No** decide si $f(N)=o(N)$.

## 1. Enunciado y notación

$f(N)$ es el mayor $k$ para el que existen enteros $1\le a_1<\dots<a_k\le N$ con todas las sumas de términos consecutivos $a_u+\dots+a_v$ ($u\le v$, «sumas de segmento») distintas dos a dos. OEIS A364132$(n)$, que escribo $A(n)$, es el menor $N$ con $f(N)\ge n$. Llamo *válida* a una sucesión creciente con todas sus sumas de segmento distintas. Erdős y Harzheim preguntan si $f(N)=o(N)$.

## 2. Qué se sabía (búsqueda del 24-12-2026, repetida el 25-12-2026 a las 00:20, 00:45 y 02:15)

- OEIS A364132: términos $A(1),\dots,A(29)$, el último $A(29)=79$ (B. Pawlik, J. Wang, K. Russell).
- Frontier Atlas (K. Russell, `certificates/erdos-357`, último cambio 02-11-2026): $A(23..29)$.
- **jartox11**, envíos 47dhm2 y 2dvngq de este sitio (21-12-2026, PARCIAL) y repositorio `jartox11/erdos-mining/problems/357`: $A(30)=82$ y $A(31)=86$, con la «regla de cadena» (R1 abajo). Con eso $f(N)$ se conocía para $N\le 86$. Su cuaderno dice que el caso $n=32$ se abandonó sin registro.
- Cotas asintóticas (no dan valores exactos): $f(n)\le(35/72+o(1))n$ en `grigiq/erdos-357-upper-bound` (Lean, 12-2026), que mejora la de `dreadpiratechan/erdos-357`.
- **No encontré** $A(32)$ ni $f(87)$, $f(88)$, $f(89)$ en: la página y los envíos de #357 de este sitio, MathMining (solo las dos filas de jartox11), OEIS, los repositorios de jartox11, Frontier Atlas, `dreadpiratechan/erdos-357`, `chy4pro/erdos-357-distinct-block-sums`, `grigiq/erdos-357-upper-bound`, ni en la búsqueda de repositorios y de código de GitHub («erdos 357», «A364132»). No leí erdosproblems.com.

**Lo nuevo es** el valor $A(32)=89$: la sucesión de 32 términos de §3 (cota superior) y las dos búsquedas exhaustivas $(32,87)$ y $(32,88)$ (cota inferior); también las reglas de poda R2 y R3 y la escalera de §4, con sus pruebas. **No es nuevo**: la regla R1, que es de jartox11; los valores $A(n)$ para $n\le 31$, que aquí solo se reproducen como control; y el hecho $A(32)\ge 87$, que se deduce de $A(31)=86$.

## 3. Resultado

**Teorema (d, asistido por ordenador).** $A364132(32)=89$. Por tanto $f(87)=f(88)=31$ y $f(89)=32$, y $f(N)$ queda determinado para todo $N\le 89$.

*Cota superior.* La sucesión de 32 términos

`2 7 8 10 19 26 32 34 47 51 52 53 54 56 60 62 65 69 71 73 74 75 76 78 79 82 83 84 85 86 88 89`

es creciente, está en $\{1,\dots,89\}$ y sus $528$ sumas de segmento son distintas (comprobación literal, §5.1).

*Cota inferior.* No hay sucesión válida de 32 términos en $\{1,\dots,88\}$. Se obtiene así:

| paso | afirmación | cómo | nodos |
|---|---|---|---|
| base | ninguna de 32 términos con $a_{32}\le 86$ | lema 4 y $A(31)=86$ (jartox11; repetido aquí, §5.4) | — |
| $N=87$ | ninguna con $a_{32}=87$ | búsqueda exhaustiva, 1595 tareas | 29 398 045 857 |
| $N=88$ | ninguna con $a_{32}=88$ | búsqueda exhaustiva, 1652 tareas | 49 853 389 572 |
| $N=89$ | existe con $a_{32}=89$ | la búsqueda se detuvo en la primera | — |

No conté cuántas sucesiones válidas de 32 términos hay en $\{1,\dots,89\}$: el programa paró en la primera.

## 4. La búsqueda y sus reglas

Se construye la sucesión de izquierda a derecha. Un *nodo* es un prefijo válido $s_1<\dots<s_j$; faltan $r=n-j$ términos. Sea $P_a=s_1+\dots+s_a$ y

- $D=\{P_b-P_a: a<b\le j\}$, las sumas de segmento del prefijo;
- $B=\{b\ge 1:\ (P_j-P_a)+b\in D \text{ para algún } 0\le a\le j\}$; contiene a $D$ (tómese $a=j$);
- $C=\{v: s_j<v\le N,\ v\notin D\}$, los valores *libres*;
- para $u<w$ en $C$ hay *arista* $u\to w$ si $u+w\notin D$; $L(u)$ es el número de vértices del camino más largo que empieza en $u$ **y termina en $N$** ($L(u)=0$ si no hay ninguno).

Añadir $x>s_j$ da un prefijo válido si y solo si $x\notin B$: las sumas nuevas son $(P_j-P_a)+x$, distintas entre sí.

**Reglas.** Los hijos de un nodo son los $x$ que cumplen:

- **R1** (regla de cadena de jartox11, aquí con caminos que terminan en $N$), $r\ge 2$: $x\in C\setminus B$ y existe $v>x$ en $C$ con $x+v\notin B$ y $L(v)\ge r-1$.
- **R2**, $r\ge 3$: además, para ese $v$, existe $w>v$ en $C$ con $v+w\notin D$, $x+v+w\notin B$ y $L(w)\ge r-2$.
- **R3** (tramos forzados), $r\ge 3$: sea $X$ el conjunto de los $x$ que pasan R1 y R2. Si $L(x)=r$ para todo $x\in X$, se definen $Q_1=X$, $Q_2=\{v: L(v)=r-1,\ \exists x\in Q_1,\ x<v,\ x+v\notin B\}$ y $Q_{i+1}=\{w: L(w)=r-i,\ \exists u\in Q_i,\ u<w,\ u+w\notin D\}$. Si $Q_i=\{g_i\}$ para todo $i$ de un tramo $a..b$, se forman las sumas $g_u+\dots+g_v$ ($a\le u<v\le b$) y, si $a=1$, también $(P_j-P_k)+g_1+\dots+g_v$ ($k<j$, $v\le b$). Si alguna está en $D$, o dos coinciden, o una coincide con un término forzado, el nodo **no tiene hijos**.
- $r=1$: el único hijo posible es $x=N$, si $N\in C\setminus B$.

La versión sin restricción (usada solo en los controles de §5) quita «y termina en $N$» de $L$ y, con $r=1$, admite todo $x\in C\setminus B$; los lemas valen igual. No se usa ninguna simetría: invertir una sucesión creciente no da otra creciente.

**Lema 1 (a).** Sea $s_1<\dots<s_n=N$ válida y $t_i=s_{j+i}$. Entonces $t_1$ pasa R1 y R2 en el nodo $s_1,\dots,s_j$.
*Prueba.* Todo segmento de la sucesión completa que no está dentro del prefijo tiene suma fuera de $D$. Aplicado a los segmentos de un término: $t_i\in C$. A los de dos: $t_i+t_{i+1}\notin D$, así que $t_i\to t_{i+1}$ es arista y $t_i,\dots,t_r=N$ es un camino que termina en $N$: $L(t_i)\ge r-i+1$. A los segmentos $s_{a+1},\dots,s_j,t_1$: $t_1\notin B$. A $s_{a+1},\dots,t_2$ y a $t_1,t_2$: $t_1+t_2\notin B$. A $s_{a+1},\dots,t_3$ y a $t_1,t_2,t_3$: $t_1+t_2+t_3\notin B$. Basta tomar $v=t_2$, $w=t_3$. $\square$

**Lema 2 (a).** En las condiciones de R3, $t_i\in Q_i$ para todo $i$.
*Prueba.* $t_1\in X$ por el lema 1, luego $L(t_1)=r$. Una arista $u\to w$ da $L(u)\ge L(w)+1$ (se antepone $u$ a un camino que termina en $N$), así que $L(t_i)\le r-i+1$; con el lema 1, $L(t_i)=r-i+1$. La pertenencia a $Q_i$ sale por inducción de $t_1+t_2\notin B$ y $t_i+t_{i+1}\notin D$. $\square$

**Lema 3 (a) (R3 no pierde soluciones).** Si $Q_i=\{g_i\}$ en un tramo, toda solución bajo el nodo tiene $t_i=g_i$ ahí (lema 2). Las sumas que forma R3 son sumas de segmentos distintos de esa solución, ninguno dentro del prefijo; deben ser distintas entre sí, distintas de los términos $g_i$ y no estar en $D$. Si no, no hay solución bajo el nodo. $\square$

**Lema 4 (a) (escalera).** Si no hay sucesión válida de $n-1$ términos en $\{1,\dots,M-1\}$, no la hay de $n$ términos en $\{1,\dots,M\}$: quitando el último término quedaría una. Y si no la hay de $n$ términos en $\{1,\dots,N-1\}$, toda válida de $n$ términos en $\{1,\dots,N\}$ tiene $a_n=N$. $\square$

Por los lemas 1–3, una búsqueda en profundidad que visita todos los hijos alcanza toda sucesión válida con $a_n=N$. Por el lema 4, las búsquedas con $a_{32}=N$ para $N=87,88$, encadenadas desde la base $N=86$, prueban que no hay ninguna en $\{1,\dots,88\}$.

Dos detalles de implementación que no cambian el árbol: (i) un hijo $x$ tiene $L(x)\ge r$ (arista $x\to v$), así que solo se prueban los $x$ con $L(x)\ge r$; (ii) la tabla de $L$ del padre se reutiliza en el hijo cuando ninguna suma nueva quita un valor libre ni la única arista que realiza algún $L(u)$; si no, se recalcula entera.

## 5. Método y comprobaciones

Programas (en `codigo/`): **Q** (`segQ2.c`, conjuntos de bits, 3 hilos; `segQ_v1.c` es su primera versión, mismas reglas); **B** (`segB.c`, escrito aparte desde el enunciado de las reglas, tablas de bytes, forma de regla de Golomb, hijos en orden decreciente; admite niveles de reglas 1, 2, 3); **pure.c** (retroceso sin ninguna poda); `brute.py` y `check.py` (literales). Cada búsqueda se corta en profundidad 2: una *tarea* por par $(s_1,s_2)$ admitido, con una línea de registro.

1. **Testigo.** `check.py` calcula las 528 sumas y confirma que son distintas; lo mismo para los testigos de $n=3..31$. Rechaza los controles `1 2 3` y `1 2 4 4`.
2. **Reglas contra fuerza bruta.** `brute.py` (todas las combinaciones) da el número de sucesiones válidas para $n\le 9$, $N\le 19$ (98 casos); `pure.c` coincide. Q (con y sin $a_n=N$, rutas de 64 y de 128 bits) coincide en los 182 casos probados. Para $n=10..18$ y $N\le A(n)+3$ (155 casos), el número de sucesiones válidas con último término exactamente $N$ coincide entre `pure.c`, Q y B. R3 nunca perdió una solución.
3. **Q y B, nodo a nodo.** Para $n=3..27$, B (reglas 1–3) y Q dan «ninguna» en $A(n)-1$ con el **mismo número de nodos** y encuentran una sucesión en $A(n)$ (50 ejecuciones). Además B da «ninguna» en $(28,74)$ con 1 570 215 831 nodos y en $(29,78)$ con 5 098 944 210 nodos (1274 tareas, en tres procesos), los mismos totales que Q. B encuentra una sucesión en $(28,75)$ (válida según `check.py`); su búsqueda en $(29,79)$ no se terminó. B con solo R1 reproduce los recuentos publicados por jartox11 para $n\le 25$ (p. ej. 82 645 en $(19,40)$ y 71 891 379 en $(25,62)$).
4. **Valores conocidos.** Q sin restricción da «ninguna» en $A(n)-1$ y encuentra una sucesión en $A(n)$ para todo $n=3..29$. Para $n=30$: Q da «ninguna» en $(30,81)$ (9 910 832 286 nodos, 1377 tareas). Para $n=31$: Q da «ninguna» en $(31,85)$ (31 135 757 823 nodos, 1539 tareas, registro verificado igual que en el punto 5), que es la base de la escalera; el testigo publicado de $A(31)=86$ pasa `check.py`.
5. **Registros de $(32,87)$ y $(32,88)$.** `verify_log.py` comprueba que cada tarea que enumera B aparece exactamente una vez, con veredicto «none», y que el total de nodos cuadra: 1595 y 1652 tareas, correcto.
6. **Muestras con B.** B repitió 90 tareas de $(32,87)$ (clases 7, 19 y 40 módulo 53 de la lista de tareas; 854 561 694 nodos, el 2,9 %) y 112 tareas de $(32,88)$ (clases 3, 11, 27 y 41 módulo 59; 3 149 123 563 nodos, el 6,3 %): mismo veredicto y mismo número de nodos que Q en las 202 tareas.
7. **Tabla incremental.** Una compilación de control (`-DCHECKTAB`, en una variante no usada en producción) comparó tablas de $L$ con las calculadas desde cero en más de $2{,}6\cdot10^8$ nodos; el motor de producción solo comparte o recalcula, y da los mismos recuentos que `segQ_v1.c` (sin compartir) en todos los casos probados.
8. **Tercer programa** (`tercero.c`, escrito aparte a partir de los lemas; solo usa R1 y R2, no R3). Enumera por su cuenta las tareas: coinciden con las de los registros salvo una en cada caso, $(56,57)$ para $N=87$ y $(57,58)$ para $N=88$, que Q descarta con R3; el tercer programa las recorre y tampoco encuentra nada. Además repitió 60 tareas elegidas al azar de cada búsqueda, entre las que tienen de 2000 a 1 500 000 nodos: «ninguna» en las 120, con un número de nodos nunca menor que el de Q, como debe ser sin R3. Salidas en `datos/tercero_32_87.txt` y `datos/tercero_32_88.txt`.

**Qué descansa en un solo programa.** Los veredictos «ninguna» de $(32,87)$ y $(32,88)$ completos los produjo solo Q (las 58 primeras tareas de $(32,87)$ con `segQ_v1.c`, el resto con `segQ2.c`). B los confirma solo en las muestras del punto 6 (202 de 3247 tareas), y el tercer programa en las del punto 8. La base $A(31)=86$ la dan dos programas de jartox11 y Q. Ningún humano revisó las pruebas ni el código.

## 6. Qué queda abierto

La pregunta $f(N)=o(N)$ no se toca. Siguiente valor: $A(33)\ge 90$. No se contaron las sucesiones extremas de $n=32$. Una segunda ejecución completa de $(32,88)$ con un programa independiente (unas 12 horas de un núcleo con B) cerraría la dependencia de un solo motor.

## 7. Reproducir

```
cc -O3 -march=native -DLASTN -o segQ2L segQ2.c -lpthread    # con a_n = N
cc -O3 -march=native -o segQ2 segQ2.c -lpthread             # sin restricción
cc -O2 -DLASTN -o segBL segB.c ; cc -O2 -o segB segB.c ; cc -O2 -o pure pure.c
./segQ2L 32 87 2 first 3 L_32_87.log    # RESULT none 32 87 nodes=29398045857
./segQ2L 32 88 2 first 3 L_32_88.log    # RESULT none 32 88 nodes=49853389572
./segQ2L 32 89 2 first 3 L_32_89.log    # RESULT found 32 89 ... (testigo)
./segQ2 31 85 2 first 3 Q_31_85.log     # RESULT none 31 85
python3 verify_log.py 32 88 L_32_88.log ./segBL
./segBL 32 87 3 count 53 7 > B.log ; python3 cmp_sample.py L_32_87.log B.log
echo "2 7 8 ... 88 89" | python3 check.py
```

En un Mac de 12 núcleos muy cargado, con 3 hilos: 38 min $(32,87)$, 70 min $(32,88)$, 24 min hasta el testigo de $(32,89)$. Los registros están en `datos/`.
