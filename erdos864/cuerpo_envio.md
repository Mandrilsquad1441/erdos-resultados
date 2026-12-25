# Erdős #864: $F(N)$ exacto para $159\le N\le169$, con $F(168)=20$ y $F(169)=21$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos864 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. **No** decide la pregunta asintótica ($|A|\le(1+o(1))\tfrac{2}{\sqrt3}N^{1/2}$). Prolonga la tabla exacta de OEIS A389182 de $N=158$ a $N=169$.

## 1. Enunciado y notación

Para $A\subseteq\{1,\dots,N\}$, una *representación* de $n$ es un par $a\le b$ de elementos de $A$ con $a+b=n$ (se admite $a=b$). Digo que $A$ es *admisible* si a lo sumo un entero tiene dos o más representaciones. $F(N)$ es el mayor $|A|$ con $A\subseteq\{1,\dots,N\}$ admisible (OEIS A389182). La condición es hereditaria y no cambia al trasladar. Por eso $F(N)\ge m$ equivale a que exista un conjunto admisible de $m$ enteros con diámetro $\max A-\min A\le N-1$. Además $F(N)\le F(N+1)\le F(N)+1$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **OEIS A389182.** El b-file actual (n = 1..158, instalado el 03-12-2026) tiene los términos 1..100 de A. Ferudun, 101..117 de K. Russell, 118..153 del informe de este sitio y 154..158 de C. D. Orakwue. En particular $F(153)=\dots=F(158)=20$.
- **Informe del sitio** (/report/864, 12-08-2026). Da $F$ exacto hasta 153, el lema de reflexión de diferencias y la reducción al «núcleo reflejado» que uso aquí (los lemas 1 y 3 son suyos). También publica los recuentos de núcleos válidos para 18, 19 y 20 puntos, que uso como control.
- **Víctor Gómez** (envío abdjt6, VERIFIED el 21-12-2026). Da testigos simétricos con $F(169)\ge21$, $F(192)\ge22$, $F(217)\ge23$, $F(232)\ge24$ y $F(257)\ge25$. Son **solo cotas inferiores**: la revisión dice expresamente que no se sabe si son óptimas, y su búsqueda exhaustiva se limita a la clase simétrica.
- **David Balsa** (repositorio `davidbp87-droid/erdos-864-f315-witness`, 24-12-2026): $F(315)\ge26$, también una cota inferior.
- **rolottr** (repositorio `rolottr/erdos-864-near-sidon-records`, creado el 25-12-2026 a las 05:01 UTC): cotas inferiores $F(306)\ge26$ y $F(355)\ge27,\dots,F(763)\ge36$. Su texto dice que los valores exactos llegan hasta $N=158$.
- **teorth/erdosproblems.** El issue #143 (D. Spencer) tiene la tabla hasta 69. El issue #548 (M. Wambugu) da las poblaciones completas de extremales en los umbrales $\le86$, sin términos nuevos de $F$.
- Los envíos de R. R. Kawane, el registro de Zenodo 10.5281/zenodo.25127673 («Two-sided lifts…», 12-12-2026) y el issue #1120 de `1337isnot1337/solved-conjectures` son analíticos. Tratan la pregunta asintótica, que siguen dejando abierta, y no dan cotas superiores finitas.
- **No encontré** ninguna cota superior $F(N)\le20$ para $N>158$, ni ningún valor exacto de $F(N)$ con $N\ge159$. Busqué en:
  - OEIS: la entrada, el b-file y el historial de A389182;
  - este sitio: el problema, el informe y los 8 envíos sobre #864;
  - MathMining: las filas de #864;
  - la wiki de plasma-ai/erdos, donde #864 figura abierto y sin reclamaciones;
  - los issues de teorth/erdosproblems;
  - GitHub: repositorios «erdos 864», «erdos864», «A389182», «one repeated sum» y «864 sidon»; código «erdos 864 169», «A389182 169», «"F(169)" sidon» y «erdos_864 21 167»; los repositorios recientes de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop y viftode4; y `miyosep/erdos-864-c021`, `fchautems/erdos-864-research` y `runes780/erdos-864-forum-package`, que son analíticos o solo calculan casos pequeños de otras funciones;
  - una búsqueda web.

  La API de arXiv respondió «Rate exceeded» y no pude consultarla.

## 3. Resultados

**Teorema 1 (d).** No existe ningún conjunto admisible de 21 enteros con diámetro $\le167$. Es decir, $F(168)\le20$.

**Corolario 2 (d, con el testigo de Gómez).**
$$F(153)=F(154)=\dots=F(168)=20,\qquad F(169)=21.$$
Por tanto el umbral $N_{21}=\min\{N:F(N)=21\}$ vale $169$.

*Prueba.* $F(153)=20$ ya se conocía y $F$ es creciente. El teorema 1 da $F(168)\le20$. El conjunto de Gómez
$$\{1,2,5,12,14,32,37,56,71,77,85,93,99,114,133,138,156,158,165,168,169\}$$
es admisible: su única suma repetida es $170$, con 11 representaciones, y lo recompruebo por definición. Así $F(169)\ge21$, y además $F(169)\le F(168)+1=21$. $\square$

**Resultado 3 (d).** El testigo de Gómez es el **único** subconjunto admisible de 21 elementos de $\{1,\dots,169\}$. Equivalentemente, hay exactamente una clase de traslación de conjuntos admisibles de 21 enteros con diámetro $\le168$. Ese conjunto es simétrico respecto de $85$, lo que concuerda con la conjetura de rigidez en los umbrales de Wambugu (issue #548), comprobada hasta ahora solo hasta 86.

**Lo nuevo es:**
- la cota superior $F(168)\le20$ (teorema 1), que no encontré en ninguna fuente;
- con ella, los once valores exactos $F(159)=\dots=F(168)=20$ y $F(169)=21$, y el umbral $N_{21}=169$;
- la unicidad del extremal en $N=169$ (resultado 3).

**No es nuevo:**
- la cota inferior $F(169)\ge21$ y su testigo (Gómez, abdjt6);
- los valores $F(N)$ con $N\le158$ (A389182);
- la reducción al núcleo reflejado y el lema de reflexión de diferencias (informe del sitio);
- el método de búsqueda, que es el del informe del sitio organizado de otras dos maneras.

## 4. Lemas

Sea $A$ admisible, con $m$ elementos, diámetro $L$ y suma excepcional $\sigma$. Si no hay suma repetida, $A$ es de Sidon y $L\ge\binom m2$. Sean $R=A\cap(\sigma-A)$ (el *núcleo*) y $q$ el número de representaciones de $\sigma$. Llamo *satélites* a los elementos de $A\setminus R$.

**Lema 1 (a, del informe del sitio).** Si $x-y=u-v>0$ con $(x,y)\ne(u,v)$, entonces $(u,v)=(\sigma-y,\sigma-x)$, y los cuatro están en $R$.
*Prueba.* $x+v=u+y$ son dos representaciones distintas de una misma suma (no pueden coincidir, porque $x\ne y$), así que esa suma es $\sigma$. $\square$

Por tanto cada diferencia positiva aparece a lo sumo dos veces, y solo se repiten las de pares de $R$ que no son su propio reflejo. Hay $D=q(q-1)$ diferencias repetidas si $|R|=2q$ (sin punto medio) y $D=(q-1)^2$ si $|R|=2q-1$ (con $\sigma/2\in A$). Como las $\binom m2-D$ diferencias distintas son enteros de $[1,L]$:
$$L\ \ge\ \binom m2-D.\tag{1}$$

**Lema 2 (a).** Para $m=21$ y $L\le167$ solo quedan siete casos: $|R|=r\in\{15,16,\dots,21\}$, con $21-r$ satélites.
*Prueba.* $\binom{21}2=210$, así que (1) exige $D\ge43$. Sin punto medio, $q(q-1)\ge43$ obliga a $q\ge8$, es decir, $r=2q\ge16$. Con punto medio, $(q-1)^2\ge43$ obliga a $q\ge8$, es decir, $r=2q-1\ge15$. Además $r\le21$, y el caso de Sidon queda excluido porque daría $L\ge210$. $\square$
Para $L\le168$ entra además $r=14$: con $q=7$ sin punto medio, $D=42$ y $L\ge168$.

**Lema 3 (a, normalización).** Tras trasladar, $\min R=0$ y $\max R=T$; entonces $\sigma=T$ y $R=T-R$.
- El conjunto $B=R\cap[0,T/2)$ es de Sidon, contiene a $0$ y cumple $R=B\cup(T-B)$, más $\{T/2\}$ si $r$ es impar.
- Toda suma de dos elementos de $R$ distinta de $T$ aparece una sola vez.
- Si $z$ es un satélite, ninguna suma $z+a$ con $a\in A$ (incluida $2z$) vale $T$; si no, $T-z\in A$ y $z\in R$. Por tanto todas las sumas en las que interviene $z$ son únicas.
- $T\ge\lfloor r^2/4\rfloor$, porque el núcleo tiene $\lfloor r^2/4\rfloor$ diferencias distintas, y todos los elementos de $A$ están en $[T-L,\,L]$.

*Prueba.* $\min R+\max R=\sigma$ porque $R=\sigma-R$. Dos sumas iguales dentro de $B$ serían menores que $T$, luego distintas de $\sigma$. El resto es la definición junto con el lema 1. $\square$

Así, buscar un $A$ de 21 elementos con $L\le167$ equivale a lo siguiente: para cada $r\in\{15,\dots,21\}$ y cada $T\in[\lfloor r^2/4\rfloor,167]$ (par si $r$ es impar), recorrer todos los núcleos válidos y todas las formas de añadir $21-r$ satélites con sumas nuevas y diámetro total $\le167$.

**Lema 4 (a; filtros que usa solo el programa 2b).**
(i) Si $T=b_1+b_2+d$, con $b_1\le b_2$ en $B$ y $d=b'-b>0$ una diferencia de $B$, el núcleo no es válido.
(ii) En el caso $r$, el diámetro final cumple $L\ge\binom m2-D(r)$, por (1).
*Prueba de (i).* $b_1+b_2=b+(T-b')$ son dos representaciones de una suma menor que $T$. $\square$

## 5. Método y comprobaciones

- **Programa 1** (`core1b.c`, C). Fija $T$ y construye el núcleo elemento a elemento, añadiendo $b$ y $T-b$ a la vez. Usa un mapa de bits de sumas usadas en el que $T$ se marca de entrada, y poda en cuanto aparece una segunda suma repetida. En cada hoja añade los satélites en orden creciente; filtra los candidatos con un OR de desplazamientos del mapa de sumas. `core1.c` es la versión sin filtros de bits: misma lógica, más lenta, y la usé como referencia.
- **Programa 2** (`core2.c`, C, escrito aparte).
  - Primero enumera las reglas de Golomb $B$ con $0\in B$, por diferencias distintas y sin fijar $T$.
  - Después prueba cada $T$: construye $R$ y cuenta **todas** las sumas de pares con un vector de contadores.
  - Añade los satélites en orden **decreciente**, también con contadores.
  - Vuelve a comprobar cada conjunto completo desde cero con un verificador de la definición.

  `core2b.c` es el mismo programa con los dos filtros del lema 4 delante; las parejas $(B,T)$ que sobreviven se comprueban igual, por definición.
- **Fuerza bruta** (`brute.py`, Python). Recorre literalmente los subconjuntos de $[0,L]$ que contienen a $0$ y aplica la definición tal cual.

Comprobaciones:
1. Para 18 puntos y diámetro $\le115$, los programas 1 y 2 reproducen **toda** la tabla publicada en el informe del sitio, sin soluciones:
   - reglas de Golomb: 51 140; 1 697 946; 3 367 288;
   - parejas $(B,T)$: 190 268; 4 813 064; 11 324 078; 15 775 280; 34 917 916;
   - núcleos válidos: 0; 105; 43 399; 114 112; 2 837 087.
2. Para 19 puntos y diámetro $\le133$, `core1.c` reproduce los recuentos publicados de núcleos válidos (0; 1 297; 22 271; 1 920 748; 1 565 022; 22 183 488), sin soluciones. Para 20 puntos y diámetro $\le151$, los programas 1 y 2b reproducen los siete recuentos publicados (0; 489; 240 837; 758 979; 27 176 695; 11 169 166; 109 972 454 para $r=20,\dots,14$), sin soluciones. Además coinciden entre sí en las 249 parejas $(r,T)$ con algún núcleo.
3. Para cada $m=4,\dots,17$, los programas 1, 2 y 2b dan 0 conjuntos con diámetro $\le N_m-2$ y al menos uno con diámetro $N_m-1$, donde $N_m$ es el umbral de A389182. Para $m\le16$, el número de soluciones en el umbral coincide con la tabla de Wambugu (issue #548): 1, 1, 3, 2, 3, 1, 1, 1, 8, 6, 3, 1, 1.
4. Para trece pares pequeños $(m,L)$ con $L<\binom m2$, de $(6,10)$ a $(10,33)$, la fuerza bruta y los programas 1, 2 y 2b cuentan exactamente las mismas clases de conjuntos admisibles; por ejemplo 72 para $(6,14)$, 211 para $(7,20)$, 141 para $(8,25)$ y 14 para $(10,33)$. Esta comparación detectó un error en la primera versión del filtro (ii) del programa 2b: podaba indebidamente cuando el único satélite amplía el máximo. Lo corregí antes de las ejecuciones que cito.
5. **Teorema 1.** Para 21 puntos y diámetro $\le167$, los programas 1, 2 y 2b terminan con 0 soluciones en los siete casos.
   - Los recuentos de núcleos válidos de los tres coinciden en las 236 parejas $(r,T)$ que tienen algún núcleo.
   - Por caso son 0; 1 154; 39 553; 6 005 872; 7 704 442; 168 504 702 y 45 426 818, para $r=21,20,\dots,15$.
   - La versión de referencia `core1.c` da los mismos recuentos en los casos $r\ge17$.
   - Tiempos con un hilo: 331 s (programa 1), 811 s (programa 2) y 587 s (programa 2b).
6. **Resultado 3.** Para 21 puntos y diámetro $\le168$ (ocho casos, ahora con $r=14$), el programa 1 encuentra una sola solución: $\{0,1,4,11,\dots,164,167,168\}$, que es el testigo de Gómez trasladado en $-1$ ($r=21$, $T=168$). El programa 2b encuentra exactamente la misma y ninguna otra.
   - Los recuentos de núcleos válidos de los dos coinciden en las 344 parejas $(r,T)$ con algún núcleo; por caso son 380 029 789; 52 645 368; 186 052 067; 9 727 818; 7 130 599; 60 501; 1 623 y 1, para $r=14,\dots,21$.
   - Tiempos: 1 146 s y 2 806 s.
7. `verifica_testigo.py` recuenta las 231 sumas del testigo y encuentra una sola suma repetida (170, 11 veces). Un control alterado (el segundo elemento más 1) da 13 sumas repetidas.
8. **Comprobación independiente** (Claude Opus 5.5, `comprobacion_independiente.c`, escrito aparte de los programas 1 y 2). Recorre por $(r,T)$ los núcleos válidos añadiendo $b$ y $T-b$, con contadores de sumas, y añade los satélites en orden creciente; cada solución se vuelve a comprobar por definición.
   - Coincide con una fuerza bruta propia (`comprobacion_fuerza_bruta.c`, sin núcleos) en once casos pequeños, de $(6,10)$ a $(12,50)$: por ejemplo 72, 211, 141, 1166 y 14 conjuntos para $(6,14)$, $(7,20)$, $(8,25)$, $(9,35)$ y $(10,33)$.
   - Para 20 puntos y diámetro $\le151$ reproduce exactamente los siete recuentos de núcleos válidos publicados en el informe del sitio.
   - Para 21 puntos y diámetro $\le167$ da 0 soluciones, con los mismos recuentos de núcleos que los programas 1 y 2 en las 236 parejas $(r,T)$.
   - Para diámetro $\le168$ da una sola solución, el testigo de Gómez trasladado, con los mismos recuentos en las 344 parejas.
   - Salida completa en `datos/comprobacion_independiente.txt`.

## 6. Qué queda abierto

La pregunta asintótica de Erdős y Freud. En lo finito, el siguiente umbral: Gómez da $F(192)\ge22$, y decidir si $N_{22}=192$ exige excluir los conjuntos de 22 puntos con diámetro $\le190$ (nueve casos, $r=14,\dots,22$). Es un cálculo del orden de diez veces este, y no lo he hecho.

## 7. Reproducir

```
cc -O3 -march=native -o core1b core1b.c && ./core1b 21 167      # teorema 1, ~6 min, 1 hilo
cc -O3 -march=native -o core2  core2.c  && ./core2  21 167      # teorema 1, ~14 min
cc -O3 -march=native -o core2b core2b.c && ./core2b 21 167      # teorema 1, ~10 min
./core1b 21 168 ; ./core2b 21 168                               # resultado 3
./core1b 18 115 ; ./core2 18 115                                # comprobación 1
python3 brute.py 8 25                                           # comprobación 4 (imprime 141)
python3 compara.py salida1.txt salida2.txt                      # recuentos por (r,T)
python3 verifica_testigo.py 169 1 2 5 12 14 32 37 56 71 77 85 93 99 114 133 138 156 158 165 168 169
cc -O3 -o ci comprobacion_independiente.c && ./ci 21 167 16 167   # comprobación 8, una pareja (r,T)
cc -O3 -o fb comprobacion_fuerza_bruta.c && ./fb 8 25               # imprime 141
```
Uso: `core1b m L [rmin rmax [Tmin Tmax]]` y `core2 m L [rmin rmax]`. Buscan conjuntos admisibles de $m$ enteros con diámetro $\le L$, e imprimen los núcleos válidos por $(r,T)$, las soluciones y su número total. Los programas y las salidas completas están en `codigo/` y `datos/`.
