# Erdős #891: todos los comienzos malos hasta $10^{30}$ para $k=5,\dots,10$ (primeros datos para $k=9,10$; $k=8$ de $10^{18}$ a $10^{30}$)

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos891 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (clasificación finita exacta). **No** decide la pregunta para ningún $k$. Para $k=9,10$ no encontré ningún cálculo previo. Para $k=8$, rolottr publicó en GitHub el 24-12-2026 la clasificación hasta $10^{18}$; mis recuentos coinciden exactamente con los suyos y aquí llego a $10^{30}$. Para $k=5,6,7$ amplía de $10^{24}$ a $10^{30}$ la clasificación publicada por Mauricio Leyva (envío 9n4ceg y su repositorio); rolottr llevó $k=7$ hasta $10^{19}$.

**Lo nuevo es** la clasificación completa de los comienzos malos para $k=9$ y $k=10$ hasta $10^{30}$ (no encontré ningún dato previo), la de $k=8$ en el rango $(10^{18},10^{30}]$ y la de $k=5,6,7$ en el rango $(10^{24},10^{30}]$. **Ya era público**, y no lo reclamo: los lemas del centro y del testigo (informe del sitio y envío 9n4ceg), $k=5,6,7$ hasta $10^{24}$ (Leyva), $k=7$ hasta $10^{19}$ y $k=8$ hasta $10^{18}$ (rolottr; envío f8a3k9 de Nicolas Fernando Martini, verificado el 26-12).

## 1. Enunciado y notación

Sea $P_k=p_1p_2\cdots p_k$ el producto de los $k$ primeros primos y $\omega(m)$ el número de primos distintos que dividen a $m$ (Formal Conjectures formaliza la pregunta con $\omega$). Erdős pregunta si, para cada $k\ge2$ y todo $n$ suficientemente grande, el intervalo $[n,n+P_k)$ contiene un entero $m$ con $\omega(m)>k$.

Llamo **$k$-malo** a un $n\ge1$ tal que $\omega(m)\le k$ para todo $m\in[n,n+P_k)$, y escribo $S_k(Y)=\{m\le Y:\ \omega(m)\ge k+1\}$. Un **centro** es un entero $R=p_1^{a_1}\cdots p_k^{a_k}$ con todos los $a_i\ge1$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/891, 28-07-2026): el lema del centro (lema 1 abajo), el criterio del testigo más cercano y el lema del certificado; la lista completa de comienzos $2$-malos hasta $10^{30}$ (69, el último 4372) y $3$-malos hasta $10^{12}$ (464, el último 8615).
- **Envío 9n4ceg de Mauricio Leyva** (21-12-2026, calificado PARTIAL) y su repositorio `Mauricio-Leyva/erdos-891-smooth-centres`: $k=2$ hasta $10^{300}$, $k=3$ hasta $10^{40}$, $k=4$ hasta $10^{24}$ y, con un segundo programa en Rust (commit 54c1d4bf, 21-12-2026), $k=5,6,7$ hasta $10^{24}$. Sus recuentos (comienzos malos / último) son 4575 / 50 841, 54 792 / 207 900, 893 250 / 2 404 710 y 16 313 640 / 38 858 820. **Todos estos valores ya eran públicos**; aquí los reproduzco como control.
- **Repositorio `rolottr/erdos-891-smooth-centres-k8`** (creado el 24-12-2026 a las 19:06 UTC, después de mi búsqueda inicial; no figura como envío en este sitio): $k=7$ hasta $10^{19}$ y $k=8$ hasta $10^{18}$, con 52 centros malos, 373 982 280 comienzos malos y el último en 846 111 420. Mis cifras para $k=8$ coinciden exactamente con esas tres, y para $k=7$ tampoco encuentro comienzos malos por encima de 38 858 820.
- **No encontré nada para $k\ge9$, ni para $k=8$ por encima de $10^{18}$.** Busqué en los envíos de este sitio para #891 (solo está 9n4ceg), en los datos de MathMining (un envío, el mismo), en plasma-ai/erdos (estado: #891 abierto, sin reclamaciones; su página wiki E0891 solo reconstruye el argumento de Schinzel y no tiene cálculos), en GitHub (repositorios «erdos 891», «erdos-891», «erdos891»: aparte del de Leyva solo hay una plantilla vacía de vibemathing, de 07-09-2026; código con los valores nuevos: 559516917960 da 0 resultados, 20181324240 da 7 (los cinco que revisé no tienen relación con el problema) «846111420 erdos» y «373982280 846111420» dan 0, 296574658380 da 1 (unos datos de red sin relación) y 10222923480 da un recuento de 1 sin ningún resultado visible («10222923480 omega» da 0); issues de teorth/erdosproblems), en todo el repositorio de Leyva (su programa en Rust solo admite $k\le7$) y en OEIS (sin resultados para las sucesiones 4372, 8615, 50841, 207900, 2404710, 38858820 y 69, 464, 4575, 54792, 893250, 16313640 ni para ventanas desplazadas de ellas; sin resultados, o solo sucesiones sin relación, para los recuentos y últimos comienzos nuevos y para los extremos de los últimos bloques).
- Contexto (b): Schinzel (1959) probó el enunciado con $p_1\cdots p_{k-1}p_{k+1}$ en lugar de $P_k$, usando el teorema de Pólya; Erdős y Selfridge (1967) conjeturan que $P_k$ basta y dicen no poder mejorar a Schinzel ni para $k=2$.

## 3. Resultados

### Resultado 1 (d): clasificación completa para $n\le10^{30}$

| $k$ | $P_k$ | comienzos $k$-malos $n\le10^{30}$ | bloques | último comienzo malo | centros en ventanas malas | centros $\le10^{30}+P_k$ |
|---|---|---|---|---|---|---|
| 5 | 2 310 | 54 792 | 20 | 207 900 | 36 | 1 712 985 |
| 6 | 30 030 | 893 250 | 17 | 2 404 710 | 39 | 6 419 526 |
| 7 | 510 510 | 16 313 640 | 20 | 38 858 820 | 45 | 17 571 928 |
| 8* | 9 699 690 | 373 982 280 | 22 | 846 111 420 | 52 | 38 127 815 |
| 9* | 223 092 870 | 10 222 923 480 | 20 | 20 181 324 240 | 59 | 64 161 068 |
| 10* | 6 469 693 230 | 296 574 658 380 | 20 | 559 516 917 960 | 59 | 82 832 518 |

Las filas $k=5,6,7$ coinciden con los recuentos de Leyva hasta $10^{24}$; lo nuevo en ellas es el rango $(10^{24},10^{30}]$. Las filas $k=9,10$ (marcadas *) son nuevas. En la fila $k=8$ (marcada *) lo nuevo es el rango $(10^{18},10^{30}]$: rolottr publicó la clasificación hasta $10^{18}$ con los mismos recuentos.

Consecuencia: el intervalo $[n,n+P_k)$ contiene un $m$ con $\omega(m)>k$ para todo $n$ con $846\,111\,420<n\le10^{30}$ si $k=8$, con $20\,181\,324\,240<n\le10^{30}$ si $k=9$, y con $559\,516\,917\,960<n\le10^{30}$ si $k=10$.

### Resultado 2 (d): los bloques para $k=8,9,10$

Cada bloque $a$–$b$ es un intervalo maximal de comienzos malos. Su forma es siempre $a=s+1$, $b=s'-P_k$, con $s<s'$ elementos consecutivos de $S_k$ y $s'-s>P_k$ (salvo el primero, donde $s=0$).

```
k=8 (22 bloques): 1-213393180 223092871-271591320 281291011-290990700 300690391-330810480
  340510171-349188840 363993631-370870500 380570191-387987600 406816411-407386980
  417086671-424744320 434444011-436486050 458948491-471711240 485555071-487969020
  514083571-522291000 538047511-538077540 551861311-552882330 572281711-575855280
  636605971-639158520 654443791-659578920 727987261-728222880 750403291-750870120
  821230411-821620800 843873031-846111420
k=9 (20 bloques): 1-6246600360 6469693231-6692786100 6915878971-8031343320 8254436191-8496928440
  8720021311-8923714800 9146807671-9369900540 9592993411-10184674500 10555815271-10902451560
  11125544431-11309838540 11532931411-11574583020 11823922111-11872420560
  12095513431-12105213120 12328305991-12375783420 12598876291-12706593900
  13220677471-13244671440 14132448331-14418844440 15052207171-15204637140
  16003977991-16062686640 17158751611-17216949750 20170220071-20181324240
k=10 (20 bloques): 1-194090796900 200560490131-232908956280 239378649511-249417828660
  255887521891-258787729200 265257422431-271727115660 283551037771-290913102480
  297382795711-297605888580 304075581811-316171095240 325046311591-331962190560
  342893741191-348471062940 357520873711-360071892180 366541585411-368491223100
  374960916331-375242207340 401120980261-401567166000 409841001571-415398923940
  437485118071-441064303680 463363890991-465817912560 496123317691-497050914360
  522900588211-523647464340 559458209311-559516917960
```

### Resultado 3 (a, d): certificados de los últimos bloques

El primer bloque es siempre $[1,\,P_{k+1}-P_k]$, porque el menor entero con $\omega\ge k+1$ es $P_{k+1}$ (a). Los extremos de los últimos bloques son, por división (d, comprobable a mano):

- $k=8$: $843\,873\,030=2\cdot 3^{2}\cdot 5\cdot 7\cdot 11\cdot 13\cdot 17\cdot 19\cdot 29$ y $855\,811\,110=2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 17\cdot 19\cdot 31\cdot 37$ tienen $\omega=9$ y $9$; su diferencia es $11\,938\,080>P_{8}$, lo que da el bloque $843\,873\,031$–$846\,111\,420$. El centro de esas ventanas es $853\,572\,720=2^{4}\cdot 3\cdot 5\cdot 7\cdot 11^{2}\cdot 13\cdot 17\cdot 19=88\,P_{8}$.
- $k=9$: $20\,170\,220\,070=2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 13\cdot 19\cdot 23\cdot 29\cdot 53$ y $20\,404\,417\,110=2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 17\cdot 19\cdot 23\cdot 29\cdot 41$ tienen $\omega=10$ y $10$; su diferencia es $234\,197\,040>P_{9}$, lo que da el bloque $20\,170\,220\,071$–$20\,181\,324\,240$. El centro de esas ventanas es $20\,301\,451\,170=2\cdot 3\cdot 5\cdot 7^{2}\cdot 11\cdot 13^{2}\cdot 17\cdot 19\cdot 23=91\,P_{9}$.
- $k=10$: $559\,458\,209\,310=2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 13\cdot 17\cdot 23\cdot 29\cdot 31\cdot 53$ y $565\,986\,611\,190=2\cdot 3\cdot 5\cdot 7\cdot 11\cdot 13\cdot 17\cdot 19\cdot 23\cdot 43\cdot 59$ tienen $\omega=11$ y $11$; su diferencia es $6\,528\,401\,880>P_{10}$, lo que da el bloque $559\,458\,209\,311$–$559\,516\,917\,960$. El centro de esas ventanas es $562\,863\,311\,010=2\cdot 3^{2}\cdot 5\cdot 7\cdot 11\cdot 13\cdot 17\cdot 19\cdot 23\cdot 29^{2}=87\,P_{10}$.

Que no haya ningún entero con $\omega\ge k+1$ entre esos dos extremos lo da la parte densa del cálculo (sección 5).

## 4. Lemas y pruebas (a)

**Lema 1 (centro, del informe del sitio).** Si $n$ es $k$-malo, el único múltiplo $R$ de $P_k$ en $[n,n+P_k)$ es un centro.
*Prueba.* $p_1,\dots,p_k$ dividen a $R$, así que $\omega(R)\ge k$; como $\omega(R)\le k$, no lo divide ningún otro primo. $\square$

**Lema 2 (testigos).** Si $\omega(R-u)\ge k+1$ y $\omega(R+v)\ge k+1$ con $u,v\ge1$ y $u+v\le P_k$, ninguna ventana mala contiene a $R$.
*Prueba.* Una ventana $[n,n+P_k-1]$ que contiene a $R$ y evita $R-u$ y $R+v$ cumple $n\ge R-u+1$ y $n+P_k-1\le R+v-1$, de donde $u+v\ge P_k+1$. $\square$

**Lema 3 (candidatos).** Sea $R$ un centro, $q\in\{p_1,\dots,p_k\}$ y $d=jP_k/q$ con $q\nmid j$. Entonces $V=R\pm d$ es divisible exactamente por los $k-1$ primos $p_i\ne q$ entre los $p_1,\dots,p_k$, y $\omega(V)=k-1+\#\{p>p_k:\ p\mid V\}$. En particular, $\omega(V)\ge k+1$ si hay dos primos en $(p_k,B]$ que dividen a $V$, o uno y, tras quitar de $V$ todas las potencias de los primos $\le B$ que lo dividen, queda un cofactor $>1$ (que solo tiene primos $>B$).
*Prueba.* $p_i\mid R$ para todo $i$; $p_i\mid d$ si $p_i\ne q$; $q\nmid d$. $\square$

**Lema 4 (reducción).** Sea $F_k$ el conjunto de centros $R\le10^{30}+P_k$ para los que la búsqueda no halla testigos $R-u$, $R+v$ con $u,v\le P_k/2$. Si $\max F_k+P_k-1\le Y$, los comienzos $k$-malos $n\le10^{30}$ son exactamente los $n\in[s+1,\,s'-P_k]$ con $s<s'$ consecutivos en $\{0\}\cup S_k(Y)\cup\{Y+1\}$.
*Prueba.* Si $n\le10^{30}$ es malo, su centro $R$ (lema 1) cumple $R\le n+P_k-1$ y, por el lema 2, $R\in F_k$; luego $n\le R$ y $n+P_k-1\le\max F_k+P_k-1\le Y$. Para los $n$ con $n+P_k-1\le Y$, ser malo equivale a que la ventana no corte a $S_k(Y)$, que es la condición del enunciado. $\square$

**Lema 5 (núcleos).** Todo $m\le Y$ con $\omega(m)\ge k+1$ es múltiplo de un libre de cuadrados $s\le m$ con exactamente $k+1$ factores primos, y el mayor primo de $s$ es $\le Y/P_k$. Esto justifica el programa D3. $\square$

## 5. Método y comprobaciones

Programas (en `codigo/`):
- **D1** `dfs_omega.c`: enumera $S_k(Y)$ recorriendo exponentes de primos con poda, ordena y lista los bloques.
- **D2** `sieve_omega.c`, sin código común con D1: criba segmentada de $\omega(m)$ para todo $m\le Y$; el primo grande restante se detecta comparando $64\log_2 m$ con la suma de $64\log_2$ de las potencias halladas (el error de redondeo es $\le20$ unidades y un primo $>\sqrt Y$ aporta más de 600).
- **D3** `kern_omega.c`: enumera los núcleos del lema 5 y todos sus múltiplos, y quita repetidos.
- **S1** `centres.c`: recorre todos los centros hasta $10^{30}+P_k$ con aritmética de 128 bits y busca testigos según el lema 3, con $B=2000$ y restos actualizados por recurrencia.
- **S2** `centres2.c`, escrito aparte: genera los centros con un odómetro de exponentes, construye el mismo conjunto de candidatos de otra forma (todos los $d\le P_k/2$ divisibles por al menos $k-1$ de los $p_i$) y certifica cada testigo por división por **todos** los primos $\le2000$ (cuenta primos distintos más uno si queda cofactor $>1$), sin usar el lema 3.
- **V** `verify891.py` y tres guiones cortos en Python (solo biblioteca estándar).

D1–D3 y S1–S2 no usan tests de primalidad ni aleatoriedad: todo testigo es una cota inferior exacta de $\omega$. (V usa una muestra aleatoria con semilla fija.)

Comprobaciones:
1. D1 y D2 reproducen todos los valores publicados para $k=2,\dots,7$ (69/4372, 464/8615, 4575/50 841, 54 792/207 900, 893 250/2 404 710, 16 313 640/38 858 820) con el mismo $|S_k(Y)|$ y el mismo hash FNV-1a de la lista.
2. Parte densa de $k=8,9,10$, con igualdad de $|S|$, hash y bloques:
   - $k=8$: D1 = D2 en $Y=10^{10}$ ($|S|=22\,691$, hash `8ea3fee54f3ee3db`); D1 = D3 en $Y=10^{11}$ ($|S|=1\,227\,252$, `bda7dc3fb8577890`); D1 en $Y=10^{12}$ da los mismos 22 bloques.
   - $k=9$: D1 = D2 en $Y=5\cdot10^{10}$ ($|S|=964$, `24a7fe654d09d7b7`); D1 = D3 en $Y=10^{12}$ ($|S|=463\,356$, `b2fad6fd12aa10b5`); D1 en $Y=10^{13}$ da los mismos 20 bloques.
   - $k=10$: D1 = D3 en $Y=2\cdot10^{12}$ ($|S|=2\,735$, `c07b34b90f86d69a`); D1 en $Y=10^{14}$ da los mismos 20 bloques. D2 no se ejecutó para $k=10$ (tardaría más de una hora); D2 sí valida D1 para todo $k\le9$.
   - $k=5,6,7$: D1 = D3 en $Y=10^7,10^8,10^9$, y D1 = D2 en esas mismas $Y$.
3. S1 y S2 dan los mismos centros, los mismos $F_k$ (lista idéntica) y la misma huella, que incluye para cada centro la posición del primer testigo a cada lado:

| $k$ | centros | $\#F_k$ | huella | S1 (s CPU) | S2 (s CPU) |
|---|---|---|---|---|---|
| 5 | 1 712 985 | 47 | `8de53fb282781494` | 1,37 | 8,08 |
| 6 | 6 419 526 | 54 | `13763036f8d6a0a2` | 5,88 | 33,38 |
| 7 | 17 571 928 | 63 | `d96d5a5b77fe6f9c` | 17,15 | 96,26 |
| 8 | 38 127 815 | 61 | `0cdc576a4ac82989` | 38,16 | 211,57 |
| 9 | 64 161 068 | 75 | `42c1df2b276739c7` | 71,11 | 378,93 |
| 10 | 82 832 518 | 71 | `6e55fe4270da1cb3` | 97,49 | 461,51 |

4. El número de centros coincide con un recuento independiente en Python (`count_centres.py`) para cada $k$, y con los de Leyva en $10^{24}$ para $k=5,6,7$ (519 993; 1 483 419; 3 032 936) y en $10^{14}$ para $k=7$ (32 420).
5. Todo centro de una ventana mala está en $F_k$, y $\max F_k+P_k-1\le Y$ para una $Y$ con la parte densa hecha por dos programas (`fail_check.py`): $k=5$: $\max F_k=935\,550$, $Y=10^7$; $k=6$: $\max F_k=7\,687\,680$, $Y=10^8$; $k=7$: $\max F_k=603\,933\,330$, $Y=10^9$; $k=8$: $\max F_k=3\,685\,882\,200$, $Y=10^{10}$; $k=9$: $\max F_k=34\,133\,209\,110$, $Y=5\cdot10^{10}$; $k=10$: $\max F_k=1\,261\,590\,179\,850$, $Y=2\cdot10^{12}$.
6. V comprueba con la definición literal ($\omega$ por división) que los bloques de $k=2,3,4,5$ hasta $6000$, $10^4$, $6\cdot10^4$ y $3\cdot10^5$ coinciden con D1; comprueba por división que los dos extremos de **todos** los bloques de $k=8,9,10$ tienen $\omega\ge k+1$ y que el primer bloque es $[1,P_{k+1}-P_k]$; y encuentra testigos a ambos lados, con código propio, para 3000 centros aleatorios en $[10^{15},10^{30}]$ por cada $k=5,\dots,10$.
7. Los centros en ventanas malas (36, 39, 45) y el último de ellos (207 900, 2 432 430, 39 309 270) coinciden con los JSON de Leyva para $k=5,6,7$.

Límite del método, comprobado: para $k=4$ (solo 7 candidatos por lado) la búsqueda con $B=2000$ deja centros sin testigo por un lado hasta $4\cdot10^{29}$; por eso **no** afirmo nada nuevo para $k\le4$.

## 6. Observaciones (c)

El último centro malo es $t\,P_k$ con $t=90,81,77,88,91,87$ para $k=5,\dots,10$, y el mayor centro sin testigos es $\max F_k=t'P_k$ con $t'=405,256,1183,380,153,195$. Entre $\max F_k$ y $10^{30}$ todos los centros tienen testigos a distancia $\le P_k/2$ con solo dividir por primos $\le2000$. Esto no prueba nada para $n>10^{30}$.

## 7. Qué queda abierto

La pregunta para cada $k\ge2$. Un centro malo más allá de $10^{30}$ no contradiría nada de lo anterior. La parte dispersa crece solo como $(\log X)^k$ y la de $k=10$ hasta $10^{30}$ tardó 97,49 s de CPU (S1) y 461,51 s (S2), así que ampliar $X$ es barato, pero ningún cálculo finito decide «para todo $n$ suficientemente grande».

## 8. Reproducir

```
cc -O3 -march=native -o dfs_omega dfs_omega.c      # igual para sieve_omega, kern_omega, centres, centres2
./dfs_omega 8 100000000000;  ./kern_omega 8 100000000000;  ./sieve_omega 8 10000000000
./dfs_omega 9 1000000000000; ./kern_omega 9 1000000000000; ./sieve_omega 9 50000000000
./dfs_omega 10 2000000000000; ./kern_omega 10 2000000000000
./centres  10 1 1000000000000000000006469693230 2000   # y centres2; Rhi = 10^30 + P_k para cada k
python3 -I fail_check.py 10 dfs_k10_Y2000000000000.txt S1_k10_1e30.txt
python3 -I verify891.py dfs_k%d_Y1000000.txt dfs_k8_Y100000000000.txt dfs_k9_Y1000000000000.txt dfs_k10_Y2000000000000.txt
```

`codigo/reproducir.sh` contiene todas las órdenes. Las salidas completas están en `datos/`. Todo se ejecutó en un solo hilo; los tiempos de CPU están en `datos/tiempos.txt`.
