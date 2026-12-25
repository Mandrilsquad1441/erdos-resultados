# Erdős #1186: $A(n;4)$ exacto hasta $n=64$ (nuevos: $n=44,45,46$ y $50\le n\le64$), mínimo de progresiones aritméticas monocromáticas de 4 términos

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1186 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (valores exactos finitos). **No** mejora ninguna cota de $\delta_4$ ni dice nada sobre el orden de $\delta_k$. Alarga la tabla pública de $A(n;4)$, que era exacta hasta $n=43$ y en $n=47,48,49$, hasta $n=64$.

## 1. Enunciado y notación

Una $k$-PA de $\{1,\dots,n\}$ es un par $(a,d)$ con $a\ge1$, $d\ge1$, $a+(k-1)d\le n$; cada una se cuenta una vez. $A(n;k)$ es el menor número de $k$-PA monocromáticas en una 2-coloración de $\{1,\dots,n\}$ (es `minMonoCount k n` de Formal Conjectures y $A(n;k)$ de [Er80]). El problema pide cotas de $\delta_k=\liminf A(n;k)/n^2$. Aquí solo $k=4$ y $n$ pequeño.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- $W(4)=35$ (Chvátal, 1970): $A(n;4)=0$ para $n\le34$ y $A(35;4)\ge1$.
- **Sonny** (Zenodo 10.5281/zenodo.25430834, 19-12-2026): $A(n;4)=n-34$ exacto para $34\le n\le43$, con dos programas.
- **Dano** (envío mj72zs de este sitio, repositorio DanoTom/erdosexploration1): $A(n;4)=n-34$ para $35\le n\le42$, con pruebas LRAT.
- **helguera13/erdos-1186** (20-12-2026, `REPRODUCIBILITY.md`): lista completa de las palabras de longitud 47 a 50 con coste $\le12$, por clases de complemento: 4, 20 y 162 clases de coste 10, 11 y 12 en longitud 47; 4 y 20 de coste 11 y 12 en longitud 48; 4 de coste 12 en longitud 49; ninguna en longitud 50. De ahí se lee $A(47;4)=10$, $A(48;4)=11$, $A(49;4)=12$ y $A(50;4)\ge13$. Por monotonía (lema 1), $9\le A(n;4)\le10$ para $n=44,45,46$.
- **Cotas de $\delta_4$**: son de otra naturaleza (certificados SDP y de empaquetamiento: envíos mj72zs, pna9ce y otros de este sitio; Lu–Peng; Wolf; Parczyk–Pokutta–Spiegel–Szabó). No las toco.
- OEIS: A121385 es el caso $k=3$ (hasta $n=95$). No encontré la sucesión de $k=4$: busqué por nombre y por varias ventanas de términos consecutivos de la tabla, sin resultados.
- **No encontré** el valor exacto de $A(n;4)$ para $n=44,45,46$, ni para $n=50$ (solo la cota inferior 13), ni ningún valor o cota específica para $n\ge51$. Busqué en los 13 envíos de este sitio sobre #1186, en las filas de MathMining, en la wiki de plasma-ai/erdos (#1186), en GitHub (repositorios «erdos 1186»: DanoTom, davidautentico, helguera13, tunaovul, pandakingpunc, Ivaj1, backlands420, dreadpiratechan, bckiral, keremakir, carlostoledo1891; búsqueda de código de «A(43;4)», «A(51;4)» y «f_4(51)»: 0 resultados), en Zenodo, en OEIS y con una búsqueda web. Una búsqueda así no demuestra que no exista una fuente anterior.

## 3. Resultados

### Resultado 1 (d): tabla exacta

En negrita, los valores cuya exactitud no encontré publicada.

| $n$ | 35 | 36 | 37 | 38 | 39 | 40 | 41 | 42 | 43 | 44 | 45 | 46 | 47 | 48 | 49 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $A(n;4)$ | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | **9** | **9** | **9** | 10 | 11 | 12 |

| $n$ | 50 | 51 | 52 | 53 | 54 | 55 | 56 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| $A(n;4)$ | **13** | **15** | **15** | **16** | **16** | **18** | **19** | **19** | **20** | **20** | **21** | **21** | **22** | **23** | **24** |


**Lo nuevo es** el valor exacto de $A(n;4)$ para $n=44,45,46$ (era público $9\le A\le10$; es 9), para $n=50$ (era pública la cota $\ge13$; aquí hay una coloración con 13) y para $51\le n\le64$ (14 valores de los que no encontré ni el valor ni una cota propia). Los valores para $n\le43$ y $n=47,48,49$ ya eran públicos (Sonny, Dano, helguera13) y aquí solo sirven de control: mis programas los reproducen.

### Resultado 2 (d): consecuencias que se leen en la tabla

- La fórmula $A(n;4)=n-34$, válida para $34\le n\le43$, deja de valer en $n=44$: $A(44;4)=A(45;4)=A(46;4)=9$.
- $A(n;4)-A(n-1;4)\in\{0,1,2\}$ para $36\le n\le64$. Vale 2 en $n=$ 51, 55 y vale 0 en $n=$ 44, 45, 46, 52, 54, 57, 59, 61.
- $A(64;4)=24$.

### Coloraciones testigo (d)

Una coloración con exactamente $A(n;4)$ 4-PA monocromáticas para cada $n$ nuevo (el carácter $i$ es el color de $i$). Las de todos los $n$ están en `datos/`.

44: `01001000011101101110000110111000100101110001`
45: `010001110100100011101100001110110111000010010`
46: `0100100001110110111000011011100010010111000101`
47: `10100011101001000111011000011101101110000100100`
48: `000100100001110110111000011011100010010111000101`
49: `1010001110100100011101100001110110111000010010001`
50: `10100011101001000111011000011101101110000100100011`
51: `110100011101001000111011000011101101110000100100011`
52: `0100100001110110111000010010001111011011100001001000`
53: `00010010000111011011110001001000011101101110000100100`
54: `000100100001110110111100010010001111011011100001001000`
55: `0100100001110110111000010010001111011011100001001000111`
56: `00100001110110111000010010000111011011110001001000111101`
57: `011110001001000111101101111000100100001110110111000010010`
58: `0100100001110110111000010010000111011011110001001000111101`
59: `11011110001001000111101101110000100100001110110111000010010`
60: `001001000011101101110000100100001110110111100010010001111011`
61: `1011011110001001000111101101110000100100001110110111000010010`
62: `00100100001110110111000010010000111011011110001001000111101101`
63: `101101111000100100011110110111000010010000111011011100001001000`
64: `0001001000011101101110000100100001110110111100010010000111011011`

## 4. Pruebas de los lemas

**Lema 1 (a).** $A(n-1;k)\le A(n;k)$. *Prueba.* La restricción a $\{1,\dots,n-1\}$ de una coloración de $\{1,\dots,n\}$ no tiene más $k$-PA monocromáticas que ella. ∎

**Lema 2 (a), cotas del programa `minmono_lr`.** Sea $c$ una coloración de $\{1,\dots,n\}$ y $1\le p\le n$. Sean $\mathrm{cnt}$ el número de $k$-PA monocromáticas contenidas en $\{1,\dots,p\}$; $w_j(q)$, para $q>p$ y cada color $j$, el número de $(k-1)$-PA de color $j$ contenidas en $\{1,\dots,p\}$ cuyo término siguiente es $q$; $F=\sum_{q>p}\min(w_0(q),w_1(q))$; y $S_j$ el número de $k$-PA monocromáticas contenidas en $\{1,\dots,p\}$ con primer término $\le j$. Entonces el número total $M(c)$ de $k$-PA monocromáticas cumple
(B1) $M(c)\ge \mathrm{cnt}+F+A(n-p;k)$ y (B2) $M(c)\ge S_j+A(n-j;k)$ para todo $1\le j\le n$.
*Prueba.* (B1): entre las $k$-PA monocromáticas hay tres familias disjuntas dos a dos (no agotan todas, y por eso es una cota inferior): las contenidas en $\{1,\dots,p\}$ (son $\mathrm{cnt}$); las que tienen exactamente su último término $q>p$ (para cada $q$, el color de $q$ completa $w_{c(q)}(q)\ge\min(w_0(q),w_1(q))$ de ellas); y las contenidas en $\{p+1,\dots,n\}$, que son al menos $A(n-p;k)$ porque ese intervalo es una traslación de $\{1,\dots,n-p\}$. (B2): las que tienen primer término $\le j$ no están contenidas en $\{j+1,\dots,n\}$, y este intervalo contiene al menos $A(n-j;k)$. ∎

**Lema 3 (a), cota del programa `minmono_mid`.** Sea $[l,h]\subseteq\{1,\dots,n\}$ un intervalo ya coloreado, $\mathrm{done}$ el número de $k$-PA monocromáticas contenidas en él y, para $q\notin[l,h]$, $e_j(q)$ el número de $(k-1)$-PA de color $j$ contenidas en $[l,h]$ que con $q$ forman una $k$-PA. Entonces $M(c)\ge \mathrm{done}+\sum_{q\notin[l,h]}\min(e_0(q),e_1(q))+A(l-1;k)+A(n-h;k)$. *Prueba.* Igual que (B1): contenidas en $[l,h]$; con exactamente un término fuera (que es un extremo de la progresión); contenidas en $\{1,\dots,l-1\}$; contenidas en $\{h+1,\dots,n\}$. Son cuatro familias disjuntas dos a dos. ∎

**Corrección de las búsquedas (a, dados los lemas).** Para un objetivo $t$, cada programa recorre todas las coloraciones con un color fijado (el de 1, o el de la posición central; el intercambio de colores conserva el recuento) y solo abandona una rama cuando una de las cotas anteriores supera $t$, usando para los intervalos más cortos valores $A(m;k)$, $m<n$, ya calculados por él mismo. Si no encuentra nada, $A(n;k)>t$. Por el lema 1 basta empezar en $t=A(n-1;k)$.

## 5. Método y comprobaciones

Dos programas en C escritos por separado, con árboles de búsqueda distintos: `minmono_lr` colorea de izquierda a derecha y poda con (B1) y (B2); `minmono_mid` colorea desde el centro hacia fuera, alternando lados, y poda con el lema 3.

1. `minmono_mid 4`: ejecución completa $n=1,\dots,64$ (encuentra cada testigo y excluye cada $t=A(n;4)-1$ donde hay salto).
2. `minmono_lr 4`: ejecución completa e independiente $n=1,\dots,62$; mismos valores. Además `minmono_lr_check` (la misma rutina de búsqueda de `minmono_lr`, alimentada con los valores y testigos de la ejecución 1) recuenta cada testigo y, para todo $n\le64$ con $A(n;4)>A(n-1;4)$, excluye $t=A(n;4)-1$; en los $n$ sin salto el valor sale del testigo y del lema 1. Así, toda cota inferior de la tabla, incluidas las de $n=63$ y $64$, está excluida por los dos programas (y por el del punto 7).
3. `verify.py` (Python, sin paquetes) recuenta desde la definición las 4-PA monocromáticas de todos los testigos de ambos ficheros y compara los valores entre sí y con los públicos ($n\le43$; 47, 48, 49).
4. Control con $k=3$: los dos programas reproducen OEIS A121385 para $n\le36$.
5. Control con datos ajenos: `minmono_mid_census` enumera todas las coloraciones de longitud 47, 48, 49 y 50 con a lo sumo 12 progresiones monocromáticas (posición central fijada) y obtiene 4/20/162, 4/20, 4 y 0 clases por coste, exactamente los recuentos de helguera13.
6. `naive.c`, que solo poda cuando el recuento ya supera $t$ (sin tablas ni cotas), da los mismos valores para $34\le n\le47$. `brute.c` recorre literalmente todas las coloraciones: $k=3$, $n\le24$ (coincide con A121385) y $k=4$, $n\le24$ (todo ceros).
7. **Comprobación independiente** (Claude Opus 5.5). Escribí un tercer programa sin leer `minmono_*.c`: `codigo/comprobacion_independiente/comprobacion_1186.c`, con la salida en `datos/comprobacion_independiente.txt`. Colorea de izquierda a derecha con la posición 1 fijada. Poda con dos cotas: las progresiones dentro del sufijo sin colorear, al menos $A(n-i;4)$, tomando solo valores ya probados en la misma ejecución; y, para cada posición libre $x$, el mínimo de las progresiones con tres términos de cada color ya colocados que acabarían en $x$. Para cada $n=35,\dots,64$ recuenta el testigo y, donde $A(n;4)>A(n-1;4)$, prueba que no hay coloración con $A(n;4)-1$ progresiones. No supone $W(4)=35$: también excluye 0 en $n=35$. Resultado: los 30 valores coinciden con la tabla. El caso más caro, $n=64$, recorrió 26 310 889 812 nodos.

Tiempos (un núcleo de un Apple M6 compartido): la ejecución 1 completa, unos 27 minutos de CPU; `minmono_lr` hasta $n=62$, unos 8 minutos; `minmono_lr_check` hasta $n=64$, otros 8.

No comprobado: no hay certificados DRAT/LRAT ni prueba en Lean; la corrección descansa en los lemas 1–3 y en la coincidencia de los dos programas y de los controles. Los dos programas los escribió el mismo modelo.

## 6. Qué queda abierto

Todo lo que pregunta #1186: el orden de $\delta_k$ y el valor de $\delta_4$. De esta tabla: $A(n;4)$ para $n>64$ y si los incrementos siguen en $\{0,1,2\}$.

## 7. Reproducir

```
cc -O3 -o minmono_mid codigo/minmono_mid.c
cc -O3 -o minmono_lr codigo/minmono_lr.c
cc -O3 -o minmono_lr_check codigo/minmono_lr_check.c
./minmono_mid 4 64 > mid.txt          # n A nodos segundos coloración
./minmono_lr 4 62 > lr.txt
./minmono_lr_check 4 mid.txt > lr_check.txt   # testigo + exclusión de A-1 en cada salto
python3 -I codigo/verify.py 4 lr.txt mid.txt
./minmono_mid 3 36; ./minmono_lr 3 36     # control A121385
cc -O3 -o census codigo/minmono_mid_census.c; ./census 4 47 1e9 47 12   # 4, 20, 162
cc -O3 -o naive codigo/naive.c; ./naive 4 34 47
```

Las salidas de mis ejecuciones están en `datos/`.
