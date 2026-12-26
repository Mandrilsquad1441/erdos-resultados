# Erdős #563: las filas $n=14$ y $n=15$ de $F(n,\alpha)$ completas, las filas $n=16$ y $n=17$ salvo un intervalo, y cuatro celdas de $n=18$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos563 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, finito. Cierra las dos celdas abiertas de la fila $n=14$ con una prueba a mano de media página, y da valores exactos nuevos para $n=15,\dots,18$ (unos con prueba a mano, tres por búsqueda exhaustiva con dos programas, confirmadas por un tercero escrito aparte por otra instancia). **No** dice nada sobre la pregunta del problema, que es asintótica ($F(n,\alpha)\sim c_\alpha\log n$).

## 1. Enunciado y notación

Se colorean de rojo y azul las aristas de $K_n$. $F(n,\alpha)$ es el menor $m$ tal que alguna coloración tiene, en todo conjunto $X$ de al menos $m$ vértices, más de $\alpha\binom{|X|}{2}$ aristas de cada color ($F=n+1$ si ninguna coloración sirve).

Como en el informe del sitio y en los envíos anteriores, escribo
$$q(n,m)=\max_{\text{coloraciones de }K_n}\ \min_{|X|=m}\ \min\{\text{rojas}(X),\ \text{azules}(X)\}.$$
$G$ es el grafo de las aristas rojas, $E$ su número de aristas, $d(v)$ el grado rojo y $e(S)$ el número de aristas rojas dentro de $S$.

Tres hechos elementales, ya usados en los trabajos citados en la sección 2:

- **(L1) Promedio.** Si $|X|=m+1$, cada arista de $X$ está en $m-1$ de los $m+1$ subconjuntos de $m$ vértices, así que $(m-1)\,e(X)=\sum_{v\in X}e(X\setminus v)$. Por tanto, si todo $m$-conjunto tiene al menos $t$ aristas de cada color, todo $(m+1)$-conjunto tiene al menos $\lceil (m+1)t/(m-1)\rceil$. En particular $q(n,m)\le\lfloor (m-1)\,q(n,m+1)/(m+1)\rfloor$.
- **(L2) Monotonía.** Borrar un vértice conserva la propiedad, luego $q(n+1,m)\le q(n,m)$.
- **(L0) Reducción.** Por (L1), $F(n,\alpha)=\min\{m\le n:\ q(n,m)>\alpha\binom m2\}$.

Uso además la identidad $e(V\setminus S)=E-\sum_{v\in S}d(v)+e(S)$, que traduce una condición sobre los conjuntos grandes en una condición sobre sus complementarios pequeños.

## 2. Qué se sabía (búsqueda del 25-12-2026; última comprobación del sitio y de GitHub el 25-12-2026 a las 19:56 CET, 18:56 UTC; repetida el 26-12-2026 a las 10:05 y a las 11:50 CET: solo se añadió el envío `1gfe7y` de Aleznox, citado abajo, que no toca estos valores)

- **Informe del sitio** (/report/563, 27-07-2026): tabla para $n\le7$ y la reducción (L0).
- **jartox11** (uedkya) y **Danzper** (kxvz8u), 21-12-2026: $F(n,\alpha)$ completo para $8\le n\le13$. El repositorio de Danzper da además $F(n,\alpha)$ para $n=14,15$ cuando $\alpha<5/12$ y para $n=16,17$ cuando $\alpha<5/14$, a partir de sus números de Ramsey de conjuntos ($R(8,18)=15$, $R(8,19)\ge18$, $R(9,21)=14$, $R(9,22)\ge16$, …). De ahí salen $q(14,9)=q(15,9)=15$ y $q(16,8)=q(17,8)=10$, que uso como datos.
- **Ivaj** (wp6psw, 22-12-2026, Lean): fórmula exacta de $F(n,\alpha)$ para todo $n\ge6$ cuando $\alpha$ está a distancia $O(1/n^2)$ de $1/2$. Para $n=14,\dots,17$ equivale a: $q(14,13)=38$, $q(14,14)=45$; $q(15,13)=38$, $q(15,14)=45$, $q(15,15)=52$; $q(16,14)=44$, $q(16,15)=52$, $q(16,16)=60$; $q(17,14)=44$, $q(17,15)=52$, $q(17,16)=60$, $q(17,17)=68$; $q(18,17)=67$, $q(18,18)=76$.
- **David Balsa** (bk5szu, 24-12-2026): fila $n=14$, $q(14,m)=0,1,2,4,7,11,15,\ 20\text{–}21,\ 25\text{–}27,\ 31\text{–}32,\ 38,\ 45$ para $m=3,\dots,14$; es decir, $F(14,\alpha)$ para $\alpha<4/9$. La cota $q(14,10)\ge20$, $q(14,11)\ge25$ viene de dos $K_7$ disjuntos.
- **Aleznox** (repositorio `Aleznox/erdos-563`, 25-12-2026, 11:16 UTC; en este sitio, envío `1gfe7y`, VERIFIED, publicado el 26-12-2026): $q(14,12)=32$. Dice expresamente que quedan abiertas $q(14,10)\in\{20,21\}$ y $q(14,11)\in\{25,26,27\}$.
- **rolottr / N. F. Martini** (je3m83, ghq7yp, ttrmnp; el último del 25-12-2026): cotas inferiores uniformes de $F(n,\alpha)$ en Lean (ventanas simétricas y segundo momento). No dan valores de $q(n,m)$ para $n\ge14$.
- **No encontré** en ningún sitio los valores $q(14,10)$, $q(14,11)$, ni $q(n,m)$ para $n=15,16,17$ y $10\le m\le 13$ ($m\le 12$ si $n=15$), ni $q(18,m)$ para $13\le m\le16$. La tabla de Danzper termina en $n=17$. Busqué en la página del problema y sus 7 envíos, en GitHub (repositorios «erdos 563» por fecha de actualización; los repositorios recientes de rolottr, Aleznox, davidbp87-droid, Danzper, jartox11, Ivaj1, backlands420, Javilop; búsqueda de código de «q(14,11)», «q(15,12)» y «F(15»), en la wiki de plasma-ai/erdos (#563 abierto, sin reclamaciones) y en las filas de MathMining. No pude consultar los artículos antiguos de Harborth y Mengersen sobre números de Ramsey de conjuntos; tratan conjuntos de 5 o 6 vértices, no los de 10 a 13 vértices de aquí, pero no lo he comprobado.

**Lo nuevo es** (i) $q(14,11)=25$ y $q(14,10)=20$, con prueba a mano, que completan la fila $n=14$: $F(14,\alpha)=11$ en $[4/9,7/15)$ y $F(14,\alpha)=12$ en $[5/11,27/55)$ eran los dos tramos sin decidir; (ii) $q(15,12)=31$, $q(15,11)=25$ y $q(15,10)=19$, que dan $F(15,\alpha)$ en todo el tramo $[5/12,19/39)$ que faltaba; (iii) para $n=16$ y $n=17$, $q(n,13)=37$, $q(n,12)=30$, $q(n,11)=24$ y $q(n,10)=19$, que dan $F(16,\alpha)$ y $F(17,\alpha)$ en $[5/14,44/91)$ salvo en $[7/18,5/12)$; (iv) $q(18,16)=59$, $q(18,15)=50$, $q(18,14)=43$ y $q(18,13)=36$, con prueba a mano, que dan $F(18,\alpha)$ en $[5/11,67/136)$. **No es mío**: las cotas inferiores de la fila 14, $q(14,12)=32$, los valores de Danzper ($m\le9$) y de Ivaj listados arriba, ni los lemas (L0)–(L2).

## 3. Resultados

Etiquetas: (a) elemental, prueba completa en la sección 4; (b) módulo un resultado citado; (d) computacional.

**Teorema 1 (a).** $q(14,11)=25$ y $q(14,10)=20$.

**Teorema 2.** $q(15,12)=31$ (a), $q(15,11)=25$ (a) y $q(15,10)=19$ (d; la cota $q(15,10)\le 20$ es (a)).

**Teorema 3.** Para $n=16$ y $n=17$: $q(n,13)=37$ (b, módulo $q(16,14)=44$ de Ivaj, que además está entre los controles de la sección 5); $q(n,12)=30$, $q(n,11)=24$ y $q(n,10)=19$ (d); y $14\le q(n,9)\le 15$ (la cota superior es pública; la inferior la da el grafo de Paley).

**Teorema 4.** $q(18,16)=59$ (a), $q(18,15)=50$ (a), $q(18,14)=43$ y $q(18,13)=36$ (a; las cotas superiores salen de $q(18,15)=50$ por (L1)).

Tabla de $q(n,m)$. Con * los valores nuevos; el resto es público (sección 2).

| $n$ | $m=8$ | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 14 | 11 | 15 | 20 * | 25 * | 32 | 38 | 45 | | | | |
| 15 | | 15 | 19 * | 25 * | 31 * | 38 | 45 | 52 | | | |
| 16 | 10 | 14–15 | 19 * | 24 * | 30 * | 37 * | 44 | 52 | 60 | | |
| 17 | 10 | 14–15 | 19 * | 24 * | 30 * | 37 * | 44 | 52 | 60 | 68 | |
| 18 | | | | | | 36 * | 43 * | 50 * | 59 * | 67 | 76 |

**Corolario (por (L0)).** Valores de $F(n,\alpha)$; cada intervalo es de $\alpha$.

- $n=14$: $10$ en $[5/12,4/9)$; $11$ en $[4/9,5/11)$; $12$ en $[5/11,16/33)$; $13$ en $[16/33,19/39)$; $14$ en $[19/39,45/91)$; $15$ en $[45/91,1/2)$. Con la tabla pública para $\alpha<5/12$, la fila queda completa.
- $n=15$: $10$ en $[5/12,19/45)$; $11$ en $[19/45,5/11)$; $12$ en $[5/11,31/66)$; $13$ en $[31/66,19/39)$; $14$ en $[19/39,45/91)$; $15$ en $[45/91,52/105)$; $16$ en $[52/105,1/2)$. Con la tabla pública para $\alpha<5/12$, la fila queda completa.
- $n=16$ y $n=17$ (la misma fila): $9$ en $[5/14,7/18)$; $9$ o $10$ en $[7/18,5/12)$; $10$ en $[5/12,19/45)$; $11$ en $[19/45,24/55)$; $12$ en $[24/55,5/11)$; $13$ en $[5/11,37/78)$; $14$ en $[37/78,44/91)$; $15$ en $[44/91,52/105)$; $16$ en $[52/105,1/2)$. Para $\alpha<5/14$ la tabla es pública. Queda sin decidir solo $[7/18,5/12)$, donde $F=9$ si y solo si $q(n,9)=15$.
- $n=18$: $13$ en $[5/11,6/13)$; $14$ en $[6/13,43/91)$; $15$ en $[43/91,10/21)$; $16$ en $[10/21,59/120)$; $17$ en $[59/120,67/136)$; $18$ en $[67/136,76/153)$ y $19$ en $[76/153,1/2)$ (estos dos últimos, de Ivaj). Para $\alpha<5/11$ no afirmo nada sobre $n=18$.

Testigos (matrices en `datos/testigos.txt`):

- **W15a**, 15 vértices, 51 aristas: todo 12-conjunto tiene entre 31 y 35 aristas rojas.
- **W15b**, 15 vértices, 51 aristas: todo 11-conjunto tiene entre 25 y 30, y todo 10-conjunto entre 19 y 26.
- **W18a**, 18 vértices, 76 aristas: mínimos $50$ y $59$ en los conjuntos de 15 y 16 vértices. **W18c**, 18 vértices, 72 aristas: mínimo $36$ en los de 13. **W18d**, 18 vértices, 76 aristas: mínimo $43$ en los de 14.
- **P17**, el grafo de Paley de 17 vértices ($i\sim j$ si $i-j$ es un cuadrado no nulo módulo 17), y **P17−v**: mínimos $19,24,30,37$ del color más escaso en los conjuntos de $10,11,12,13$ vértices, y $14$ en los de 9.

## 4. Pruebas

**Teorema 1, $q(14,11)\le25$.** Supongamos una coloración de $K_{14}$ con al menos 26 aristas de cada color en todo 11-conjunto: rojas en $[26,29]$. Por (L1), los 12-conjuntos tienen rojas en $[31{,}2;\,34{,}8]$, o sea $[32,34]$; los 13-conjuntos en $[37{,}8;\,40{,}2]$, o sea $[38,40]$; y $E\in[44{,}3;\,46{,}7]$, o sea $E\in\{45,46\}$. Cambiando los colores si hace falta, $E=45$. Con la identidad de la sección 1:

1. $d(v)\in[5,7]$ para todo $v$;
2. $d(a)+d(b)-e(ab)\in[11,13]$ para todo par;
3. $d(a)+d(b)+d(c)-e(abc)\in[16,19]$ para toda terna.

Sean $x_7,x_6,x_5$ los números de vértices de grado 7, 6, 5. De $x_7+x_6+x_5=14$ y $7x_7+6x_6+5x_5=90$ sale $x_7-x_5=6$. Por (2), dos vértices de grado 5 darían $10-e\le10<11$: luego $x_5\le1$. También por (2), dos vértices de grado 7 son adyacentes ($14-e\le13$), y uno de grado 5 y otro de grado 6 no lo son ($11-e\ge11$).

*Caso $x_5=0$:* $x_7=6$, $x_6=8$. Los seis vértices de grado 7 forman un $K_6$ (conjunto $A$); cada uno tiene 5 vecinos en $A$ y 2 fuera, luego hay 12 aristas entre $A$ y el resto $B$. La suma de grados en $B$ es $48=12+2e(B)$, así que $e(B)=18$. Por (3), una terna de $B$ cumple $18-e\ge16$: $B$ no tiene triángulos. Por el teorema de Mantel, $e(B)\le 8^2/4=16<18$. Contradicción.

*Caso $x_5=1$:* $x_7=7$, $x_6=6$. Los siete vértices de grado 7 forman un $K_7$ ($A$); cada uno tiene 6 vecinos en $A$ y 1 fuera: salen 7 aristas de $A$. El vértice de grado 5 no es adyacente a ninguno de grado 6, así que sus 5 vecinos están en $A$. Quedan 2 aristas entre $A$ y el conjunto $B$ de los seis vértices de grado 6. Entonces $36=2+2e(B)$, $e(B)=17>\binom62=15$. Contradicción. $\square$

La cota inferior $q(14,11)\ge25$ es pública (dos $K_7$ disjuntos).

**Teorema 1, $q(14,10)=20$.** Si $q(14,10)\ge21$, por (L1) todo 11-conjunto tendría al menos $\lceil 11\cdot21/9\rceil=26$ aristas de cada color, contra lo anterior. La cota inferior 20 es pública. $\square$

**Teorema 2, $q(15,12)\le31$.** Supongamos rojas en $[32,34]$ en todo 12-conjunto de $K_{15}$. Por (L1): 13-conjuntos en $[38,40]$, 14-conjuntos en $[44{,}3;\,46{,}7]=[45,46]$, y $E\in[51{,}9;\,53{,}1]$, o sea $E\in\{52,53\}$; cambiando colores, $E=52$. Entonces $d(v)\in\{6,7\}$, y como la suma de grados es 104, hay 14 vértices de grado 7 y uno, $v$, de grado 6. Para las ternas, $d(a)+d(b)+d(c)-e(abc)\in[18,20]$. Tres vértices de grado 7 dan $21-e\le20$: tienen alguna arista. La terna $\{v,x,y\}$ con $x,y$ de grado 7 da $20-e\ge18$: tiene a lo sumo 2 aristas, luego dos vecinos de $v$ nunca son adyacentes. Los 6 vecinos de $v$ son de grado 7 y forman un conjunto independiente; tres de ellos no tienen ninguna arista. Contradicción. $\square$

W15a da $q(15,12)\ge31$. Por (L1), $q(15,11)\le\lfloor 10\cdot31/12\rfloor=25$, y W15b da la igualdad. Por (L2), $q(15,10)\le q(14,10)=20$; W15b da $q(15,10)\ge19$. Que no hay coloración de $K_{15}$ con 20 es el resultado de la búsqueda exhaustiva (sección 5).

**Teorema 3.** Por (L1) y $q(16,14)=44$, $q(16,13)\le\lfloor 12\cdot44/14\rfloor=37$, y por (L2) lo mismo para $n=17$. P17 da $q(17,13)\ge37$: es 8-regular y, al ser el grafo extremal de $R(4,4)=18$, todo 4-conjunto tiene entre 1 y 5 aristas, así que todo 13-conjunto tiene $68-32+e(S)\in[37,41]$ de 78. Por (L2), también $q(16,13)\ge 37$. Para $m=10,11,12$: las cotas inferiores $19,24,30$ las da P17 (comprobado por fuerza bruta) y pasan a $n=16$ por (L2). Las cotas superiores para $n=16$ son: $q(16,10)\le q(15,10)=19$ por (L2), y $q(16,11)\le24$, $q(16,12)\le30$ por búsqueda exhaustiva; pasan a $n=17$ por (L2). Los valores $q(17,14)=44$, $q(17,15)=52$ y $q(17,16)=60$ de Ivaj salen también de los de $n=16$ (que están entre los controles), (L2) y P17. $\square$

**Teorema 4.** Si todo 16-conjunto tuviera 60 aristas de cada color, por (L1) todo 17-conjunto tendría $\lceil17\cdot60/15\rceil=68$ y cada color tendría al menos $\lceil18\cdot68/16\rceil=77$ aristas; pero entre los dos suman 153. Luego $q(18,16)\le59$, y W18a da la igualdad. (L1) solo da $q(18,15)\le\lfloor14\cdot59/16\rfloor=51$. Veamos que 51 es imposible, con el mismo esquema del teorema 1. Si todo 15-conjunto tuviera rojas en $[51,54]$, por (L1) los 16-conjuntos estarían en $[59,61]$, los 17-conjuntos en $[67,69]$ y $E\in\{76,77\}$; cambiando colores, $E=76$. Entonces $d(v)\in[7,9]$; $d(a)+d(b)-e(ab)\in[15,17]$; y $d(a)+d(b)+d(c)-e(abc)\in[22,25]$. La suma de grados es $152$, luego $x_9-x_7=8$. Dos vértices de grado 7 darían $14-e<15$: $x_7\le1$. Dos de grado 9 son adyacentes ($18-e\le17$); uno de grado 7 y otro de grado 8 no lo son ($15-e\ge15$); y tres de grado 8 no forman triángulo ($24-e\ge22$). *Caso $x_7=0$:* $x_9=8$, $x_8=10$; los de grado 9 forman un $K_8$ y mandan $8\cdot2=16$ aristas al conjunto $B$ de los de grado 8; $80=16+2e(B)$ da $e(B)=32$, pero $B$ no tiene triángulos y $e(B)\le10^2/4=25$. *Caso $x_7=1$:* $x_9=9$, $x_8=8$; los de grado 9 forman un $K_9$ y de él salen 9 aristas, 7 de ellas al vértice de grado 7 (que no tiene otros vecinos posibles); quedan 2 hacia $B$, y $64=2+2e(B)$ da $e(B)=31>\binom82=28$. Contradicción en ambos casos. W18a da $q(18,15)\ge50$. Entonces $q(18,14)\le\lfloor13\cdot50/15\rfloor=43$ y $q(18,13)\le\lfloor12\cdot43/14\rfloor=36$; W18d da $q(18,14)\ge43$ y W18c da $q(18,13)\ge36$. Para el corolario uso además $q(18,12)\le\lfloor11\cdot36/13\rfloor=30$ y, por (L2), $q(18,m)\le q(17,m)$ para $m\le11$. $\square$

## 5. Método y comprobaciones

Las cotas superiores (d) son afirmaciones de no existencia: ninguna coloración de $K_{15}$ con 20 en todo 10-conjunto, ninguna de $K_{16}$ con 25 en todo 11-conjunto, ninguna de $K_{16}$ con 31 en todo 12-conjunto. Cada una se decidió con dos programas en C escritos por separado, sin código común:

- **Programa A** (`progA.c` con `celda.sh`): fija $E$ (por (L1) y el cambio de colores, pocos valores), enumera las sucesiones de grados no crecientes, convierte cada condición en un intervalo para $e(S)$, $|S|=n-m\le5$ en las celdas usadas, y hace una búsqueda en profundidad sobre los pares con propagación unitaria y ruptura de simetría entre vértices de igual grado.
- **Programa B** (`progB.c`): la misma reducción matemática, programada de nuevo: grados no decrecientes, sin filtro de Erdős–Gallai, restricciones de cardinalidad genéricas (estrellas y conjuntos), otro orden de valores.

Los dos comparten la reducción (grados fijados e intervalos para los complementarios) y el autor; no son independientes en ese sentido. Un tercer programa, escrito por otra instancia de Claude Opus 5.5 sin leer el código de A ni de B, da el mismo resultado en las tres celdas (punto 6). No hay certificado tipo DRAT.

Comprobaciones hechas:

1. Las tres celdas (d): A y B dan «no existe» en todos los valores de $E$ (`datos/A_*.log`, `datos/B_*.log`). Nodos: $(15,10,20)$: A 1 967 162, B 8 530 864; $(16,12,31)$: A 435 662, B 137 680; $(16,11,25)$: B 26 134 127 (A tardó unos 11 minutos).
2. Las celdas con prueba a mano, $(14,11,26)$, $(14,10,21)$, $(15,12,32)$, $(15,11,26)$ y $(18,15,51)$: A y B dan «no existe». También coinciden en $(18,16,59)$ y $(18,15,50)$ (existe) y en $(17,13,37)$ (existe) y $(17,13,38)$ (no existe).
3. Controles con valores públicos: 38 celdas con $8\le n\le16$ y $n-m\le5$ (para cada valor público $q$, existe con $q$ y no existe con $q+1$), entre ellas $q(10,6)=5$, $q(11,7)=8$, $q(13,8)=12$, $q(13,9)=16$, $q(14,9)=15$, $q(14,12)=32$ y los valores de Ivaj para $n=14,15,16$. A y B coinciden entre sí y con lo publicado en todas (`datos/verifica_todo.log`: 58 líneas «coinciden», ninguna discrepancia). En $(15,10,19)$, que es de existencia, B no terminó en su límite de 20 minutos y A sí encontró coloración; ahí la prueba es el testigo W15b.
4. Testigos: `perfil.py` (Python, fuerza bruta sobre todos los subconjuntos, sin relación con A ni B) calcula el perfil completo de W15a, W15b, W18a, W18c, W18d, P17, P17−v y $2K_7$ (`datos/perfiles.txt`).
5. Una versión anterior de A, con otro orden de búsqueda, dio el mismo resultado en $(14,11,26)$, $(14,10,21)$ y en $(15,10,20)$ para $E=49,50,51$; la paré en $E=52$ por lenta.
6. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A ni B ni leyó su código; `codigo/comprobacion_independiente/`, salidas en `datos/comprobacion_independiente.txt`). (a) `c563.c`, programa propio con la misma reducción elemental ($E$ y grados fijados, intervalos para $e(S)$ en los complementarios) y otra búsqueda: pares en orden de filas, poda solo por cotas y grados, y como única ruptura de simetría la regla de clases (si $k<p<q$ tienen igual grado e igual adyacencia a las filas $<k$, $A[k][q]=1$ obliga a $A[k][p]=1$; válida reordenando fila a fila dentro de cada clase); sin propagación unitaria. `c563v2.c` añade contadores de holgura nula y una comprobación anticipada de grados. (b) `c563v2` da «no existe» en las tres celdas (d): $(15,10,20)$ con 848 105 365 nodos, $(16,12,31)$ con 424 236 881 y $(16,11,25)$ con 21 666 235 350 (repartida en procesos por sucesión de grados; las sucesiones repetidas dan los mismos nodos). `c563` da «no existe» en $(15,10,20)$ (21 357 709 133 nodos) y $(16,12,31)$ (24 152 767 788); en $(16,11,25)$ terminó dos de sus tres partes, sin solución, y paré la tercera. (c) Las dos versiones dan lo esperado en 35 celdas de control de $n=10$ a $18$ (los valores públicos del punto 3 con $q$ y $q+1$, y las celdas con prueba a mano; en 7 basta (L1)); `c563` da además «no existe» en $(18,15,51)$. Sus 18 testigos se comprueban por fuerza bruta (`checkwit.py`). (d) `w563.py`, fuerza bruta propia, recalcula los 19 mínimos de los testigos (P17, P17−v y $2K_7$ construidos por el script): coinciden con la sección 3. (e) A y B, recompilados, repiten «no existe» en las tres celdas; B con los mismos nodos (8 530 864, 137 680 y 26 134 127, este con el `progB.c` actual). (f) Releí las pruebas a mano de los teoremas 1, 2 y 4 y recalculé el corolario desde la tabla.

No comprobado: no rehíce los valores públicos de $q(n,m)$ con $m\le9$ para $n\ge15$ (los tomo de Danzper). No he usado un resolutor SAT. El testigo W18d lo encontró el programa A en unos 5 minutos; el programa B no lo encontró en 7 (no hace falta: el testigo se comprueba aparte).

## 6. Qué queda abierto

- $q(16,9)$ y $q(17,9)$: valen 14 o 15. Con 15 la fila sería $F=9$ en $[5/14,5/12)$. Equivale a decidir si el número de Ramsey de conjuntos $R(9,22)$ de Danzper es 16, 17 o al menos 18. Una búsqueda por recocido de un testigo con 16 vértices no encontró ninguno, lo que no prueba nada.
- $q(18,m)$ para $m\le12$ (solo sé $28\le q(18,12)\le30$), y las filas $n\ge19$.
- La pregunta de Erdős, $F(n,\alpha)\sim c_\alpha\log n$, que este cálculo no toca.

## 7. Reproducir

```
cd codigo
./verifica_todo.sh rapido      # compila A y B; controles y celdas nuevas salvo (16,11,25); hasta 20 min más por la celda (15,10,19) de B
./celda.sh 16 11 25            # programa A, unos 11 minutos
./progB 16 11 25               # programa B, unos 3,5 minutos
python3 -I perfil.py ../datos/testigos.txt
./comprobacion_independiente/corre.sh 4   # comprobación independiente: controles con c563 y c563v2, celdas (d) con c563v2 en 4 procesos (unas 6 h de CPU), testigos
```

`celda.sh n m t` y `progB n m t` responden a «¿existe una coloración de $K_n$ con al menos $t$ aristas de cada color en todo $m$-conjunto?». Requisitos: un compilador de C, zsh y Python 3.
