# Erdős #889: $v_0(n)\ge 3$ para todo $14\,433\,527\le n\le 10^{15}$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos889 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional, en un rango finito. **No** demuestra que $v_0(n)\ge3$ para todo $n$ grande ni decide si $v_0(n)\to\infty$. Amplía el rango comprobado de $10^{12}$ (envío `pwaz52` de este sitio) y de $10^{13}$ (repositorio público de rolottr) a $10^{15}$.

## 1. Enunciado y notación

$v(n,k)$ es el número de primos que dividen a $n+k$ y a ninguno de $n,n+1,\dots,n+k-1$, y $v_0(n)=\max_{k\ge0}v(n,k)$. Erdős y Selfridge preguntan si $v_0(n)\to\infty$. Llamo *excepción* a un $n$ con $v_0(n)\le2$.

## 2. Qué se sabía (última comprobación: 26-12-2026, 11:58 CET, repetida a las 12:11 CET sin cambios)

- **Erdős–Selfridge (1967):** $v_0(n)\ge2$ para $n\ge17$.
- **Informe de este sitio** (/report/889, 28-07-2026): el lema 1 de abajo y la lista exacta de las 2112 excepciones $n\le5\cdot10^7$; la mayor es $14\,433\,526$ (SHA-256 de la lista: `1c39d5d7…4dd458`).
- **chy4pro/automath** (GitHub, 25-09-2026): la misma lista hasta $10^9$.
- **Bitmatico** (envío `pwaz52`, 24-12-2026, veredicto PARTIAL; Zenodo 25586250): ninguna excepción más hasta $10^{12}$. El sitio lo repitió hasta $10^{10}$.
- **rolottr** (GitHub, `erdos-889-v0-census-1e11-r3-1e13`, 25-12-2026): ninguna excepción más hasta $10^{13}$, con dos programas; además recuentos de $v_0\ge4$ y $v_0\ge5$ hasta $10^{11}$ (davidbp87-droid tenía $v_0\ge4$ hasta $10^9$). Su README describe el método de bloques con pares de primos $p_1<p_2$ y múltiplos $m=p_1p_2t$. **El lema 2 y la familia de testigos del programa A son, en esencia, ese método**; no lo presento como nuevo. No ejecuté ni copié su código: los dos programas de aquí están escritos desde cero.
- **FGK666/erdos-889-v1-finite** (GitHub, 25-12-2026) prueba, con cotas efectivas y Lean, que $v_l(n)=1$ solo tiene un número finito de soluciones para cada $l\ge1$; trata otra variante y no da rangos de $v_0\ge3$.
- **No encontré** ningún rango mayor que $10^{13}$ para $v_0\ge3$. Busqué en la página del problema y sus envíos, en MathMining (una sola fila sobre #889, la de Bitmatico), en GitHub (repositorios «erdos 889», «erdos889», «erdos-889» ordenados por actualización; código con el valor 14433526; los repositorios recientes de rolottr y de davidbp87-droid) y en OEIS (A401013, A401014: valores de $v_0$ hasta $n=10^4$). No consulté erdosproblems.com. En DataCite (títulos con «889» y «Erdős») solo salen los registros de Bitmatico y las notas de Yi Yu, que tratan casi todo $n$ y no un rango completo. Una búsqueda no demuestra la novedad.

**Lo nuevo es** el rango $10^{13}<n\le10^{15}$: en él no hay ninguna excepción, y lo comprueban dos programas escritos por separado. Con lo ya público, el conjunto $\{n\le10^{15}: v_0(n)\le2\}$ tiene exactamente 2112 elementos y el mayor es $14\,433\,526$. No es nuevo: la lista de excepciones, el rango hasta $10^{13}$, el lema 1 ni la idea de los bloques.

## 3. Resultados

**Resultado 1 (d).** Para todo entero $n$ con $14\,433\,527\le n\le10^{15}$ se cumple $v_0(n)\ge3$.

**Resultado 2 (d).** El conjunto $\{1\le n\le10^{15}:v_0(n)\le2\}$ es la lista de 2112 valores del informe del sitio; su mayor elemento es $14\,433\,526$. (La lista se recalcula aquí con dos programas, §5, comprobaciones 1 y 2.)

| rango de $n$ | quién lo había comprobado | aquí |
|---|---|---|
| $1\dots1{,}4\cdot10^7$ | informe, automath, Bitmatico, rolottr | programa B (criba local) y `check889.py`: la misma lista |
| $1{,}4\cdot10^7\dots10^{13}$ | Bitmatico ($10^{12}$), rolottr ($10^{13}$) | programa A, entero, como control: el único `OPEN` es $14\,433\,526$ |
| $10^{13}\dots10^{15}$ | nadie, que yo sepa | programas A y B, enteros |

## 4. Lemas

**Lema 1 (a; informe del sitio).** $v(n,k)=\#\{p\text{ primo}: p\mid n+k,\ p>k\}$.

*Prueba.* Si $p\le k$, entonces $p$ divide a $n+k-p$, que es uno de $n,\dots,n+k-1$. Si $p>k$ y $p\mid n+i$ con $0\le i<k$, entonces $p\mid k-i\in[1,k]$, imposible. ∎

**Lema 2 (a; bloques, $Q=2H$).** Sean $H\ge1$, $Q=2H$ y $j\ge0$. Si el bloque $[(j+1)H,(j+2)H)$ contiene un $m$ con tres factores primos distintos $\ge Q$, entonces $v_0(n)\ge3$ para todo $n$ del bloque $[jH,(j+1)H)$.

*Prueba.* Para ese $n$, $k=m-n$ cumple $1\le k\le 2H-1<Q$. Los tres primos dividen a $n+k=m$ y son mayores que $k$; por el lema 1, $v(n,k)\ge3$. ∎

**Lema 3 (a; bloques, $Q=3H$).** Sean $H\ge1$, $Q=3H$. Si el bloque $j+1$ o el bloque $j+2$ contiene un $m$ con tres factores primos distintos $\ge Q$, entonces $v_0(n)\ge3$ para todo $n$ del bloque $j$.

*Prueba.* Igual: $1\le m-n\le3H-1<Q$. ∎

**Lema 4 (a; criba local).** Sea $Y\ge2$. Para un entero $m\ge1$ sean $s_1>s_2>s_3$ sus mayores factores primos $\le Y$ (0 si no hay tantos) y $c$ el cociente de $m$ por su parte $Y$-lisa. Pongo $L(m)=s_2$ si $c>1$ y $L(m)=s_3$ si $c=1$. Entonces $v(n,m-n)\ge3$ para todo $n$ con $m-L(m)<n\le m$.

*Prueba.* Si $c>1$, $c$ tiene un factor primo $q>Y\ge s_1$, y $q,s_1,s_2$ son tres primos distintos de $m$, todos $\ge s_2=L(m)>m-n$. Si $c=1$, valen $s_1,s_2,s_3$. Lema 1. ∎

El lema 4 solo da una cota inferior de $v$ (cuenta un único primo en $c$). Por eso un $n$ que no quede cubierto por los lemas 2–4 no es todavía una excepción: los programas lo imprimen como `OPEN` y hay que decidirlo aparte. En todo el rango $[1{,}4\cdot10^7,10^{15}]$ solo aparece un `OPEN`: $14\,433\,526$, que es una excepción de verdad.

**Testigos.** Programa A (lema 2): $m=p_1p_2t$ con $Q\le p_1<p_2<cQ$ primos y el mayor factor primo de $t$ mayor que $p_2$. Programa B (lema 3): $m=s\,p_1p_2p_3$ con $Q\le p_1<p_2<p_3$ primos, $p_2<cQ$ y $s\ge1$ cualquiera. En ambos casos $m$ tiene tres primos distintos $\ge Q$ por construcción.

## 5. Método y comprobaciones

Los dos programas (C, enteros de 64 bits, sin coma flotante en la parte que decide) parten $[A,B)$ en bloques, marcan en un mapa de bits los bloques que contienen un testigo y aplican el lema 2 o el 3. A los bloques sin marca les aplican el lema 4 en la ventana $[jH, jH+H+E)$, con $Y=5000$, $E=1000$ (A) o $Y=6000$, $E=1200$ (B).

| | programa A (`engA.c`) | programa B (`engB.c`) |
|---|---|---|
| bloques | $H=2^h$, $Q=2H$ | $H$ cualquiera (no potencia de 2), $Q=3H$ |
| regla | lema 2 | lema 3 |
| testigos | pares $(p_1,p_2)$ y tabla del mayor primo de $t$ | $(s,p_1,p_2)$ y lista de primos $p_3$ con tabla de $\pi(x)$ |
| criba de primos | criba simple | criba solo de impares |
| criba local | divisiones sucesivas, mínimo acumulado hacia abajo | producto de potencias de primos, vector de diferencias |

Lo que comparten: los lemas, el lenguaje, el compilador (clang, `-O3 -march=native`) y la máquina. El autor de B conocía A.

Comprobaciones hechas:

1. **Lista de excepciones (dos programas).** `engB` en modo de criba local sobre $[1,2\cdot10^7)$ imprime 2112 valores; `check889.py` (Python, solo biblioteca estándar, criba de los tres mayores primos) da la misma lista para $n\le2\cdot10^7$, con el SHA-256 del informe del sitio, y comprueba por división cada excepción para todo $k$ con $(k+1)(k+2)(k+3)\le n+k$ (si $v(n,k)\ge3$, tres primos distintos $>k$ dividen a $n+k$). También compara con la definición literal para $n\le1500$.
2. **Control con las excepciones conocidas.** `engA` sobre $[10^6,1{,}5\cdot10^7)$ y `engB` sobre $[10^6,1{,}5\cdot10^7)$ imprimen como `OPEN` exactamente las 58 excepciones mayores que $10^6$ de la lista del informe, y ninguna otra.
3. **Rango nuevo, programa A.** $[10^{13},10^{15}]$ en 11 tiras: 140 075 683 601 bloques, 1 578 089 909 904 testigos marcados, 3 268 513 bloques por criba local, 0 `OPEN`.
4. **Rango nuevo, programa B.** $[10^{13},10^{15}]$ en 9 tiras: 124 347 239 101 bloques, 960 053 277 797 testigos marcados, 207 359 bloques por criba local, 0 `OPEN`.
5. **Rango ya público, como control.** `engA` sobre $[1{,}4\cdot10^7,10^{13})$ en 8 tiras: el único `OPEN` es $14\,433\,526$. El programa B no recorrió este rango entero (solo $[1,2\cdot10^7)$ en modo local y $[10^6,1{,}5\cdot10^7)$).
6. **Sin huecos.** `ranges.py` lee los registros y comprueba que las tiras de cada programa cubren $[10^{13},10^{15}]$ sin huecos y que el número de líneas `OPEN` coincide con el resumen de cada tira.
7. **Auditoría de testigos.** Compilados con `-DAUDIT`, los dos programas comprueban cada testigo antes de marcarlo: que $m$ es divisible por los tres primos, que estos son primos (por división), que $Q\le p_1<p_2<p_3$ y que $m$ cae en el segmento. Probado en cuatro tramos de $2\cdot10^8$ y $2\cdot10^7$ enteros junto a $10^{15}$ y $2\cdot10^{13}$: 587 727 testigos, ningún fallo. Las pasadas largas se hicieron sin esta opción.
8. **Muestreo ajeno a los programas en C.** `spot889.py` (Python, división por los primos $<10^5$) halla un testigo para $n=10^{12},10^{13},10^{14},10^{15}$ y para 300 valores al azar de $[10^{13},10^{15}]$. Ejemplos: $10^{13}+1=11\cdot859\cdot1\,058\,313\,049$ da $v(10^{13},1)\ge3$; $10^{15}+1=7\cdot11\cdot13\cdot211\cdot241\cdot2161\cdot9091$ da $v(10^{15},1)=7$.

9. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió A, B ni los guiones ni leyó su código; `codigo/comprobacion_independiente/v889.c`, ventanas en `ventanas.py`, salida en `datos/salida_comprobacion_independiente.txt`). No usa bloques ni testigos: por el lema 1, $v_0(n)\ge3$ si y solo si algún $m\ge n$ con al menos tres factores primos distintos tiene el tercero mayor, $q_3(m)$, mayor que $m-n$; así cada $m$ cubre $[m-q_3(m)+1,\,m]$, y basta mirar $m\le n+m^{1/3}$. El programa factoriza todos los $m$ de cada ventana con una criba segmentada y lista los $n$ no cubiertos. En $[1,2\cdot10^7]$ devuelve exactamente las 2112 excepciones. En el rango nuevo es mucho más lento que A y B, así que solo hice un muestreo: 402 ventanas, con $4{,}2\cdot10^{10}$ valores de $n$ en total (las de $10^9$ valores en cada extremo, $[10^{13},10^{13}+10^9)$ y $(10^{15}-10^9,10^{15}]$, y 400 de $10^8$ valores al azar, la mitad uniformes y la mitad uniformes en escala logarítmica). Ningún $n$ quedó sin cubrir. Es un muestreo del $0{,}002\,\%$ del rango, no una segunda pasada completa.

**No comprobado.** No hay prueba formal. Las dos pasadas del rango nuevo se hicieron en una sola máquina, con un compilador, y cada tira se ejecutó una vez con cada programa. Los registros no guardan los testigos (hay más de $10^{11}$ bloques): quien quiera comprobar un tramo tiene que volver a ejecutar el programa en ese tramo (unos segundos por cada $10^{12}$). Las seis tiras de A entre $2{,}5\cdot10^{14}$ y $10^{15}$ y las tres por debajo de $3{,}8\cdot10^9$ se ejecutaron con el binario compilado antes de añadir al fuente el bloque opcional `AUDIT`; el resto del código es el mismo, y los dos binarios dan la misma salida en un tramo de prueba. **Depende de un solo programa de los míos** el tramo $[2\cdot10^7,10^{13})$ (solo `engA`); ese tramo ya era público, con programas de otros autores.

## 6. Qué queda abierto

Todo lo asintótico: no se sabe si $14\,433\,526$ es la última excepción, ni si $v_0(n)\ge3$ para todo $n$ grande. Un rango finito no puede decidirlo. Tampoco digo nada sobre $v_0\ge4$ (los recuentos públicos de rolottr llegan a $10^{11}$ y ahí las excepciones siguen siendo muchas).

## 7. Reproducir

```
cc -O3 -march=native -o engA codigo/engA.c
cc -O3 -march=native -o engB codigo/engB.c
python3 -I codigo/check889.py datos/E3_list.txt      # lista de 2112 excepciones, unos segundos
python3 -I codigo/spot889.py 300                      # muestreo
./engA 14000000 15000000 5 4 20                       # imprime OPEN 14433526 y nada más
./engB 1 20000000 1000000 0 100                       # criba local: las 2112 excepciones
sh codigo/run_all_A.sh ; sh codigo/run_all_B.sh       # rango completo (parámetros de cada tira dentro)
python3 -I codigo/ranges.py datos/logA 10000000000000 1000000000000000
python3 -I codigo/ranges.py datos/logB 10000000000000 1000000000000000
cc -O3 -o v889 codigo/comprobacion_independiente/v889.c -lm
./v889 1 20000000 | sort -n                         # comprobación independiente: las 2112 excepciones
python3 -I codigo/comprobacion_independiente/ventanas.py | while read a w; do ./v889 $a $w; done   # muestreo, ~25 min
```

Uso: `engA A B h c [bits_de_segmento]` certifica $[A,B)$ con $H=2^h$ y primos en $[2H,2cH)$; `engB A B H c [bloques_por_segmento]` con primos $p_1,p_2$ en $[3H,3cH)$ ($c=0$: solo criba local). Tiempo total medido aquí: del orden de 2 h de procesador para A y 1,3 h para B en el rango nuevo, en una máquina compartida y muy cargada (Apple Silicon, un hilo por tira). Un tramo suelto, por ejemplo `./engA 500000000000000 500400000000000 13 2.5 26`, tarda unos 2 segundos.
