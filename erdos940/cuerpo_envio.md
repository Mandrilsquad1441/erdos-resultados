# Erdős #940: los enteros que no son suma de a lo sumo $r$ números $r$-llenos, completos hasta $4\cdot10^{10}$ para $r=5$ y $r=6$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos940 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional. **No** decide ninguna de las dos preguntas de #940 para ningún $r$. Para $r=5$ y $r=6$ amplía de $10^9$ a $4\cdot10^{10}$ la lista exacta, ya publicada hasta $10^9$, de los enteros que no son suma de a lo sumo $r$ números $r$-llenos.

## 1. Enunciado y notación

Un entero $m\ge1$ es *$r$-lleno* ($r$-powerful) si $p^r\mid m$ para todo primo $p\mid m$. El 1 es $r$-lleno. Sea $A_r=\{0\}\cup\{m: m \text{ es } r\text{-lleno}\}$ y
$$S^{(r)}_k=\{a_1+\dots+a_k:\ a_i\in A_r\},$$
los enteros $\ge0$ que son suma de a lo sumo $k$ números $r$-llenos, con repetición. Cuando $r$ está claro escribo $S_k$. Es el convenio de Formal Conjectures (`erdos_940`: multiconjunto de cardinal $\le r$ de elementos con `r.Full`, que admite el 0).

Para $r\ge3$, Erdős pregunta (i) si $S^{(r)}_r$ tiene densidad 0 y (ii) si hay infinitos enteros fuera de $S^{(r)}_r$. Llamo *excepción* a un $n\ge1$ con $n\notin S^{(r)}_r$, y $E_r(X)$ es el número de excepciones $\le X$. No hay que confundirlo con #1107, que usa $r+1$ sumandos.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **Envío `dw6kjp` de este sitio** (backlands420, PARTIAL el 26-12-2026; lo vi a las 23:55 CET): $S_3(10^{11})$ y $S_4(10^{10})$, es decir, $r=3$ y $r=4$. Este envío trata $r=5$ y $r=6$; no se solapan.
- **backlands420, envío `4undgk`** (VERIFICADO el 25-12-2026). Da los recuentos de su repositorio: $r=3$ hasta $10^{10}$, $r=4$ hasta $10^9$ y $r=5$ hasta $10^8$. Lo de $r=5$ coincide con lo que se cita abajo, y no llega a $10^9$ ni trata $r=6$.
- **Teoremas.** La pregunta (ii) tiene respuesta afirmativa para $r=3$: Beyer de Ryke (arXiv:2609.35772) prueba que el complemento de $S^{(3)}_3$ tiene densidad inferior positiva. También para $r=4$: plasma-ai/erdos-940 prueba lo mismo para $S^{(4)}_4$, en Lean. Para $r\ge5$, (ii) sigue abierta, y (i) está abierta para todo $r\ge3$; Wang (arXiv:2108.03398) responde (i) negativamente para $r=3$, pero de forma condicional. Fuentes: la wiki de plasma-ai/erdos (entrada E0940) y Formal Conjectures (`ErdosProblems/940.lean`).
- **Informe del sitio** (/report/1107): tabla exacta de capas hasta $10^8$. De ella salen $|S^{(5)}_5\cap[1,10^8]|=99\,647\,566$ y $|S^{(6)}_6\cap[1,10^8]|=98\,482\,450$, es decir, $E_5(10^8)=352\,434$ y $E_6(10^8)=1\,517\,550$.
- **backlands420/erdos-940-sumset-density** (y su continuación `-2`): $S^{(3)}_3$ hasta $10^{11}$, $S^{(4)}_4$ hasta $10^{10}$ y $S^{(5)}_5$ hasta $10^8$. Los valores de $r=5$ son los mismos que los del informe.
- **L. Jack, repositorio `leandrejack-afk/erdos-computations`.** Los ficheros `e1107/review/out/dp_5_1e9_tail1e10.log` y `dp_6_1e9_tail1e10.log` dan el histograma del número mínimo de sumandos en $[0,10^9]$. De ellos se lee:
  - $E_5(10^9)=353\,872$, con mayor excepción $881\,539\,510$;
  - $E_6(10^9)=1\,572\,382$, con mayor excepción $999\,454\,527$.

  Su comprobación del intervalo $(10^9,10^{10}]$ es para $r+1$ sumandos (#1107), no para $r$.
- **Listas de #1107** ($r+1$ sumandos):
  - OEIS A401477 ($r=5$: 6 018 términos, el mayor 449 560) y A401478 ($r=6$: 37 036 términos, el mayor 4 034 495).
  - backlands420/erdos-1107-r-full-exceptions ($r=7,\dots,10$ hasta $4\cdot10^{10}$). Su registro da también la capa de $r$ sumandos en $4\cdot10^{10}$, pero solo para $r=7,\dots,10$.
- **Envíos al sitio sobre #940:** solo egskac (analítico, $r=3$, UNVERIFIED).
- **No encontré** ningún recuento ni lista de excepciones de $S^{(5)}_5$ o de $S^{(6)}_6$ por encima de $10^9$. Busqué en:
  - **GitHub, repositorios:** «erdos 940», «erdos-940», «r-full sums», «powerful numbers sum erdos», y los repositorios recientes sobre #940 y #1107.
  - **GitHub, código:** los valores nuevos 1 190 422 724, 1 182 624 286, 1 061 825 758, 1 037 062 259, 1 004 729 080, 4 589 244 431, 353 877 y 1 572 590. Solo dieron coincidencias ajenas. La búsqueda de 3 482 878 655 se agotó por tiempo (HTTP 408).
  - **OEIS:** ventanas de términos de ambas listas; «5-full», «6-full», «5-powerful», «6-powerful», «sum of at most five», «sum of at most six»; los valores nuevos.
  - **arXiv:** sumas de números llenos o potentes.
  - **El sitio:** /problem/940, /report/940, /report/1107 y los envíos egskac y pt3yxf.
  - **Otros:** los datos de MathMining y la wiki de plasma-ai/erdos.

## 3. Resultados

Con * marco lo que no encontré publicado. Todo lo demás coincide con los valores publicados.

### Resultado 1 (d): recuentos exactos

| $X$ | $E_5(X)$ | $E_6(X)$ |
|---|---|---|
| $10^6$ | 142 007 | 283 917 |
| $10^7$ | 273 425 | 945 852 |
| $10^8$ | 352 434 | 1 517 550 |
| $10^9$ | 353 872 | 1 572 382 |
| $10^{10}$ | 353 877 * | 1 572 590 * |
| $4\cdot10^{10}$ | 353 877 * | 1 572 590 * |

Luego:
- $|S^{(5)}_5\cap[1,10^{10}]|=9\,999\,646\,123$ * y $|S^{(6)}_6\cap[1,10^{10}]|=9\,998\,427\,410$ *;
- $|S^{(5)}_5\cap[1,4\cdot10^{10}]|=39\,999\,646\,123$ * y $|S^{(6)}_6\cap[1,4\cdot10^{10}]|=39\,998\,427\,410$ *.

Excepciones por década:

| intervalo | $r=5$ | $r=6$ |
|---|---|---|
| $[1,10]$ | 5 | 4 |
| $(10,10^2]$ | 76 | 84 |
| $(10^2,10^3]$ | 669 | 808 |
| $(10^3,10^4]$ | 4 923 | 6 668 |
| $(10^4,10^5]$ | 30 733 | 47 465 |
| $(10^5,10^6]$ | 105 601 | 228 888 |
| $(10^6,10^7]$ | 131 418 | 661 935 |
| $(10^7,10^8]$ | 79 009 | 571 698 |
| $(10^8,10^9]$ | 1 438 | 54 832 |
| $(10^9,10^{10}]$ | 5 * | 208 * |
| $(10^{10},4\cdot10^{10}]$ | 0 * | 0 * |

### Resultado 2 (d): las excepciones por encima de $10^9$

- **$r=5$:** hay exactamente cinco: $1\,004\,729\,080$, $1\,037\,062\,259$, $1\,061\,825\,758$, $1\,182\,624\,286$ y $1\,190\,422\,724$ *.
- **$r=6$:** hay exactamente 208 * (fichero `datos/excepciones_r6_mayores_1e9.txt`).
  - Por bloques de $10^9$ se reparten así: 199 en $(1,2]\cdot10^9$, 6 en $(2,3]\cdot10^9$, 1 en $(3,4]\cdot10^9$, 2 en $(4,5]\cdot10^9$ y ninguna después.
  - Las cinco mayores son $2\,308\,542\,991$, $2\,799\,667\,087$, $3\,482\,878\,655$, $4\,572\,823\,871$ y $4\,589\,244\,431$.

### Resultado 3 (d, con testigos (a)): sin más excepciones hasta $4\cdot10^{10}$

Todo entero de $[1\,190\,422\,725,\ 4\cdot10^{10}]$ es suma de a lo sumo cinco números 5-llenos *. Todo entero de $[4\,589\,244\,432,\ 4\cdot10^{10}]$ es suma de a lo sumo seis números 6-llenos *.

Los primeros enteros de esos intervalos tienen representaciones que se comprueban a mano:
$$1\,190\,422\,725=2^6 3^6 7^5+5^5 7^6+2^9 3^{10}+2^{23}+2^9,$$
$$4\,589\,244\,432=2^{20}3^7+7^{11}+2^6 13^6+5^{10}+2^9+2^6.$$

### Observación (c)

El número de excepciones por década cae deprisa. Para $r=5$ pasa de 1 438 en $(10^8,10^9]$ a 5 en $(10^9,10^{10}]$ y a 0 hasta $4\cdot10^{10}$. Para $r=6$ pasa de 54 832 a 208 y a 0. Esto **no** indica que la respuesta a (ii) sea negativa para $r=5,6$.

Como hay $\asymp X^{1/r}$ números $r$-llenos $\le X$, el número de sumas de $r$ de ellos que no pasan de $X$ es $\asymp X$. Por tanto, el número medio de representaciones de un entero está acotado. Para $r=3,4$ se sabe además, por los teoremas citados, que el complemento tiene densidad inferior positiva. Para $r=5,6$ esa media es grande, así que unas excepciones infinitas pero extremadamente raras serían compatibles con estos datos.

**Lo nuevo es** lo siguiente:
- los recuentos exactos $E_5(X)$ y $E_6(X)$ para $X=10^{10}$ y $X=4\cdot10^{10}$;
- la lista completa de las excepciones por encima de $10^9$: cinco para $r=5$ y 208 para $r=6$, con mayores $1\,190\,422\,724$ y $4\,589\,244\,431$;
- que no hay ninguna otra excepción hasta $4\cdot10^{10}$ para ninguno de los dos valores de $r$.

Ya era público, y aquí solo se reproduce: $E_5$ y $E_6$ hasta $10^9$ con la mayor excepción hasta $10^9$ (L. Jack), las capas hasta $10^8$ (informe del sitio y backlands420) y las listas de #1107 (A401477 y A401478).

## 4. Pruebas de los lemas (a)

**Lema 1 (forma única).** $n\ge1$ es $r$-lleno si y solo si $n=m^r d$ con $m\ge1$ y $d=\prod_{p\mid m}p^{s_p}$, $0\le s_p\le r-1$. Además, $m$ y $d$ están determinados por $n$.

*Prueba.* Si $n=\prod p^{e_p}$ con $e_p\ge r$, la división $e_p=rq_p+s_p$ con $0\le s_p\le r-1$ da $q_p\ge1$. Basta tomar $m=\prod p^{q_p}$ y $d=\prod p^{s_p}$, y los primos de $d$ dividen a $m$. Recíprocamente, en $m^rd$ cada primo aparece con exponente $rq_p+s_p\ge r$. La unicidad es la de la división entera. $\square$

**Lema 2 (descomposiciones).** Como $0\in A_r$, se cumple $S^{(r)}_j+S^{(r)}_k=S^{(r)}_{j+k}$ y $S^{(r)}_k\subseteq S^{(r)}_{k+1}$. Por tanto:
- $S^{(5)}_5=S_4+A_5=S_2+S_2+A_5$ y $S^{(6)}_6=S_4+S_2=S_2+S_2+S_2$;
- para cada $B\ge0$, $n\in S^{(5)}_5$ si y solo si se da una de estas dos condiciones:
  - $n-a\in S_4$ para algún $a\in A_5$ con $a\le B$;
  - $n-a-a'\in S_3$ para algunos $a,a'\in A_5$ con $a>B$.

Los programas usan exactamente estas igualdades. La primera condición se resuelve con mapas de bits por ventanas y la segunda con búsquedas exactas. $\square$

**Lema 3 (consistencia con #1107).** Por el lema 2, $S^{(r)}_r\subseteq S^{(r)}_{r+1}$. Por tanto, toda excepción de #1107 es una excepción de #940. $\square$

## 5. Método y comprobaciones

**Programas** (en `codigo/`; todos corren en un solo ordenador, con un hilo y menos de 1,1 GB de memoria):
- **A** (`e940a.c`):
  - genera los $r$-llenos por recursión sobre primos;
  - calcula $S_2$ como lista ordenada sin repeticiones y construye $S_4=S_2+S_2$ como mapa de bits por ventanas de $2^{30}$, a partir de los pares $s\le s'$;
  - cubre $n$ con $n-t\in S_4$, $t\in T$, $t\le B$, con OR de palabras de 64 bits ($T=A_5$ si $r=5$; $T=S_2$ si $r=6$);
  - comprueba los candidatos que quedan contra todos los $t>B$, decidiendo si $m\in S_4$ con un mapa global de $S_4$ en $[0,2^{31}]$ o con una tabla hash de $S_2$.
- **B** (`e940b.c`, $r=5$) y **B6** (`e940b6.c`, $r=6$), escritos aparte:
  - generan los $r$-llenos por la forma del lema 1, factorizando $m$ por división;
  - guardan $S_3$ como lista ordenada sin repeticiones;
  - por ventanas: $S_4=S_3+A$ y luego, con desplazamientos $a\le B$, $S_5$ (y $S_6$);
  - deciden los residuos con $a>B$ por búsqueda binaria en $S_3$, según el lema 2 (para $r=6$, con los pares $a>B$, $a'\in A_6$ y la prueba $n-a-a'\in S_4$).
- **F** (`rfull_shift.c`, `dump_miss.c`): conjunto suma completo en $[0,X]$ mediante $r-1$ rondas de desplazamiento y OR. Lo usé hasta $10^9$.
- **C** (`brute940.py`): factoriza cada $n\le N$ por división para decidir si es $r$-lleno, y calcula con programación dinámica el número mínimo de sumandos.
- **D** (`check_big.py`, Python con numpy):
  - generador propio, con cada valor verificado por división;
  - decide si un $n$ concreto está en $S^{(r)}_r$ y, si lo está, da y verifica una representación explícita.

**Comprobaciones**

1. **$r=5$ hasta $10^{10}$:** A y B dan listas idénticas byte a byte (353 877 líneas). La de B llega hasta $4\cdot10^{10}$ y es la misma lista. SHA-256 en `datos/sha256.txt`.
2. **$r=6$ hasta $10^{10}$:** A y B6 dan listas idénticas byte a byte (1 572 590 líneas). La de B6 hasta $4\cdot10^{10}$ es la misma lista.
3. **Tramo $(9\,663\,676\,416,\ 4\cdot10^{10}]$:** A, arrancado en ese punto, no encuentra ninguna excepción para $r=5$ ni para $r=6$. Esto coincide con B y B6.
4. **Hasta $10^9$:** las listas de A, B y B6 coinciden con las de F (353 872 y 1 572 382 líneas).
5. **Fuerza bruta:** C da las mismas listas hasta $3\cdot10^5$, con 72 517 excepciones para $r=5$ y 117 944 para $r=6$.
6. **Valores publicados que reproduzco:**
   - $E_5(10^8)$ y $E_6(10^8)$ (informe del sitio);
   - $|S^{(5)}_5\cap[1,10^6]|=857\,993$ y $|S^{(5)}_5\cap[1,10^7]|=9\,726\,575$ (backlands420);
   - $E_5(10^7)$, $E_5(10^9)$, $E_6(10^9)$ y sus mayores excepciones (L. Jack).
7. **Lema 3:** los 6 018 términos de A401477 y los 37 036 de A401478 (b-files de OEIS) están todos en nuestras listas.
8. **Bordes de ventana y rutas lentas:**
   - A con ventanas pequeñas ($W=2^{24}$, $B=2^{22}$) hasta $10^9$, y con la tabla hash forzada ($Y=2^{25}$) hasta $2\cdot10^8$;
   - B con $W=B=2^{27}$, con $W=2^{22}$ y $B=2^{20}$, y con $S_3$ construido en 7 trozos, hasta $10^9$.

   Todas las variantes dan la misma lista.
9. **D, independiente:**
   - confirma que las cinco excepciones de $r=5$ mayores que $10^9$ y las excepciones $3\,482\,878\,655$, $4\,572\,823\,871$ y $4\,589\,244\,431$ de $r=6$ no son representables;
   - da representaciones verificadas de sus vecinos $n\pm1$ (para $r=5$) y de $4\,589\,244\,430$ y $4\,589\,244\,432$;
   - concuerda con la lista en $[99\,950,10^5]$ ($r=5$) y en $[999\,400,999\,500]$ ($r=6$).

   Registros en `datos/registros/d5_check.txt` y `datos/registros/d6_check.txt`.
10. **Comprobación independiente** (Claude Opus 5.5, programas propios escritos aparte de A–F: `codigo/comprobacion_independiente.c` y `codigo/comprobacion_independiente_directa.c`).
    - El directo marca, ventana a ventana, *todas* las sumas $s+t$ con $s\in S_{\lfloor r/2\rfloor}$ y $t\in S_{\lceil r/2\rceil}$. Hasta $3\cdot10^5$ da exactamente las listas de C (72 517 y 117 944 excepciones).
    - El rápido construye $S_4=A_r+S_3$ en cada ventana, cubre con desplazamientos pequeños ($A_5$ o $S_2$, hasta $2^{24}$) y decide cada entero no cubierto de forma exacta: $n\in S_2+S_3$ ($r=5$) o $n\in S_3+S_3$ ($r=6$), recorriendo con dos punteros toda la lista. Coincide con el directo en $[0,3\cdot10^5]$ y en $[1{,}5\cdot10^5,3\cdot10^5]$, y en $(10^8,10^9]$ da las 1 438 excepciones de $r=5$ publicadas, con la mayor en 881 539 510.
    - En $(10^9,4\cdot10^{10}]$ encuentra exactamente las 5 excepciones de $r=5$ y las 208 de $r=6$ de este envío, idénticas byte a byte, y ninguna en $(2\cdot10^{10},4\cdot10^{10}]$. Registros en `datos/registros/coord_*.txt`.

**Tiempos:** A tardó 5 min ($r=5$, $10^{10}$) y 7 min ($r=6$, $10^{10}$); B, 1 min y 4,5 min ($10^{10}$ y $4\cdot10^{10}$); B6, 1,5 min ($10^{10}$).

## 6. Qué queda abierto

- Las preguntas (i) y (ii) siguen abiertas para $r=5$ y $r=6$. Una lista finita hasta $4\cdot10^{10}$ no prueba nada sobre lo que pasa más allá.
- Para $r\ge7$ quedan por hacer las mismas listas de $r$ sumandos por encima de $4\cdot10^{10}$; las capas hasta $4\cdot10^{10}$ ya están publicadas para $r=7,\dots,10$.
- Una prueba de (ii) para $r=5$ necesitaría un argumento analítico, como los de Beyer de Ryke ($r=3$) o plasma-ai ($r=4$).

## 7. Reproducir

```
cc -O3 -march=native -o e940a e940a.c ; cc -O3 -march=native -o e940b e940b.c ; cc -O3 -march=native -o e940b6 e940b6.c
./e940a 5 10000000000 > a5.txt ;  ./e940b 40000000000 29 29 > b5.txt     # r = 5
./e940a 6 10000000000 > a6.txt ;  ./e940b6 40000000000 > b6.txt          # r = 6
./e940a 5 40000000000 30 30 31 9663676416 ; ./e940a 6 40000000000 30 30 31 9663676416   # tramos finales (sin salida)
cmp a5.txt b5.txt ; cmp a6.txt b6.txt
python3 -I brute940.py 5 300000 ; python3 -I check_big.py 5 1190422724 1190422725
cc -O3 -o ci comprobacion_independiente.c ; ./ci 5 1000000001 40000000000 24 27 c5.txt ; ./ci 6 1000000001 40000000000 24 27 c6.txt   # comprobación 10
```

Cada programa escribe las excepciones en la salida estándar, una por línea, y un resumen por potencias de 10 y por ventanas en la salida de error. Los resúmenes de nuestras ejecuciones están en `datos/registros/`.
