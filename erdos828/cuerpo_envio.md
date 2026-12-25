# Erdős #828: todos los $n$ con $\phi(n)\mid n+a$ y $\omega(n)\le7$, para cada $1\le a\le100$

**Tipo:** resultado parcial y computacional (d), con dos construcciones elementales (a). **No** decide si hay infinitas soluciones para algún $a>0$. Para cada $1\le a\le100$ da la lista **completa**, sin límite de tamaño, de las soluciones con a lo sumo siete factores primos distintos (la mayor tiene 34 cifras). Hasta donde he encontrado, esto solo estaba publicado para $a=1$.

## 1. Enunciado y notación

Erdős pregunta si para todo $a\in\mathbb Z$ hay infinitos $n$ con $\phi(n)\mid n+a$. Escribo $F_a=\{n\ge1:\phi(n)\mid n+a\}$, $\omega(n)$ para el número de primos distintos de $n$ y $k=(n+a)/\phi(n)$. Aquí $a>0$ siempre.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/828, 28-07-2026): para $a>0$, una familia infinita de soluciones necesita $\omega(n)\to\infty$; por Pomerance (1977), cada capa $\{n\in F_a:\omega(n)=K\}$ es finita, con $n<\max\{16a^3,\ aK^{2^K}\}$; la lista exacta para $a=1$ y $\omega\le7$ (Lehmer 1932 hasta seis primos, Wong para siete); y los recuentos para $|a|\le20$, $n\le10^7$.
- **Envío de David Balsa** (c0h32c, 24-12-2026, VERIFIED): todos los pares $(a,n)$ con $1\le a\le100$ y $n\le10^9$; son 1591.
- **OEIS:** A203966 ($a=1$), A207667 ($a=2$, 14 términos) y A392283 ($a=3$, 20 términos; Alekseyev: «no hay otros por debajo de $10^{26}$», y da dos términos grandes, $1039619980803100740810795122685$ y $32576974833437288924302842789885$). Busqué por términos las filas $a=4,\dots,16$ y no están. Además, A202855 ($\phi(k)-1\mid k$) es exactamente la unión de las soluciones con cociente $k=a$, para todos los $a$ a la vez; sus 10 términos ($3,4,6,12,\dots,27971850688528380$) están en mis listas ($a=3$, $a=6$ y ocho con $a=4$). También busqué en OEIS las dos mayores soluciones de cada $a$ (146 consultas): para $a\ge5$ solo aparecen, por coincidencia, en sucesiones sin relación (como $8(2^n-1)$ o A066172).
- **Preprints sin arbitraje**: Bado (ResearchGate, 2026) trata el caso de hasta tres factores primos; Yi Yu (Zenodo, noviembre–diciembre de 2026) da clasificaciones estructurales para $\omega(n)\le r$ y $|a|$ pequeño frente a $n$, sin listas para un $a$ fijo.
- **No encontré** ninguna lista de soluciones con $n>10^9$ para $a\ge4$, ni la completitud de la capa $\omega\le7$ para ningún $a\ge2$. Busqué en los envíos de este sitio (solo el de Balsa), en MathMining (solo ese envío), en GitHub (repositorios «erdos 828»; código con el ejemplo de $a=13$, sin resultados; la API limitó otras búsquedas de código), en los issues de teorth/erdosproblems, en la wiki de plasma-ai/erdos (#828 sin reclamaciones), en Zenodo, en arXiv y en OEIS.

## 3. Resultados

### Resultado 1 (d): las capas $\omega(n)\le7$ completas

Para cada $1\le a\le100$ determino el conjunto finito $\{n\in F_a:\ \omega(n)\le7\}$. En total hay **2084** pares $(a,n)$; la lista completa, con factorizaciones, está en `datos/soluciones_omega7.txt`. Número de soluciones para cada $a$ (la fila que empieza en $a_0$ y la columna $+j$ dan $a=a_0+j$):

| $a$ | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 9 | 14 | 21 | 17 | 10 | 21 | 8 | 20 | 25 | 33 |
| 11 | 6 | 24 | 8 | 20 | 45 | 24 | 11 | 27 | 8 | 36 |
| 21 | 18 | 11 | 6 | 27 | 15 | 13 | 34 | 26 | 6 | 39 |
| 31 | 7 | 26 | 14 | 20 | 13 | 31 | 8 | 12 | 22 | 40 |
| 41 | 6 | 21 | 11 | 14 | 54 | 11 | 8 | 31 | 7 | 51 |
| 51 | 35 | 17 | 6 | 35 | 10 | 29 | 18 | 13 | 9 | 42 |
| 61 | 8 | 11 | 28 | 31 | 12 | 18 | 7 | 24 | 14 | 55 |
| 71 | 9 | 35 | 8 | 20 | 74 | 16 | 8 | 22 | 11 | 43 |
| 81 | 43 | 12 | 9 | 24 | 15 | 14 | 19 | 21 | 8 | 52 |
| 91 | 9 | 13 | 17 | 13 | 12 | 34 | 9 | 24 | 24 | 55 |

- Por número de primos: 100 con $\omega=0$ ($n=1$), 381 con $\omega=1$, 441 con 2, 259 con 3, 200 con 4, 226 con 5, 259 con 6 y 218 con 7.
- 1591 tienen $n\le10^9$: son **exactamente** los pares de Balsa. Las otras **493** tienen $n>10^9$, y 405 de ellas $n>10^{10}$. La mayor es $n=3138686665614001187725731879190485=3\cdot5\cdot17\cdot257\cdot65537\cdot4295075717\cdot170144250044399$, para $a=43$.
- $a=1$: reproduce los nueve términos conocidos. $a=2$: los 14 de A207667. $a=3$: los 20 de A392283 más el término $1039619980803100740810795122685$ de Alekseyev ($\omega=7$; su otro término grande tiene $\omega=8$). Así, para $a=2$ y $a=3$ toda solución nueva tiene al menos ocho primos distintos.
- Ejemplos nuevos: $a=13$, $n=48901526933832948293810538938355=3\cdot5\cdot17\cdot353\cdot929\cdot83623937\cdot6992962672132109$; $a=14$, $n=25006874318236881874930=2\cdot5\cdot7\cdot37\cdot1297\cdot1680253\cdot4430420947$.
- Todas cumplen $n\le a\,(2^{2^{\omega(n)}}-1)$; hay igualdad en 55 casos (por ejemplo $a=1$ y $n=2^{2^r}-1$, $r\le5$). Es compatible con la clasificación (sin arbitraje) de Yi Yu, que para $a>0$ y $\omega(n)\le r$ excluye $n>a(2^{2^r}-1)$ (con una condición adicional de tamaño sobre $a$); la búsqueda no usa ese resultado.

### Resultado 2 (d): todos los $n\le10^{10}$

La criba C da, para $1\le a\le100$ y $n\le10^{10}$, **1679** pares $(a,n)$ con $\phi(n)\mid n+a$. Son exactamente las soluciones del resultado 1 con $n\le10^{10}$; en particular ninguna tiene $\omega(n)\ge8$. Esto amplía de $10^9$ a $10^{10}$ la tabla de Balsa: hay 88 pares nuevos en $(10^9,10^{10}]$. Por tanto, para $1\le a\le100$, toda solución que no esté en la lista tiene $n>10^{10}$ y $\omega(n)\ge8$.

### Lema 3 (a): dos construcciones que explican la mayoría de las soluciones grandes

Sea $m\in F_b$ ($b\ge1$).
- **(I)** Para $c\ge1$, $cm\in F_{cb}$ si y solo si $\phi(cm)\mid c\,k\,\phi(m)$, donde $k=(m+b)/\phi(m)$. Ocurre siempre que todo primo de $c$ divide a $m$, o que $c=2^j$ y $m$ es impar.
- **(II)** Si $q=(m+a+b)/b$ es un primo que no divide a $m$, entonces $mq\in F_a$, con el mismo cociente $k$.

Con $a=b=1$, (II) es el paso $m\mapsto m(m+2)$ de la cadena conocida $1,3,15,255,65535,4294967295$ de $a=1$, y el comentario de Alekseyev en A392283 es el caso $c=3$, $3\nmid m$, $k$ par de (I). De las 493 soluciones con $n>10^9$, 365 son de la forma (I) y 278 de la forma (II) a partir de soluciones de la propia tabla (hay solapamiento); **60** no son de ninguna de las dos formas. Ejemplos: $a=3$, $n=23307153405$ (ya en A392283); $a=10$, $n=39450602870=2\cdot5\cdot7\cdot37\cdot1483\cdot10271$; $a=43$, la mayor de todas. La de $a=13$ citada arriba es (II) con $m=6992962672132095\in F_1$ y $q=m+14$.

## 4. Pruebas

**Lema 3.** (I): $cm+cb=c(m+b)=c\,k\,\phi(m)$. Si todo primo de $c$ divide a $m$, $\phi(cm)=c\,\phi(m)$; si $c=2^j$ y $m$ es impar, $\phi(cm)=2^{j-1}\phi(m)$; en los dos casos $\phi(cm)\mid c\,\phi(m)$. (II): sea $k=(m+b)/\phi(m)$. Como $bq=m+a+b$, se tiene $mq+a=mq-m+bq-b=(m+b)(q-1)=k\,\phi(m)(q-1)=k\,\phi(mq)$. $\square$

**Reducciones de la búsqueda (a).** Sea $n\in F_a$, $n>2$.
1. Si $p^e\,\|\,n$ con $e\ge2$, entonces $p^{e-1}\mid\phi(n)\mid n+a$ y $p^{e-1}\mid n$, luego $p^{e-1}\mid a$. Por tanto los primos que no dividen a $a$ aparecen con exponente 1, y $e\le v_p(a)+1$.
2. Si $M\mid n$, entonces $\phi(M)\mid\phi(n)$, y $\gcd(M,\phi(M))$ divide a $\gcd(n,\phi(n))$, que divide a $a$. Se usa para podar prefijos.
3. $k$ es entero y $k>n/\phi(n)\ge1$. Si $\omega(n)\le7$, $n/\phi(n)\le\prod_{p\le17}p/(p-1)<5{,}54$ y $a/\phi(n)\le a$, luego $2\le k\le a+5$.
4. Sea $n=M\cdot p_1\cdots p_t$, con $M$ ya fijado, $\Phi=\phi(M)$, y $p_1<\dots<p_t$ primos nuevos de exponente 1. De $k\Phi\prod(p_i-1)=M\prod p_i+a$ salen: $k\Phi>M$; $p_1>k\Phi/(k\Phi-M)$ (porque $(M/\Phi)\,p_1/(p_1-1)<k$); y $k\Phi(p_1-1)^t\le Mp_1^t+a$ (porque $p_i/(p_i-1)\le p_1/(p_1-1)$ y $p_i-1\ge p_1-1$). Dividida por $p_1^t$, la última condición es monótona en $p_1$, así que acota $p_1$.
5. Si $t=1$: $p_1=(k\Phi+a)/(k\Phi-M)$.
6. Si $t=2$: con $A=k\Phi-M$ y $B=k\Phi$, $(Ap_1-B)(Ap_2-B)=BM+aA$. Los dos factores son positivos por 4, y el menor es $<\sqrt{BM+aA}$. Basta recorrer los divisores de $BM+aA$.

## 5. Método y comprobaciones

- **A** (`dfs828.py`): para cada $a$ y cada $r\le7$ recorre las soluciones con $\omega(n)=r$ exactamente. Elige los primos en orden creciente (con su exponente, por 1), con las cotas de 4, y cierra con 5 y 6. Factoriza con Pollard–Brent; la primalidad es Miller–Rabin con los 13 primeros primos como bases, determinista por debajo de $3{,}3\cdot10^{24}$, y el programa se detiene si algún número supera ese límite (el mayor que tuvo que factorizar fue $1{,}2\cdot10^{24}$).
- **B** (`dfs828b.py`, organizado de otra forma): separa antes la parte $h=\prod p^{e}$ con $e\ge2$ (solo primos de $a$), fija $k$ en un bucle externo y recorre después la parte libre de cuadrados.
- **C** (`census828.c`): criba segmentada de $\phi(n)$ para todo $n\le10^{10}$ y prueba directa de $\phi(n)\mid n+a$ para $a\le100$.
- **V** (`verify828.py`): refactoriza cada solución por su cuenta, certifica cada factor primo (Miller–Rabin determinista o, por encima de $3{,}3\cdot10^{24}$, certificado de Lucas con $p-1$ factorizado), recalcula $\phi(n)$ y comprueba $\phi(n)\mid n+a$ y $\omega(n)\le7$.

Comprobaciones:
1. A y B dan exactamente las mismas listas para todos los $a\le100$, tanto con $\omega\le6$ como con $\omega\le7$.
2. Para $a=1$, A reproduce los recuentos del informe del sitio: 44 factorizaciones finales con seis primos, el mayor número factorizado, $165975101165975109607$, igual al del informe, y ninguna solución con siete.
3. Las soluciones de A con $n\le10^9$ son exactamente los 1591 pares de Balsa.
4. La criba C y el programa A dan exactamente los mismos 1679 pares con $n\le10^{10}$.
5. C coincide con una criba en Python escrita aparte para $n\le2\cdot10^6$ ($1448$ pares).
6. V certifica las 2084 soluciones. El mayor factor primo que aparece es $6992962672132169<3{,}3\cdot10^{24}$, así que no hizo falta ningún certificado de Lucas.

## 6. Qué queda abierto

La pregunta de Erdős para cada $a>0$: las soluciones nuevas, si existen, tienen al menos ocho primos distintos (para $1\le a\le100$ y $n>10^{10}$). Pasar a $\omega=8$ con este método es mucho más caro: ya para $a=1$, Wong estima más de 216 millones de prefijos de seis primos.

## 7. Reproducir

```
python3 dfs828.py 1 100 7 > A_R7.txt          # ~25 min
python3 dfs828b.py 1 100 7 > B_R7.txt         # ~25 min
cc -O3 -march=native -o census828 census828.c && ./census828 10000000000 100 > C_1e10.txt
python3 verify828.py A_R7.txt B_R7.txt 7 soluciones_omega7.txt && python3 stats828.py soluciones_omega7.txt
```

Los programas están en `codigo/` y las salidas completas en `datos/`.
