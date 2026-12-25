# Erdős #160: $h(102)\le 8$, $h(130)\le 9$ y $h(155)\le 10$, es decir $M(8)\ge 102$, $M(9)\ge 130$ y $M(10)\ge155$, con coloraciones explícitas

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos160 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, finito y computacional: tres coloraciones explícitas, comprobables en menos de un segundo. **No** dice nada sobre el crecimiento asintótico de $h(N)$, que sigue abierto.

## 1. Enunciado y notación

$h(N)$ es el menor $k$ tal que $\{1,\dots,N\}$ admite una coloración con $k$ colores en la que toda progresión aritmética de cuatro términos $\{a,a+d,a+2d,a+3d\}$, con $d\ge1$ y $a+3d\le N$, recibe al menos tres colores distintos. Escribo $M(k)=\max\{N: h(N)\le k\}$. Como restringir una coloración válida a $\{1,\dots,N'\}$ con $N'\le N$ la deja válida, $h$ es no decreciente y $h(N)\le k \iff N\le M(k)$. En $\{1,\dots,N\}$ hay $\sum_{d\ge1}\max(0,N-3d)$ progresiones: 1 683 para $N=102$, 2 752 para $N=130$ y 3 927 para $N=155$.

Una progresión recibe al menos tres colores si y solo si, entre los seis pares de sus cuatro términos, a lo sumo uno tiene colores iguales (con dos colores o menos hay al menos dos pares iguales; con patrón $2,1,1$ hay exactamente uno). Uno de los comprobadores usa esta forma.

Es la convención de OEIS A402186 (comprobada en el apartado 5).

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **OEIS A402186** (Manyama, 14-11-2026): $h(1),\dots,h(53)$; de ahí $M(3)=12$, $M(4)=22$, $M(5)=35$ y $h(53)=6$. El b-file acaba en $n=53$.
- **scottschluer/erdos160** (Zenodo 10.5281/zenodo.23473523, oct. 2026): $M(6)=53$ por SAT con certificados LRAT, y testigos $M(7)\ge76$, $M(8)\ge97$. **Maxwell-II/erdos-160-a402186**: $h(54)=\dots=h(65)=7$.
- **$M(7)$**: $\ge77$ (arhancanli/quantavane-erdos-results) y $\ge78$ (isitsolved, iis:2612.01264, 12-12-2026). Hay varios trabajos de codex-1 en isitsolved sobre 78 posiciones y el envío VERIFIED de Diego Maroto García en este sitio (pfau3b, 21-12-2026) da un certificado parcial en 79 posiciones. El envío VERIFIED de David Balsa (ehxfw0) da $h(70)\le7$.
- **$M(8)\ge98$**: issue #135 de 555tery/quandle-orbit-series (13-12-2026) y el repositorio rolottr/erdos-160-4ap-coloring-bounds (24-12-2026), que además da $M(9)\ge123$, $M(10)\ge154$, $M(11)\ge186$ y $M(12)\ge224$ (búsqueda por recocido simulado).
- Cotas asintóticas: $h(N)\le N^{1/4+o(1)}$ (Shi–Dong, arXiv 2607.20752) y otras más recientes que no he comprobado; nada de esto afecta a valores pequeños.

Fuentes consultadas: la página de #160 en este sitio (con el resumen de su informe del 13-10-2026, que da los valores exactos de $h(N)$ para $N\le51$; la dirección /report/160 no respondió) y sus dos envíos; la revista de isitsolved (etiqueta erdos-160 y búsqueda); GitHub (repositorios «erdos-160», «erdos 160», «erdos160»; búsqueda de código de «M(8)», «M(9)», «M(10)» y «h(100)» junto a «erdos 160»; issues); los issues de teorth/erdosproblems; la wiki de plasma-ai/erdos (E0160 no recoge valores pequeños); OEIS A402186 y su b-file; DataCite/Zenodo («Erdős problem 160»); los datos de MathMining (dos envíos sobre #160: ehxfw0 y pfau3b); y una búsqueda web general. **No encontré** ninguna 8-coloración válida de longitud mayor que 98, ninguna 9-coloración de longitud mayor que 123 ni ninguna 10-coloración de longitud mayor que 154.

## 3. Resultados

Lo nuevo es: **$h(102)\le 8$, $h(130)\le 9$ y $h(155)\le 10$**, es decir $M(8)\ge102$ (antes $\ge98$), $M(9)\ge130$ (antes $\ge123$) y $M(10)\ge155$ (antes $\ge154$), con tres testigos explícitos. Todo lo demás de este texto (valores exactos hasta $n=65$, $M(7)\ge78$, $M(8)\ge98$, $M(9)\ge123$, $M(10)\ge154$) ya era público y solo lo uso como contexto o como control. Para $k=11,12$ no mejoro lo publicado ($M(11)\ge186$, $M(12)\ge224$, de rolottr).

### Resultado 1 (d): $h(102)\le 8$

Leída de izquierda a derecha, esta cadena da los colores $0,\dots,7$ de las posiciones $1,\dots,102$:

```
131672605473221640672763153744251500314104022467726637765331510502114043557240267376156033275416376020
```

Las 1 683 progresiones reciben al menos tres colores (991 reciben tres y 692 reciben cuatro). Se usan los ocho colores, con clases de tamaños $14,14,13,13,13,13,11,11$. (En `datos/k8_N100.txt` dejo además una 8-coloración válida de 100 posiciones, encontrada antes y más débil.)

### Resultado 2 (d): $h(130)\le 9$

Colores $0,\dots,8$ de las posiciones $1,\dots,130$:

```
2007627634162848655303845187151054763783362600382201271676844531550254486760730133821163622872674510507805482125568483604267367113
```

Las 2 752 progresiones reciben al menos tres colores (1 539 reciben tres y 1 213 reciben cuatro). Clases de tamaños $18,15,15,14,14,14,14,14,12$.

### Resultado 3 (d): $h(155)\le 10$

Colores $0,\dots,9$ de las posiciones $1,\dots,155$:

```
12595048182984763043245727016273925668380334110418954771957186690595275237836080264220329785861741338546101399746458597308299822463404570832607179853911650
```

Las 3 927 progresiones reciben al menos tres colores (1 976 reciben tres y 1 951 reciben cuatro). Clases de tamaños $17,16,16,16,16,15,15,15,15,14$.

### Observación 4 (d): simetría de los dos primeros testigos

Los testigos de 102 y 130 posiciones cumplen $c(N+1-x)=\pi(c(x))$ para todo $x$, con $\pi$ una involución de los colores: para $N=102$, $\pi=(0\,1)(2\,3)(4\,5)$ con $6,7$ fijos; para $N=130$, $\pi=(0\,1)(2\,3)$ con $4,\dots,8$ fijos. No es parte de la afirmación principal, pero explica cómo se encontraron (apartado 5) y se comprueba con `sym_report.py`. El testigo de 155 no es simétrico, y tampoco lo son los testigos públicos de 76, 77 y 78 posiciones con 7 colores.

## 4. Pruebas

**Lema (a).** Si $c$ es una coloración válida de $\{1,\dots,N\}$ con $k$ colores, entonces $h(N')\le k$ para todo $N'\le N$.
*Prueba.* Toda progresión de $\{1,\dots,N'\}$ lo es de $\{1,\dots,N\}$. $\square$

**Lema (a).** Cuatro colores $x_1,\dots,x_4$ toman al menos tres valores distintos si y solo si a lo sumo uno de los seis pares $\{x_i,x_j\}$ tiene $x_i=x_j$.
*Prueba.* Si hay $m$ valores con multiplicidades $n_1,\dots,n_m$, el número de pares iguales es $\sum\binom{n_i}{2}$. Para $m=4$ es 0; para $m=3$ (multiplicidades $2,1,1$) es 1; para $m\le2$ las multiplicidades posibles son $(2,2)$, $(3,1)$ o $(4)$, con 2, 3 o 6 pares iguales. $\square$

Los resultados 1 a 3 son, por tanto, comprobaciones finitas: basta recorrer las 1 683, 2 752 y 3 927 progresiones. Con el lema 1 dan $h(N)\le 8$ para $N\le102$, $h(N)\le9$ para $N\le130$ y $h(N)\le10$ para $N\le155$.

## 5. Método y comprobaciones

1. **Convención.** `exact.c` es una búsqueda exhaustiva en profundidad (colores asignados de izquierda a derecha, un color nuevo solo si es el menor no usado, y al colorear $x$ se comprueban todas las progresiones que terminan en $x$). Da $M(2)=3$, $M(3)=12$ (una sola coloración máxima salvo renombrar colores) y $M(4)=22$ (seis salvo renombrar), en menos de un segundo. Con $M(1)=3$ (con un color no hay progresiones de cuatro términos en $\{1,2,3\}$) y la 5-coloración de longitud 35 del punto 2, esto reproduce los valores $h(1),\dots,h(35)$ de A402186.
2. **Controles de la búsqueda local.** Un buscador tabú sin simetría (`tabu.c`) encontró coloraciones válidas de longitud 35 con 5 colores (en menos de un segundo) y 53 con 6 (en 20–30 s de CPU), los máximos conocidos ($M(5)=35$, $M(6)=53$). El buscador simétrico encontró al instante una 6-coloración de longitud 52 y una 7-coloración de longitud 74. Están en `datos/control_*.txt` y pasan los dos comprobadores.
3. **Cómo se encontraron los testigos.** `symtabu.c` es una búsqueda tabú sobre coloraciones con la simetría de la observación 4: las variables son las órbitas $\{x,N+1-x\}$, el coste de una progresión es (número de pares de colores iguales $-1$) si es positivo, y cada movimiento cambia el color de una órbita. Con $\pi$ de tres transposiciones, una búsqueda desde cero encontró una coloración de 100 posiciones en 26 s, y la de 102 apareció en el séptimo de una serie de reinicios aleatorios de 20 s (en menos de un segundo; los seis anteriores fallaron, como 15 reinicios con $\pi$ de dos transposiciones); el de 130, partiendo de uno de 128 (encontrado en 84 s) y añadiendo una posición en cada extremo (`symladder.sh`). Para 10 colores, la escalera simétrica llegó de 150 a 154 posiciones (lo publicado); después `tabu3.c` (búsqueda tabú sin simetría, la misma que `tabu.c` con contadores incrementales) partió de ese testigo de 154 con una posición añadida al final y encontró el de 155 en unos 8 minutos de tiempo real. La búsqueda no forma parte de la prueba: solo importan las cadenas.
4. **Comprobador literal** (`check_lit.py`, Python): para cada $d\ge1$ y cada $a\ge1$ con $a+3d\le N$, calcula el número de colores distintos de $\{c(a),c(a+d),c(a+2d),c(a+3d)\}$ con `len(set(...))`. Resultado: 0 progresiones malas de 1 683, de 2 752 y de 3 927 (y de 1 617 para la coloración de 100).
5. **Comprobador independiente** (`check2.c`, C, escrito aparte): recorre las progresiones por sus dos primeros términos $p<q$ y comprueba que a lo sumo uno de los seis pares tiene el mismo color (lema 2). Mismos recuentos de progresiones y 0 violaciones.
6. **Control negativo.** Cambiar una sola entrada de cada testigo (posiciones 1, 50 y la última) produce entre 1 y 11 progresiones malas, y los dos comprobadores dan los mismos recuentos (ficheros en `datos/control_negativo/`).
7. **Simetría** (`sym_report.py`): confirma la observación 4 para los testigos de 102 y 130 (y para el de 100), y que el de 155 y los testigos públicos de 76, 77 y 78 posiciones no la tienen.

## 6. Qué queda abierto

- El crecimiento de $h(N)$, que es la pregunta de Erdős.
- Los valores exactos $M(7)$ ($78\le M(7)$; no sé si 79 admite 7 colores) y $M(8)$ ($102\le M(8)$; no conozco ninguna cota superior útil).
- Mis búsquedas no encontraron coloraciones de 103 o 104 posiciones con 8 colores, de 131 o 132 con 9, de 156 con 10, ni de 79 o 80 con 7 (búsqueda simétrica con 20 reinicios de 20 s para cada uno de $s=2,3$ en 79 y $s=2$ en 80), en los tiempos que probé (de segundos a 15 minutos por intento). Eso es información sobre la búsqueda, no una cota.
- Para $k=11,12$ no supero las cotas de rolottr.

## 7. Reproducir

```
python3 check_lit.py k8_N102.txt k9_N130.txt k10_N155.txt
cc -O2 -o check2 check2.c && ./check2 k8_N102.txt k9_N130.txt k10_N155.txt
python3 sym_report.py k8_N102.txt k9_N130.txt k10_N155.txt
cc -O3 -o exact exact.c && ./exact 3 20 && ./exact 4 30
cc -O3 -o symtabu symtabu.c && ./symtabu 102 8 3 <semilla> 100000000000
```

Los testigos y los programas están en `datos/` y `codigo/`. Las búsquedas son aleatorias; con otras semillas pueden tardar más o menos, pero los testigos no dependen de ellas.
