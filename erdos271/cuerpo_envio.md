# Erdős #271: la sucesión de Stanley $S(0,4)$ certificada hasta $a_{3\,500\,000}$, con una ráfaga y un salto récord nuevos

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos271 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (cálculo exacto finito, con certificado). **No** demuestra ni refuta ninguna ley de crecimiento. Amplía de 2 068 909 a 3 500 001 términos el prefijo público más largo de $S(0,4)$ que encontré, y llega a la siguiente ráfaga completa y al siguiente salto récord, que ningún dato público alcanzaba.

## 1. Enunciado y notación

$A(n)=S(0,n)$: $a_0=0$, $a_1=n$, y $a_{k+1}$ es el menor entero $>a_k$ tal que $\{a_0,\dots,a_{k+1}\}$ no contiene ninguna progresión aritmética de tres términos (la lectura creciente de Odlyzko y Stanley, la que usan todas las fuentes). Erdős pregunta si los $a_k$ se pueden determinar explícitamente y cómo crecen. Odlyzko y Stanley conjeturaron que, salvo para $n=3^m$ y $n=2\cdot3^m$, $a_k\asymp k^2/\log k$. Aquí $n=4$ (OEIS A005487), el caso «irregular» de referencia.

Indexo desde 0 ($a_0=0$, $a_1=4$), como el informe del sitio, y pongo $q_j=a_j\log j/j^2$. Sothanaphan y segno-seerinx numeran desde 1. Cuando comparo con ellos uso su índice $n=j+1$ y su
$$y(n)=\log a_{n-1}-2\log n+\log\log n,$$
de modo que $y$ acotado equivale a $a=\Theta(n^2/\log n)$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Envíos `dqkrq4` (thealex9817) y `dt5vlz` (D. Balsa) de este sitio** (24-12-2026, VERIFIED el 25-12-2026; revisados después de escribir esto): $a_0,\dots,a_{200000}$ de $S(0,4)$, con $a_{200000}=1\,333\,042\,839$. Coinciden con mis términos; lo nuevo de este envío empieza por encima de los $2\,068\,909$ términos de Kok.
- **OEIS A005487**: b-file $a_0,\dots,a_{10000}$.
- **Sothanaphan**, arXiv:2512.11983 (12-12-2025): 20 000 términos. Conjetura que $\Theta(k^2/\log k)$ vale como cota superior pero falla por abajo: los valles bajarían como $\Omega(k^{2-\delta})$ con $\delta\approx0{,}1$, y los picos encajarían con $k^2/\log k$.
- **Informe del sitio** (/report/271, 28-07-2026): $a_0,\dots,a_{20000}$ certificados en los dos sentidos, con SHA-256 `845d8b86…7923`.
- **segno-seerinx/stanley-phases** (GitHub, 08-12-2026): los 483 416 términos $\le8\cdot10^9$ de $S(0,4)$, y $S(0,5)$, $S(0,7)$, $S(0,8)$ hasta unos $6\cdot10^5$. Define las «ráfagas» que uso abajo, lista las de $S(0,4)$ entre $n=8\,658$ y $n=463\,854$, y da las pendientes de los valles y un periodo logarítmico $\approx0{,}493$.
- **D. Kok**, Zenodo 10.5281/zenodo.25113951 (13-12-2026): paquete de reproducibilidad de un manuscrito sobre la «estructura causal» y los «intervalos prohibidos gigantes» de $S(0,4)$. Trae los 2 068 909 primeros términos (hasta $a_{2\,068\,908}$), cuatro predicciones prospectivas acertadas de intervalos gigantes y un «teorema de salto forzado». Solo leí la descripción del registro y la lista de ficheros del paquete. No lo descargué, así que no comparé sus datos con los míos. No encontré el manuscrito publicado aparte.
- **davidbp87-droid/erdos-271-stanley-s04-a200000** (GitHub, 24-12-2026): $a_0,\dots,a_{200000}$, certificados en los dos sentidos.
- Foro de erdosproblems.com, según la copia de `przchojecki/agentic-erdos` (`notes/ep271.md`): un cálculo con $k\le2000$ y la cota $a_k\le(k-1)(k+2)/2+n$. Lindhurst (1990) calculó $S(0,4)$, con un alcance que nadie cita.
- Busqué también en los envíos de este sitio (sobre #271 solo está el informe), en MathMining (ninguna fila sobre #271), en plasma-ai/erdos (abierto, solo la reclamación de Rolnick), en los issues de teorth/erdosproblems, en GitHub (repositorios y código: «erdos 271», «Stanley sequence», A005487 y tres valores nuevos de abajo, sin resultados), en DataCite/Zenodo y en arXiv.
- **No encontré ningún cálculo de $S(0,4)$ con más de 2 068 909 términos.**

Marcas: **\*** = valor con $j>2\,068\,908$, fuera de todo dato público que encontré. **†** = calculado por mí sobre términos que ya eran públicos (los de Kok), sin encontrar el valor publicado. Sin marca = ya publicado, o comprobación.

**Lo nuevo es** el prefijo exacto y certificado $a_0,\dots,a_{3\,500\,000}$ de $S(0,4)$ (resultado 1), más allá de los $2\,068\,909$ términos de Kok, y lo que solo se ve con él: el siguiente salto gigante (resultado 2), la siguiente ráfaga completa y el salto récord en $j=3\,374\,478$ (resultado 3), y los valores marcados con * en las tablas de extremos de $q_j$ (resultado 4). Los valores con † los calculé sobre términos que ya eran públicos sin encontrarlos publicados. **Ya era público**, y aquí solo lo reproduzco o lo uso: los primeros $2\,068\,909$ términos (Kok; antes OEIS, Sothanaphan, el informe del sitio, segno-seerinx y Balsa con prefijos más cortos; también el primer millón de términos de DerFredy, envío bsmpgk del 25-12), la definición de las ráfagas y las ráfagas hasta $n=463\,854$ (segno-seerinx), y las conjeturas y rectas de Sothanaphan.

## 3. Resultados

### Resultado 1 (d): el prefijo exacto $a_0,\dots,a_{3\,500\,000}$

$$a_{3\,500\,000}=339\,881\,114\,869\ ^{*}$$

`datos/s4_3500000.bin` tiene los 3 500 001 términos, cada uno como entero sin signo de 8 bytes en little-endian. `datos/a_cada_1000.txt` da los $a_j$ con $1000\mid j$.

| prefijo | SHA-256 | comparación |
|---|---|---|
| $a_0..a_{20000}$ | `845d8b86…7923` | igual al del informe del sitio |
| $a_0..a_{200000}$ | `febfa03a…d4ff` | igual al de davidbp87 |
| $a_0..a_{483415}$ | `96cad12a…d48d` | los términos $\le8\cdot10^9$ (alcance de segno) |
| $a_0..a_{2068908}$ | `64beed5d…3308` | alcance de Kok (no comparado) |
| $a_0..a_{3500000}$ | `8daed17df79fedd9ccac12ad6d821fcd46174fcf38f6c7a554c07e6c0fccadb7` | nuevo |

| $j$ | $a_j$ | $q_j$ |
|---|---|---|
| 1 000 000 † | 23 403 319 699 | 0,323329 |
| 2 000 000 † | 71 704 689 340 | 0,260085 |
| 2 068 908 † | 115 576 007 053 | 0,392668 |
| 2 500 000 * | 145 682 077 672 | 0,343386 |
| 2 750 000 * | 154 258 857 724 | 0,302441 |
| 3 000 000 * | 166 381 485 853 | 0,275715 |
| 3 250 000 * | 181 310 300 649 | 0,257382 |
| 3 500 000 * | 339 881 114 869 | 0,418075 |

Conteo $N(x)=\#\{j:a_j\le x\}$: $N(10^{10})=678\,099$ †, $N(10^{11})=2\,068\,904$ †, $N(2\cdot10^{11})=3\,371\,617$ *, $N(3\cdot10^{11})=3\,374\,483$ *.

### Resultado 2 (d): el siguiente salto gigante

El mayor salto $a_{j+1}-a_j$ de cada ráfaga, desde la de $n=173\,306$, está en $j=177\,157$, $290\,156$, $474\,996$, $776\,226$, $1\,268\,184$, $2\,068\,907$ y, **nuevo**, $j=3\,374\,478$ *. Cada uno es además el mayor salto hasta ese punto. El nuevo es
$$a_{3\,374\,479}-a_{3\,374\,478}=292\,017\,269\,355-256\,703\,292\,539=35\,313\,976\,816\ ^{*},$$
un 13,76 % del valor. Medido como salto$/(2a_j/j)$, es el mayor de los datos con $j\ge1002$: 232 109, frente a 110 747 en $j=2\,068\,907$. En cociente $a_{j+1}/a_j$ el mayor sigue siendo 1,1434, en $j=474\,996$. Los cocientes entre los índices de la lista son $1{,}6378$, $1{,}6370$, $1{,}6342$, $1{,}6338$, $1{,}6314$ y $1{,}6310$ *, y bajan despacio y sin saltos. Kok estudia estos «intervalos gigantes» con datos hasta $j=2\,068\,908$, así que el de $3\,374\,478$ queda fuera de su alcance.

### Resultado 3 (d): las ráfagas hasta $n=3{,}4\cdot10^6$

Uso la definición de segno-seerinx (`envelope2.py`, reescrito en `bursts.py`). Un salto grande es $a_n-a_{n-1}>8\cdot(2a_{n-1}/n)$. Los saltos grandes a menos de $0{,}01n$ se agrupan, se descartan los grupos de menos de 3 saltos y se funden los grupos que empiezan a menos de un factor 1,3. El **valle** es $y$ al empezar la ráfaga y el **pico**, $y$ justo después de su último salto grande. Estas son las últimas filas (todas en `datos/bursttab.txt`):

| valle $n$ | $y$ | pico $n$ | $y$ | $n_{\rm pico}/n_{\rm valle}$ | $a_{\rm pico}/a_{\rm valle}$ |
|---|---|---|---|---|---|
| 173 306 | −1,2654 | 178 126 | −0,7703 | 1,028 | 1,729 |
| 284 092 | −1,2851 | 291 789 | −0,7827 | 1,027 | 1,740 |
| 463 854 | −1,3061 | 477 818 | −0,7991 | 1,030 | 1,758 |
| 764 298 † | −1,3234 | 782 482 † | −0,8104 | 1,024 | 1,748 |
| 1 245 326 † | −1,3396 | 1 275 674 † | −0,8243 | 1,024 | 1,754 |
| 2 028 578 † | −1,3527 | **2 087 691** * | −0,8340 | 1,029 | 1,776 |
| **3 239 862** * | −1,3552 | **3 401 184** * | −0,8443 | 1,050 | 1,831 |

1. Entre $n=8\,658$ y $463\,854$ la lista coincide **exactamente** con la de segno-seerinx (9 ráfagas). También coinciden sus valores de $y$ y sus pendientes, con diferencias de a lo sumo 0,002.
2. **Nueva ráfaga** *: empieza en $n=3\,239\,862$, acaba en $3\,401\,184$ y contiene el salto del resultado 2. Es más larga que las anteriores (5 % del índice, frente a 2–4 %) y crece más (factor 1,83, el mayor hasta ahora).
3. **Los picos bajan estrictamente desde $n=5\,472$**, con 13 bajadas seguidas, hasta $-0{,}8443$ *.
4. Los valles de segno bajan desde $n=1\,965$ (15 bajadas), pero la última es mínima ($-1{,}3527\to-1{,}3552$), porque la nueva ráfaga empieza antes. Los **mínimos locales** de $y$ entre picos consecutivos (`datos/minimos_locales.txt`) bajan en los 15 pasos desde $n=1\,772$: $\dots,-1{,}3397$ ($n=1\,247\,128$ †), $-1{,}3532$ ($2\,036\,483$ †), $-1{,}3662$ ($3\,323\,420$ *). Las pendientes $\Delta y/\Delta\log n$ están entre $-0{,}065$ y $-0{,}121$ hasta $n=4\cdot10^4$, y valen $-0{,}032$, $-0{,}028$ y $-0{,}027$ * en los tres últimos pasos.
5. La prueba de autosemejanza de segno (`selfsim.py`, reescrita en `selfsim4.py`) da un periodo óptimo en $\log n$ de $0{,}494$ con $n\le483\,416$, $0{,}490$ con $n\le2\,068\,909$ y $0{,}490$ (cociente 1,632) con $n\le3\,500\,001$ *. El error cuadrático medio queda entre 0,012 y 0,015. Un periodo antes, $y$ está de media $0{,}012$ * más alto.

### Resultado 4 (d): extremos de $q_j$ y las rectas de Sothanaphan

- Mínimos de $q_j$ en los bloques diádicos $[2^m,2^{m+1})$: hasta $m=17$ coinciden con los de davidbp87. Luego vienen 0,270542 † ($m=18$), 0,266144 † ($m=19$), 0,258408 † ($m=20$, $j=2\,036\,482$) y **0,255075** * ($m=21$, bloque cortado en $3\,500\,000$; $j=3\,323\,419$, $a_j=187\,615\,686\,446$). Este último es el mínimo de $q_j$ en todo $20\,001\le j\le3\,500\,000$.
- Para $j>200\,000$, $q_j\le0{,}458097$ (en $j=292\,701$). Para $j>2\,068\,908$, $q_j\le0{,}434380$ * (en $j=2\,083\,820$).
- En las coordenadas de Sothanaphan ($k=j+1$, $f=\log a_{k-1}-2\log k+\log\log k$), para $k\ge20\,001$: $f\le-0{,}6857$, bajo su recta superior $-0{,}64$, y $f-(-0{,}1\log k-0{,}14)\ge0{,}0095$, sobre su recta inferior. En $k=3\,323\,420$ *, $f=-1{,}3662$, y la recta inferior vale $-1{,}6417$.

## 4. El lema del certificado (a)

**Lema.** Sean $0=t_0<t_1=n<t_2<\dots<t_K$ enteros con:
1. ningún $t_m$ es de la forma $2t_j-t_i$ con $i<j$;
2. todo entero $c$ con $n<c\le t_K$ que no es un $t_m$ es de la forma $2t_j-t_i$ con $i<j$.

Entonces $t_k=a_k$ para todo $k\le K$, donde $a_k$ son los términos de $S(0,n)$.

*Prueba.* Sea $G$ el conjunto de términos de $S(0,n)$ y $T=\{t_0,\dots,t_K\}$. Probamos por inducción en $c\in[0,t_K]$ que $c\in T\iff c\in G$. Para $c\le n$ es cierto, porque los dos conjuntos contienen $0$ y $n$ y nada entre medias. Sea $c>n$ y supongamos que $T\cap[0,c)=G\cap[0,c)$. Como $c$ es mayor que todos los términos anteriores, añadirlo solo puede crear progresiones $x<y<c$ con $c=2y-x$. Por tanto $c\in G$ si y solo si $c$ no es $2y-x$ con $x<y$ en $G\cap[0,c)=T\cap[0,c)$. Si $c=2y-x$ con $x<y$, entonces $y<c$. Así que esto equivale a que $c$ no sea $2t_j-t_i$ con $i<j$, lo cual, por 1 y 2, equivale a $c\in T$. Luego $T=G\cap[0,t_K]$, y como $T$ tiene $K+1$ elementos, $t_k=a_k$. $\square$

Las condiciones 1 y 2 hablan de un entero $c$ cada vez, y si $c\le t_M$ solo intervienen pares con $y<c\le t_M$. Por eso se pueden comprobar por tramos de $c$ (un tramo sobre un prefijo y otro sobre el fichero entero), y el certificado no depende del generador.

## 5. Método y comprobaciones

- **Generador** (`gen.c`): marcado hacia delante por ventanas de $2^{24}$ enteros. Cada término $y$ guarda un puntero a su menor $x$ pendiente, y los extremos $2y-x$ se marcan ventana a ventana; el primer entero no marcado es el siguiente término. Puede reanudar desde un prefijo, recalculando los punteros por búsqueda binaria. Se ejecutó desde cero hasta $j=2\,300\,000$ ($2{,}10\cdot10^{12}$ marcas, 2 163 s de CPU) y, reanudado, hasta $3\,500\,000$ ($3{,}33\cdot10^{12}$ marcas, 3 286 s). Usó 1 hilo y unos 45 MB.
- **Verificador** (`verify.c`, escrito aparte): solo lee el fichero. Comprueba $t_0=0<t_1=4<t_2<\dots$ y las condiciones 1 y 2 del lema para todo entero de un tramo $[S,t_K]$, usando todos los pares. Recorre los pares en otro orden que el generador (el bucle exterior va sobre $x$) y usa palabras de 32 bits en vez de 64.
- **Oráculo literal** (`oracle.py`): aplica la definición directamente a los primeros 1 201 términos. En los primeros 261 revisa además todas las ternas y cada entero saltado.

Comprobaciones:
1. **Certificado, tramo A:** `verify` (versión sin $S$, `verify_v1.c`) sobre el prefijo de 2 300 001 términos, para $c\in[0,\,139\,271\,721\,496]$: **PASS**, con $2\,099\,639\,945\,880$ pares marcados, 0 términos cubiertos y 0 enteros sin cubrir (2 144 s de CPU).
2. **Certificado, tramo B:** `verify` con $S=a_{2300000}+1=139\,271\,721\,497$ sobre el fichero de 3 500 001 términos, para $c\in[S,\,339\,881\,114\,869]$: **PASS**, con $3\,331\,105\,902\,633$ pares marcados, los 1 200 000 términos del tramo, 0 términos cubiertos y 0 enteros sin cubrir (3 436 s de CPU). Los primeros $8\cdot2\,300\,001$ bytes del fichero grande son idénticos al prefijo del tramo A. Por la observación que sigue al lema, A y B cubren todo $[0,a_{3500000}]$.
3. El verificador da PASS sobre los prefijos de 20 001 y 200 001 términos. En modo tramo, sobre el de 200 001 con $S=a_{20000}+1$, da PASS, y tras sumar 1 a $a_{150000}$ da FAIL (14 términos cubiertos y 10 enteros sin cubrir).
4. `negctl.py`: el verificador rechaza las ocho mutaciones del prefijo de 20 001 términos (un término intermedio $\pm1$, el último $\pm1$, quitar un término, cambiar $a_m,a_{m+1}$ por $a_m+1,a_m+2$, insertar un entero omitido y cambiar la semilla).
5. Reanudación: desde el prefijo de 20 001 términos hasta $j=200\,000$ da el SHA-256 de davidbp87. Desde el de 200 001 con $K=200\,000$ da un fichero idéntico.
6. Anclas externas: el b-file de OEIS coincide término a término. Los SHA-256 de 20 001 y 200 001 términos coinciden con los del sitio y de davidbp87. Hay 483 416 términos $\le8\cdot10^9$, la longitud del fichero de segno. Y se reproducen la lista de ráfagas y los valores $y$ de segno.
7. El generador da el mismo $a_{200000}$ con ventanas de $2^{21}$, $2^{23}$, $2^{24}$ y $2^{26}$. Todo el cálculo exacto va en enteros de 64 bits ($2a_K<2^{40}$). Las estadísticas usan coma flotante doble (exacta para $a\le2^{53}$) y se dan redondeadas.

## 6. Qué queda abierto, y observaciones (c)

Sigue abierto todo lo asintótico: ninguna $A(n)$ irregular tiene un crecimiento demostrado, y ninguna tabla finita puede decidirlo.

Observaciones (c), sin valor de prueba. Con 3,5 millones de términos, $y$ sigue bajando en los mínimos locales y en los picos, cada vez más despacio (la pendiente de los mínimos es $\approx-0{,}027$ en el último periodo). La recta inferior $-0{,}1\log k-0{,}14$ de Sothanaphan queda cada vez más por debajo. Que también bajen los picos no casa con la lectura de que siguen $k^2/\log k$. Los datos encajan con una deriva lenta de todo el perfil, por ejemplo $a\approx n^2/(\log n)^{1+c}$ con $c$ pequeño. Pero también encajan con un $\delta$ que tiende a cero, o con una vuelta a $\Theta(n^2/\log n)$ mucho más lejos. El periodo en $\log n$ parece estabilizarse en 0,490. Aun así, la nueva ráfaga es más larga y crece más que las anteriores, y el salto gigante pasa del 10,7 % al 13,8 % del valor, así que la forma no es exactamente autosemejante. Una prueba natural, que no hice, es ver si el selector de Kok predice el salto de $j=3\,374\,478$ a partir del prefijo anterior.

## 7. Reproducir

```
cc -O3 -march=native -o gen gen.c && cc -O3 -march=native -o verify verify.c
nice -n 10 ./gen 4 2300000 24 s4_2300000.bin                    # ~36 min
nice -n 10 ./gen 4 3500000 24 s4_3500000.bin s4_2300000.bin     # reanuda, ~55 min
nice -n 10 ./verify s4_2300000.bin 24                           # tramo A
nice -n 10 ./verify s4_3500000.bin 24 139271721497              # tramo B
python3 oracle.py 4 1200 s4_3500000.bin; python3 negctl.py s4_20000.bin
python3 analyze.py s4_3500000.bin; python3 bursts.py s4_3500000.bin > bursts.txt
python3 bursttab.py s4_3500000.bin bursts.txt; python3 locmin.py s4_3500000.bin bursts.txt
python3 selfsim4.py s4_3500000.bin 483416 1000001 2068909 2300001 3500001
```

Los programas están en `codigo/` y las salidas en `datos/`. `gen.c` y `verify.c` son C99 sin dependencias. Los scripts usan numpy, salvo `oracle.py` y `negctl.py`. El prefijo de 2 300 001 términos son los primeros 18 400 008 bytes de `s4_3500000.bin`.
