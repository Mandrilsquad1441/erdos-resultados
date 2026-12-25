# Erdős #1194: $R_{66}=403/33$ y $R_N=99/8$ para $67\le N\le71$, los seis primeros valores del cociente mínimo simultáneo más allá de la tabla pública, y $R_{72}>99/8$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1194 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (seis valores exactos finitos, con reglas testigo). **No** resuelve el problema ni mejora ninguna cota asintótica de $a_n/n$. Alarga de $N=65$ a $N=71$ la tabla pública de $R_N$, que dejaba $R_{66}$ como primer caso abierto.

## 1. Enunciado y notación

Un conjunto $A$ de enteros positivos es un conjunto de diferencias perfecto si todo $n\ge1$ se escribe de forma única como $a-b$ con $a,b\in A$; $a_n$ es el mayor de los dos elementos. Erdős #1194 pregunta cómo de rápido debe crecer $a_n/n$ (Erdős probó que $\limsup a_n/n=\infty$ es inevitable).

Versión finita, con la notación del envío fgen82 de este sitio. Una *regla* es un conjunto finito $B\subset\mathbb Z_{\ge0}$ con $0\in B$ y todas las diferencias positivas distintas (regla de Golomb). *Cubre* $N$ si todo $d=1,\dots,N$ es diferencia de dos marcas; $h_B(d)$ es la mayor de las dos marcas del único par a distancia $d$. La *puntuación* de $B$ es $\max_{d\le N}(h_B(d)+1)/d$, y

$$R_N=\min_B\ \max_{1\le d\le N}\frac{h_B(d)+1}{d}.$$

El informe del sitio (`/report/1194`) prueba que $R_N=\min_A\max_{d\le N}a_d/d$ sobre los conjuntos de diferencias perfectos con mínimo 1, y que $R_N$ es no decreciente. Solo uso la definición con reglas.

## 2. Qué se sabía (búsqueda del 25-12-2026, 12:21 CET)

- **Juan Sebastian Prieto, envío `463ae9`** (VERIFICADO el 25-12-2026). Sube la constante de la cota asintótica a $D+N+1>0{,}962991\,[N(N+1)(N+2)]^{2/5}$. Trata la cota asintótica, no los valores exactos de $R_N$ para $N$ concretos, y no se solapa con lo de aquí.
- **Bitmatico** (envío fgen82 de este sitio, verificado como parcial; Zenodo 10.5281/zenodo.25547490, v1.0, 23-12-2026): $R_N$ exacto para $N\le65$; el último tramo es $R_N=11$ para $60\le N\le65$. El propio envío señala como abiertos «$L_{91}$ y $R_{66}$». El informe del sitio advierte de que la parte de cota inferior para $N>51$ no fue repetida por el revisor.
- $L_N$ (la longitud mínima, otra cantidad): exacto para $N\le90$ (Bitmatico; antes f3rnandomoreno $N\le60$, backlands420 $N\le55$); davidbp87-droid/erdos-1194-golomb-cover-101 (25-12-2026) da $L_N\le307$ para $91\le N\le101$. Nada de eso da $R_N$.
- Cotas asintóticas para prefijos (envíos vg7uqx y qxtx7e; jsprieto10/erdos-sidon-bounds) y la construcción $a_n\le Cn^3/\log n$ (schulzee): no dan valores de $R_N$.
- **No encontré** $R_N$ para ningún $N\ge66$, ni cotas específicas para ellos. Busqué en los 4 envíos de este sitio sobre #1194 (fgen82, qxtx7e, vg7uqx, yta8gb), en GitHub (búsqueda de repositorios «erdos 1194»: los 9 resultados, leídos los README de los dos más recientes), en el registro de Zenodo citado (sigue en v1.0) y en las filas de MathMining. Una búsqueda así no demuestra que no exista una fuente anterior.

## 3. Resultados

### Resultado 1 (d): $R_{66}=\dfrac{403}{33}=12{,}2121\ldots$

Regla testigo (24 marcas):

`0 1 4 11 17 19 39 44 53 65 94 124 182 219 242 266 298 329 374 425 620 677 739 805`

Cubre $1,\dots,66$ y su puntuación es $806/66=403/33$, alcanzada solo en $d=66$ ($h(66)=805$). Ninguna regla que cubra 66 tiene puntuación menor.

### Resultado 2 (d): $R_{67}=R_{68}=R_{69}=R_{70}=R_{71}=\dfrac{99}{8}=12{,}375$

Regla testigo (25 marcas):

`0 2 8 9 13 29 32 47 57 69 83 100 135 197 230 276 341 383 446 487 545 595 654 727 791`

Sus diferencias incluyen $1,\dots,71$ (la primera que falta es 72) y su puntuación es $792/64=99/8$ para cada $N$ de 67 a 71, alcanzada solo en $d=64$ ($h(64)=791$). Ninguna regla que cubra 67 tiene puntuación menor (d); como $R_N$ es no decreciente y la misma regla cubre hasta 71, $R_N=99/8$ para $67\le N\le71$ (a, dado $R_{67}$).

### Resultado 3 (d): $R_{72}>\dfrac{99}{8}$

Ninguna regla que cubra 72 tiene puntuación $\le99/8$ (los dos programas, comprobación 6). No doy el valor de $R_{72}$.

**Lo nuevo es** el valor exacto de $R_N$ para $66\le N\le71$, con sus dos reglas testigo, y la cota $R_{72}>99/8$. Todos los valores de $R_N$ con $N\le65$ ya eran públicos (Bitmatico, fgen82) y aquí solo sirven de control: `rn` reproduce la tabla pública entera ($N\le65$) y `rn2`/`rn2opt` seis de sus valores (comprobación 5).

### Consecuencias inmediatas (a, dados los resultados 1 y 2)

- El tramo $R_N=11$ es exactamente $60\le N\le65$; $R_{66}=403/33$ vale solo para $N=66$; el tramo $99/8$ es exactamente $67\le N\le71$, porque $R_{72}>99/8$ (resultado 3).
- En términos del problema: todo conjunto de diferencias perfecto con mínimo 1 tiene algún $d\le66$ con $a_d\ge\frac{403}{33}d$ y algún $d\le67$ con $a_d\ge\frac{99}{8}d$; y existen conjuntos de diferencias perfectos (extendiendo las reglas, por el lema de extensión del informe del sitio) con $a_d\le\frac{403}{33}d$ para todo $d\le66$, o con $a_d\le\frac{99}{8}d$ para todo $d\le71$.
- $R_{66}>12$: de hecho ninguna regla que cubra 66 tiene puntuación $\le12$ (comprobación 4).

## 4. Pruebas de los lemas

**Lema 1 (a), reducción del espacio de búsqueda.** Sea $B$ una regla que cubre $N$ con puntuación $\le r$. Sea $B'$ el conjunto de las marcas que pertenecen a algún par con diferencia $\le N$, trasladado para que su mínimo sea 0. Entonces $B'$ es una regla, cubre $N$, su puntuación es $\le r$ y toda marca de $B'$ es $\le\max_{d\le N}T(d)$, donde $T(d)=\lfloor rd\rfloor-1$ es la mayor marca superior permitida para $d$ (con desigualdad estricta, $T(d)=\lceil rd\rceil-2$). *Prueba.* Quitar marcas no crea diferencias repetidas y conserva los pares de diferencia $\le N$; trasladar hacia abajo no aumenta ningún $h(d)$. Cada marca de $B'$ es la marca superior o la inferior de un par de diferencia $d\le N$, luego es $\le h(d)\le T(d)$. ∎

**Lema 2 (a), ramificación exhaustiva.** Sea $S$ un conjunto de marcas con diferencias distintas contenido en una regla $B$ como la del lema 1, y $d\le N$ una diferencia que aún no aparece en $S$. Entonces $B$ contiene exactamente un par $(y-d,y)$, con $d\le y\le T(d)$, y no ambos extremos están en $S$. Por tanto las ramas «añadir a $S$ las marcas que falten de $(y-d,y)$», $y=d,\dots,T(d)$, son disjuntas y cubren todas las reglas $B\supseteq S$. Una rama se descarta, sin perder ninguna regla, si la marca añadida repite una diferencia o crea una diferencia $d'\le N$ con marca superior $>T(d')$. ∎

**Lema 3 (a), monotonía.** $R_{N}\le R_{N+1}$, porque una regla que cubre $N+1$ cubre $N$ con puntuación no mayor. Así, para probar $R_{N+1}>R_N$ basta ver que ninguna regla que cubra $N+1$ tiene puntuación $\le R_N$.

## 5. Método y comprobaciones

Dos programas en C escritos por separado, ambos basados en los lemas 1 y 2 pero con árboles distintos. `rn.c` elige en cada nodo la diferencia ausente con **menos** posiciones posibles (mantiene la lista de posiciones libres) y, cuando no hay regla con la puntuación anterior, hace ramificación y poda bajando la cota con cada regla encontrada. `rn2.c` (decisión) y `rn2opt.c` (optimización) eligen siempre la **menor** diferencia ausente y recorren $y$ en orden creciente, sin lista de posiciones.

1. `rn 44`: desde $N=1$, reproduce la tabla pública hasta $N=44$. `rn 66 45 133 17`: ejecución encadenada $N=45,\dots,66$ partiendo de $R_{44}=133/17$; reproduce todos los valores públicos de $N=45$ a $65$ y da $R_{66}=403/33$ (99 950 069 nodos, 740 s para $N=66$).
2. `rn2`, decisión independiente para $N=66$: ninguna regla con puntuación $<806/66$ (52 162 615 nodos, 109 s). Junto con la regla testigo, $R_{66}=403/33$.
3. $N=67$: `rn2opt 67 13 1 le` da óptimo $792/64$ entre las reglas con puntuación $\le13$ (121 250 753 nodos, 281 s). El otro programa, `rn 67 67 806 66 99 8` (ramificación y poda desde la cota no estricta $99/8$), termina con óptimo $792/64$ y la misma regla (52 757 972 nodos, 407 s). `rn2 68 792 64 le` responde «sí» con esa misma regla.
4. Decisiones adicionales con `rn2` para $N=66$: ninguna regla con puntuación $\le11$ (12 s), $\le23/2$ (29 s), $\le12$ (78 s). Para $N=67$: ninguna con puntuación $\le806/66$ (108 s), luego $R_{67}>R_{66}$.
5. Controles de `rn2`/`rn2opt` contra la tabla pública: $N=14$ ($45/14$), $35$ ($86/11$), $45$ ($8$), $50$ ($421/47$), $56$ ($285/28$), $60$ ($11$): en todos, «no» con cota estricta y «sí» u óptimo igual al valor público.
6. $N=72$: `rn2 72 99 8 le` responde «no» (68 315 742 nodos, 146 s) y `rn 72 72 99 8 99 8` termina sin encontrar ninguna regla con puntuación $\le99/8$ (52 841 487 nodos, 446 s).
7. `check_ruler.py` (Python, aritmética racional exacta, sin paquetes) comprueba desde la definición cada regla impresa por `rn` y `rn2opt` ($N=1,\dots,67$) y la regla del resultado 2 para cada $N$ de 67 a 71: diferencias distintas, mínimo 0, cobertura de $1,\dots,N$ y puntuación igual a la anunciada.

8. **Comprobación independiente** (Claude Opus 5.5, programa propio escrito sin leer `rn`, `rn2` ni `rn2opt`; `codigo/comprobacion_independiente.c`, salida en `datos/comprobacion_independiente.txt`). Es un decisor: ¿hay una regla que cubra $N$ con puntuación $\le p/q$ (o $<p/q$)? Parte de $\{0\}$, ramifica sobre la más restringida de las tres menores diferencias aún ausentes (cuenta sus colocaciones posibles) y vuelve a comprobar desde cero cada regla que encuentra.
   - Controles con la tabla pública: $N=14,35,45,50$, «sí» con $\le$ y «no» con $<$; además «no» con $<$ en $N=56$ ($285/28$) y $N=60$ ($11$).
   - $N=66$: «no» con $<806/66$ y «sí» con $\le806/66$; encuentra la misma regla testigo.
   - $N=67$: «no» con $<99/8$ y «sí» con $\le99/8$; encuentra la misma regla testigo.
   - $N=72$: «no» con $\le99/8$.
   - Con fracciones exactas comprobé que la regla del resultado 2 es de Golomb, que su primera diferencia ausente es 72 y que su puntuación es $99/8$ para cada $N$ de 67 a 71, alcanzada solo en $d=64$.

Un núcleo de un Apple M6 compartido; el total de CPU de todo lo anterior es de unos 55 minutos.

No comprobado: no hay certificados independientes (DRAT o similar) de las búsquedas exhaustivas. La optimalidad descansa en los lemas 1 y 2 y en la coincidencia de tres programas: dos del mismo modelo y el de la comprobación 8, de otro. No ejecuté el paquete de Bitmatico (solo leí el envío y el informe).

## 6. Qué queda abierto

Todo lo que pregunta #1194. De esta tabla: $R_{72}$ (solo sé que es $>99/8$) y los siguientes, y $L_{91}$.

## 7. Reproducir

```
cc -O3 -o rn codigo/rn.c; cc -O3 -o rn2 codigo/rn2.c; cc -O3 -o rn2opt codigo/rn2opt.c
./rn 66 45 133 17 > rn_45_66.txt        # N=45..66 desde R_44=133/17 (unos 20 min)
./rn2 66 806 66 lt                      # NO  => R_66 >= 403/33
./rn2 66 12 1 le                        # NO
./rn2 67 806 66 le                      # NO  => R_67 > R_66
./rn2opt 67 13 1 le                     # R=792/64 y la regla
./rn 67 67 806 66 99 8                  # el otro programa, cota inicial 99/8
./rn2 72 99 8 le; ./rn 72 72 99 8 99 8   # NO y «no ruler» => R_72 > 99/8
./rn 44 > rn_1_44.txt                   # control: tabla pública N<=44 (segundos)
python3 -I codigo/check_ruler.py rn_45_66.txt
```

Las salidas de mis ejecuciones están en `datos/`.
