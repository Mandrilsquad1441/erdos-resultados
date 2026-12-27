# Erdős #149 (conjetura de Erdős–Nešetřil): se cumple para todos los grafos de Cayley de grupos abelianos finitos de grado $\le 7$ (en particular, para todos los circulantes de grado $\le7$) y para todos los circulantes de hasta 55 vértices

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos149 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: un teorema para una familia infinita (en parte módulo un teorema publicado) y un censo finito con certificados comprobados por dos programas. **No** resuelve el problema.

## 1. Enunciado y notación

Un *coloreo fuerte de aristas* de $G$ asigna colores a las aristas de modo que dos aristas distintas del mismo color no comparten vértice ni están unidas por una arista; $sq(G)$ es el mínimo número de colores. El problema #149 pregunta si $sq(G)\le\frac54\Delta^2$ para todo grafo de grado máximo $\Delta$. Erdős y Nešetřil conjeturaron de hecho $sq(G)\le B(\Delta)$ con $B(\Delta)=\frac54\Delta^2$ si $\Delta$ es par y $B(\Delta)=\frac14(5\Delta^2-2\Delta+1)$ si es impar; como $B(\Delta)\le\frac54\Delta^2$, esto es más fuerte.

Sea $\Gamma$ un grupo abeliano finito y $\hat S=-\hat S\subseteq\Gamma\setminus\{0\}$; $G=\mathrm{Cay}(\Gamma,\hat S)$ une $x$ con $x+s$ para $s\in\hat S$ y es $\Delta$-regular, $\Delta=|\hat S|$. Pongo $A=\hat S\cup\{0\}$ y $n'=|\langle\hat S\rangle|$ (el orden de cada componente conexa, que es el grafo de Cayley del subgrupo $\langle\hat S\rangle$). $\hat S$ consta de $k$ pares $\{s,-s\}$ con $2s\ne0$ (*tipos ordinarios*) y $j$ involuciones (*tipos involutivos*): $\Delta=2k+j$. Los **circulantes** son el caso $\Gamma=\mathbb Z_n$: $\mathrm{Circ}(n,S)$, con $S\subseteq\{1,\dots,\lfloor n/2\rfloor\}$ no vacío, une $i\ne j$ cuando $\min(|i-j|,n-|i-j|)\in S$; ahí $j\le1$ y $n'=n/\gcd(n,S)$. Codifico $S$ como $\sum_{d\in S}2^{d-1}$. Llamo *trivial* a un circulante con a lo sumo $B(\Delta)$ aristas (basta dar un color distinto a cada arista).

## 2. Qué se sabía (búsqueda del 27-12-2026; última revisión del sitio y de GitHub a las 06:39 CET)

- **Teoremas generales.** $\Delta\le3$: $sq\le10$ (Andersen 1992; Horák, Qing y Trotter 1993). $\Delta=4$: $sq\le21$ (Huang, Santana y Yu 2018); el valor conjeturado 20 sigue abierto. $\Delta=5$: 37 (Zang, arXiv:1510.00785). $\Delta=6$: 57 (Wang, arXiv:2609.33945), 56 en Lean (envío kh6txp); $\Delta=7$: 79 y $\Delta\ge8$: $2\Delta^2-2\Delta-6$ (envíos eww68f, wy84ma). Un preprint de Zenodo (Correia, 10.5281/zenodo.25408224) afirma 55 y 78. En general, $1{,}772\Delta^2$ para $\Delta$ grande (Hurley, de Joannis de Verclos y Kang; el repositorio runzemath/Strong-chromatic-index-certificates afirma $1{,}6388\Delta^2$ con certificados) y, según la revisión del sitio, la conjetura para $\Delta\ge1275$ (Cheng y Wang, arXiv:2612.29989; no lo he leído). Dara, Mishra, Narayanan y Tuza (arXiv:2107.00718) calculan $sq$ de los grafos de Cayley unitarios $\mathrm{Cay}(\mathbb Z_n,\mathbb Z_n^{\times})$.
- **Familias de Cayley ya estudiadas.** Hipercubos, $sq(Q_d)=2d$; mallas toroidales $C_m\square C_n$ (Togni, DMTCS 9, 2007: valores exactos o cercanos); los grafos de Cayley unitarios citados. Romeo (arXiv:1811.06409) da el número de emparejamiento inducido de los circulantes, que acota $sq$ por abajo. Son casos particulares; ninguno da la cota para todos los grafos de Cayley abelianos de grado fijo.
- **Envíos de este sitio** (los 4 de /problem/149, todos leídos): thealex9817 (3v6a97), todos los grafos con $\Delta\le4$ y $n\le11$ y los 4-regulares de 14 vértices; Nicolas Fernando Martini (kh6txp, eww68f, wy84ma), las cotas en Lean citadas. Ninguno trata circulantes.
- **GitHub.** Frostbyrne/erdos-lean (`search/erdos149`, 12-12-2026): por SAT, todo circulante 4-regular $C_n(a,b)$ con $11\le n\le60$ admite 20 colores. Es lo único que encontré sobre circulantes; no cubre todo $n$ ni $\Delta\ge5$. Los demás repositorios sobre #149 que encontré (rolottr, hapybeing, James-Software, zxcipo753, TheAlex9817, Theodore-Liu) tratan grafos generales.
- **arXiv y web** («strong chromatic index» con «circulant» o «Cayley»): solo el artículo de los grafos de Cayley unitarios. No encontré ningún resultado que dé la cota conjeturada para circulantes o grafos de Cayley abelianos de grado fijo.

**Lo nuevo es** (i) la demostración, para **todo** grafo de Cayley de un grupo abeliano finito (en particular todo circulante, de cualquier orden), de la cota conjeturada por Erdős y Nešetřil en grado 4, 5 y 6 ($sq\le20$, $29$, $45$) y de $sq\le60<\frac54\cdot49$ en grado 7; para grafos generales lo mejor publicado en esos grados es 21, 37, 56 (55 afirmado) y 79 (78 afirmado); y (ii) un censo con certificados de todos los circulantes de hasta 55 vértices y cualquier grado. De las 6 990 617 clases no triviales del censo, lo ya cubierto por resultados públicos es: las 268 de grado $\le3$ (teorema), las 744 de grado 4 (cálculo de Frostbyrne, $n\le60$), las 5 907 no conexas de grado $\ge5$ (se reducen a un orden menor) y a lo sumo 7 grafos de Cayley unitarios; quedan al menos **6 983 691 clases conexas de grado $\ge5$ no cubiertas por ningún resultado público que yo conozca**, de las cuales 6 977 943 tienen grado $\ge8$ (las de grado 5, 6 y 7 las cubre además, para todo $n$, el teorema A de este texto).

## 3. Resultados

Para un tipo ordinario $\{s,-s\}$, las $|\Gamma|$ aristas $\{x,x+s\}$, $x\in\Gamma$, son las *de tipo $s$*; para una involución $u\in\hat S$, las $|\Gamma|/2$ aristas $\{x,x+u\}$ son las de tipo $u$. Sea $T_s=A+\{0,s,-s\}$ y $H_s=\mathrm{Cay}(\Gamma,T_s\setminus\{0\})$; sea $H_u=\mathrm{Cay}(\Gamma/\langle u\rangle,\pi(\hat S\setminus\{u\}))$, con $\pi$ la proyección.

**Lema 1 (a).** Dos aristas distintas de tipo $s$, $\{x,x+s\}$ y $\{y,y+s\}$, están en conflicto (comparten vértice o las une una arista) si y solo si $y-x\in T_s$; dos de tipo $u$, si y solo si $\pi(y-x)\in\pi(\hat S\setminus\{u\})$. Por tanto $sq(G)\le\sum_{t}\chi(H_t)$, sumando sobre los $k+j$ tipos (una paleta distinta para cada tipo). Además $H_s$ es regular de grado $d_s\le3\Delta-2$ y $H_u$ de grado $\le\Delta-1$.

**Lema 2 (b, módulo el teorema de Kneser).** Sea $\Gamma$ un grupo abeliano finito, $C=-C\subseteq\Gamma\setminus\{0\}$ con $|C|=d\ge3$. Si $\mathrm{Cay}(\Gamma,C)$ contiene una clique de $d$ vértices, entonces $C\cup\{0\}$ es un subgrupo (y $|\langle C\rangle|=d+1$) o $C=(Q\setminus\{0\})\cup\{c_0\}$ con $Q$ subgrupo de orden $d$ y $c_0$ una involución (y $|\langle C\rangle|=2d$).

**Lema 3.** Sea $M=3\Delta-2$. Para un tipo ordinario $s$: (a) $\chi(H_s)\le M+1$, y $\chi(H_s)\le M$ salvo si $n'=M+1$; (b) si $\Delta\ge5$, $\chi(H_s)\le M-1$ salvo si $n'\in\{M,\,M+1,\,2M\}$ (módulo el teorema de Cranston y Rabern y el lema 2). Para un tipo involutivo $u$ y $\Delta\ge4$: (a) $\chi(H_u)\le\Delta$, y $\chi(H_u)\le\Delta-1$ salvo si $n'=2\Delta$.

**Teorema A.** Sea $G$ un grafo de Cayley de un grupo abeliano finito, de grado $\Delta$ (por ejemplo, un circulante de cualquier orden).

- $\Delta=4$: $sq(G)\le20=B(4)$. [(a) + teorema C en $n'=11$]
- $\Delta=5$: $sq(G)\le30$ [(a) + teorema C en $n'\in\{10,14\}$] y de hecho $sq(G)\le29=B(5)$ [(b) + teorema C en $n'\in\{10,13,14,26\}$].
- $\Delta=6$: $sq(G)\le45=B(6)$. [(b) + teoremas C y D en $n'\in\{16,17,32\}$]
- $\Delta=7$: $sq(G)\le60<\frac54\cdot49$. [(b) + teoremas C y D en $n'\in\{14,19,20,38\}$]

En los cuatro casos $sq(G)\le\frac54\Delta^2$: la respuesta al problema #149 es sí para todos los grafos de Cayley abelianos de grado $\le7$. Las cotas 20, 29 y 45 son exactamente las conjeturadas; 20 y 45 se alcanzan en $C_5[2K_1]=\mathrm{Circ}(10,\{2,3\})$ y $C_5[3K_1]=\mathrm{Circ}(15,\{1,4,6\})$.

**Proposición B.** Para todo grafo de Cayley abeliano de grado $\Delta\ge4$ con $k$ tipos ordinarios y $j$ involutivos: (a) $sq(G)\le k(3\Delta-1)+j\Delta$; (b) si $\Delta\ge5$ y $n'>6\Delta-4$, $sq(G)\le k(3\Delta-3)+j(\Delta-1)$, que para $j=0$ es $\frac32\Delta(\Delta-1)$.

**Teorema C (d).** Para $3\le n\le55$ y todo $S$, $sq(\mathrm{Circ}(n,S))\le B(\Delta)\le\frac54\Delta^2$. Hay 536 870 853 conjuntos $S$; 448 189 304 dan grafos triviales y los otros 88 681 549 forman 6 990 617 clases bajo multiplicación por unidades (6 984 316 conexas), cada una con un coloreo fuerte explícito de a lo sumo $B(\Delta)$ colores (3 278 804 798 aristas coloreadas en total). Por grado: 1 012 clases con $\Delta\le4$, 6 533 con $\Delta\in\{5,6,7\}$ y 6 983 072 con $\Delta\ge8$ (el máximo es $\Delta=21$; desglose por orden y grado en `datos/recuento_clases.txt`).

**Teorema D (d).** En los ocho grupos abelianos no cíclicos de orden 16 o 32 que tienen elementos de orden $>2$ ($\mathbb Z_2\times\mathbb Z_8$, $\mathbb Z_4^2$, $\mathbb Z_2^2\times\mathbb Z_4$, $\mathbb Z_2\times\mathbb Z_{16}$, $\mathbb Z_4\times\mathbb Z_8$, $\mathbb Z_2^2\times\mathbb Z_8$, $\mathbb Z_2\times\mathbb Z_4^2$, $\mathbb Z_2^3\times\mathbb Z_4$), los 1 268 grafos de Cayley de grado 6 con tres tipos ordinarios tienen $sq\le40$; en $\mathbb Z_2\times\mathbb Z_{10}$, los 168 de grado 7 con tres tipos ordinarios y una involución tienen $sq\le42$.

## 4. Pruebas

**Lema 1.** Hay conflicto entre $\{x,x+s\}$ y $\{y,y+s\}$ si y solo si alguna diferencia entre un extremo de la segunda y uno de la primera está en $A$ (0 si coinciden, un elemento de $\hat S$ si son adyacentes), es decir $(y-x)+\{0,s,-s\}$ corta a $A$, es decir $y-x\in A+\{0,s,-s\}=T_s$ ($A=-A$). Para una involución $u$, $\{0,u\}-\{0,u\}=\{0,u\}$, así que hay conflicto si y solo si $y-x\in A+\{0,u\}$; como las aristas son distintas, $y-x\notin\{0,u\}$ y la condición es $\pi(y-x)\in\pi(\hat S\setminus\{u\})$. Un coloreo propio de cada $H_t$, con paletas disjuntas para tipos distintos, es entonces un coloreo fuerte. En $A+\{0,\pm s\}$ hay $3(\Delta+1)$ sumas; $0$ aparece tres veces ($0+0$, $s-s$, $-s+s$) y $s$ y $-s$ dos veces cada uno, luego $|T_s|\le3\Delta-1$ y $d_s\le3\Delta-2$. $\square$

**Lema 2.** Sea $Q$ la clique; trasladando, $0\in Q$. Para cada $q\in Q$, $Q-q$ es una clique que contiene a $0$, luego $X=Q-Q\subseteq C\cup\{0\}$ y $d\le|X|\le d+1$. Sea $K$ el estabilizador de $X$; por el teorema de Kneser, $|X|\ge2|Q+K|-|K|$. Si $Q+K$ es unión de $c$ clases de $K$, $c|K|\ge d$ y $(2c-1)|K|\le d+1\le c|K|+1$, de donde $(c-1)|K|\le1$; $c=2$, $|K|=1$ daría $d=2$, así que $c=1$: $Q\subseteq K$, $X\subseteq K$ y, como $X$ es unión de clases de $K$, $X=K$. Si $|K|=d+1$, $C\cup\{0\}=K$. Si $|K|=d$, $Q=K$ es un subgrupo, $C=(Q\setminus\{0\})\cup\{c_0\}$ con $c_0\notin Q$, y $-c_0\in C\setminus Q$ obliga a $-c_0=c_0$. $\square$

**Lema 3.** Las componentes de $H_s$ son las clases del subgrupo $\langle T_s\rangle=\langle\hat S\rangle$, de orden $n'$, y son isomorfas. (a) El coloreo voraz da $\chi\le d_s+1\le M+1$, y $\le M$ si $d_s<M$. Si $d_s=M\ge10$, por el teorema de Brooks $\chi\le M$ salvo que las componentes sean completas, es decir $n'=M+1$. (b) Si $d_s\le M-2$, voraz. Si $d_s=M-1$, Brooks da $\chi\le M-1$ salvo $n'=M$. Si $d_s=M\ge13$: $H_s$ es vértice-transitivo, y Cranston y Rabern (Electron. J. Combin. 22(2), 2015, #P2.1, «Main Theorem») prueban que un grafo vértice-transitivo con $\Delta\ge13$ y sin $K_\Delta$ tiene $\chi\le\Delta-1$; si $H_s$ contiene $K_{M}$, el lema 2 da $n'\in\{M+1,2M\}$. $H_u$ tiene grado $\le\Delta-1$ y componentes de orden $n'/2$: voraz da $\chi\le\Delta$, y $\le\Delta-1$ si el grado es $\le\Delta-2$; si es $\Delta-1\ge3$, Brooks salvo componentes completas, $n'/2=\Delta$. $\square$

**Teorema A.** Sumo las paletas del lema 3 con el lema 1, según $(k,j)$. Uso que un grupo con involuciones tiene orden par, y que si $j\ge3$ el grupo $\langle\hat S\rangle$ no es cíclico, luego $n'\notin\{10,14\}$ (los grupos de esos órdenes son cíclicos).

- $\Delta=4$. $(2,0)$: $10+10=20$ si $n'\ne11$. $(1,2)$: $n'$ par, $10+4+4=18$. $(0,4)$: $4\cdot4=16$.
- $\Delta=5$ ($M=13$). $(2,1)$: con (b), $12+12+4=28$ si $n'\notin\{13,14,26,10\}$; con (a), $13+13+4=30$ si $n'\notin\{14,10\}$. $(1,3)$: $n'\ne14$, $13+3\cdot5=28$. $(0,5)$: $25$.
- $\Delta=6$ ($M=16$). $(3,0)$: $3\cdot15=45$ si $n'\notin\{16,17,32\}$. $(2,2)$ y $(1,4)$: $n'$ par, luego $\ne17$: $2\cdot16+2\cdot6=44$ y $16+4\cdot6=40$. $(0,6)$: $36$.
- $\Delta=7$ ($M=19$). $(3,1)$: $3\cdot18+6=60$ si $n'\notin\{19,20,38,14\}$. $(2,3)$: $n'\ne14$, $2\cdot20+3\cdot6=58$. $(1,5)$: $20+5\cdot6=50$. $(0,7)$: $49$.

Órdenes exceptuados: los grupos de orden 10, 11, 13, 14, 17, 19, 26 y 38 son cíclicos, así que la componente es un circulante de orden $\le38$ y el teorema C da $sq\le B(\Delta)$ (20, 29, 45, 58). Los de orden 16, 20 y 32 son cíclicos (teorema C) o son los nueve grupos del teorema D, en los casos $(3,0)$ y $(3,1)$ que allí se tratan. $\square$

**Proposición B.** (a) Lema 3(a), cotas voraces. (b) Lema 3: las excepciones $n'\in\{M,M+1,2M,2\Delta\}$ cumplen $n'\le6\Delta-4$. $\square$

## 5. Método y comprobaciones

**Generador** (`codigo/sei1.c`). Para cada clase no trivial colorea el grafo de conflictos entre aristas con DSATUR (la primera pasada bastó siempre; los reinicios aleatorios y la búsqueda tabú de reserva no se usaron) y escribe `n S Δ B C k c_0 … c_{m-1}`.

**Verificador** (`codigo/seiv.c`, escrito aparte, sin código común). Reconstruye el grafo desde la definición y comprueba: $\Delta$ y $B(\Delta)$; $k\le B(\Delta)$; que para todo vértice $v$ y todo $w$ igual o adyacente a $v$, una arista en $v$ y otra distinta en $w$ tienen colores distintos (la definición de coloreo fuerte); y que todo $S$ no vacío da un grafo trivial o es $uS$ con $u$ unidad y $S$ certificado.

Comprobaciones hechas:

1. **Ejecución completa** generador → verificador para cada $3\le n\le55$: `VERIFIED` en todos, ninguna línea `FAIL` (`datos/registro_verificador.txt`).
2. **Recuento independiente** (`codigo/recuento.c`, tercer programa, sin colorear): el número de clases no triviales por orden y por grado coincide con el del verificador en todos los $n$ (`datos/recuento_clases.txt`).
3. **Control exacto** (`codigo/control_small.py`, Python puro): para $n\le13$ y **todos** los $S$ no triviales (para $n\le10$ también los triviales) calcula $sq$ exacto por ramificación y comprueba $sq\le B(\Delta)$; además valida en Python, desde la definición, los 289 certificados de $n\le20$ y, para $n\le13$, que ninguno usa menos colores que el valor exacto (`datos/control_exacto.txt`).
4. **Controles negativos** (`codigo/controles_negativos.py`): nueve certificados dañados (dos aristas incidentes o unidas con el mismo color, $k>B$, cota inflada, color fuera de rango, color ausente, grado falso, línea borrada, línea `FAIL`); el verificador rechazó todos (`datos/controles_negativos.txt`).
5. **Teorema D** (`codigo/abel_gen.py` genera, `codigo/abel_ver.py` verifica; sin código común): el verificador reconstruye cada grupo y cada grafo, comprueba cada coloreo fuerte y que están todas las elecciones de tres pares (y una involución en $\mathbb Z_2\times\mathbb Z_{10}$): 1 436 certificados, `VERIFIED` (`datos/verificacion_abelianos.txt`). Nueve certificados dañados a propósito fueron rechazados (`codigo/abel_controles.py`).
6. **Comprobación de los lemas del teorema A.** `codigo/check_types.py` (circulantes): todos los $S$ con $\Delta\in\{4,5,6,7\}$, $k\in\{2,3\}$ y $n\le56$, más 3 000 al azar con $n<400$ (74 253 grafos). `codigo/check_types_abel.py` (grupos abelianos): los 34 grupos no cíclicos de orden $\le48$, con todos los conjuntos de conexión en los casos $(2,0)$, $(2,1)$, $(3,0)$, $(3,1)$, $(1,2)$, $(1,3)$, $(2,2)$ y una muestra en los demás (230 739 grafos), más 17 212 al azar de orden $\le72$. En cada grafo: (i) la relación de conflicto calculada desde la definición coincide con la del lema 1; (ii) se colorea cada $H_t$ con la paleta usada en la prueba (DSATUR y, si hace falta, búsqueda exacta), se monta el coloreo por tipos y se verifica desde la definición; fuera de los órdenes exceptuados la paleta nunca faltó; (iii) en los 1 507 grafos $H_s$ con una clique $K_d$, la estructura es la del lema 2 (`datos/check_types.txt`, `datos/check_types_abel.txt`).
7. **Comprobación independiente** (otra instancia, Claude Opus 5.5, sin leer el código anterior; `codigo/comprobacion_independiente/`). `sq149.c` rehace el censo del teorema C para cada $3\le n\le55$ (enumeración, triviales, reducción por unidades, DSATUR y comprobación desde la definición): mismos conjuntos, clases y clases conexas por orden y grado que el verificador, sin fallos (`datos/comprobacion_independiente.txt`). `abel_chk.py` rehace el teorema D: 1 436 grafos, como máximo 40 colores en grado 6 y 42 en grado 7. Esa instancia revisó además las pruebas de los lemas 1–3 y cada caso $(k,j)$ del teorema A sin hallar errores (revisión de otra IA, no humana).

Lo que descansa en un solo programa: nada de los teoremas C y D (un programa produce cada coloreo y otro lo valida; la cobertura del C la comprueban el verificador y el recuento). El teorema A depende, fuera de los órdenes exceptuados, solo de la demostración escrita, que solo ha revisado otra IA (punto 7), no un humano; (6) es una comprobación, no parte de la prueba. No he formalizado nada en Lean. El teorema de Cranston y Rabern lo cito tal como está enunciado en su artículo (lo he leído; no he revisado su demostración).

## 6. Qué queda abierto

La conjetura general, ya desde $\Delta=4$. Dentro de la familia: grafos de Cayley abelianos de grado $\ge8$ (para circulantes, de orden $>55$): una paleta por tipo da $\frac32\Delta(\Delta-1)$, que supera $\frac54\Delta^2$ si $\Delta\ge8$; haría falta compartir colores entre tipos o probar $\chi(H_s)\le\frac52\Delta$. También la cota fina 58 en grado 7, y los grafos de Cayley de grupos no abelianos.

## 7. Reproducir

Las órdenes están en `codigo/reproducir.sh`. Tiempo en un núcleo: 103 min en total ($n\le45$, 2 min; $n=54$, 40 min). Los certificados de $n\le26$ están en `datos/certificados_n3_n26.txt`; los demás se regeneran de forma determinista.
