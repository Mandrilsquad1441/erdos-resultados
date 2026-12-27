# Erdős #1100 (iii): nuevas cotas inferiores $g(14)\ge 1020$, $g(15)\ge 1622$, $g(16)\ge 2638$, $g(17)\ge 4166$, con certificados de pesos enteros

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos1100 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional. Son cotas inferiores finitas de $g(k)$ para 4 valores de $k$. **No** dicen nada sobre el crecimiento asintótico de $g(k)$, que sigue abierto, ni sobre los valores exactos.

## 1. Enunciado y notación

Para $n$ con divisores $1=d_1<\dots<d_{\tau(n)}=n$, $\tau_\perp(n)$ es el número de índices $i$ ($1\le i<\tau(n)$) con $\gcd(d_i,d_{i+1})=1$. La parte (iii) del problema pregunta por el crecimiento de
$$g(k)=\max\{\tau_\perp(n): n \text{ libre de cuadrados},\ \omega(n)=k\}.$$
Uso la misma convención que la página del sitio (/problem/1100): se cuentan los $2^k-1$ pares consecutivos, incluido el par $(1,d_2)$.

**Forma de pesos.** Un *certificado de pesos* es un vector de enteros positivos $w=(w_1,\dots,w_k)$ cuyas $2^k$ sumas de subconjuntos $s(A)=\sum_{i\in A}w_i$ son todas distintas. Su *valor* $c(w)$ es el número de pares de subconjuntos $(A,B)$ consecutivos en el orden creciente de $s$ con $A\cap B=\emptyset$. El lema 2 da $g(k)\ge c(w)$.

## 2. Qué se sabía (búsqueda del 24/25-12-2026)

- **Valores exactos:** $g(1..7)=1,2,4,7,13,22,38$ (farilyaz/MathProofs; javiergp, envío VERIFIED en este sitio el 23-12-2026) y $g(8)=62$ (Foundation-0/math0).
- **Cotas inferiores con testigo para $k=9..13$:** 101, 164, 247 y 634 para $k=9,10,11,13$ (iivvannn/erdos-1100-lower-bounds, 22-12-2026) y 405 para $k=12$ (farilyaz). No las mejoro.
- **$k\ge14$, lo mejor publicado que encontré:**

| $k$ | familia de Foundation-0 (`fibonacci.md`) | familias de farilyaz (`STRUCTURED.md`) | otros |
|---|---|---|---|
| 14 | **956** | 938 | 895 (barrido de farilyaz), 807 (javiergp) |
| 15 | **1537** | 1470 | 1311 (barrido de farilyaz) |
| 16 | 2492 | 2366 | **2578** (certificado de pesos de farilyaz) |
| 17 | **4021** | 3825 | |

  La familia de Foundation-0 da exactamente $18F_m+16F_{m-1}+m-4-3(-1)^m$ con $m=k-5$. Su repositorio da la fórmula y los pesos, no la tabla numérica: los valores 956, 1537, 2492 y 4021 los he obtenido evaluando la fórmula y, además, contando con mis dos verificadores sobre los pesos de esa familia (coinciden). iivvannn escribe que no buscó en $k=12$ ni en $k\ge14$.
- **Asintótica (no la toco):** $g(k)\gg\varphi^k$ por varias construcciones, y $g(k)\le 3(3\cdot2^{-2/3})^k$ (Erdős–Tenenbaum 1989), afinada por javiergp.
- **Dónde busqué:** la página y el informe del sitio para #1100 y su único envío (k852y9); los repositorios de farilyaz, iivvannn, javiergp y Foundation-0 (ficheros y fechas de los últimos cambios); `search/repositories` de GitHub con «erdos-1100» y «erdos 1100» (6 repositorios; los otros cuatro tratan otras partes del problema); la wiki de plasma-ai/erdos (E1100); los issues de teorth/erdosproblems; los datos de MathMining (1 fila sobre #1100, la de javiergp); y la búsqueda de código de GitHub con los valores nuevos (véase §5, punto 8). No leí erdosproblems.com. «Lo mejor publicado» significa lo mejor que encontré en esas fuentes.

**Lo nuevo es** la tabla del §3: 4 vectores de pesos enteros, uno para cada $k\in\{14,15,16,17\}$, cuyo valor supera en cada caso al mejor valor publicado que encontré. **No es nuevo** el marco: la forma de pesos, el paso a primos por Bertrand (lema 2) y la idea de mover un peso cada vez ya están en los repositorios de farilyaz, Foundation-0 e iivvannn. Tampoco hay método nuevo: es una búsqueda local aleatoria, y la forma de encontrar los vectores no interviene en su comprobación.

- **Envío posterior** (revisados el 27-12-2026 hacia las 03:50 CET, antes de enviar; aparecieron en el sitio después de que escribiera esto): lt7zod (David Balsa, 25-12-2026; repositorio davidbp87-droid/erdos-1100-gk-lower-bounds) da $g(9)\ge97$, $g(10)\ge155$, $g(11)\ge238$, $g(12)\ge378$, $g(13)\ge556$ y $g(14)\ge847$. Para $k=14$ mi cota ($1020$) es mayor; no trato $k\le13$.

## 3. Resultados (d)

| $k$ | cota nueva $g(k)\ge$ | mejor publicado | mejora | certificado de pesos $w_1\dots w_k$ |
|---|---|---|---|---|
| 14 | **1020** | 956 | +64 | `41437 82892 165743 331503 248409 165272 81904 80932 78990 75104 67335 51796 20719 165610` |
| 15 | **1622** | 1537 | +85 | `50618 101223 202489 404948 100949 100647 100052 98865 96492 91746 82256 63275 25309 202342 303642` |
| 16 | **2638** | 2578 | +60 | `16777130 33552478 67106432 134208981 33456020 33354638 33160334 32765271 31980345 30405438 27261802 20968966 8388572 100614893 100638148 100672010` |
| 17 | **4166** | 4021 | +145 | `16776579 33553156 67106290 134212837 33455291 33356147 33160164 32766554 31980501 30407412 27261974 20970463 8388265 100616830 100638350 100671898 167775320` |

Cada fila es una afirmación finita: los $2^k$ subconjuntos tienen sumas distintas y, ordenados por suma, exactamente el número indicado de pares consecutivos son disjuntos. Con el lema 2, cada fila da un $n$ libre de cuadrados con $\omega(n)=k$ y $\tau_\perp(n)$ igual a ese número. No doy primos explícitos: los que produce el lema 2 tienen entre unas $10^5$ y $10^9$ cifras decimales y no hacen falta para la cota.

## 4. Lemas (a)

Los dos son conocidos (están en los repositorios citados). Los pruebo aquí para que el texto sea autocontenido.

**Lema 1.** Sea $n=p_1\cdots p_k$ libre de cuadrados y $d_A=\prod_{i\in A}p_i$. Entonces $A\mapsto d_A$ es una biyección entre subconjuntos de $\{1..k\}$ y divisores de $n$, y $\gcd(d_A,d_B)=1$ si y solo si $A\cap B=\emptyset$.
*Prueba.* Factorización única: $\gcd(d_A,d_B)=d_{A\cap B}$. $\square$

**Lema 2 (transferencia).** Si $w$ es un certificado de pesos de longitud $k$, existe $n$ libre de cuadrados con $\omega(n)=k$ y $\tau_\perp(n)=c(w)$. En particular $g(k)\ge c(w)$.
*Prueba.* Los $w_i$ son distintos entre sí (son sumas de subconjuntos de un elemento). Sea $W_i=(k+1)w_i$. Por el postulado de Bertrand hay un primo $p_i$ con $2^{W_i}<p_i<2^{W_i+1}$. Estos intervalos son disjuntos, luego los $p_i$ son distintos. Escribo $\log_2p_i=W_i+e_i$ con $0<e_i<1$. Para $A\ne B$ sea $\delta=s(A)-s(B)$, un entero no nulo. Entonces
$$\log_2 d_A-\log_2 d_B=(k+1)\delta+\sum_{i\in A\setminus B}e_i-\sum_{i\in B\setminus A}e_i ,$$
y las dos últimas sumas difieren en menos de $k$ en valor absoluto, porque cada una está en $[0,k)$. Como $|(k+1)\delta|\ge k+1$, el signo de $\log_2d_A-\log_2d_B$ es el de $\delta$. Por tanto $d_A<d_B$ si y solo si $s(A)<s(B)$: el orden de los divisores de $n=\prod p_i$ es el orden de las sumas, los pares consecutivos se corresponden y, por el lema 1, los coprimos son exactamente los disjuntos. $\square$

**Observación (simetría).** El complemento invierte el orden de las sumas. El par central une dos complementarios y es disjunto; por encima de la mitad ningún par es disjunto (dos subconjuntos disjuntos suman a lo más el total). Luego $c(w)=1+\#\{\text{pares disjuntos con las dos sumas bajo la mitad del total}\}$. El segundo verificador comprueba esta identidad en cada certificado.

## 5. Método y comprobaciones

**Búsqueda** (`codigo/busca_sa.c`, `codigo/escalera.py`; no hace falta para comprobar nada). Fijados los otros $k-1$ pesos, con sumas ordenadas $S$, la lista completa es la mezcla de $S$ y $S+x$, y el valor como función de $x$ solo cambia cuando $x$ cruza una diferencia de dos elementos de $S$. El programa hace recocido simulado: elige un peso, propone $x=|S_a-S_b|\pm1$ (la mitad de las veces con diferencias cercanas al valor actual) y evalúa con una mezcla lineal, descartando los empates. Las semillas se construyen «en escalera»: al mejor vector de $k-1$ pesos se le añade un peso nuevo y se optimiza. La escalera partió del vector público de iivvannn para $k=13$ (634) y subió a $k=14$, 15, 16 y 17. Partir de las familias públicas dio menos: 1014 en $k=14$ y 1547 en $k=15$ desde la familia $B=(1,2,4)$ de farilyaz. Al final, `codigo/reduce.py` multiplica el vector por un factor real al azar, redondea y se queda con un vector más pequeño si conserva el valor. Funcionó para $k=14$ y $k=15$ (pesos de 19 bits en lugar de 27; son los de la tabla). Para $k=16$ y 17 no encontró ninguno con pesos de hasta 21 bits en 120 intentos por tamaño, y la tabla da los vectores tal como salieron de la búsqueda. Los vectores sin reducir están en `datos/vectores_sin_reducir.txt` y pasan los mismos verificadores.

**Comprobaciones.**
1. **Verificador literal** (`codigo/verifica_literal.py`, Python, enteros exactos): construye las $2^k$ sumas con su subconjunto, exige que sean distintas, ordena y cuenta los pares consecutivos disjuntos. Da los valores de la tabla.
2. **Segundo verificador** (`codigo/verifica2.c`, escrito aparte; no comparte código con el buscador ni con el de Python): suma en 128 bits desde la máscara, ordena índices con `qsort`, exige orden estricto, cuenta, y comprueba además la identidad de simetría y que el par central es de complementarios. Da los mismos valores.
3. El evaluador del buscador (un tercer código, por mezclas sucesivas) da los mismos valores sobre los vectores de la tabla.
4. **Reproducción de lo público** (`datos/publicos.txt`): los dos verificadores reproducen 247 y 634 (pesos de iivvannn para $k=11,13$), 895, 1311 y 2578 (certificados de farilyaz para $k=14,15,16$), los valores de la familia $B=(1,2,4)$ para $k=12..16$ (382, 598, 938, 1470, 2304), los de $B=(1,4,6,8)$ para $k=16,17$ (2366, 3825) y los de la familia de Foundation-0 para $k=14..18$ (956, 1537, 2492, 4021, 6510). Esto confirma que uso la misma convención de conteo que ellos.
5. **Controles de la definición:** el verificador literal comprueba antes $\tau_\perp(30)=4$, $\tau_\perp(210)=7$ y $\tau_\perp(14630)=13$ listando divisores y calculando mcd, y rechaza un vector con empate.
6. **Control del lema 2** (`codigo/control_lema.py`): para los 313 vectores de pesos distintos con sumas distintas y $k=2,3,4,5$ (pesos hasta 12, 12, 10, 13) toma el menor primo mayor que $2^{(k+1)w_i}$, comprueba que es menor que $2^{(k+1)w_i+1}$, ordena los divisores verdaderos de $n$ y cuenta mcd. Coincide siempre con $c(w)$.
7. **Controles negativos** (`datos/controles_negativos.txt`): para cada una de las 4 filas, declarar el valor más uno, el valor menos uno, o poner $w_1:=w_2$ (empate) hace fallar a los dos verificadores.
8. **Novedad de los valores:** véase la lista de fuentes del §2; el resultado de la búsqueda de código de GitHub está en `datos/novedad.txt`.

## 6. Qué queda abierto

- El crecimiento de $g(k)$: sigue entre $\varphi^k$ y $(3\cdot2^{-2/3})^k$ salvo factores polinómicos. Estas cotas finitas no lo mueven.
- Los valores exactos para $k\ge9$. No tengo ninguna cota superior nueva, y nada indica que los vectores de la tabla sean óptimos: salen de unas dos horas de búsqueda local con dos hilos.
- $k=12$ y $k=13$: mi búsqueda quedó en 391 y 608, por debajo de los 405 y 634 públicos.
- $k\ge18$: no busqué.

## 7. Reproducir

```sh
cc -O2 -o verifica2 codigo/verifica2.c
python3 -I codigo/verifica_literal.py datos/certificados.txt   # unos segundos por fila
./verifica2 datos/certificados.txt
python3 -I codigo/verifica_literal.py datos/publicos.txt && ./verifica2 datos/publicos.txt
python3 -I codigo/control_lema.py
```
Formato de los ficheros de datos: una línea `k valor : w_1 ... w_k` por vector. La búsqueda (opcional): `cc -O3 -o busca_sa codigo/busca_sa.c -lm` y `python3 -I codigo/escalera.py TAG 14 17 semilla13.txt 2000000 4`, donde la semilla es una línea con un vector de 13 pesos; es aleatoria y no reproduce necesariamente los mismos vectores.
