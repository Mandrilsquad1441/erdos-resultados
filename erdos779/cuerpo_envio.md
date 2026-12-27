# Erdős #779: pruebas de primalidad para $1004\le n\le 1032$; el rango probado pasa de $n\le1003$ a $n\le 1032$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos779 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (avance finito, con certificados). **No** resuelve el problema para todo $n$. Añade 29 valores de $n$ con prueba completa de primalidad, contiguos al rango probado publicado ($2\le n\le1003$).

## 1. Enunciado y notación

Sea $n>1$, sean $p_1<\dots<p_n$ los $n$ primeros primos y $P_n=p_1\cdots p_n$. Deaconescu preguntó si siempre existe un primo $p$ con $p_n<p<P_n$ tal que $P_n+p$ es primo. Escribo $Q_j=p_1\cdots p_j$. Todos los testigos de este envío son de la forma $p=Q_{401}\,k+1$ y $N=P_n+p$. Aquí $Q_{401}$ tiene 3898 bits, $p$ entre 3910 y 3917 bits y $N$ entre 11 323 y 11 687 bits.

## 2. Qué se sabía (búsqueda del 26-12-2026, revisada el 27-12-2026 a las 01:06 CET)

- **Envíos de este sitio** (los 7 de /problem/779, todos leídos):
  - jartox11: $n\le600$ (qj375y) y $n\le700$ (n8q6am), enviados el 21-12 y verificados el 22-12. Usan el mismo esquema que este envío: $p=Q_jk+1$ con $Q_j^3\ge P_n$, y prueban $p$ y $P_n+p$ con el test $N-1$ de Brillhart–Lehmer–Selfridge (BLS). Después $801\le n\le1000$ (ryq3v2, enviado y verificado el 24-12).
  - backlands420: $701\le n\le800$ (5bcu6c, enviado el 23-12 y verificado el 24-12).
  - David Balsa: $n=1001,1002,1003$ (tybdy3, verificado el 25-12). Con él, el **rango probado público era $2\le n\le1003$**.
  - PedroFR91 (hppg6d): testigos mínimos con certificado ECPP para $n\le488$; para $n\le5300$ (b-file de OEIS) y $5301\le n\le5315$ solo hay primos **probables**.
  - thealex9817 (exk7xw): testigos mínimos para $n\le252$, con prueba de primalidad para $n\le142$.
  - Informe del sitio (/report/779, 27-07-2026): APRCL para $2\le n\le100$; el candidato de $n=3001$ solo pasa BPSW.
- **OEIS A005235** (números de Fortune): el b-file llega a $n=5300$ con primos probables, sin pruebas.
- **GitHub** (repositorios y código, consultados por última vez el 27-12-2026 a las 01:06 CET): davidbp87-droid/erdos-779-proved-1001-1003 (último cambio 25-12, 03:08 UTC), backlands420/erdos-779-proved-701-754, jartox11/erdos-mining (carpeta problems/779, último cambio 24-12, $n\le1000$), PedroFR91/erdos (valores de Fortune 5301–5351, solo probables) y TheAlex9817/erdos-mining. Ninguno prueba nada para $n\ge1004$.
- **Wiki plasma-ai/erdos** (E0779): abierto, sin reclamaciones. Recoge que el proponente lo comprobó para $n\le1000$, sin dar certificados.

No encontré ninguna prueba de primalidad publicada para ningún $n\ge1004$. Los primos probables (OEIS, PedroFR91) llegan mucho más lejos, hasta $n\le5351$, pero no son pruebas.

## 3. Resultado

**Teorema (d).** Para cada entero $n$ con $1004\le n\le 1032$, el número $p=Q_{401}k_n+1$, con $k_n$ de la tabla, es primo, cumple $p_n<p<P_n$, y $P_n+p$ es primo. Los dos números están **probados** primos con el lema 2 (no son primos probables).

Junto con los envíos anteriores, la respuesta a la pregunta de Deaconescu es afirmativa, con prueba, para todo $2\le n\le 1032$.

| $n$ | $p_n$ | $k_n$ | bits de $p$ | bits de $N=P_n+p$ |
|---|---|---|---|---|
| 1004 | 7949 | 177100 | 3915 | 11323 |
| 1005 | 7951 | 81098 | 3914 | 11336 |
| 1006 | 7963 | 325648 | 3916 | 11349 |
| 1007 | 7993 | 97509 | 3914 | 11362 |
| 1008 | 8009 | 60208 | 3914 | 11375 |
| 1009 | 8011 | 45311 | 3913 | 11388 |
| 1010 | 8017 | 50264 | 3914 | 11401 |
| 1011 | 8039 | 244063 | 3916 | 11414 |
| 1012 | 8053 | 70051 | 3914 | 11427 |
| 1013 | 8059 | 104717 | 3915 | 11440 |
| 1014 | 8069 | 93709 | 3914 | 11453 |
| 1015 | 8081 | 9983 | 3911 | 11466 |
| 1016 | 8087 | 265513 | 3916 | 11479 |
| 1017 | 8089 | 28851 | 3913 | 11492 |
| 1018 | 8093 | 196498 | 3915 | 11505 |
| 1019 | 8101 | 123303 | 3915 | 11518 |
| 1020 | 8111 | 94019 | 3914 | 11531 |
| 1021 | 8117 | 248464 | 3916 | 11544 |
| 1022 | 8123 | 15034 | 3912 | 11557 |
| 1023 | 8147 | 106931 | 3915 | 11570 |
| 1024 | 8161 | 35773 | 3913 | 11583 |
| 1025 | 8167 | 149167 | 3915 | 11596 |
| 1026 | 8171 | 3173 | 3910 | 11609 |
| 1027 | 8179 | 437279 | 3917 | 11622 |
| 1028 | 8191 | 33816 | 3913 | 11635 |
| 1029 | 8209 | 59872 | 3914 | 11648 |
| 1030 | 8219 | 4171 | 3910 | 11661 |
| 1031 | 8221 | 3801 | 3910 | 11674 |
| 1032 | 8231 | 135134 | 3915 | 11687 |

**Lo nuevo es** la prueba completa para los 29 valores $1004\le n\le 1032$: antes de este envío no había ninguna prueba pública por encima de $n=1003$. El método (esquema $Q_jk+1$ con BLS) es el de los envíos anteriores; tampoco digo nada sobre el testigo mínimo.

## 4. Pruebas (a)

**Lema 1 (Pocklington).** Sea $x$ impar, $x-1=FR$ con $\gcd(F,R)=1$. Supongamos que para cada primo $q\mid F$ hay una base $a_q$ con $a_q^{x-1}\equiv1\pmod x$ y $\gcd(a_q^{(x-1)/q}-1,\,x)=1$. Entonces todo primo $r\mid x$ cumple $r\equiv1\pmod F$.
*Prueba.* Sea $e$ el orden de $a_q$ módulo $r$ (existe porque $a_q^{x-1}\equiv1\pmod r$). Divide a $x-1$, pero no a $(x-1)/q$, porque $r\nmid a_q^{(x-1)/q}-1$. Luego $v_q(e)=v_q(x-1)=v_q(F)$, ya que $\gcd(F,R)=1$. Como $e\mid r-1$, $q^{v_q(F)}\mid r-1$ para cada $q\mid F$. $\square$

**Lema 2 (forma de BLS que uso).** Supongamos además que $6\mid F$, $x\le 2F^3$, y escribamos $R=2Fs+r$ con $0\le r<2F$. Si $s=0$ o $r^2-8s$ no es un cuadrado perfecto, $x$ es primo.
*Prueba.* Supongamos que $x$ es compuesto. Por el lema 1, cada factor primo es $\ge F+1$.
1. Con cuatro o más factores (contados con multiplicidad), $x\ge(F+1)^4>2F^3$. Con tres, $x=(aF+1)(bF+1)(cF+1)>abc\,F^3$, luego $abc=1$ y $x=(F+1)^3$. Pero entonces $R=F^2+3F+3$ es múltiplo de 3, y $3\mid F$ contradice $\gcd(F,R)=1$. Así que $x=(aF+1)(bF+1)$ con $1\le a\le b$.
2. Entonces $R=abF+a+b$. Como $F$ es par y $\gcd(F,R)=1$, $R$ es impar, luego $a+b$ es impar y $ab$ es par.
3. $abF^2<x\le2F^3$ da $ab<2F$, y como $ab$ es par, $ab\le2F-2$. Además $a+b\le ab+1<2F$.
4. Por tanto $R=2F\cdot\tfrac{ab}{2}+(a+b)$ con $0\le a+b<2F$, es decir $s=ab/2\ge1$ y $r=a+b$. Entonces $r^2-8s=(a-b)^2$ es un cuadrado. Contradicción. $\square$

**Por qué se aplica a $p$ y a $N$** (a). Sea $F$ la parte $Q_{401}$-lisa completa de $x-1$, de modo que $\gcd(F,R)=1$ por construcción.
- Para $x=p$: $p-1=Q_{401}k$, luego $Q_{401}\mid F$, y $p\le Q_{401}^2<2F^3$.
- Para $x=N$: $N-1=P_n+Q_{401}k=Q_{401}(P_n/Q_{401}+k)$, porque $Q_{401}\mid P_n$ ($401<n$). Luego $Q_{401}\mid F$, y $N<2P_n\le2Q_{401}^3\le2F^3$. La desigualdad $Q_{401}^3\ge P_n$ es exacta para $n\le1032$ y falla para $n=1033$.
- En los dos casos, $6\mid Q_{401}\mid F$.
- Además $p>Q_{401}>p_n$ y, como todos los $k_n\le437\,279$, $p\le Q_{401}\cdot437\,279+1<P_n$.

Queda una comprobación finita (d) para cada $n$: las bases del lema 1, una por cada uno de los 401 primos $q\mid F$, y la condición de $s$ y $r$. La hacen los dos verificadores de la sección 5.

## 5. Método y comprobaciones

- **Búsqueda** (C, `s779c.c`: aritmética de Montgomery propia y Miller–Rabin). Solo es un filtro; ninguna afirmación depende de ella.
  - Fase 1: lista de los $k\le420\,000$ tales que $p=Q_{401}k+1$ no tiene factores primos $\le2^{28}$ y es primo probable fuerte en las bases $p_{402},\dots,p_{409}$ (con alguna base que dé $a^{(p-1)/2}\equiv-1$). Salen 2 105 valores de $k$. La lista se calculó por tramos: $k\le240\,000$, después $(240\,000,\,330\,000]$ y $(330\,000,\,420\,000]$.
  - Fase 2: para cada $n$, criba de $N=P_n+p$ por todos los primos de $(p_n,2^{28}]$; luego Miller–Rabin en bases $p_{402}$ y $p_{403}$, en orden creciente de $k$. Me quedo con el primer $k$ que pasa. Para $n=1006,1011,1016,1021,1027$ no hubo ningún $N$ primo con $k\le240\,000$, y repetí la fase 2 con los tramos siguientes. Los cuatro primeros salieron ahí. Para $n=1027$ tampoco hubo ninguno con $k\le420\,000$: usé el modo `joint` (criba conjunta de $p$ y $N$ para un solo $n$) en $420\,000<k\le1\,200\,000$, que dio $k=437\,279$. En todos los casos $k_n$ es el primer $k$ que pasa los filtros en el orden creciente.
  - Las bases pequeñas no sirven para $q=2$: como $p\equiv1$ módulo cada primo pequeño, son residuos cuadráticos (lo mismo observa Balsa). Por eso la búsqueda usa bases a partir de $p_{402}=2753$, y los verificadores prueban $2,3,5,7$ y después primos a partir de $p_{402}$.
- **Verificador A** (`ver779a.py`) y **verificador B** (`ver779b.py`), escritos por separado, en Python sin bibliotecas externas. Cada uno:
  - rehace $P_n$, $Q_{401}$, $p$ y $N$ a partir de $(n,j,k)$ con su propia generación de primos;
  - calcula $F$, comprueba $6\mid F$, $\gcd(F,R)=1$ y $x\le2F^3$;
  - busca bases para todos los $q\mid F$, calculando $a^{(x-1)/q}$ para todos los $q$ con un árbol de productos;
  - comprueba la condición de $s$ y $r$ y que $p_n<p<P_n$.

  A recorre el árbol de forma recursiva y B con una pila explícita. Los dos dan PASS/OK en los 29 registros (salidas en `datos/`).
- **Controles:**
  1. Los dos verificadores aceptan los testigos publicados de $n=999,1000$ (jartox11) y $n=1001,1002,1003$ (Balsa), y rechazan dos registros alterados ($k-2$ en $n=1000$ y $k+2$ en $n=1001$).
  2. Prueba de solidez en todos los impares $x<3\cdot10^6$ donde el criterio es aplicable con $Q=30030$: son 195 577 números, 46 793 de ellos primos. Ninguno de los dos certifica un compuesto. A certifica todos los primos. B certifica todos menos cuatro: $x=19$, donde una de sus bases es el propio $x$, y tres primos para los que sus 12 bases fijas no bastan para algún $q$. Eso es una limitación de completitud, no de solidez.
  3. Tampoco certifican ninguno de los 7 522 compuestos $(1+uF)(1+vF)$ ni de los 895 compuestos $(1+uF)(1+vF)(1+wF)$ probados con $F\in\{6,30,210,2310,30030\}$.
  4. Con $j=30$ fijo, la búsqueda en C da la misma lista (14 752 valores de $k\le200\,000$) y los mismos testigos para $40\le n\le70$ que una búsqueda de referencia en Python (`ref779_fixedj.py`). También da los mismos testigos con criba hasta $2^{20}$ y hasta $2^{24}$, y procesando los $n$ de 1 en 1, de 2 en 2 o de 3 en 3.
  5. La cuadratura de Montgomery coincide con la multiplicación en 1 460 casos aleatorios y de borde (`test_sqr.c`). El Miller–Rabin en C (`mrcheck.c`, el mismo código) acepta, en cuatro bases, los diez primos ya probados de jartox11 y Balsa ($p$ y $N$ para $999\le n\le1003$).
- **Comprobación independiente** (Claude Opus 5.5, otra instancia que no escribió la búsqueda ni A ni B ni leyó su código; `codigo/comprobacion_independiente/v779.py`, salida en `datos/salida_comprobacion_independiente.txt`). Repasé a mano los lemas 1 y 2 y escribí un tercer verificador en Python que rehace $Q_{401}$, $P_n$, $p$ y $N$ con su propia criba, comprueba $p_n<p<P_n$, $Q_{401}^3\ge P_n$ (y que falla para $n=1033$), y aplica el lema 2 con $F$ igual a la parte $Q_{401}$-lisa de $x-1$, buscando bases con su propio árbol de productos. Resultado: prueba primos $p$ y $N$ en los **29** registros (unos 8 min en total). Controles: acepta los testigos publicados de $n=999$–$1003$ y rechaza los dos registros alterados; con $F$ la parte 30030-lisa, de los 26 747 impares $x<3\cdot10^5$ a los que se aplica el lema certifica los 7 443 primos y ningún compuesto; y no certifica ninguno de 5 225 compuestos construidos $(1+uF)(1+vF)$ y $(1+uF)(1+vF)(1+wF)$.
- **Qué se apoya en un solo programa:** ninguna parte del teorema. Cada registro lo prueban A y B por separado. Solo dependen de la búsqueda en C (un programa) los tiempos, las estadísticas y el orden en que se eligió $k$, y no afirmo que $k_n$ sea mínimo.
- **Coste:** unos 70 min de CPU la fase 1 y unos 75 min la fase 2, con cada prueba de Miller–Rabin de $N$ en unos 0,53 s. Cada verificador tarda unos 20 s por $n$ en Python (A 10 min y B 9 min para los 29 registros).

## 6. Qué queda abierto

- El problema para todo $n$. (c) Haría falta una cota inferior, uniforme en $n$, para el número de pares de primos $(p,P_n+p)$ con $p_n<p<P_n$. No conozco ningún resultado que la dé, ni siquiera bajo GRH.
- Pruebas para $n>1032$. El método sirve igual, pero con $j>401$, porque $Q_{401}^3<P_{1033}$, y por tanto con una lista nueva de fase 1. Después cuesta unos 3 min de CPU por $n$.
- El testigo mínimo (números de Fortune) con prueba para $n>488$.
- La expectativa de Erdős de que el menor $p$ es $n^{O(1)}$: aquí $p\approx P_n^{1/3}$.

## 7. Reproducir

```
cd codigo
cc -O3 -march=native -o s779c s779c.c -lm
./s779c plist 401 1 420000 28 > plist401.txt        # 2105 valores de k (= datos/lista_k_j401_hasta_420000.txt)
./s779c nsearch 1004 1032 1 401 28 plist401.txt     # todos salvo 1027 (NONE)
./s779c joint 1027 401 420001 1200000 28            # 1027 401 437279
python3 ver779a.py ../datos/testigos_1004_1032.txt
python3 ver779b.py ../datos/testigos_1004_1032.txt
python3 controls779.py 3000000
./s779c plist 30 1 200000 20 > pl30.txt             # control 4
./s779c nsearch 40 70 1 30 20 pl30.txt > ns30.txt
python3 ref779_fixedj.py pl30.txt ns30.txt
cc -O3 -march=native -o test_sqr test_sqr.c -lm && ./test_sqr
cc -O3 -march=native -o mrcheck mrcheck.c -lm && python3 mr_input.py | ./mrcheck
```

`datos/testigos_1004_1032.txt` contiene una línea `n j k` por valor de $n$. `datos/verificacion_A.txt` y `datos/verificacion_B.txt` son las salidas completas de los dos verificadores sobre ese fichero, y `datos/controles.txt` la de todos los controles. `datos/busqueda_registros.txt` guarda los registros de la búsqueda, y `datos/lista_k_j401_hasta_420000.txt` la lista de la fase 1.
