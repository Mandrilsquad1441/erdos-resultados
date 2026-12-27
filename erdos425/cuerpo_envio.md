# Erdős #425: $F_3(n)$ exacto para $98\le n\le 120$ y $F_4(n)$ exacto para $98\le n\le 109$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos425 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: valores finitos de la parte (ii) para $r=3$ y $r=4$. **No** toca la pregunta asintótica. Amplía la tabla de $F_3$ de fq6are ($n\le97$) y la de $F_4$ de q7bsjv ($n\le83$, más $84\le n\le89$, calculados allí pero no reclamados).

## 1. Enunciado y notación

Un conjunto $A\subseteq[n]=\{1,\dots,n\}$ es **$r$-bueno** si dos subconjuntos distintos de $A$ con $r$ elementos (se solapen o no) tienen siempre productos distintos (`RProductsDistinct r A` en Formal Conjectures). $F_r(n)$ es el mayor tamaño de un $A\subseteq[n]$ $r$-bueno. La parte (ii) de #425 pregunta si $F_r(n)\le\pi(n)+O(n^{(r+1)/(2r)})$. Escribo $s=\lfloor\sqrt n\rfloor$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **rolottr/erdos-425-exact-f2-n110** (GitHub, 25-12-2026, 12:07 UTC; lo vi después de escribir esto): $F_2(n)$ exacto para $88\le n\le110$. Es $F_2$, no $F_3$ ni $F_4$, así que no toca lo que reclamo aquí. Cita las mismas fronteras de $F_3$ (jartox11, $n\le97$) y $F_4$ (Bitmatico, $n\le83$) que uso.
- **Informe del sitio** (/report/425): $F_2(n)$ exacto hasta $n=61$ y su lema 3 (el lema 1 de abajo). $F_2$ es OEIS A400464; según fq6are, el repositorio thpvz1437/erdos-425-distinct-products lo da hasta $n=87$.
- **fq6are** (jartox11, 22-12-2026, PARTIAL): $F_3(n)$ para $n\le97$. El revisor lo confirmó para $n\le72$; de 73 a 97 se apoya en los registros del autor. En su repositorio (jartox11/erdos-mining) la carpeta de #425 no cambia desde el 22-12-2026 y sus registros llegan a $n=96$.
- **q7bsjv** (Bitmatico, 24-12-2026, PARTIAL): $F_4(n)$ para $n\le83$ (el revisor lo reprodujo hasta 79) y $F_r(n)=F_4(n)$ para $9\le n\le63$ y $4\le r\le F_4(n)-3$. El registro de su programa 1 (Zenodo 25586694, v1.0, la única versión) da además $F_4(84),\dots,F_4(89)=32,32,32,32,32,33$, que el texto **no** reclama. Los cuento como públicos y aquí solo los recalculo como control.
- Para $r=3$, fq6are cita una cota $\pi(n)+O(n^{2/3})$ con prueba en Lean (nlopez7/erdos-425-triple-products). No la he comprobado; no afecta a los valores finitos.
- **No encontré** ningún valor de $F_3(n)$ con $n\ge98$ ni de $F_4(n)$ con $n\ge90$. Busqué en la página del problema, el informe y los dos envíos de este sitio; en el repositorio de jartox11 (también sus cambios del 24-12) y en la cuenta de GitHub de Bitmatico (`bitmaticode`, sin nada sobre #425); en Zenodo (búsqueda de frases «Problem 425», «Erdős #425», «RProductsDistinct»: solo el registro de Bitmatico); en GitHub (repositorios «erdos 425»: theslyprofessor, nlopez7, thpvz1437, KitaKen1, vibemathing); en la wiki de plasma-ai/erdos (#425 abierto, sin reclamaciones); en los datos públicos de MathMining (solo fq6are y q7bsjv para #425); en OEIS (tramos de las dos tablas: sin resultados); y en Formal Conjectures (solo el enunciado).

- **Después de escribir esto** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): usb2gm (thealex9817, 25-12-2026) publica $F_4(n)$ exacto para $84\le n\le97$, con los mismos valores que obtengo; por eso solo reclamo $F_4$ desde $n=98$. El repositorio osvo/erdos-425-factor-partitions (Juan Camilo Osorio Oviedo, 27-12-2026) trata la parte asintótica (ii) y no da valores exactos.

## 3. Resultados

### Resultado 1 (d): $F_3(n)$, todos nuevos

| $n$ | 98 | 99 | 100 | 101 | 102 | 103 | 104 | 105 | 106 | 107 | 108 | 109 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $F_3(n)$ | 37 | 37 | 37 | 38 | 38 | 39 | 39 | 39 | 39 | 40 | 40 | 41 |
| $F_3-\pi$ | 12 | 12 | 12 | 12 | 12 | 12 | 12 | 12 | 12 | 12 | 12 | 12 |

| $n$ | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 120 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| $F_3(n)$ | 41 | 41 | 41 | 42 | 42 | 43 | 43 | 43 | 43 | 43 | 43 |
| $F_3-\pi$ | 12 | 12 | 12 | 12 | 12 | 13 | 13 | 13 | 13 | 13 | 13 |


### Resultado 2 (d): $F_4(n)$

Con * los nuevos, confirmados por A y B. Sin marca, ya públicos: hasta $n=89$ en el registro de q7bsjv y hasta $n=97$ en usb2gm (thealex9817), con los mismos valores.

| $n$ | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 95 | 96 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $F_4(n)$ | 32 | 32 | 32 | 32 | 32 | 33 | 33 | 33 | 33 | 33 | 33 | 33 | 33 |
| $F_4-\pi$ | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 |

| $n$ | 97 | 98 | 99 | 100 | 101 | 102 | 103 | 104 | 105 | 106 | 107 | 108 | 109 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $F_4(n)$ | 34 | 34* | 34* | 34* | 35* | 35* | 36* | 36* | 36* | 36* | 37* | 37* | 38* |
| $F_4-\pi$ | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 | 9 |


**Lo nuevo es** el valor exacto de $F_3(n)$ para los 23 enteros $98\le n\le120$ y de $F_4(n)$ para los 12 enteros $98\le n\le 109$. Cada valor tiene un conjunto testigo comprobado desde la definición y una cota superior obtenida por dos programas de búsqueda distintos (A en cada $n$ compuesto, B en el último $n$ de cada meseta). También es nuevo el lema 4 (cocientes prohibidos), que da las cotas de A, y la parte (iv) del lema 3 en esa generalidad. **Ya era público**, y aquí solo se recalcula: $F_3(n)$ para $n\le97$ (fq6are); $F_4(n)$ para $n\le83$ (q7bsjv) y $F_4(84..89)$ (registro de q7bsjv); $F_4(n)$ para $84\le n\le97$ (usb2gm, de thealex9817, que vi después de calcularlo; coincide); los lemas 1 y 2; las partes (i)-(iii) del lema 3; la idea de exigir $n\in A$ en los saltos (programa 1 de q7bsjv).

Observaciones (c, solo sobre estos datos): $F_3(n)-\pi(n)$ vale 12 para $95\le n\le114$ y 13 para $115\le n\le120$, tras el salto compuesto en $115=5\cdot23$ (entre los saltos compuestos anteriores están $55=5\cdot11$ y $95=5\cdot19$). $F_4(n)-\pi(n)=9$ para todo $84\le n\le109$: en ese tramo $F_4$ solo sube en los primos. Así sigue valiendo hasta $n=109$ la observación de q7bsjv, comprobada allí para $27\le n\le83$: $F_4(n)+1$ es el número de potencias de primo $p^k\le n$ ($k\ge1$). q7bsjv explica por qué falla para $n$ grande.

## 4. Lemas y pruebas (a)

Fijo $n\ge 2$ y $r\in\{3,4\}$. Escribo $s=\lfloor\sqrt n\rfloor$. Una **$k$-relación** en $A$ es un par de subconjuntos disjuntos $X,Y\subseteq A$ con $|X|=|Y|=k$ y $\prod X=\prod Y$. Llamo **libre** a $A$ si no tiene $k$-relaciones con $2\le k\le r$.

**Lema 1 (conocido: lema 3 del informe del sitio; lema 1 de q7bsjv).** Si $|A|\ge 2r-1$, $A$ es $r$-bueno si y solo si es libre. (a)
*Prueba.* Si $S\ne T$ son $r$-subconjuntos con igual producto, $X=S\setminus T$, $Y=T\setminus S$ son disjuntos, del mismo tamaño $k\le r$, con igual producto; $k=1$ es imposible (dos números distintos), así que $k\ge2$. Recíprocamente, dada una $k$-relación $X,Y$ con $k<r$, como $|A\setminus(X\cup Y)|\ge 2r-1-2k\ge r-k$ hay $Z$ con $r-k$ elementos fuera de $X\cup Y$, y $X\cup Z\ne Y\cup Z$ tienen igual producto; si $k=r$, $X,Y$ ya son dos $r$-subconjuntos. $\square$

**Lema 2 (inducción en $n$).** $F_r(n-1)\le F_r(n)\le F_r(n-1)+1$, y si $F_r(n)=F_r(n-1)+1$, todo conjunto $r$-bueno $A\subseteq[n]$ con $|A|=F_r(n)$ contiene a $n$. Si $n$ es primo y $A\subseteq[n-1]$ es libre, $A\cup\{n\}$ es libre. (a)
*Prueba.* Un subconjunto de un conjunto $r$-bueno es $r$-bueno; quitar $n$ da la segunda desigualdad. Si $F_r(n)>F_r(n-1)$ y $n\notin A$, $A\subseteq[n-1]$ tendría más de $F_r(n-1)$ elementos. Si $n$ es primo, es el único múltiplo de $n$ en $[n]$ y no puede estar en una relación (el exponente de $n$ sería distinto en los dos lados). $\square$

**Descomposición.** Todo $a\le n$ es o bien **$s$-liso** (todos sus primos $\le s$; forman el *núcleo* $S$, que incluye el 1) o bien $a=pc$ con un único primo $p>s$ y $c\le m_p:=\lfloor n/p\rfloor<\sqrt n$. Los primos $p>n/2$ ("grandes") solo tienen el múltiplo $p$. Para los primos $s<p\le n/2$ ("medianos") el *patrón* de $p$ en $A$ es $C_p=\{c: pc\in A\}\subseteq\{1,\dots,m_p\}$. Como $p^2>n$, cada elemento tiene exponente $0$ o $1$ en $p$, y en una relación **cada primo $p>s$ divide al mismo número de elementos de $X$ que de $Y$**.

**Lema 3 (forma normal).** Si existe un $A\subseteq[n]$ libre con $|A|\ge T$, existe otro libre $A'\subseteq[n]$ con $|A'|\ge T$ tal que: (i) todo primo grande está en $A'$; (ii) cada primo mediano tiene patrón $\{1\}$ (solo $p$) o un patrón con al menos dos elementos y máximo común divisor $1$ (patrón *activo*); (iii) los patrones activos están en los primos medianos más pequeños; (iv) ordenando los patrones por la clave $(\max C, \sum_{c\in C}2^c)$, las claves no crecen al crecer $p$. (a) Las partes (i)-(iii) son las reducciones (s), (d) y el lema 3 de q7bsjv (fq6are usa las mismas ideas); (iv) extiende a todos los primos medianos el intercambio de primos con igual $\lfloor n/p\rfloor$ de esos dos envíos.
*Prueba.* (i)-(ii): si $p>s$ tiene un solo múltiplo $x$ en $A$, $x$ no está en ninguna relación (exponente de $p$), y se cambia por $p$; si no tiene ninguno, se añade $p$. Si el patrón activo tiene mcd $g>1$, se dividen sus elementos por $g$: en toda relación hay tantos elementos de ese patrón en $X$ como en $Y$, luego ambos lados se dividen por la misma potencia de $g$ y las relaciones se corresponden. (iii)-(iv): cambiar entre sí los patrones de dos primos $p,q>s$ es una biyección que conserva las relaciones (solo importa cuántos elementos de cada primo hay a cada lado), siempre que cada patrón quepa en $\{1,\dots,m\}$ del primo que lo recibe. Sean $p_1<p_2<\cdots$ los primos medianos ($m_{p_1}\ge m_{p_2}\ge\cdots$). Ordeno los patrones activos de mayor a menor clave y doy el $i$-ésimo a $p_i$. Cabe: si el $i$-ésimo tuviera máximo $>m_{p_i}$, los $i$ primeros también (la clave empieza por el máximo), y en el conjunto original cada uno estaba en un primo $p$ con $m_p>m_{p_i}$, o sea $p<p_i$; pero solo hay $i-1$ primos así. Los demás primos medianos reciben $\{1\}$. Ningún paso cambia el tamaño ni saca de $[n]$. $\square$

**Saltos.** Si $T=F_r(n-1)+1$ y existe $A$ de tamaño $T$, el conjunto normalizado $A'$ tiene tamaño exactamente $T$ (lema 2), luego contiene a $n$ (lema 2 otra vez; es la idea del programa 1 de q7bsjv). Así, para $n$ compuesto basta buscar conjuntos normalizados que contienen a $n$: si $n$ es liso, $n$ está en el núcleo; si $n=pc$ con $p$ mediano, $c=m_p$ está en el patrón de $p$ y por (iii) todos los primos medianos menores que $p$ son activos.

Tamaño: $|A'|=\#\{\text{primos }>s\}+|K|+\sum_{\text{activos}}(|C_p|-1)$, con $K=A'\cap S$. Llamo $V=|K|+\sum(|C_p|-1)$.

**Lema 4 (cocientes prohibidos; no lo encontré en fq6are ni en q7bsjv).** Sea $A$ libre en forma normal, $K$ su núcleo. Para $k\ge1$ sea $Q_k(K)$ el conjunto de cocientes $\prod Y/\prod X$ con $X,Y\subseteq K$ disjuntos de tamaño $k$. Para un patrón $C$ sea $Q(C)=\{c/c': c\ne c'\in C\}$. Entonces: (a) $Q(C_p)\cap Q(C_q)=\emptyset$ para $p\ne q$ activos; (b) $Q(C_p)\cap Q_k(K)=\emptyset$ para $k\le r-1$; (c) si $r\ge3$, ningún cociente $(c_1d_1)/(c_2d_2)$ con $c_1\ne c_2\in C_p$, $d_1\ne d_2\in C_q$, $p\ne q$, ni $(c_1c_2)/(c_3c_4)$ con $c_i\in C_p$ distintos, está en $Q_k(K)$ para $k\le r-2$. (a)
*Prueba.* (a) $c/c'=d/d'$ da $pc\cdot qd'=pc'\cdot qd$, una 2-relación. (b) $c/c'=\prod Y/\prod X$ da $\{pc\}\cup X$ frente a $\{pc'\}\cup Y$, una $(k+1)$-relación con $k+1\le r$. (c) $(c_1d_1)/(c_2d_2)=\prod Y/\prod X$ da $\{pc_1,qd_1\}\cup X$ frente a $\{pc_2,qd_2\}\cup Y$, una $(k+2)$-relación; igual con $\{pc_1,pc_2\}\cup X$ frente a $\{pc_3,pc_4\}\cup Y$. Todos los elementos son distintos porque los del núcleo no son múltiplos de $p$ ni de $q$. $\square$

## 5. Método y comprobaciones

Por el lema 2 basta, para cada $n$ compuesto, decidir si existe un conjunto libre de tamaño $F(n-1)+1$; si existe, hay un salto y guardo el conjunto; si no, $F(n)=F(n-1)$. Los dos programas de búsqueda trabajan sobre la forma normal del lema 3.

- **A** (`cfirst.c`, C, 1 hilo): para cada $n$ compuesto busca un conjunto libre de tamaño $F(n-1)+1$ **que contiene a $n$** (párrafo «Saltos»). Construye primero un árbol con todas las sucesiones canónicas de patrones activos, cada nodo con su conjunto $q$ de cocientes $c/c'$ y su conjunto $f$ de cocientes del lema 4(c). Luego recorre los núcleos $K$ en profundidad (elementos lisos en orden decreciente) manteniendo los cocientes prohibidos por $K$: $b$ (lema 4(b)) y $b_2$ (lema 4(c)). La cota en cada nodo es $|K|$ + una cota de «muñeca rusa» para el resto del núcleo + el mayor valor de patrones con $q\cap b=\emptyset$ y $(q\cup f)\cap b_2=\emptyset$ (tablas de máximos sobre subconjuntos de los primeros 27 cocientes). Donde la cota no poda, recorre el árbol de patrones con la prueba completa de productos. Los productos de $k$-subconjuntos se guardan en mapas de bits. Usé dos versiones: v2 (sin el lema 4(c)) y v4 (con él).
- **B** (`pfirst.c`, C, 1 hilo, escrito aparte con otras estructuras): decide si existe **algún** conjunto libre de tamaño $T$ en $[n]$, sin forzar $n$. Recorre primero los patrones (con otro orden canónico: máximo, luego suma, luego lista decreciente; el lema 3 vale para cualquier orden total que refine el máximo) y, para cada multiconjunto, calcula de forma exacta el mayor núcleo compatible. Cota: una tabla con el mayor núcleo libre cuyos cocientes prohibidos (lema 4(b) con $k\le2$, o $k\le3$ en la variante `KBMAX=3`) evitan un conjunto dado, calculada recorriendo **todos** los núcleos libres que pueden llegar a un tamaño útil. Usa tablas hash de productos con deshacer en pila. No usa el lema 4(c) ni el párrafo «Saltos».
- **Tercero** (`tercero.c`, C, escrito aparte de A y B): para cada $n$ compuesto decide si hay un conjunto libre en forma normal de tamaño $F(n-1)+1$ que contiene a $n$. Primero los patrones activos en orden canónico de clave, luego el núcleo con una cota de «muñeca rusa» calculada sobre el núcleo solo. La libertad se comprueba con productos enteros exactos de todos los subconjuntos de $k\le r$ elementos de la parte que puede entrar en relaciones (núcleo y patrones activos), guardados en mapas de bits. Usa los lemas 1-3 y el párrafo «Saltos», no el lema 4.
- **C** (Python, definición literal): `witnesses_logs.py` arma un conjunto testigo para cada $n$ (el de A en cada salto compuesto, el anterior más $n$ en cada primo, el anterior en cada meseta) y comprueba que tiene $F(n)$ elementos en $[n]$ y que los $\binom{F(n)}{r}$ productos son distintos. `brute.py` calcula $F_r(n)$ para $n\le30$ solo con la definición y el lema 2.

Comprobaciones:
1. A (v4) reproduce la tabla de fq6are para todo $n\le97$ y la de q7bsjv para todo $n\le83$, y también los valores no reclamados $F_4(84..89)$.
2. Las versiones v2 y v4 de A dan los mismos valores en todo el rango donde corrieron las dos ($r=3$: $71\le n\le120$; $r=4$: $12\le n\le95$).
3. B confirma la cota superior en el último $n$ de cada meseta del rango nuevo: $r=3$: $n=100,102,106,108,112,114,120$; $r=4$: $n=96,100,102,106,108$ (109 es primo). Todas terminan en `NONE`. Con la monotonía, esto da la cota superior para todos los $n$ nuevos; los saltos quedan cerrados por $F(n)\le F(n-1)+1$. Para $r=4$ en $n=106$ y $108$ usé B compilado con `-DKBMAX=3`: la tabla de núcleos usa el lema 4(b) hasta $k=3$ y no solo $k\le2$. Las dos compilaciones dan `NONE` en $n=96$ y en $n=72$ ($F_4(72)\le28$); la de `KBMAX=3` encuentra en $n=81$ un conjunto de 31 elementos (comprobado desde la definición) y da $F_4(81)\le31$. B (normal) también da $F_3(60)\le26$ y $F_3(66)\le27$ (valores publicados).
4. C comprueba desde la definición un conjunto de tamaño $F_r(n)$ para cada $n\le 120$ ($r=3$) y $n\le 109$ ($r=4$).
5. `brute.py` coincide con las dos tablas para $n\le30$.

Límites: no hay certificados SAT; las cotas superiores dependen de ejecutar A y B. Los dos los escribió el mismo modelo y comparten los lemas 1-3 y 4(a)-(b) (B usa 4(b) con $k\le2$ o $k\le3$). C y `brute.py` no usan los lemas 1, 3 y 4.
6. **Tercer programa** (`datos/tercero_salidas.txt`). En los pasos publicados (todos los $n$ compuestos con $12\le n\le97$ para $r=3$ y $12\le n\le89$ para $r=4$) da el mismo resultado que las tablas de fq6are y q7bsjv en los 125 casos. En el rango nuevo da `NONE` en todos los $n$ compuestos de $90\le n\le109$ para $r=4$ y de $98\le n\le120$ para $r=3$, salvo $n=115$, donde encuentra el salto. Junto con $F(n)\le F(n-1)+1$ y los saltos en los primos, esto confirma de forma independiente los 20 valores de $F_4$ con $90\le n\le109$ (los 8 primeros ya están en usb2gm) y los 23 valores de $F_3$. El caso más largo, $r=3$, $n=119$, necesitó $1{,}17\cdot10^{10}$ nodos.

## 6. Qué queda abierto

La pregunta asintótica (ii) para todo $r\ge2$ (y la (i) para $r=2$). Estos valores no la deciden. No extiendo la afirmación de q7bsjv sobre $F_r=F_4$ para muchos $r$. Los programas están limitados por $s\le11$ ($n<144$); el coste crece deprisa con $n$.

## 7. Reproducir

En `codigo/` (C99 y Python 3 sin paquetes; ejecutar desde esa carpeta):

```
cc -O3 -march=native -o cfirst cfirst.c
cc -O3 -march=native -o pfirst pfirst.c
cc -O3 -march=native -DKBMAX=3 -o pfirst_kb3 pfirst.c   # variante usada para r=4, n=106 y 108
python3 -I drive2.py 3 12 8 120      # A, r=3: una línea por n; guarda cada salida en ../logs/r3/
python3 -I drive2.py 4 12 8 109      # A, r=4 (F_4(11)=8)
./pfirst 120 3 44                     # B en un fin de meseta: debe acabar en NONE
python3 -I witnesses_logs.py 3 ../datos/tabla_F3.txt ../datos/A_salidas_r3 testigos_F3.txt
python3 -I brute.py 3 30              # solo la definición, n <= 30
```

`./cfirst n r T 1` busca un conjunto libre de tamaño $T$ que contiene a $n$ e imprime `FOUND ... defcheck=OK set: ...` o `NONE`. En esta máquina (compartida, a media potencia) A tardó en total 925 s de CPU para $r=3$, $n\le120$, y 1531 s para $r=4$, $n\le 109$; cada ejecución de B en un fin de meseta tardó entre 4 y 40 minutos de CPU. En `datos/` están las tablas, los testigos (`n F a1 a2 ...`), los registros de A y las salidas de B.
