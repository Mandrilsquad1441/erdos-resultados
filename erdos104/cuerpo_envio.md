# Erdős #104 (OEIS A003829): cotas inferiores explícitas y certificadas para $a(n)$, $35\le n\le 250$, que mejoran las publicadas

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos104 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (d), con certificados exactos que se comprueban en segundos. **No** toca la pregunta asintótica ($o(n^2)$ ni $O(n^{3/2})$); da configuraciones explícitas con más círculos unidad que cualquier valor publicado que encontré, para cada $n$ entre 35 y 250 salvo $n=40$ (donde solo igualo el valor publicado).

## 1. Enunciado y notación

Para un conjunto finito $P\subset\mathbb R^2$, sea $u(P)$ el número de circunferencias de radio 1 distintas que contienen al menos tres puntos de $P$, y $a(n)=\max_{|P|=n}u(P)$ (OEIS A003829, enlazada desde la página del problema). Erdős pregunta si $a(n)=o(n^2)$. Uso dos hechos elementales:

- **(a) Monotonía.** $a(n+1)\ge a(n)$: añadir un punto no destruye ninguna circunferencia con $\ge3$ puntos.
- **(a) Semejanza.** Si todas las circunferencias contadas tienen radio $R$, al escalar $P$ por $1/R$ pasan a ser unitarias y su número no cambia.

## 2. Qué se sabía (búsqueda del 26-12-2026, última comprobación a las 11:36 CET, repetida a las 11:45 CET: el sitio sigue sin envíos para #104 y no hay repositorios nuevos con valores de $a(n)$)

- **OEIS A003829**: $a(3),\dots,a(8)=1,4,4,8,12,16$ (Harborth–Mengersen 1986; Harborth 1985 para $a(8)$).
- **$a(9)=20$** (Mahajan–Chopra, con la prueba de cota superior completada por el proyecto fransys-code) y **$a(10)=25$**, $28\le a(11)\le 32$ (erdos-frontier-atlas; también H. Huang, Zenodo 24786924, que da además $a(n)\ge 54+4(n-18)$ para $18\le n\le 26$).
- **Mahajan–Chopra** (página «Nine points in the unit-circle problem», actualizada en diciembre de 2026, y su manuscrito, tabla 7) publican cotas inferiores: para $11\le n\le 32$ (las de $n=11,12,13$ son del erdos-frontier-atlas; las demás, de su búsqueda en sumas de vectores unitarios; p. ej. $a(32)\ge128$), y para $n$ mayores, a partir de ventanas de la red triangular o cuadrada con un radio racional: $a(40)\ge164$, $a(50)\ge233$, $a(61)\ge327$, $a(80)\ge462$, $a(100)\ge611$, $a(120)\ge715$, $a(140)\ge959$, $a(160)\ge1238$, $a(169)\ge1350$. Son los únicos valores publicados con $n>32$ que encontré.
- **Elekes (1984)** probó $a(n)\gg n^{3/2}$. La construcción de ese tipo con sumas $u_i+u_j$ de $k$ vectores unitarios genéricos da $\binom k3+k$ circunferencias con $n=\binom k2$ puntos; en el rango de este envío da menos (p. ej. $n=231$: 1562, frente a 2324 aquí).
- **Asintótica**: hay pruebas públicas de $a(n)=o(n^2)$ (Epoch AI / GPT-6.3 Astra, en Lean, diciembre de 2026, y otras recogidas en la wiki de plasma-ai/erdos); la cota $O(n^{3/2})$ sigue abierta. Este envío no trata esa parte.
- **Este sitio**: /problem/104 no tenía ningún envío; no hay informe del sitio. MathMining: ninguna fila para #104.
- Busqué además en GitHub (repositorios ordenados por actualización con «erdos 104», «A003829», «unit circles»; búsqueda de código de «A003829»), en los issues de teorth/erdosproblems y en la wiki de plasma-ai/erdos. No encontré cotas para ningún $n>32$ distinto de los nueve de arriba.

## 3. Resultados

**Lo nuevo es** una configuración explícita de $n$ puntos de la red triangular, con su radio, para cada $n$ de 35 a 250, cuyo número **exacto** de circunferencias (de ese radio, o sea unitarias tras escalar) con $\ge3$ puntos supera el mejor valor publicado o implicado por monotonía a partir de los publicados, para todo $n\in[35,250]$ salvo $n=40$. En los ocho tamaños con valor publicado por encima de 40 la mejora es pequeña (entre +0,8 % y +6,2 %); en el resto del rango la ganancia frente a la monotonía es mayor (por ejemplo, $n=45$: 202 frente a 164; $n=130$: 862 frente a 715; $n=200$: 1779 frente a 1350). Para $n=33,34$ mi método no alcanza el 128 publicado para $n=32$, y en $n=40$ solo lo iguala; no reclamo esos tres valores. Todo lo demás (los valores para $n\le32$, $a(9)$, $a(10)$, las cotas superiores, la asintótica) es de otros y está citado arriba.

### Resultado (d): mejoras en los tamaños publicados

| $n$ | publicado (M–C) | este envío | mejora |
|---|---|---|---|
| 40 | 164 | 164 | igual (no se reclama) |
| 50 | 233 | 245 | +12 (+5,2 %) |
| 61 | 327 | 336 | +9 (+2,8 %) |
| 80 | 462 | 471 | +9 (+1,9 %) |
| 100 | 611 | 616 | +5 (+0,8 %) |
| 120 | 715 | 759 | +44 (+6,2 %) |
| 140 | 959 | 987 | +28 (+2,9 %) |
| 160 | 1238 | 1272 | +34 (+2,7 %) |
| 169 | 1350 | 1388 | +38 (+2,8 %) |

### Resultado (d): tabla completa, $a(n)\ge$ valor indicado

Fila $d$, columna $+k$: cota para $n=d+k$. Entre paréntesis, valores que **no** superan lo publicado (no se reclaman).

| $n$ | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---|---|---|---|---|---|---|---|---|---|---|
| 30 |  |  |  | (116) | (124) | 130 | 138 | 144 | 150 | 157 |
| 40 | (164) | 170 | 178 | 186 | 194 | 202 | 210 | 219 | 227 | 236 |
| 50 | 245 | 254 | 262 | 270 | 279 | 287 | 295 | 303 | 312 | 320 |
| 60 | 328 | 336 | 343 | 351 | 358 | 365 | 373 | 380 | 388 | 395 |
| 70 | 402 | 409 | 416 | 424 | 432 | 438 | 444 | 451 | 458 | 464 |
| 80 | 471 | 477 | 484 | 492 | 504 | 510 | 517 | 524 | 530 | 537 |
| 90 | 544 | 552 | 559 | 568 | 575 | 582 | 589 | 595 | 602 | 609 |
| 100 | 616 | 623 | 631 | 638 | 646 | 654 | 660 | 666 | 672 | 677 |
| 110 | 683 | 690 | 694 | 698 | 703 | 716 | 720 | 733 | 738 | 751 |
| 120 | 759 | 767 | 777 | 787 | 798 | 809 | 818 | 828 | 838 | 849 |
| 130 | 862 | 874 | 887 | 895 | 910 | 919 | 938 | 951 | 964 | 973 |
| 140 | 987 | 1000 | 1014 | 1028 | 1040 | 1056 | 1069 | 1084 | 1098 | 1112 |
| 150 | 1126 | 1141 | 1154 | 1169 | 1184 | 1199 | 1214 | 1228 | 1244 | 1260 |
| 160 | 1272 | 1284 | 1296 | 1308 | 1322 | 1336 | 1348 | 1362 | 1376 | 1388 |
| 170 | 1402 | 1415 | 1429 | 1443 | 1458 | 1471 | 1484 | 1497 | 1510 | 1524 |
| 180 | 1536 | 1549 | 1562 | 1574 | 1588 | 1600 | 1614 | 1626 | 1638 | 1651 |
| 190 | 1663 | 1676 | 1688 | 1700 | 1712 | 1724 | 1736 | 1747 | 1758 | 1768 |
| 200 | 1779 | 1790 | 1802 | 1812 | 1830 | 1846 | 1861 | 1881 | 1896 | 1912 |
| 210 | 1935 | 1953 | 1971 | 1989 | 2007 | 2025 | 2043 | 2061 | 2079 | 2097 |
| 220 | 2116 | 2135 | 2154 | 2172 | 2191 | 2210 | 2227 | 2245 | 2264 | 2284 |
| 230 | 2303 | 2324 | 2344 | 2364 | 2384 | 2402 | 2422 | 2442 | 2460 | 2480 |
| 240 | 2498 | 2516 | 2536 | 2554 | 2574 | 2592 | 2614 | 2634 | 2651 | 2668 |
| 250 | 2688 |  |  |  |  |  |  |  |  |  |

Cada valor es el número exacto de circunferencias de radio $R$ con $\ge3$ puntos del conjunto dado; ambos verificadores obtienen exactamente ese número (no solo una cota). Como cota de $a(n)$ es una cota inferior. Para $n\ge 169$ la razón $u(P)/n^{3/2}$ se mantiene en torno a 0,63–0,68.

### La construcción

Identifico $(x,y)\in\mathbb Z^2$ con $x+y\,e^{i\pi/3}$ (red triangular de lado 1, $|x+ye^{i\pi/3}|^2=x^2+xy+y^2$). Para cada $n$, el fichero `datos/certificados.jsonl` da $R^2\in\mathbb Q$ y la lista de los $n$ puntos. Los radios usados son pocos: $R^2\in\{91/3,\ 91,\ 133,\ 1729/121,\ 637,\ 1729\}$. Los puntos se eligieron por recocido simulado entre los subconjuntos de un disco de la red con 1,4 n o 2 n puntos, con el radio fijo; el certificado no depende de cómo se encontraron.

## 4. Por qué el recuento es exacto (a)

**Lema.** Si $C$ es una circunferencia de radio $R$ con al menos tres puntos $p,q,r\in P$, entonces $C$ es la circunferencia circunscrita de $\{p,q,r\}$; su centro es la única solución de $2\langle q-p,c-p\rangle=|q-p|^2$, $2\langle r-p,c-p\rangle=|r-p|^2$.

Así, recorrer todas las ternas no colineales, quedarse con las de circunradio exactamente $R$ y contar centros distintos da $u(P)$ exactamente. En coordenadas de la red el sistema tiene coeficientes enteros (matriz de Gram $\begin{pmatrix}2&1\\1&2\end{pmatrix}$ para $2|\cdot|^2$), el centro es racional en esas coordenadas y $|c-p|^2=R^2$ se comprueba con enteros. $\square$

## 5. Método y comprobaciones

1. **Búsqueda** (C, `lsa.c`): para un radio fijo, enumera con enteros todos los centros con $\ge3$ puntos de un disco de la red y maximiza por recocido simulado el número de centros con $\ge3$ puntos elegidos. Los radios candidatos salen de contar, para ventanas de la red, todas las ternas por circunradio (`tri.c`).
2. **Verificador 1** (`verify_triples.py`, Python, solo biblioteca estándar): todas las ternas, aritmética entera exacta, centros como fracciones reducidas; da el recuento exacto y el histograma de puntos por circunferencia.
3. **Verificador 2** (`verify_pairs.py`, escrito por separado, otro algoritmo): recorre los **pares**, calcula en coma flotante los dos centros a distancia $R$ de cada par, agrupa en dos rejillas desplazadas, y **confirma cada candidato de forma exacta** con `Fraction` en otras coordenadas ($X=2x+y$, $Y=y$, $|\cdot|^2=(X^2+3Y^2)/4$). Toda circunferencia con $k\ge3$ puntos aparece por $\binom k2\ge3$ pares.
4. **Concordancia**: para los 218 conjuntos ($n=33,\dots,250$) los dos verificadores dan exactamente el número declarado. Salidas en `datos/salida_verificador1.txt` y `datos/salida_verificador2.txt`. El número declarado en cada certificado lo calculó a su vez el programa de búsqueda en C (enteros, por ternas), así que cada valor lo dan tres programas.
5. **Control con un valor publicado**: el hexágono de 169 puntos $\{|x|,|y|,|x+y|\le7\}$ con $R^2=637$ da exactamente 1350 en ambos verificadores, el valor de Mahajan–Chopra para $n=169$; y para $n=40$ obtengo 164, su valor.
6. **Comprobaciones adversarias**: puntos distintos (se comprueba); los centros se comparan como fracciones exactas; el verificador 2 solo acepta un centro exacto si cae a menos de $10^{-5}$ de su celda flotante.

7. **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió los programas de arriba ni leyó su código; `codigo/comprobacion_independiente/cnt104.c`, salida en `datos/salida_comprobacion_independiente.txt`). Un contador propio en C: para cada terna no colineal con los tres lados $\le2R$ resuelve con enteros el circuncentro en coordenadas de la red (denominador $3(a_1b_2-a_2b_1)$), lo acepta solo si su radio al cuadrado es exactamente $R^2$, y cuenta los centros distintos; una circunferencia con $k$ puntos aparece $\binom k3$ veces y de ahí sale $k$. Da el número declarado en los 218 certificados y 1350 en el hexágono de control. Además releí la tabla 7 del manuscrito de Mahajan–Chopra y la tabla de su página (modificada por última vez el 22-12-2026) y comprobé que los valores de este envío superan el mejor valor publicado en $m\le n$ para los 216 tamaños $35\le n\le250$ salvo $n=40$ (margen mínimo: +0,8 % en $n=100$).

Lo que **no** comprobé: que los valores sean óptimos (son cotas inferiores; casi seguro mejorables); las cotas publicadas de otros autores (las cito tal cual).

## 6. Qué queda abierto

- $a(n)$ exacto para $n\ge11$; las cotas superiores conocidas (Pinchasi, $\lfloor (n(n-1)-1)/3\rfloor$) quedan muy lejos.
- Para $n\le 34$ las búsquedas de Mahajan–Chopra en sumas de vectores unitarios superan a las subredes de la red triangular; no las mejoro.
- La pregunta $a(n)=O(n^{3/2})$; aquí los valores siguen del orden de $0{,}6\,n^{3/2}$ hasta $n=250$, compatible con ambas posibilidades.

## 7. Reproducir

```
python3 -I codigo/verify_triples.py datos/certificados.jsonl
python3 -I codigo/verify_pairs.py   datos/certificados.jsonl
python3 -I codigo/verify_triples.py datos/control_169.jsonl
python3 -I codigo/comprobacion_independiente/a_texto.py datos/certificados.jsonl > cfg.txt
cc -O3 -o cnt104 codigo/comprobacion_independiente/cnt104.c && ./cnt104 < cfg.txt   # comprobación independiente (segundos)
```

Cada verificador es un único fichero de Python 3 sin dependencias; el primero tarda del orden de 10–20 minutos en recorrer los 218 conjuntos (casi todo en los $n$ grandes) y el segundo algo menos; un solo conjunto se comprueba en segundos. Para regenerar la búsqueda (opcional; el resultado depende de la semilla, pero cualquier conjunto se comprueba igual):

```
cc -O3 -o codigo/lsa codigo/lsa.c && cc -O3 -o codigo/tri codigo/tri.c
python3 -I codigo/fulltable.py 33 250 1500000 busqueda.jsonl
python3 -I codigo/polish.py busqueda.jsonl pulido.jsonl 3000000 2,3,4
python3 -I codigo/mkcert.py certificados_nuevos.jsonl busqueda.jsonl pulido.jsonl
```
