# Erdős #675 (pregunta sobre los libres de cuadrados): el menor desplazamiento $T(N)$ exacto para $289\le N\le 960$ (OEIS A401757)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos675 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional, con certificación exacta. **No** determina el orden de crecimiento de $\log T(N)$ ni dice nada sobre las sumas de dos cuadrados. Amplía la tabla pública de $T(N)$ de $N\le 288$ a $N\le 960$ (de $T\approx4{,}1\cdot10^{9}$ a $T\approx6{,}8\cdot10^{20}$).

## 1. Enunciado y notación

Un entero es *libre de cuadrados* si ningún $p^2$ con $p$ primo lo divide; escribo $\mu^2(n)\in\{0,1\}$ para su indicador. Un desplazamiento $t\ge1$ es *válido para $N$* si $\mu^2(j)=\mu^2(j+t)$ para todo $1\le j\le N$. La tercera pregunta de Erdős #675 es: si $A$ es el conjunto de los libres de cuadrados, ¿cómo de rápido crece el menor desplazamiento válido

$$T(N)=\min\{t\ge1:\ \mu^2(j)=\mu^2(j+t)\ \text{para todo}\ 1\le j\le N\}\,?$$

$T(N)$ es exactamente OEIS A401757 (enlazada desde la página del problema). Llamo *meseta* a un intervalo maximal de $N$ en el que $T(N)$ es constante.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **OEIS A401757** (Manyama, 04-11-2026): b-file con $T(N)$ para $1\le N\le 200$.
- **Nota de Ho reescrita por Claude Opus 5.5** (boonsuan.github.io/erdos675_squarefree.pdf; consulté el 25-12-2026 la versión modificada el 24-12-2026, que sigue llegando solo a $N\le288$), tabla 2: $T(N)$ para todo $N\le 288$, obtenida recorriendo $t=1,2,\dots,10^{11}$, y la cota $T(289)>10^{11}$. La misma nota da los umbrales $N_2=3$, $N_3=17$, $N_5=74$, $N_7=174$, $N_{11}=417$, $N_{13}=583$ a partir de los cuales $p^2\mid T(N)$ es forzoso.
- **Cotas teóricas:** Ho (abril de 2026): $T(N)>\exp(N^c)$ para todo $c<25/72$ y $N$ grande. Cheng (14-12-2026): $\log T(N)\ll\sqrt N$ sin hipótesis. Rusakiewicz (envío uatxpn de este sitio, VERIFIED): $\limsup \log T(N)/\sqrt N\le 8\sqrt3/\pi\approx4{,}41$. El orden de crecimiento sigue abierto.
- **No encontré** ningún valor de $T(N)$ con $N\ge289$. Busqué en: los tres envíos de este sitio sobre #675 (uatxpn, 95dzhf, 8tztes) y sus repositorios (jrusakie/erdos-675, incluidos los .tex); las filas de MathMining; la wiki de plasma-ai/erdos (E0675 y sus tres reclamaciones); GitHub por repositorios («erdos 675», «erdos675», «squarefree translation erdos») y por código (los valores 3609452700 y 450481500, «A401757» y «25886700 squarefree»: solo aparece una copia del programa de OEIS); los issues de teorth/erdosproblems (el #521 solo enlaza A401757); los repositorios recientes de rolottr, davidbp87-droid, backlands420, jartox11, Aleznox, Javilop y viftode4; la nota de Cheng (no trae tablas); OEIS; arXiv y una búsqueda web. No leí erdosproblems.com.

**Lo nuevo es** la tabla exacta de $T(N)$ para $289\le N\le 960$ (diez valores nuevos, resultado 1) y las observaciones del resultado 2 que dependen de ella. Lo que **ya era público**: todos los valores con $N\le288$, la cota $T(289)>10^{11}$, el lema 1 en su forma «$p^2\mid t$ para $N\ge N_p$» (es el argumento local de Ho) y los umbrales $N_p$ citados. El método de búsqueda (clases residuales admisibles por primo, sección 5) es una variante directa de ese argumento local; no lo presento como idea nueva, solo como la forma de llegar más lejos que el recorrido lineal.

## 3. Resultados

### Resultado 1 (d): tabla exacta de $T(N)$, $1\le N\le 960$

Las diez últimas filas (marcadas con *) son nuevas. Las anteriores coinciden con OEIS ($N\le200$) y con la tabla de la nota de Ho ($N\le288$).

| $N$ | $T(N)$ | factorización | $\ln T/\sqrt{N_1}$ |
|---|---|---|---|
| 121–160 | 25 886 700 | $2^2 3^2 5^2 7^2\cdot587$ | 1,552 |
| 161–168 | 37 352 700 | $2^2 3^2 5^2 7^3 11^2$ | 1,374 |
| 169–185 | 450 481 500 | $2^2 3^4 5^3 7^2\cdot227$ | 1,533 |
| 186–241 | 3 609 452 700 | $2^2 3^2 5^2 7^2\cdot81847$ | 1,614 |
| 242–288 | 4 108 797 000 | $2^3 3^2 5^3 7^3 11^3$ | 1,423 |
| 289–336 * | 639 926 456 400 | $2^4 3^2 5^2 7^3 11^2\cdot4283$ | 1,599 |
| 337–360 * | 6 211 604 599 200 | $2^5 3^3 5^2 7^3 11^2 13^2\cdot41$ | 1,605 |
| 361–410 * | 59 729 880 810 600 | $2^3 3^3 5^2 7^3 11^2 13^2\cdot19\cdot83$ | 1,670 |
| 411–528 * | 282 903 058 538 100 | $2^2 3^2 5^2 7^2 11^3 13^2 19^2\cdot79$ | 1,641 |
| 529–577 * | 24 078 855 069 769 500 | $2^2 3^3 5^3 7^2 11^2 13^2\cdot641\cdot2777$ | 1,640 |
| 578–765 * | 59 178 827 254 446 900 | $2^2 3^2 5^2 7^2 11^2 13^2 17^3 19^2\cdot37$ | 1,606 |
| 766–806 * | 520 284 443 111 433 000 | $2^3 3^2 5^3 7^3 11^2 13^2 17^2 19^2\cdot79$ | 1,474 |
| 807–850 * | 1 985 548 442 572 094 400 | $2^6 3^2 5^2 7^2 11^2 13^2 17^2 19^2\cdot1319$ | 1,483 |
| 851–897 * | 136 665 081 027 389 514 600 | $2^3 3^2 5^2 7^2 11^2 13^2 17^2 19^2\cdot367\cdot1979$ | 1,589 |
| 898–960 * | 677 677 355 283 626 497 800 | $2^3 3^5 5^2 7^2 11^2 13^2 17^2 19^2\cdot133387$ | 1,601 |

$N_1$ es el primer $N$ de la meseta. La tabla completa ($N=1,\dots,960$) está en `datos/T_1_960.txt`. En particular $T(289)=639\,926\,456\,400$, coherente con la cota pública $T(289)>10^{11}$.

### Resultado 2 (d): lo que muestran los valores nuevos

Son observaciones sobre el rango calculado; no afirmo nada asintótico.

1. **Crecimiento.** En los comienzos de meseta con $289\le N\le 960$, $\ln T(N)/\sqrt N$ está entre 1,47 y 1,67. Queda muy por debajo de la cota superior $8\sqrt3/\pi\approx4{,}41$ para el límite superior y no muestra tendencia clara. Entre $N=288$ y $N=960$, $\ln T$ pasa de 22,1 a 48,0.
2. **Los cuadrados de primos cercanos a $\sqrt N$ no dividen a $T(N)$.** $23^2\nmid T(N)$ para todo $529\le N\le 960$ y $29^2\nmid T(N)$ para todo $841\le N\le 960$. La posición $j=p^2$ se compensa con otro cuadrado: por ejemplo $17^2\mid T(529)+529$, $29^2\mid T(578)+529$, $43^2\mid T(766)+529$, $661^2\mid T(851)+529$, $139^2\mid T(841)+841$ y $23^2\mid T(851)+841$.
3. **No hay salto en $N=29^2=841$.** $T(807)$ sigue siendo válido en $N=841$ porque $139^2\mid T(807)+841$. En cambio sí hay salto en $N=17^2,19^2,23^2$ (289, 361, 529), y los demás saltos ocurren en $N=337,411,578,766,807,851,898$.
4. **La divisibilidad llega antes que los umbrales.** $11^2\mid T(N)$ para todo $289\le N\le 960$ y $13^2\mid T(N)$ para todo $337\le N\le960$, aunque solo es forzoso desde $N_{11}=417$ y $N_{13}=583$. $17^2$ y $19^2$ dividen a $T(N)$ para todo $578\le N\le960$; con la definición del lema 1, los umbrales forzosos de 17, 19 y 23 son 1303, 1686 y 2479 (cálculo propio, misma definición que los $N_p$ de la nota de Ho, cuyos seis valores citados reproduzco).

## 4. Lemas y pruebas

**Lema 1 (a) (argumento local de Ho).** Sea $t$ válido para $N$, $p$ primo y $r=t \bmod p^2$. Entonces todo $j\in[1,N]$ con $j\equiv -r \pmod{p^2}$ **no** es libre de cuadrados. Es decir, $t \bmod p^2$ pertenece a

$$A_p(N)=\{r\in[0,p^2):\ \mu^2(j)=0\ \text{para todo}\ 1\le j\le N,\ j\equiv -r \!\!\pmod{p^2}\}.$$

*Prueba.* Si $j\equiv -r$, entonces $p^2\mid j+t$, luego $\mu^2(j+t)=0$ y, por validez, $\mu^2(j)=0$. $\square$

Siempre $0\in A_p(N)$. Si $A_p(N)=\{0\}$, el lema da $p^2\mid t$; el menor $N$ con esa propiedad es el umbral $N_p$.

**Lema 2 (a) (monotonía).** Todo $t$ válido para $N+1$ lo es para $N$; por tanto $T(N)\le T(N+1)$, y si $T(N)$ es válido para $N+1$ entonces $T(N+1)=T(N)$. Si no lo es, $T(N+1)>T(N)$.

**Lema 3 (a) (test exacto de libre de cuadrados).** Sea $x\ge1$. Se recorre cada primo $p$ en orden creciente mientras $p^3\le m$, donde $m$ es el cofactor actual (al principio $m=x$): si $p\mid m$ se sustituye $m$ por $m/p$, y si $p$ sigue dividiendo a $m$, $x$ no es libre de cuadrados. Al terminar, todos los factores primos de $m$ superan $m^{1/3}$, así que $m$ es $1$, un primo, el cuadrado de un primo o el producto de dos primos distintos. Entonces $x$ es libre de cuadrados si y solo si $m$ no es un cuadrado perfecto mayor que 1. $\square$ (`verify675b.c` usa la variante que prueba todos los primos $p\le x^{1/3}$ sin reducir el cofactor.)

**Proposición 4 (a) (corrección de la búsqueda).** Sean $N$, un intervalo $[a,b]$ y un conjunto finito $\mathcal P$ de primos. Si se enumeran todos los $t\in[a,b]$ con $t\bmod p^2\in A_p(N)$ para todo $p\in\mathcal P$, y cada uno se somete al test exacto «$\mu^2(j)=\mu^2(j+t)$ para todo $j\le N$», entonces el menor que lo supera es el menor desplazamiento válido para $N$ en $[a,b]$, y si ninguno lo supera no hay ninguno en $[a,b]$. *Prueba.* Por el lema 1 la enumeración contiene a todos los válidos de $[a,b]$; cualquier filtro adicional que solo descarte $t$ con una discrepancia demostrada conserva esa propiedad. $\square$

## 5. Método y comprobaciones

**Programa principal** (`codigo/t675w.c`, C, aritmética de 128 bits). Recorre $N=1,2,\dots$ manteniendo $t=T(N-1)$. Si $\mu^2(N)=\mu^2(N+t)$ (test del lema 3), $T(N)=t$ (lema 2). Si no, busca el menor válido mayor que $t$ en ventanas $[a,2a)$ consecutivas: calcula $A_p(N)$ para todos los primos $p\le\sqrt N$; combina por el teorema chino los residuos admisibles de los primeros primos (mientras el módulo no supere la anchura de la ventana) y exige $t\bmod p^2\in A_p(N)$ a los restantes; descarta los $t$ para los que algún primo $q$ con $\sqrt N<q\le 20000$ cumple $q^2\mid j+t$ con $j\le N$ libre de cuadrados; ordena los supervivientes y aplica a cada uno el test exacto completo (todos los $j\le N$, lema 3 con todos los primos hasta $2\cdot10^7$, lo que cubre $x\le 8\cdot10^{21}$). El primero que lo supera es $T(N)$ por la proposición 4. Tarda unos 4 minutos hasta $N=960$ en un núcleo.

Comprobaciones realizadas:

1. **Fuerza bruta literal** (`codigo/brute675.c`): criba segmentada del indicador $\mu^2$ y recorrido de $t=1,2,3,\dots$ sin lema ni teorema chino. Recorriendo todos los $t\le 639\,926\,456\,400$ (unos 20 minutos) reproduce $T(N)$ para todo $N\le 336$. En particular confirma el primer valor nuevo, $T(289)=\dots=T(336)=639\,926\,456\,400$, sin usar ningún lema.
2. **Segundo programa, escrito aparte** (`codigo/verify675.py`, Python con numpy). Para cada meseta $[N_1,N_2]$ con valor $T$ y valor anterior $T'$ comprueba (V) que $T$ es válido para $N_2$ con aritmética entera de Python y su propio test de libre de cuadrados (restos por Horner vectorizado), y (M) que ningún $t\in[T',T)$ es válido para $N_1$: enumera por su cuenta las clases admisibles, y refuta cada superviviente con una discrepancia exacta. Por inducción sobre las mesetas, (V) y (M) dan $T(N)$ para todo $N$. Resultado: todas las mesetas con $N\le 850$ pasan (V) y (M) (unos 2 minutos), y las dos últimas pasan (V). Para la parte (M) de las mesetas 851–897 y 898–960 Python es demasiado lento (hay que refutar del orden de $10^6$ candidatos, cada uno con una prueba de que un número de unos $10^{20}$ es libre de cuadrados), así que la hice con `codigo/verify675b.c`, una versión en C del mismo verificador: lee la tabla, no busca, trabaja con un único intervalo $[T',T)$ y tiene su propio test de libre de cuadrados. Las dos mesetas pasan (V) y (M): 36 299 444 candidatos enumerados y 496 679 supervivientes refutados en la primera (4 minutos), 63 423 703 y 650 259 en la segunda (10 minutos). En las mesetas con $N\le850$ los dos verificadores enumeran exactamente el mismo número de candidatos (por ejemplo 76 229 en la meseta 289–336 y 1 766 401 en la 807–850). La parte (M) de las dos últimas mesetas descansa, por tanto, en dos programas en C (`t675w.c` y `verify675b.c`) y no en Python.
3. **Dos versiones del programa principal**: la de 64 bits (`codigo/t675.c`, otro camino aritmético) y la de 128 bits dan la misma tabla para $N\le 850$.
4. **Datos públicos**: la tabla coincide con el b-file de OEIS A401757 ($N\le200$) y con la tabla 2 de la nota de Ho ($N\le288$), y $T(289)=6{,}4\cdot10^{11}>10^{11}$.
5. **Pruebas de mutación** del verificador: si se borra la meseta 242–288 (poniendo $T=639\,926\,456\,400$, que es válido pero no mínimo), responde «NOT MINIMAL: t=4108797000»; si se suma $44100$ a $T(186)$, responde «INVALID: mismatch at j=113». Así que las dos partes de la comprobación pueden fallar.
6. **Umbrales**: mi cálculo de los menores $N$ con $A_p(N)=\{0\}$ da 3, 17, 74, 174, 417, 583 para $p=2,\dots,13$, igual que los $N_p$ publicados.

7. **Comprobación independiente** (programas escritos aparte, sin leer los anteriores):
   - *Validez* (`codigo/comprobacion_validez.py`, Python, enteros): para cada meseta $[N_1,N_2]$ con $N_1\ge186$, factoriza **por completo** cada $j+T$, $1\le j\le N_2+1$ (división por tentativa, Miller-Rabin determinista por debajo de $3{,}3\cdot10^{24}$ y Pollard-Brent), y comprueba $\mu^2(j)=\mu^2(j+T)$ para $j\le N_2$ y la discrepancia en $j=N_2+1$. Las doce mesetas pasan, incluida $T(960)$ en $j=961$ (`datos/comprobacion_validez.txt`).
   - *Minimalidad* (`codigo/comprobacion_m675.c`, C, 128 bits): para cada comienzo de meseta $N_1$ (las 28 mesetas) recorre un árbol de clases residuales módulo $p^2$, con $t\bmod p^2\in A_p(N_1)$ (lema 1) para los primos pequeños hasta que el módulo supera $T$, y descarta cada $t\le T$ restante con un testigo explícito: un $j$ libre de cuadrados con $q^2\mid j+t$ ($q\le2\cdot10^5$), o un $j$ no libre de cuadrados con $j+t$ demostrado libre de cuadrados (cofactor primo por Miller-Rabin). Los $t$ que quedan sin testigo se resuelven con `codigo/comprobacion_resolver.py`, que factoriza por completo. En las 28 mesetas el único $t\le T$ sin refutar es el propio $T$. En las dos últimas: 17 030 381 y 34 315 552 candidatos enumerados; 73 744 y 105 927 de ellos necesitaron factorización completa, y todos quedaron refutados (`datos/comprobacion_independiente.txt`). Antes lo probé contra una fuerza bruta literal en ventanas pequeñas ($N_1=5,13,25,31,50,120$, todos los $t\le3\cdot10^6$): nunca falta un $t$ válido.
   Con esto, la parte (M) de las dos últimas mesetas tiene también una comprobación independiente de las de `t675w.c` y `verify675b.c`.

Los ejemplos del resultado 2 (divisores cuadrados de $T+j$) se comprueban con una división entera cada uno.

## 6. Qué queda abierto

- El orden de crecimiento de $\log T(N)$: los datos son compatibles con $\log T(N)\asymp\sqrt N$, pero un rango finito no decide nada. Sigue sin cota inferior del tipo $\log T(N)\gg\sqrt N$.
- $T(961)$: no lo doy. Los programas certifican los tests hasta $8\cdot10^{21}$ y dejé la búsqueda de $T(961)$ sin terminar tras unos 20 minutos: el coste lo dominan los candidatos que solo se pueden descartar demostrando que un número de unos $10^{21}$ es libre de cuadrados. No afirmo ninguna cota inferior para $T(961)$ más allá de $T(961)>T(960)$ (porque $961=31^2$ no es libre de cuadrados y $T(960)+961$ sí lo es).
- Las otras dos preguntas de #675 (sumas de dos cuadrados; partición de los primos) no se tocan aquí.

## 7. Reproducir

```
cc -O3 -march=native -o t675w codigo/t675w.c -lm
./t675w 960 > T_1_960.txt            # ~4 min, 1 núcleo, < 300 MB
cc -O3 -march=native -o t675 codigo/t675.c -lm
./t675 850 > T64.txt                 # ~2 s; debe coincidir con las 850 primeras líneas
cc -O3 -march=native -o brute675 codigo/brute675.c -lm
./brute675 5000000000 288            # ~7 s; fuerza bruta, N <= 288
./brute675 650000000000 336          # ~20 min; fuerza bruta, N <= 336
python3 codigo/verify675.py T_1_960.txt 1 850      # (V) y (M), ~2 min
python3 codigo/verify675.py T_1_960.txt 851 960 V  # solo (V), segundos
cc -O3 -march=native -o verify675b codigo/verify675b.c -lm
./verify675b T_1_960.txt             # (V) y (M) de todas las mesetas; las dos últimas tardan ~14 min
python3 codigo/comprobacion_validez.py T_1_960.txt 186            # validez por factorización completa
cc -O3 -march=native -o m675 codigo/comprobacion_m675.c && ./m675 898 677677355283626497800 > out_898.txt   # ~22 min
python3 codigo/comprobacion_resolver.py 898 677677355283626497800 out_898.txt   # factoriza los casos dudosos
```

Los programas no usan bibliotecas externas salvo numpy en `verify675.py`. Las salidas de mis ejecuciones están en `datos/` (tabla, registros de los verificadores, fuerza bruta, mutaciones, factorizaciones y testigos del resultado 2).
