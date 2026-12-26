# Erdős #665: $f(n)$ en la ventana sin plano proyectivo de orden 10: 13 de los 18 valores de $92\le n\le 109$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos665 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial (valores exactos y cotas). La pregunta de Erdős y Larson sigue abierta. Parte de los valores se deduce de bibliografía antigua de diseños; se dice cuál en §2 y §3.

## 1. Enunciado y notación

Un *diseño equilibrado por pares* (PBD) propio sobre $n$ puntos es una familia de bloques $A$, $2\le|A|<n$, tal que cada par de puntos está en exactamente un bloque. $f(n)$ es el mayor valor posible del tamaño mínimo de bloque. Se pregunta si $f(n)\ge\sqrt n-C$.

$r_x$ = número de bloques por $x$; $K$ = tamaño máximo de bloque; "bloques $\ge k$" = todos los bloques tienen al menos $k$ puntos.

- (H1) Si $x\notin B$, entonces $r_x\ge|B|$ y exactamente $r_x-|B|$ bloques por $x$ son disjuntos de $B$.
- (H2) $n-1=\sum_{C\ni x}(|C|-1)$. Con bloques $\ge k$: $n-1=(k-1)r_x+e_x$, $e_x=\sum_{C\ni x}(|C|-k)$. Llamo *tipo* de $x$ al par $(r_x,e_x)$.
- **Lema 1.** Con bloques $\ge k$: $(k-1)K\le n-1$ (tómese $x$ fuera de un bloque máximo).

## 2. Qué se sabía

- Informe del sitio (julio de 2026): $f(n)$ exacto para $3\le n\le21$.
- DavidDiazMerino (envío xc727d): $f$ exacto en $q^2\le n\le q^2+q+1$, $q\ge4$ potencia de primo.
- backlands420 (envío uxfgq2; repositorio `backlands420/erdos-665-exact-intervals`, commit 66ee1df): $f$ exacto en $q^2-q\le n\le q^2+q+1$, $q$ potencia de primo, usando la clasificación de Batten (1980) de espacios lineales con rectas de tamaño $\{m-1,m,m+1\}$. Su texto dice que fuera de esos intervalos no afirma nada.
- La tabla pública cubre así $3\le n\le31$, $42\le n\le91$, $110\le n\le133$, … Quedan fuera las ventanas de $q=6$ ($32..41$) y $q=10$ ($92..109$), donde no hay plano del orden adecuado. El 25 dic 2026 a las 14:56 CET no encontré nada sobre ellas en la página del problema, sus dos envíos ni GitHub (búsquedas de repositorios "erdos 665", "erdos-665", "erdos665" y de issues; una búsqueda web sobre PBD con bloques $\ge5$ y $\ge6$).
- **Después** (25 dic, 16:31 UTC), David Balsa publicó en GitHub `davidbp87-droid/erdos-665-f32-41` (texto escrito por IA, Muse Spark) la ventana $q=6$ completa: $f=4$ en $32,33$ y $f=5$ en $34..41$, con cotas superiores tomadas de los teoremas 26 y 28 de la tesis de Ling (1996) y diseños explícitos salvo para $n=34$. En $32,33$ y $35..41$ coincide conmigo. **En $n=34$ no:** su $f(34)\ge5$ no trae diseño y se apoya en leer la lista de excepciones del teorema 26 como «$[32,34)=\{32,33\}$». La lista publicada de Ling, Zhu, Colbourn y Mullin (siguiente punto) excluye $v=34$ incluso con bloques de 5 a 9, y mis dos búsquedas (Teorema B) tampoco encuentran ese diseño: $f(34)=4$. Repasado el 26 dic 2026 a las 10:30 CET: el sitio sigue listando solo los dos envíos de arriba.
- **Revisión del sitio del envío de Balsa** (`d8nlll`, revisado el 26-12-2026, REFUTED; lo vi a las 21:20 CET): el árbitro del sitio llegó por su cuenta a $f(34)=4$ (lista de excepciones de Ling leída como intervalo cerrado, más un argumento de recuento para bloques de tamaño 8) y dio por buenos los otros nueve valores. Así que la corrección $f(34)=4$ **ya es pública** por esa vía y no la reclamo como nueva; mi Teorema B es solo otra prueba, independiente, del mismo hecho.
- Bibliografía de diseños que el sitio no cita: Ling, Zhu, Colbourn y Mullin: un PBD con tamaños de bloque en $\{5,\dots,9\}$ existe para todo $v\ge10$ salvo $v\in[10,20]\cup[22,24]\cup[27,29]\cup[32,34]$. Lo leí citado (Lema 2.5 de Zhu–Ge, arXiv:1202.6447, donde el último intervalo está impreso cerrado, $[32,34]$); no consulté el original. Con el Lema 1 esto ya da $f\le4$ en $32,33,34$ y $f\ge5$ en $35..41$. Para bloques $\ge8$ existen tablas de Bennett–Zhu y Greig (*Some pairwise balanced designs*, Electron. J. Combin. 1999) que no pude consultar y que podrían contener parte de la ventana $q=10$.
- Tarry (1900): no hay dos cuadrados latinos ortogonales de orden 6. Lam, Thiel y Swiercz (1989): no hay plano proyectivo de orden 10.

## 3. Resultados

**Teorema 1 (ventana $q=6$).** $f(32)=f(33)=f(34)=4$ y $f(n)=5$ para $35\le n\le41$.

**Teorema 2 (ventana $q=10$).** $f(n)\le9$ para $92\le n\le109$. Además $f(n)=9$ para $n\in\{99,100,101,102,103,108,109\}$; $f(n)=8$ para $93\le n\le98$; y $8\le f(n)\le9$ para $n\in\{92,104,105,106,107\}$.

Con los resultados públicos, $f(n)$ queda determinado para todo $3\le n\le91$.

Etiquetas:
- (a) Cotas superiores $f\le5$ en $32..41$ y $f\le9$ en $92..109$ (Teoremas A y C), salvo: (b) $n=36,37$ usan Tarry; $n=100,101$ usan Lam–Thiel–Swiercz.
- (a)+(d) Construcciones dentro de $PG(2,7)$ y $PG(2,11)$ (ficheros `datos/pbd_n*.txt`).
- (a)+(d) $f\le4$ en $32,33,34$ (Teorema B): reducción a mano y tres búsquedas exhaustivas pequeñas.
- (b) $f\le8$ en $93..98$: es el argumento de backlands420 para su fila $s=-q+3,\dots,-2$, que no usa que $q$ sea potencia de primo, aplicado a $q=10$; depende del teorema de Batten tal como lo leyeron backlands420 y el árbitro del sitio (yo no lo he leído, y el árbitro advierte de que para $m<23$ se apoya en una lectura del resumen).

**Lo nuevo es**, respecto a lo publicado en el sitio y en GitHub: (1) los valores de $f(n)$ en la ventana $q=10$ (13 de 18 exactos, cota $\{8,9\}$ en el resto), que nadie cubre; (2) en la ventana $q=6$ no reclamo nada: Balsa publicó antes que yo nueve de los diez valores, y el árbitro del sitio, al revisar su envío `d8nlll`, ya corrigió $f(34)=4$; aquí solo hay otra prueba de ese valor, que no depende de leer bien una tesis. Respecto a la teoría de diseños es poco: en la ventana $q=6$ los valores se deducen de Ling–Zhu–Colbourn–Mullin (y, para 33 y 34, también de Batten), y aquí solo se añade una prueba independiente y comprobable más la cota $f\le5$; en la ventana $q=10$ no encontré enunciados estos valores, pero las construcciones son truncaciones estándar de planos y las cotas son elementales o se apoyan en Batten y Lam, así que pueden ser conocidos.

## 4. Pruebas de los lemas

**Teorema A** (no hay PBD con bloques $\ge6$ para $32\le n\le41$). Por el Lema 1, $5K\le n-1\le40$: $K\le8$, y $K\ge7$ exige $n\ge36$. Un punto con $r_x=6$ está en todos los bloques de tamaño $\ge7$ (H1).
- $K=6$: $5\mid n-1$, $n\in\{36,41\}$. $n=36$: sería un plano afín de orden 6 (Tarry). $n=41$: $b=41\cdot8/6\notin\mathbb Z$.
- $K=8$: $n=41$ y todo $x\notin B$ tiene tipo $(8,0)$: solo bloques de 6. Los bloques $\ne B$ por $y\in B$ tienen entonces 6 puntos y reparten los 33 puntos de fuera en grupos de 5: imposible.
- $K=7$, $n=36$: tipos $(7,0)$, $(6,5)$. Los 7 puntos de $B$ son $(6,5)$: cada uno está en cinco bloques de 7 y, por tener $r=6$, en todos los bloques de 7; dos bloques de 7 compartirían 7 puntos.
- $K=7$, $n=37$: tipos $(7,1)$, $(6,6)$. Si $z$ es $(6,6)$, sus seis bloques de 7 parten el resto en 6 clases de 6 y todo otro bloque tiene 6 puntos (no pasa por $z$) y corta una vez cada clase: un $TD(6,6)$, es decir 4 cuadrados latinos ortogonales de orden 6 (Tarry). Si no hay tal $z$, cada punto está en exactamente un bloque de 7 y $7\nmid37$.
- $K=7$, $n=38,39,40$: tipo único $(7,e)$, $e=2,3,4$; cada punto está en $e$ bloques de 7 y $7b_7=en=76,117,160$: imposible.
- $K=7$, $n=41$: $15b_6+21b_7=820$ y $3\nmid820$. $\square$

**Teorema C** (no hay PBD con bloques $\ge10$ para $92\le n\le109$). El mismo esquema con $9K\le n-1$.
- $n\le99$: $K=10$, luego $9\mid n-1$: no.
- $n=100$: $K=10$ da un plano afín de orden 10 (Lam). $K=11$: tipos $(11,0)$, $(10,9)$; los 11 puntos de $B$ son $(10,9)$ y están en todos los bloques de 11: imposible.
- $n=101$: $9\nmid100$, luego $K=11$; tipos $(11,1)$, $(10,10)$. Un punto $(10,10)$ da un $TD(10,10)$, es decir 8 cuadrados latinos ortogonales de orden 10, que se completan a 9 (hecho clásico) y dan un plano de orden 10 (Lam). Si no lo hay, cada punto está en un único bloque de 11 y $11\nmid101$.
- $102\le n\le108$: $9\nmid n-1$, luego $K=11$; tipo único $(11,e)$ con $e=n-100$; $11b_{11}=en$ y $11\nmid en$.
- $n=109$: $K=10$: $b=109\cdot12/10$. $K=12$: fuera de $B$ todo es $(12,0)$, así que todo bloque $\ne B$ tiene 10 puntos y $9\nmid97$. $K=11$: $45b_{10}+55b_{11}=5886$, $5\nmid5886$. $\square$

**$f\le8$ en $93..98$ (b).** Con bloques $\ge9$: $8K\le97$, $K\le12$. $K=12$ exige $n\in\{97,98\}$. $n=97$: todo bloque $\ne B$ tiene 9 puntos y $8\nmid85$. $n=98$: cada punto de fuera está en un único bloque de 10, que corta a $B$; esos bloques reparten los 86 puntos de fuera en grupos de 9: imposible. Luego los tamaños están en $\{9,10,11\}$ y el teorema de Batten con $m=10$ no deja ningún espacio lineal con entre $m^2-m+3=93$ y $m^2-2=98$ puntos. (Argumento de backlands420.)

**Construcciones.** En un plano proyectivo de orden $p$, si toda recta corta a $X$ en $0$, $1$ o $\ge k$ puntos, las trazas de tamaño $\ge2$ forman un PBD sobre $X$ con bloques $\ge k$. *Haz:* $k$ rectas completas por un punto $c$ (sin $c$) más $t_j\in\{0,1\}\cup[k,p]$ puntos en otras rectas por $c$: $n=kp+\sum t_j$. *Polígono:* complemento de $m$ rectas en posición general, conservando a lo sumo un punto no vértice de cada una: las demás rectas pierden a lo sumo $m$ puntos.
- $PG(2,7)$: haz $k=5$: $n=35,36,37,38,40,41$; triángulo con un punto conservado por lado: $n=39$ (rectas de 5, 6, 7); haz $k=4$: $n=32,33,34$.
- $PG(2,11)$, $k=9$: haz: $n=99,100,101,102,108,109$; triángulo: $n=103$. $k=8$: haz: $n=92,96,97,98,104,105,106,107$; cuatro rectas: $n=93,94,95$.

**Teorema B** (no hay PBD con bloques $\ge5$ para $n=32,33,34$).

*Lema 2: $K=7$.* $4K\le33$ da $K\le8$. $K=8$: todo $x\notin B$ tiene $r=8$; $n=32$: no hay tal tipo; $n=33$: tipo $(8,0)$, y $y\in B$ repartiría 25 puntos en grupos de 4; $n=34$: tipo $(8,1)$, cada punto de fuera está en un único bloque de 6, que corta a $B$: 26 puntos en grupos de 5. $K=5$: $n(n-1)/20\notin\mathbb Z$. $K=6$: $n=32$: todo punto es $(7,3)$ y $5b_5=4\cdot32$; $n=33$: $5b_5=264-5n_7$; $n=34$: $15b_6+10b_5=561$.

Sea $B$ un bloque de 7. Los bloques $\ne B$ por $y\in B$ parten los $n-7$ puntos de fuera en $r_y-1$ partes de tamaño 4, 5 o 6. Si $r_y=6$, todo bloque de 7 pasa por $y$, luego ningún otro punto de $B$ tiene una parte de tamaño 6 (regla R). Un bloque disjunto de $B$ consta de puntos con $r=8$ (H1), que solo existen para $n=33$ (tipo $(8,0)$) y $n=34$ (tipo $(8,1)$). `aritmetica_lemas.py` enumera las soluciones de $\sum_{y\in B}\sum_{\rm partes}\binom s2+10d_5+15d_6=\binom{n-7}2$ ($d_5,d_6$ = bloques de 5 y 6 disjuntos de $B$), aplica R y deja:

*Lema 3 ($n=32$).* Solución única: $y_1,y_2$ con cinco bloques de 6; $y_3,\dots,y_7$ con un bloque de 6 y cinco de 5; nada evita a $B$. Los bloques por $y_1$, $y_2$ dan una cuadrícula $5\times5$ de los 25 puntos de fuera; cada uno de estos es $(7,3)$ y está en un único bloque de 6 por algún $y_i$, $i\ge3$: cinco transversales disjuntas, o sea un cuadrado latino $L$ de orden 5. Los 25 bloques de 5 restantes son 4-conjuntos de celdas con filas, columnas y símbolos distintos (los de $y_i$ parten las 20 celdas de símbolo $\ne i$) que cubren una vez cada par de celdas en posición general. Búsqueda en los 56 cuadrados reducidos: **no existe**.

*Lema 4 ($n=33$).* Solución única: cada punto de $B$ está en dos bloques de 7 y cinco de 5, y un único bloque $C$ (5 puntos, tipo $(8,0)$) evita a $B$. Vale para todo bloque de 7: hay 8 bloques de 7 que se cortan dos a dos (vértices de $K_8$; los 28 puntos son las aristas) más $C$. Los 7 bloques $\ne C$ por cada $w\in C$ son emparejamientos perfectos que forman una 1-factorización. Hacen falta cinco 1-factorizaciones de $K_8$ cuyos emparejamientos, tomados de dos distintas, compartan a lo sumo una arista. Búsqueda: **no existe**.

*Lema 5 ($n=34$).* Dos soluciones. (ii) Un bloque $C$ de 6 evita a $B$ y cada punto de $B$ está en tres bloques de 5: cada $w\in C$ es $(8,1)$ y está en siete bloques de 5, que cortan a $B$; son 42 bloques distintos, pero $B$ solo admite $7\cdot3=21$. (i) Un bloque $C$ de 5 evita a $B$ (sus puntos son todos los de $r=8$) y cinco puntos de $B$ están en un segundo bloque de 7. Vale para todo bloque de 7; un punto está en a lo sumo dos ($2t_7+t_6=5$), el grafo de intersección de los $m$ bloques de 7 es 5-regular y $4{,}5m\le29$: $m=6$. Esqueleto: seis bloques de 7 que se cortan dos a dos (15 puntos $P_{ij}$, 12 puntos $Q$ propios), $s_1,s_2$ y $C$. Los demás bloques (11 de 6 y 26 de 5) cortan una vez cada bloque de 7 y cubren 425 pares. Salvo simetrías del esqueleto, el bloque por $s_1,s_2$ es $\{s_1,s_2,P_{01},P_{23},P_{45}\}$, $\{s_1,s_2,P_{01},P_{23},Q_4,Q_5\}$ o $\{s_1,s_2,w,P_{01},P_{23},P_{45}\}$. Búsqueda en los tres casos: **no existe**.

## 5. Método y comprobaciones

- Construcciones: `construir_pbd.py` y `ventana10.py` (coordenadas sobre $\mathbb F_7$, $\mathbb F_{11}$) y, escritos aparte, `singer_pbd.c` y `ventana10_b.c` (planos obtenidos de conjuntos de diferencias módulo 57 y 133 que el programa busca) construyen los 28 diseños y cuentan cada par; `verificar_pbd.c` relee los ficheros: PBD propio con el mínimo anunciado en todos.
- $n=32$: `n32_a.py` y `n32_b.c` (cobertura exacta con condición más débil): 0 soluciones. Control en órdenes 3 y 4: 1 y 6 soluciones en ambos (son PBD con bloques $\ge3$ sobre 14 puntos y $\ge4$ sobre 22, coherente con los valores públicos $f(14)=3$, $f(22)=4$).
- $n=33$: `n33_a.c` (6240 1-factorizaciones; 1728 pares compatibles, 192 ternas, 0 cuaternas) y `n33_b.py` (cobertura exacta de los 210 pares de aristas disjuntas, sin exigir 1-factorizaciones): 0. Control de `n33_b.py` en $K_6$: halla la solución.
- $n=34$: `n34_a.c` (enlaces danzantes) y `n34_b.c` (retroceso por pares): 0 soluciones en los tres casos, en ambos. `n34_b.c` también sin exigir que los bloques corten a los de 7: 0 en los dos primeros casos (el tercero se interrumpió a los 15 minutos sin terminar). Control de `n34_b.c`: cuenta 165888 completaciones de cinco rectas concurrentes a $PG(2,4)$, igual con dos órdenes de ramificación. Una pasada de `n34_a.c` sin reducir por simetría se interrumpió a los 12 minutos sin terminar: no aporta nada.
- `aritmetica_cotas.py`, `aritmetica_lemas.py` y `aritmetica_ventana10.py` repasan la aritmética de casos.

- **Comprobación independiente** (Claude Opus 5.5).
  - Releí a mano el Teorema A, el Teorema C y el argumento de $f\le8$ en $93..98$. Rehíce cada caso: tipos de punto, (H1), divisibilidad y los usos de Tarry, Lam–Thiel–Swiercz y la completación de $n-2$ cuadrados latinos ortogonales.
  - Un programa propio, escrito sin leer los de arriba (`codigo/comprobacion_independiente.py`, salida en `datos/comprobacion_independiente.txt`), relee los 28 ficheros `datos/pbd_n*.txt`. En todos, cada par de puntos está en exactamente un bloque, todos los bloques son propios y el mínimo es el anunciado.
  - Por el desacuerdo con Balsa en $n=34$ (§2), el 26 dic recompilé y volví a correr `n34_a` y `n34_b` en los tres casos del Lema 5: «no existe» en todos (12 s y 30 s como máximo), y el control de `n34_b` vuelve a dar 165888. Son los programas del texto, no uno mío. No he repetido las búsquedas de $n=32,33$. El resultado coincide con las excepciones $[32,34]$ de Ling–Zhu–Colbourn–Mullin, que leí en el PDF de Zhu–Ge.

Límites: nadie ha revisado a mano las reducciones del Teorema B; el Teorema B depende de búsquedas por ordenador; `n34_a.c` no tiene control positivo propio; $f\le8$ en $93..98$ depende de un teorema que no he leído.

## 6. Qué queda abierto

$f(n)\in\{8,9\}$ para $n=92,104,105,106,107$ (dentro de $PG(2,11)$ no encontré conjuntos con mínimo 9, sin prueba de que no existan; para $n=92$ los tamaños serían $\{9,10,11\}$ y bastaría leer la lista de Batten). Las ventanas siguientes ($q=12$: $134..155$, etc.) tropiezan con la existencia de planos de orden 12. La pregunta de Erdős sigue abierta.

## 7. Reproducir

```
cd codigo
python3 construir_pbd.py; python3 ventana10.py     # escriben ../datos/pbd_n*.txt
cc -O2 -o verificar_pbd verificar_pbd.c
for n in $(seq 32 41) $(seq 92 109); do ./verificar_pbd $n ../datos/pbd_n$n.txt; done
cc -O2 -o singer_pbd singer_pbd.c && ./singer_pbd
cc -O2 -o ventana10_b ventana10_b.c && ./ventana10_b
python3 aritmetica_cotas.py; python3 aritmetica_lemas.py; python3 aritmetica_ventana10.py
python3 n32_a.py 5; cc -O3 -o n32_b n32_b.c && ./n32_b 5
cc -O3 -o n33_a n33_a.c && ./n33_a; python3 n33_b.py 8
cc -O3 -o n34_a n34_a.c
./n34_a 1 27 28 0 9 14; ./n34_a 1 27 28 0 9 23 25; ./n34_a 1 27 28 29 0 9 14
cc -O3 -o n34_b n34_b.c && ./n34_b pg4 0 1
./n34_b n34 1 0 0 1 19 28 33; ./n34_b n34 1 0 0 1 19 28 15 17; ./n34_b n34 1 0 0 1 2 19 28 33
```
