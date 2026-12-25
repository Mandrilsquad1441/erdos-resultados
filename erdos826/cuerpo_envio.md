# Erdős #826: lista completa de los $n\le10^{12}$ con $\tau(n+k)\le3k$ para todo $k\ge1$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos826 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (censo finito exacto). **No** decide la pregunta. Amplía de $10^{11}$ a $10^{12}$ el censo con constante $3$ publicado por backlands420 (GitHub, 24-12-2026). De paso confirma, con un programa propio, el censo con constante $2$ hasta $10^{12}$, que ya era público.

## 1. Enunciado y notación

Erdős (con Straus) pregunta si hay infinitos $n$ tales que $\tau(n+k)\ll k$ para todo $k\ge1$, con una constante absoluta. Para $C>0$ escribo
$$A_C=\{n\ge1:\ \tau(n+k)\le Ck\ \text{para todo }k\ge1\},\qquad N_C(X)=\#\bigl(A_C\cap[1,X]\bigr),$$
y $D(M)=\max_{m\le M}\tau(m)$. La pregunta es si $A_C$ es infinito para algún $C$. Como $\tau(n+1)\ge2$, $A_C=\varnothing$ si $C<2$ (informe del sitio), y $A_2\subseteq A_3$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envíos `guamma` y `qyr765` de este sitio** (backlands420, 24-12-2026, PARTIAL; revisados después de escribir esto): son los dos censos de backlands420 citados abajo (constante $2$ hasta $10^{12}$ y constante $3$ hasta $10^{11}$). **Envío `u5md8s`** (Aleznox, VERIFIED): constante $2$ hasta $10^{11}$, los mismos diez números. Mis valores coinciden con todos ellos; lo nuevo de este envío es la constante $3$ por encima de $10^{11}$.
- **Envío `h2bhyp` de este sitio** (Javi Lopez, 25-12-2026, PARTIAL; revisado después de escribir esto): resultados de criba sobre cuántos $n$ cumplen $\tau(n+h)\le C|h|^{e\log2}\cdots$ para todo $h$. Es teórico y no da listas finitas, así que no se solapa con la lista exacta de este envío.
- **Informe del sitio** (/report/826, 28-07-2026): $A_2\cap[1,10^9]=\{1,2,4,6,12,36,60,72,420,4062240\}$, un criterio de corte para «todo $k$» y la obstrucción de los pares de primos $(q,2q-1)$.
- **backlands420/erdos-826-sharp-census-1e12** (GitHub, 24-12-2026): $A_2\cap[1,10^{12}]$ son los mismos diez números, con tablas de supervivientes por cuartos. **Ya público.**
- **backlands420/erdos-826-constant-3-census** (GitHub, 24-12-2026): $N_3(10^j)=7,19,35,54,88,155,274,484,849,1526,2917$ para $j=1,\dots,11$, la lista de los 2917 elementos de $A_3\cap[1,10^{11}]$ y la tabla de supervivientes hasta $j=20$. **Ya público.**
- davidbp87-droid/erdos-826-sharp-constant-census ($A_2$ hasta $10^{10}$) y Javilop/erdos-826-divisor-envelopes (resultados analíticos parciales). Contexto (b), según los informes del sitio para #826 y #891: Lau (arXiv:2604.15042) prueba que hay infinitos $n$ con $\Omega(n+j)\le C\log j$ para todo $j\ge2$, con una $C$ grande; eso da $\tau(n+j)\le j^{C\log2}$, no una cota lineal.
- **No encontré** $N_3(X)$ para ningún $X>10^{11}$ ni ningún elemento de $A_3$ mayor que $10^{11}$. Busqué en los envíos de este sitio y de MathMining para #826 (ninguno), en plasma-ai/erdos (estado: #826 abierto, sin reclamaciones; su página wiki E0826 no tiene cálculos), en GitHub (repositorios «erdos 826», «erdos-826», «erdos826»: además de los cuatro citados solo hay una plantilla vacía de vibemathing, de 06-09-2026; volví a mirar los commits de los tres repositorios anteriores el 24-12-2026 por la tarde: ninguno pasa de $10^{11}$ con constante 3) y en OEIS (sin resultados para $7,19,35,54,88,155,274,484$, para $849,1526,2917$, para los nuevos $849,1526,2917,5706$ y $2917,3801,4663,5223,5706$, para la lista de $A_2$, ni para tres ventanas de la lista de $A_3$: $1,2,3,4,6,8,10,12,16,18,24,30$, $36,42,\dots,162$ y $156,162,\dots,456$).

## 3. Resultados

### Resultado 1 (d): $N_3(X)$ hasta $10^{12}$

| $X$ | $N_3(X)$ |
|---|---|
| $10^{1}$ | 7 |
| $10^{2}$ | 19 |
| $10^{3}$ | 35 |
| $10^{4}$ | 54 |
| $10^{5}$ | 88 |
| $10^{6}$ | 155 |
| $10^{7}$ | 274 |
| $10^{8}$ | 484 |
| $10^{9}$ | 849 |
| $10^{10}$ | 1 526 |
| $10^{11}$ | 2 917 |
| $2{,}5\cdot10^{11}$* | 3 801 |
| $5\cdot10^{11}$* | 4 663 |
| $7{,}5\cdot10^{11}$* | 5 223 |
| $10^{12}$* | 5 706 |

Los valores hasta $10^{11}$ coinciden con los de backlands420. Lo nuevo es todo lo que está por encima de $10^{11}$ (marcado *).

### Resultado 2 (d): la lista completa

$A_3\cap[1,10^{12}]$ tiene **5 706** elementos; la lista está en `datos/A3_hasta_1e12.txt` (un número por línea, en orden creciente; SHA-256 del fichero `620099eb606e147f696a771a9744b98c4afb373fe63ed1c9645b60af3810bc43`). De ellos, 2 789 están en $(10^{11},10^{12}]$; el mayor es $999\,502\,756\,560$. Los diez mayores son:

```
992554355520 993589637040 994623808752 995253168000 996357675852 997642467360 998119639440 998129870640 999432662256 999502756560
```

### Resultado 3 (d): supervivientes por $j$

Número de $n$ de cada tramo con $\tau(n+k)\le3k$ para $k=1,\dots,j$. La primera columna coincide con la tabla de backlands420 para todo $j\le20$; el resto es nuevo.

| $j$ | $[1,10^{11}]$ | $(10^{11},2{,}5\cdot10^{11}]$ | $(2{,}5,5]\cdot10^{11}$ | $(5,7{,}5]\cdot10^{11}$ | $(7{,}5,10]\cdot10^{11}$ | total $\le10^{12}$ |
|---|---|---|---|---|---|---|
| 2 | 175 020 068 | 230 555 426 | 361 736 643 | 347 640 458 | 338 958 875 | 1 453 911 470 |
| 3 | 47 311 865 | 59 110 971 | 90 558 043 | 85 667 398 | 82 704 314 | 365 352 591 |
| 4 | 10 845 368 | 12 775 148 | 19 081 010 | 17 744 143 | 16 948 232 | 77 393 901 |
| 5 | 5 825 936 | 6 532 508 | 9 558 308 | 8 765 291 | 8 298 173 | 38 980 216 |
| 6 | 890 236 | 929 153 | 1 319 964 | 1 189 935 | 1 110 252 | 5 439 540 |
| 8 | 381 650 | 367 773 | 504 979 | 446 554 | 410 547 | 2 111 503 |
| 10 | 132 214 | 113 387 | 149 274 | 128 376 | 116 105 | 639 356 |
| 12 | 57 943 | 46 170 | 59 414 | 49 665 | 44 510 | 257 702 |
| 15 | 36 871 | 27 044 | 33 757 | 27 701 | 24 636 | 150 009 |
| 20 | 15 391 | 9 500 | 11 391 | 9 081 | 7 895 | 53 258 |
| 25 | 9 443 | 5 226 | 6 067 | 4 692 | 4 120 | 29 548 |
| 30 | 6 366 | 3 097 | 3 539 | 2 594 | 2 258 | 17 854 |
| 35 | 6 026 | 2 851 | 3 209 | 2 348 | 1 999 | 16 433 |
| 40 | 4 951 | 2 178 | 2 354 | 1 679 | 1 421 | 12 583 |

La tabla completa ($j=1,\dots,40$, también para $C=2$) está en `datos/tabla_j.txt`.

### Resultado 4 (d, ya público): constante 2

$A_2\cap[1,10^{12}]=\{1,2,4,6,12,36,60,72,420,4062240\}$, y las tablas de supervivientes por cuartos coinciden con las de backlands420 para todo $j$ (comprobación 2). Lo incluyo solo como control.

## 4. Lemas y pruebas (a)

**Lema 1 (corte).** Sea $C\in\{2,3\}$, $N\ge1$ y $K=\lceil D(2N)/C\rceil$. Si $1\le n\le N$ y $\tau(n+k)\le Ck$ para $1\le k<K$, entonces $n\in A_C$.
*Prueba.* Si $K\le k\le n$, $n+k\le2N$ y $\tau(n+k)\le D(2N)\le Ck$. Si $k>n$, entonces $k\ge2$, $n+k<2k$ y, como $\tau(m)\le2\sqrt m$ (los divisores van por parejas $d\leftrightarrow m/d$), $\tau(n+k)<2\sqrt{2k}\le Ck$, porque $8\le C^2k$. $\square$

Con $N=10^{12}$: $D(2\cdot10^{12}+4096)=7680$, alcanzado en $1\,927\,522\,396\,800$ (el siguiente número muy compuesto, $2\,248\,776\,129\,600$, ya pasa de $2\cdot10^{12}$; OEIS A002182 y A002183, y una búsqueda propia sobre exponentes no crecientes). Basta, pues, mirar $k\le2560$ para $C=3$ y $k\le3840$ para $C=2$. El programa A mira $k\le4096$.

**Lema 2 (familias).** Si $n\ge100$, entonces $\tau(n+1)\le3$ y $\tau(n+2)\le6$ si y solo si se da uno de estos casos: (F1) $n+1$ primo y $n+2=2q$; (F2) $n+1$ primo y $n+2=4q$; (F3) $n+1$ primo y $n+2=2q^2$; con $q$ primo impar; o (F4) $n+1=p^2$ con $p$ primo y $\tau(n+2)\le6$.
*Prueba.* $\tau(n+1)\le3$ con $n+1>3$ obliga a $n+1=p$ o $p^2$. Si $n+1=p$ es primo, $n+2=2^a m$ con $m$ impar y $(a+1)\tau(m)\le6$: $a=1$ da $m\in\{1,q,q^2\}$, $a=2$ da $m\in\{1,q\}$ y $a\in\{3,4,5\}$ da $m=1$. Para $n\ge100$ solo quedan $2q$, $4q$ y $2q^2$. $\square$

## 5. Método y comprobaciones

- **A** `tau_census.c` (C, un hilo): criba segmentada de $\tau(m)$ con ventanas de $2^{21}$ y solapamiento de 4096. Las potencias bajas de 2, 3, 5 y 7 vienen de un patrón precalculado de periodo $2^5\cdot3^3\cdot5^2\cdot7^2$; el resto de potencias $p^e$ se recorre con punteros que pasan de una ventana a la siguiente, y el único primo mayor que $\sqrt m$ se detecta con una suma de logaritmos en punto fijo. Para cada $n$ con $\tau(n+1)\le3$ comprueba $\tau(n+k)\le3k$ y $\le2k$ para $k\le4096$. Tardó 6 662 s de CPU en total, en cinco tramos.
- **B** `fam_census.c` (C, escrito aparte, sin criba de $\tau$): genera los candidatos del lema 2 con cribas de Eratóstenes de impares y calcula cada $\tau(n+k)$ por división hasta la raíz cúbica; el cofactor que queda es $1$, $q$, $q^2$ o $qr$, y se distingue con una raíz cuadrada exacta y un Miller–Rabin con las bases $2,3,\dots,37$, determinista para todos los números $<3\cdot10^{23}$ (aquí todos son $<2\cdot10^{12}$). Prueba $k=1,\dots,2560$. Con `-list` certifica una lista dada.
- **C** `check3.py` (Python, solo biblioteca estándar): para cada $n$ dado factoriza la ventana $n+1,\dots,n+2560$ con una criba pequeña por todos los primos $\le\sqrt{n+2560}$ y comprueba $\tau(n+k)\le3k$.

Comprobaciones:
1. A coincide con backlands420 hasta $10^{11}$: la misma lista de 2917 elementos de $A_3$, los mismos $N_3(10^j)$ y la misma tabla de supervivientes para $j=2,\dots,20$.
2. Para $C=2$, A da los diez números conocidos y la misma tabla que backlands420 en cada cuarto de $[1,10^{12}]$, para $j=2,\dots,40$.
3. B coincide con A (misma lista de $A_3$ y mismos supervivientes para $j=2,\dots,40$) en $[1,10^{10}]$, en cinco ventanas fijas de $10^9$ y en ocho ventanas de $10^9$ elegidas al azar (semilla 826) dentro de $(10^{11},10^{12}]$:
   - $[1,10^{10}]$: 1526 elementos de $A_3$; tras $k\le2$ quedan 21 474 863 y tras $k\le40$, 2 104 (A 62 s, B 288 s de CPU).
   - $(10^{11},\,10^{11}+10^9]$: 5 elementos de $A_3$; tras $k\le2$ quedan 1 602 199 y tras $k\le40$, 19 (A 7 s, B 32 s de CPU).
   - $(2{,}5\cdot10^{11},\,+10^9]$: 4 elementos de $A_3$; tras $k\le2$ quedan 1 490 475 y tras $k\le40$, 18 (A 7 s, B 32 s de CPU).
   - $(5\cdot10^{11},\,+10^9]$: 3 elementos de $A_3$; tras $k\le2$ quedan 1 413 866 y tras $k\le40$, 8 (A 7 s, B 32 s de CPU).
   - $(7{,}5\cdot10^{11},\,+10^9]$: 3 elementos de $A_3$; tras $k\le2$ quedan 1 369 464 y tras $k\le40$, 6 (A 7 s, B 34 s de CPU).
   - $(10^{12}-10^9,\,10^{12}]$: 2 elementos de $A_3$; tras $k\le2$ quedan 1 343 797 y tras $k\le40$, 3 (A 7 s, B 32 s de CPU).
   - $(244\,000\,000\,000,\,+10^9]$: 10 elementos; 1 492 410 tras $k\le2$ y 15 tras $k\le40$.
   - $(293\,000\,000\,000,\,+10^9]$: 6 elementos; 1 473 009 tras $k\le2$ y 13 tras $k\le40$.
   - $(356\,000\,000\,000,\,+10^9]$: 2 elementos; 1 451 161 tras $k\le2$ y 8 tras $k\le40$.
   - $(463\,000\,000\,000,\,+10^9]$: 1 elemento; 1 420 239 tras $k\le2$ y 5 tras $k\le40$.
   - $(589\,000\,000\,000,\,+10^9]$: 0 elementos; 1 395 116 tras $k\le2$ y 4 tras $k\le40$.
   - $(666\,000\,000\,000,\,+10^9]$: 0 elementos; 1 383 335 tras $k\le2$ y 2 tras $k\le40$.
   - $(753\,000\,000\,000,\,+10^9]$: 4 elementos; 1 371 090 tras $k\le2$ y 9 tras $k\le40$.
   - $(904\,000\,000\,000,\,+10^9]$: 2 elementos; 1 350 839 tras $k\le2$ y 6 tras $k\le40$.
4. B certifica, uno por uno, los 5 706 elementos de la lista ($\tau(n+k)\le3k$ para todo $k\le2560$; por el lema 1, para todo $k$). C hace lo mismo, por su cuenta, con todos ellos. Además, aplicado a todos los $n\le3000$, C acepta exactamente 41, que son los 41 elementos de la lista que no pasan de 3000; así C también comprueba que no falta ninguno en ese tramo.
5. El mayor $\tau$ que ve A en cada tramo es el del mayor número muy compuesto del tramo (A002182/A002183): $4\,032=\tau(97\,772\,875\,200)$ en $[1,100\,000\,000\,000]$; $4\,800=\tau(240\,940\,299\,600)$ en $[100\,000\,000\,001,250\,000\,000\,000]$; $5\,760=\tau(481\,880\,599\,200)$ en $[250\,000\,000\,001,500\,000\,000\,000]$; $6\,144=\tau(642\,507\,465\,600)$ en $[500\,000\,000\,001,750\,000\,000\,000]$; $6\,720=\tau(963\,761\,198\,400)$ en $[750\,000\,000\,001,1\,000\,000\,000\,000]$.
6. La primera columna de A ($j=1$) cuenta los $n\le10^{12}$ con $\tau(n+1)\le C$, es decir, con $n+1$ primo (y, si $C=3$, también con $n+1$ cuadrado de un primo). Da $37\,607\,912\,018=\pi(10^{12})$ para $C=2$ y $37\,607\,990\,516=\pi(10^{12})+\pi(10^6)$ para $C=3$, los valores conocidos (OEIS A006880; $\pi(10^6)=78\,498$). En el primer tramo da $\pi(10^{11})=4\,118\,054\,813$.

Los tramos $(10^{11},10^{12}]$ fuera de las ventanas solo los ha recorrido A. La comprobación 4 garantiza que todo número de la lista es correcto; que no falte ninguno descansa en A, contrastado con backlands420 hasta $10^{11}$, con B en las ventanas y, en todo $[1,10^{12}]$, con las tablas de $C=2$ de backlands420 (que ponen a prueba la misma criba de $\tau$).

## 6. Observaciones

(d) De los 5 687 elementos $n\ge100$ de la lista, 5 243 son de la familia F1 ($n+1$ y $(n+2)/2$ primos), 421 de F2, 10 de F3 y 13 de F4 (lema 2); los 19 restantes son $<100$. El cociente $N_3(10^{j+1})/N_3(10^j)$ vale 1,75; 1,80; 1,91 y 1,96 para $j=8,\dots,11$.

(c) Los cocientes suben un poco de década en década, pero cuatro décadas no bastan para extrapolar, y nada de esto prueba que $A_3$ sea infinito.

## 7. Qué queda abierto

Si $A_C$ es infinito para algún $C$. Con A, cada década más cuesta unas diez veces más tiempo.

## 8. Reproducir

```
cc -O3 -march=native -o tau_census tau_census.c -lm
cc -O3 -march=native -o fam_census fam_census.c -lm
./tau_census 1 100000000000 > A_1.txt                 # y los tramos (1e11,2.5e11], (2.5e11,5e11], (5e11,7.5e11], (7.5e11,1e12]
./fam_census 1 10000000000 > B_1_1e10.txt; ./tau_census 1 10000000000 > A_1_1e10.txt
python3 -I cmp826.py A_1_1e10.txt B_1_1e10.txt
python3 -I juntar.py . A_*.txt                         # N_3, tabla j, lista y SHA-256
python3 -I cmp_backlands.py c3_survivors_1e11.txt bl3_census_by_k.tsv bl2_census_by_k.tsv A_*.txt
./fam_census -list < A3_hasta_1e12.txt | tail -1
python3 -I check3.py A3_hasta_1e12.txt
```

`codigo/reproducir.sh` contiene todas las órdenes; las salidas están en `datos/`.
