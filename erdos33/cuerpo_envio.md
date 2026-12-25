# Erdős #33: $a(28)=258$ y $a(29)=280$ exactos, es decir $q(N)$ exacto hasta $N=281$ (la tabla exacta pública llega a $N=258$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos33 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (finito). **No** dice nada nuevo sobre el valor del $\limsup$. Añade un umbral exacto a la tabla de la versión finita: ningún conjunto de 28 desplazamientos cubre $[0,259]$ y ningún conjunto de 29 cubre $[0,281]$, así que $a(28)=258$, $a(29)=280$, $q(N)=28$ en $[248,258]$, $q(N)=29$ en $[259,280]$ y $q(281)=30$. **Estos resultados dependen de un solo programa exacto (A).** Ese programa reproduce todos los umbrales públicos $a(1),\dots,a(27)$. La tabla de $q(N)$ hasta $N=258$ ya es pública (envío m2y7b4 y repositorio de rolottr) y aquí solo sirve de control.

## 1. Enunciado y notación

El problema pide el menor valor posible de $\limsup_N |A\cap\{1,\dots,N\}|/\sqrt N$ cuando todo entero es $n^2+a$ con $n\ge0$ y $a\in A$. Justo después, Erdős (1956, p. 134) pregunta por la versión finita: el menor $t$ tal que todos los enteros hasta $x$ son un cuadrado más uno de $t$ desplazamientos. Uso la normalización del informe del sitio. Con $\mathcal S_0=\{0,1,4,9,\dots\}$,
$$q(N)=\min\{|D|:\ D\subseteq\{0,\dots,N\},\ \{0,\dots,N\}\subseteq D+\mathcal S_0\},$$
y, en la convención de enteros positivos, $t(X)=q(X-1)$ (basta trasladar en $1$). Digo que $D$ **cubre** $[0,N]$ si $[0,N]\subseteq D+\mathcal S_0$, y llamo **umbral** a $a(k)=\max\{N:\ q(N)\le k\}$.

**Lema 1 (a).** (i) $q$ es no decreciente y $q(N+1)\le q(N)+1$. (ii) Para cada $N$, $q(N)=\min|A\cap[0,N]|$, donde el mínimo recorre los $A\subseteq\mathbb N_0$ con $A+\mathcal S_0\supseteq\mathbb N_0$. (iii) Por tanto $q(N)=k$ si y solo si $a(k-1)<N\le a(k)$. Para certificar $a(k)=M$ basta un testigo de $k$ elementos que cubra $[0,M]$ y una prueba de que ningún conjunto de $k$ elementos cubre $[0,M+1]$.

## 2. Qué se sabía (búsquedas del 24 y del 25-12-2026; la última, a las 17:54 CET)

- **Nicolas Fernando Martini, envío `m2y7b4`** (VERIFICADO el 25-12-2026). Presenta el repositorio de rolottr citado abajo: $a(k)$ exacto para $k\le27$ con dos programas y testigos hasta $a(50)\ge747$. El árbitro anota que $a(17),\dots,a(26)$ (con dos programas) y $a(27)=247$ (con uno) ya estaban en nuestro repositorio público desde las 00:37 UTC del 25-12-2026.
- **Después de publicar yo estos datos** (repositorio `Mandrilsquad1441/erdos-resultados`, carpeta `erdos33`, 25-12-2026, 00:37 UTC) apareció `rolottr/erdos-33-square-completion-records` (25-12-2026, 08:57 UTC). Cita mi repositorio y reproduce $a(17),\dots,a(26)$. Además confirma $a(27)=247$ con dos programas suyos, que es la cifra que aquí solo sostiene mi programa A, y añade testigos para $k=31,\dots,50$ ($a(50)\ge747$). Coincide con mis testigos de $k=28,29,30$. No reclamo nada de lo que añade.
- **Informe del sitio** (/report/33, 27-07-2026): tabla exacta de $q(N)$ para $N\le100$, con búsqueda exhaustiva en Python (1 520 017 nodos para $q(99)>16$) y un testigo por fila. La última fila dice «17: al menos 100». Contiene también la reducción $c_{\rm fin}\le L\le\varphi^{5/2}c_{\rm fin}$, con $c_{\rm fin}=\limsup q(N)/\sqrt N$ y $L$ la respuesta del problema.
- **Envíos en este sitio:** dos copias de una nota de Jonathan Agustin (12-12-2026, VERIFIED) sobre la optimalidad de la construcción de van Doorn dentro de dos clases de bloques. No calcula $q(N)$. MathMining (datos actuales) solo registra esas dos filas para #33.
- **plasma-ai/erdos** (wiki E0033): seis reclamaciones (Moser; Cilleruelo y Habsieger, $4/\pi$; van Doorn, $2\varphi^{5/2}$; una nota del foro del 07-09-2026, $13\sqrt2/4$; Plasma AI, $9/2$, pendiente) y la línea «square_complement_repair_frontier». No hay ninguna tabla de $q(N)$.
- **GitHub:** los repositorios que salen con «erdos 33» son LeanMeanBean/erdos-33 (solo el PDF de $13\sqrt2/4$), una plantilla vacía de vibemathing y un repositorio Lean de lean4human sobre el liminf. Ninguno calcula $q(N)$. La búsqueda de código «90,98,113,121» solo dio ficheros de datos ajenos; las demás búsquedas de código devolvieron HTTP 429 (límite de la API) y no las repetí. Los issues de teorth/erdosproblems no tratan #33.
- **OEIS:** no están ni los umbrales $1,4,6,11,14,20,\dots$ (probé varias ventanas, también desplazadas en $\pm1$, y las ventanas con los valores nuevos $98,113,121,\dots$) ni la sucesión $q(N)$. La única coincidencia parcial, A235963, diverge en el sexto bloque. Las búsquedas por palabras clave no dieron nada relacionado.
- **Estado actual** (25-12-2026): la tabla exacta pública llega a $q(N)$ para $N\le258$, es decir, $a(1),\dots,a(27)$, con dos programas (m2y7b4 y rolottr/erdos-33-square-completion-records, commit de las 08:57 UTC). Para $k=28$ y $k=29$ solo hay testigos, que cubren $[0,258]$ y $[0,280]$ (los nuestros; rolottr los reproduce), así que $a(28)\ge258$ y $a(29)\ge280$. **No encontré** $a(28)$ ni $a(29)$ exactos, ni $q(259)$, ni ninguna prueba de imposibilidad con 28 o 29 desplazamientos.

**Lo nuevo es** las cotas superiores $a(28)\le258$ y $a(29)\le280$: ningún conjunto de 28 desplazamientos cubre $[0,259]$ y ningún conjunto de 29 cubre $[0,281]$. Con los testigos públicos, que cubren $[0,258]$ y $[0,280]$, dan $a(28)=258$ y $a(29)=280$ exactos, $q(N)=28$ para $248\le N\le258$, $q(N)=29$ para $259\le N\le280$ y $q(281)=30$. Llevan la tabla exacta de $q(N)$ de $N\le258$ a $N\le281$ y fijan los dos primeros umbrales que faltaban. Dependen de un solo programa (A). **Ya era público**, y aquí solo lo reproduzco como control: $a(1),\dots,a(27)$ y $q(N)$ para $N\le258$ (informe del sitio hasta $N=100$; m2y7b4 y rolottr hasta $N=258$; nuestro repositorio publicó primero $a(17),\dots,a(27)$, a las 00:37 UTC del 25-12-2026), y los testigos de $k=28,\dots,30$.

## 3. Resultados

### Resultado principal (d, un solo programa): $a(28)=258$ y $a(29)=280$, y $q(N)$ exacto hasta $N=281$

A (`q33a.c`, compilado con `-DW=8 -DFAIR -DSAT -DTIEMX`) prueba que ningún conjunto de 28 elementos de $\{0,\dots,259\}$ cubre $[0,259]$. La salida es `N=259 k=28 INFEASIBLE nodes=634787208 time=3047.02s` (`datos/A_k28.log`). El testigo de 28 elementos $\{0,2,4,6,8,10,12..22,24,26,28,30,32,155,167,169,198,205,216\}$ cubre $[0,258]$; D lo comprueba, y coincide con el de rolottr. Por el lema 1(iii), $a(28)=258$. Como $a(27)=247$ es público, queda $q(N)=28$ en $[248,258]$. Como $q$ crece a lo sumo 1 en cada paso, $q(259)=29$. B (unas 22 h estimadas) y el tercer programa (más lento aún) no llegan a este caso: **el resultado descansa en A**, que coincide con B y con el tercer programa en todos los casos $k\le26$ y con los dos programas de rolottr en $k=27$.

Del mismo modo, A prueba que ningún conjunto de 29 elementos de $\{0,\dots,281\}$ cubre $[0,281]$: `N=281 k=29 INFEASIBLE nodes=1006199838 time=5356.56s` (`datos/A_k29.log`). El testigo de 29 elementos $\{0,2,4,6,8,10..24,26,28,30,32,178,205,214,216,225\}$ cubre $[0,280]$; lo comprobé aparte con un programa literal, que confirma también que no cubre $[0,281]$. Así $a(29)=280$ y $q(N)=29$ en $[259,280]$; por el lema 1(i), $q(281)=30$.

Los resultados 1 y 2, y el corolario, ya son públicos. Los dejo como control del mismo programa.

### Resultado 1 (d): umbrales exactos $a(k)$ para $k\le 26$

| $k$ | $a(k)$ | nodos A | nodos B | | $k$ | $a(k)$ | nodos A | nodos B |
|---|---|---|---|---|---|---|---|---|
| 1 | 1 | 1 | 1 | | 14 | 78 | 2 129 | 6 161 |
| 2 | 4 | 1 | 1 | | 15 | 90 | 6 984 | 23 498 |
| 3 | 6 | 2 | 2 | | 16 | 98 | 10 932 | 30 567 |
| 4 | 11 | 4 | 6 | | 17 | **113** * | 24 533 | 96 977 |
| 5 | 14 | 4 | 4 | | 18 | **121** * | 44 933 | 150 285 |
| 6 | 20 | 12 | 17 | | 19 | **134** * | 166 972 | 850 879 |
| 7 | 25 | 26 | 32 | | 20 | **144** * | 379 256 | 1 480 307 |
| 8 | 33 | 28 | 30 | | 21 | **160** * | 841 018 | 4 635 491 |
| 9 | 40 | 76 | 135 | | 22 | **169** * | 2 036 009 | 8 957 784 |
| 10 | 46 | 96 | 131 | | 23 | **187** * | 5 035 365 | 36 003 952 |
| 11 | 55 | 240 | 517 | | 24 | **198** * | 15 021 082 | 97 248 019 |
| 12 | 61 | 380 | 835 | | 25 | **218** * | 28 557 755 | 410 923 633 |
| 13 | 70 | 1 653 | 4 252 | | 26 | **229** * | 97 391 608 | 1 827 833 005 |

«Nodos» son los nodos de la búsqueda exhaustiva que prueba que ningún conjunto de $k$ elementos cubre $[0,a(k)+1]$; A y B se describen en la sección 5. Con * marco los umbrales que publicamos primero en nuestro repositorio (25-12-2026, 00:37 UTC). Hoy también están en m2y7b4 y en el repositorio de rolottr. Los de $k\le16$ coinciden con el informe del sitio.

Testigos de los umbrales nuevos. Cada $D$ tiene $k$ elementos y cubre $[0,a(k)]$; «$a..b$» abrevia todos los enteros de $a$ a $b$. La lista completa, sin abreviar, está en `datos/witnesses.txt`.

- $k=17$, $[0,113]$: $\{0,2,4,6,10,12,16,20,22,30,32,41,43,53,59,63,73\}$
- $k=18$, $[0,121]$: $\{0,2,4,6..12,14,15,16,18,37,68,94,104\}$
- $k=19$, $[0,134]$: $\{0,2,3,4,7,8,10,11,12,18,30,33,41,62,64,70,92,100,111\}$
- $k=20$, $[0,144]$: $\{0,2,4,6..16,18,20,22,89,115,117\}$
- $k=21$, $[0,160]$: $\{0,2,4,6,8,12,14,16,18,22,24,26,30,36,55,68,73,92,104,106,134\}$
- $k=22$, $[0,169]$: $\{0,2,4,6,8..18,20,22,24,103,126,140,147\}$
- $k=23$, $[0,187]$: $\{0,2,4,5,6,8..18,20,22,24,103,106,140,147\}$
- $k=24$, $[0,198]$: $\{0,2,4,6,8,10..20,22,24,26,28,126,149,167,178\}$
- $k=25$, $[0,218]$: $\{0,2,4,6,8,10,12,13,14,16..22,24,26,28,30,32,34,111,158,180\}$
- $k=26$, $[0,229]$: $\{0,2,4,6,8..18,20,22,24,26,103,138,140,142,172,190,192\}$
- $k=27$, $[0,247]$: $\{0,2,4,6,7,8,10,12..22,24,26,28,86,105,128,155,174,185\}$

### Corolario (d): $q(N)$ exacto para todo $0\le N\le 247$

Por el lema 1(iii), los valores nuevos son: $q=17$ en $[99,113]$, $18$ en $[114,121]$, $19$ en $[122,134]$, $20$ en $[135,144]$, $21$ en $[145,160]$, $22$ en $[161,169]$, $23$ en $[170,187]$, $24$ en $[188,198]$, $25$ en $[199,218]$, $26$ en $[219,229]$ y $27$ en $[230,247]$.

La última franja es exacta porque $a(26)=229$ da $q(N)\ge27$ para $N\ge230$, y el testigo de $k=27$ cubre $[0,247]$. Equivale a conocer $t(X)$ para $1\le X\le248$. En particular, la fila «17: al menos 100» del informe es en realidad $q(N)=17$ exactamente para $99\le N\le113$ (su testigo ya cubría $[0,102]$).

### Resultado 2 (d): $a(27)=247$, y $q(N)$ exacto hasta $N=258$ (aquí con un programa; rolottr lo confirma con dos)

A prueba que ningún conjunto de 27 elementos cubre $[0,248]$: 200 188 753 nodos y 735 s, con `-DTIEMX`. B no llegó a este caso: por la tendencia de sus tiempos tardaría unas cinco horas. Con el testigo de $k=27$, esto da $a(27)=247$. Con el testigo de $k=28$ (resultado 3) se obtiene además $q(N)=28$ para $248\le N\le258$. rolottr confirma $a(27)=247$ con dos programas suyos.

### Resultado 3 (d): cotas superiores

Con los testigos de la heurística, comprobados aparte: $q(N)\le28$ para $N\le258$, $q(N)\le29$ para $N\le280$ y $q(N)\le30$ para $N\le293$. No afirmo que sean óptimas.

### Consecuencia (a)+(d): cotas finitas para cualquier complemento

Por el lema 1(ii), **todo** $A\subseteq\mathbb N_0$ con $A+\mathcal S_0\supseteq\mathbb N_0$ cumple $|A\cap[0,N]|\ge q(N)$ para cada $N$, y ningún complemento mejora esa cota para ese $N$. Con la tabla: $|A\cap[0,N]|\ge 1{,}68\sqrt N$ para todo $170\le N\le247$ (el mínimo de $q(N)/\sqrt N$ ahí es $23/\sqrt{187}\approx1{,}682$). En la convención positiva ($A\subseteq\mathbb N$ y todo $n\ge1$ representado) lo mismo vale para $|A\cap[1,X]|\ge t(X)$. Esto no acota el $\liminf$ ni el $\limsup$: es una afirmación sobre un rango finito.

### Observaciones (c), sin prueba

- Dentro de cada franja, $q(N)/\sqrt N$ es máximo en el primer $N$. Esos máximos valen $1{,}7086$ ($N=99$), $1{,}7202$ ($122$), $1{,}7440$ ($145$), $1{,}7640$ ($170$), $1{,}7722$ ($199$) y $1{,}7803$ ($230$). Suben despacio, por debajo de la cota elemental $2$. Un prefijo finito no decide nada sobre $c_{\rm fin}$.
- Desde $k=11$, las longitudes $a(k)-a(k-1)$ alternan entre largas ($k$ impar) y cortas ($k$ par): $9,6,9,8,12,8,15,8,13,10,16,9,18,11,20,11$, y $18$ para $k=27$.
- La relajación lineal (simplex en coma flotante, solo orientativo, `lp_relajacion.py`) vale $13{,}05$, $17{,}17$ y $19{,}80$ en $N=99,170,230$, cerca de $(4/\pi)\sqrt N$, mientras que $q$ vale $17$, $23$ y $27$. Este salto explica por qué la búsqueda exacta es cara.
- Para $20\le k\le27$, cada testigo de la lista consta de un bloque de desplazamientos pequeños, sobre todo pares, que acaba entre $22$ y $36$, y de entre $3$ y $7$ desplazamientos mayores que $a(k)/3$. No hay ninguno en medio.

## 4. Pruebas (a)

**Lema 1.** (i) Si $D$ cubre $[0,N+1]$, entonces $D\cap[0,N]$ cubre $[0,N]$, porque $u=d+m^2$ implica $d\le u$. Si $D$ cubre $[0,N]$, $D\cup\{N+1\}$ cubre $[0,N+1]$. (ii) Si $A$ es un complemento, $A\cap[0,N]$ cubre $[0,N]$ por el mismo motivo. Si $D$ es óptimo para $N$, $D\cup\{n:n>N\}$ es un complemento que alcanza $q(N)$. (iii) Se sigue de (i). $\square$

**Lema 2 (validez de las podas).** Sea $U$ el conjunto de objetivos aún sin cubrir, $P$ el de desplazamientos permitidos, $c(d)=|(d+\mathcal S_0)\cap U|$ y $H_u=\{u-j^2: j\ge0\}\cap P$. Si $U$ se cubre con un conjunto $D\subseteq P$ de $r$ desplazamientos:
1. la suma de los $r$ mayores $c(d)$ es al menos $|U|$;
2. si $u_1,\dots,u_s\in U$ tienen los $H_{u_i}$ disjuntos dos a dos, entonces $s\le r$;
3. si $y\ge0$ cumple $\sum_{u\in(d+\mathcal S_0)\cap U}y_u\le1$ para todo $d\in P$, entonces $\sum_u y_u\le r$. Es la dualidad débil de la relajación lineal: cada $u$ está cubierto al menos una vez, así que $\sum_u y_u\le\sum_{d\in D}\sum_{u\in(d+\mathcal S_0)\cap U}y_u\le r$. Un ejemplo es $y_u=1/\max_{d\in H_u}c(d)$. Otro es cualquier $y$ construido de forma voraz, restando de la holgura $1-\sum y$ de cada $d$ sin dejarla negativa. Los programas usan enteros exactos (unidades $1/\mathrm{mcm}(1,\dots,23)$ o $2^{-40}$) y redondean $y$ hacia abajo;
4. (dominancia) si $d,d'\in H_u$ y $(d+\mathcal S_0)\cap U\subseteq(d'+\mathcal S_0)\cap U$, cambiar $d$ por $d'$ en una cubierta da otra cubierta no mayor. Por eso basta ramificar sobre los candidatos no dominados; con desempate por índice, la relación no tiene ciclos;
5. (prohibición) si se ramifica sobre los candidatos $e_1,e_2,\dots$ de $u$ en orden, una cubierta que contenga alguno, y sea $e_i$ el primero, aparece en la rama de $e_i$, donde $e_1,\dots,e_{i-1}$ ya están prohibidos;
6. (memoria, solo en B) B no prohíbe nada, así que la respuesta en un nodo depende solo de $(U,r)$. Si $(U,r')$ no tiene solución, tampoco la tiene $(U,r)$ para $r\le r'$.

Todo es elemental. $\square$

## 5. Método y comprobaciones

- **A** (`q33a.c`, C): ramifica sobre el objetivo sin cubrir con menos candidatos permitidos. Usa solo los candidatos no dominados, ordenados por $c(d)$ decreciente, y prohíbe cada uno después de que falle (puntos 4 y 5). Aplica las podas 1, 2 y 3, esta última con dos vectores duales ($1/\max c$; y un reparto proporcional seguido de saturación). Usa bitsets de 512 bits.
- **B** (`q33b.c`, C, escrito por separado): no usa prohibiciones ni dominancia. Ramifica siempre sobre el **menor** objetivo sin cubrir, probando sus desplazamientos en orden creciente. Aplica las podas 1, 2 y 3, con otro vector dual ($1/\max c$ más saturación en orden decreciente), y una tabla de transposición de fallos (punto 6, 670 MB).
- **C** (`brute.c`): fuerza bruta literal, sin podas. Prueba todos los subconjuntos de $j$ elementos de $\{0,\dots,N\}$; basta el tamaño exacto $j$, porque un superconjunto de una cubierta es una cubierta.
- **D** (`check_witnesses.py`, Python): comprueba cada testigo con `math.isqrt` en las dos convenciones ($u=d+m^2$ en $[0,N]$, y $u+1=(d+1)+m^2$ en $[1,N+1]$).
- **H** (`q33h.c`, búsqueda tabú): solo sirve para **encontrar** testigos. Nada depende de ella salvo esos testigos, y D los comprueba.

Comprobaciones:
1. A (para $k\le25$) y B (para $k\le22$), en modo tabla, buscan cada uno sus propios testigos y prueban la imposibilidad en el primer $N$ que falla. Dan los mismos $a(k)$. Para $k=23,\dots,26$, A y B prueban por separado que ningún conjunto de $k$ elementos cubre $[0,a(k)+1]$. Para $k=27$ solo lo prueba A.
2. Los dos reproducen la tabla completa del informe del sitio para $N\le100$.
3. C da $q(N)$ para todo $N\le47$ (8 220 392 554 subconjuntos probados en $N=47$), igual que A, B y el informe.
4. D valida los 30 testigos ($k=1,\dots,30$) en las dos convenciones. Cada testigo con $k\le27$ cubre exactamente $[0,a(k)]$ y no $[0,a(k)+1]$.
5. H encuentra testigos justo en $a(k)$ para todo $k\le27$, y nunca más allá, lo que es coherente con A y B.
6. Revisé que cada poda se apoya solo en el lema 2 y que las tablas estáticas de cada nodo no se vuelven a leer después de la llamada recursiva. También comprobé que el código entregado reproduce los recuentos de nodos de los binarios que usé. El registro `datos/A_umbrales_k1-25_y_k28_interrumpido.log` lo produjo el código entregado. Una versión anterior, que probaba todos los $N$ uno a uno, dio los mismos nodos de imposibilidad para todo $k\le25$.

7. **Tercer programa** (`codigo/tercero.c`, C, escrito aparte de A y B, sin memoria ni cotas de programación lineal): ramifica sobre el elemento no cubierto con menos desplazamientos permitidos, prohíbe en cada rama los candidatos anteriores y poda cuando la suma de las mayores coberturas marginales no alcanza el número de elementos sin cubrir (parte 1 del lema 2). Para cada $k=17,\dots,26$ prueba que ningún $D\subseteq[0,a(k)+1]$ con $k$ elementos cubre $[0,a(k)+1]$ (`datos/tercero_k17-26.txt`; para $k=26$, $9{,}7\cdot10^9$ nodos y 4,6 h). Confirma así de forma independiente los diez umbrales nuevos $a(17),\dots,a(26)$.

8. **Ejecuciones de $a(28)$ y $a(29)$** (Claude Opus 5.5). Recompilé A desde `codigo/q33a.c` con las opciones de la sección 7. Primero repetí el control `./qa2 248 27`: salen los mismos 200 188 753 nodos (INFEASIBLE) que en `datos/B_k1-26_y_A_k27.log`. Después ejecuté `./qa2 259 28` (`datos/A_k28.log`) y `./qa2 281 29` (`datos/A_k29.log`: 1 006 199 838 nodos, 5 357 s). Revisé otra vez que las podas de A solo usan el lema 2.

Tiempos (un hilo, en una máquina compartida y muy cargada): para $k=26$, A tardó 382 s y B 3 844 s. El coste crece unas tres veces por cada $k$.

## 6. Qué queda abierto

El valor del $\limsup$: según las reclamaciones registradas, está entre $4/\pi$ y $9/2$ (esta última, pendiente de revisión). En la parte finita quedan la confirmación de $a(28)$ y $a(29)$ con un segundo programa, $a(30)$ en adelante (el testigo de 30 elementos cubre $[0,293]$) y el comportamiento de $q(N)/\sqrt N$. Por la reducción del informe, una cota uniforme $q(N)\le(c+o(1))\sqrt N$ solo mejoraría el $9/2$ si $c<9/(2\varphi^{5/2})\approx1{,}35$. Los datos (c) no apuntan a eso.

## 7. Reproducir

```
cc -O3 -march=native -DW=8 -DFAIR -DSAT -o qa q33a.c
./qa -t 25            # umbrales k=1..25 (testigo en a(k) e imposibilidad en a(k)+1)
./qa 230 26           # INFEASIBLE
cc -O3 -march=native -DW=8 -DFAIR -DSAT -DTIEMX -o qa2 q33a.c
./qa2 248 27          # resultado 2
./qa2 259 28          # resultado principal: INFEASIBLE (3047 s)
./qa2 281 29          # INFEASIBLE (5357 s)
cc -O3 -march=native -DNW=4 -DTBITS=24 -o qb q33b.c
./qb -t 22; ./qb 188 23; ./qb 199 24; ./qb 219 25; ./qb 230 26
cc -O3 -o brute brute.c && ./brute 47
cc -O3 -march=native -o tercero tercero.c && ./tercero 230 26   # NOT coverable; también 114 17, 122 18, …, 219 25
python3 check_witnesses.py ../datos/witnesses.txt 26   # 27 si se acepta el resultado 2
cc -O3 -o q33h q33h.c && ./hscan.sh 27 230
```
`-DTIEMX` solo cambia el desempate al elegir el objetivo (el de mayor $\max c$). Las dos variantes son válidas por el lema 2. Los registros están en `datos/`, y el código completo (unas 230 líneas A y 200 B) en `codigo/`.
