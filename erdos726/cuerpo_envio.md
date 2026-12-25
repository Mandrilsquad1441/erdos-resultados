# Erdős #726: extremos exactos de $2S(n)/H(n)$ en cada década hasta $10^{10}$, y dos lemas elementales sobre $S(n)-\tfrac12H(n)$

**Tipo:** resultado parcial. Una parte es computacional (d) y otra son dos lemas elementales (a). **No** decide la conjetura. Amplía de $10^7$ a $10^{10}$ la tabla exacta del informe de este sitio (28-07-2026).

## 1. Enunciado y notación

$S(n)=\sum_{p\le n,\ 2(n\bmod p)>p}1/p$. Erdős, Graham, Ruzsa y Straus (1975, p. 90) conjeturan que $S(n)\sim\tfrac12\log\log n$. Como en el informe del sitio, escribo $H(n)=\sum_{p\le n}1/p$ y $R(n)=2S(n)/H(n)$. Añado $D(n)=S(n)-\tfrac12H(n)$, de modo que $R(n)=1+2D(n)/H(n)$. Por Mertens, $H(n)=\log\log n+0{,}2614\ldots+o(1)$; así la conjetura equivale a $R(n)\to1$ y también a $D(n)=o(\log\log n)$. El primo $2$ nunca cuenta en $S$, porque $(1,2)$ no contiene enteros. Para $p$ impar escribo $g_p(n)=1$ si $2(n\bmod p)>p$ y $g_p(n)=0$ si no; para $p=2$, $g_2\equiv0$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/726, 28-07-2026): la cota $1/6\le\liminf S/\log\log n\le\limsup S/\log\log n\le5/6$ módulo la proposición 1.13 de Matomäki–Radziwiłł–Shao–Tao–Teräväinen, y cotas racionales exactas de $R(n)$ para **todo** $100\le n\le10^7$, con los mínimos y máximos por década hasta $10^7$ (testigos $121,1431,13212,208981,1170730$ y $284,5354,16673,304259,2799299$). El informe estima que llegar a $10^9$ con su programa en Python costaría 1,3–1,7 horas de núcleo y no lo hizo.
- **plasma-ai/erdos** (wiki, ficha E0726): ningún avance incondicional publicado. Recoge un preprint de Zeraoulia (Zenodo, 11-08-2026) que afirma $S(n)=\tfrac12\log\log n+O(\log\log\log n)$ **bajo una hipótesis no demostrada**, y dos comentarios de foro sin prueba: que la media de $(S(n)-\tfrac12\log\log n)^2$ sobre $n\le x$ es $O(1)$, y por tanto la asintótica vale para casi todo $n$ (18-07-2026), y que la versión «casi todo $n$» es bastante más fácil (04-09-2025).
- Sander (1994) prueba la versión con pesos $\log p/p$. No es #726.
- **No encontré** valores de $R(n)$ ni de $D(n)$ más allá de $10^7$, ni los extremos de $D$ en ninguna década, ni una prueba escrita de los lemas 1 y 2. Busqué en los envíos de este sitio (#726 no tiene envíos de lectores), en MathMining (0 envíos sobre #726), en GitHub (repositorios y código: «erdos 726», «upper half residues», dos de los testigos nuevos junto a «erdos»; solo aparecen formalizaciones del enunciado y coincidencias numéricas sin relación), en los issues de teorth/erdosproblems, en Zenodo, en arXiv y en OEIS (las sucesiones de testigos del sitio no están).

## 3. Resultados

### Resultado 1 (d): mínimos y máximos exactos de $R(n)$ sobre **todos** los enteros de cada década

Las cifras mostradas son exactas (truncadas): salen de las cotas rigurosas del programa B (pesos $\lfloor2^{100}/p\rfloor$ con su error acotado), cuya anchura es menor que $10^{-21}$. Cada testigo es el único entero de su década donde se alcanza el extremo: el segundo mejor valor de la década está a más de $10^{-4}$.

| década | mín $R$ | en $n=$ | máx $R$ | en $n=$ |
|---|---|---|---|---|
| $[10^7,10^8)$ | $0{,}380005410087\ldots$ | 33\,109\,155 | $1{,}271183222956\ldots$ | 70\,055\,123 |
| $[10^8,10^9)$ | $0{,}397885730632\ldots$ | 285\,847\,290 | $1{,}269131477608\ldots$ | 179\,780\,963 |
| $[10^9,10^{10})$ | $0{,}402131424441\ldots$ | 1\,155\,500\,391 | $1{,}270266414090\ldots$ | 1\,293\,966\,098 |

Consecuencias: para todo entero $10^7\le n\le10^{10}$ se cumple $0{,}380005410087999\le R(n)\le1{,}271183222956387$. Junto con la tabla del sitio, los mínimos por década crecen estrictamente desde $10^2$: $0{,}1870;\ 0{,}2303;\ 0{,}3092;\ 0{,}3359;\ 0{,}3618;\ 0{,}3800;\ 0{,}3979;\ 0{,}4021$. Los máximos no son monótonos ($1{,}2791$ en $[10^6,10^7]$ sigue siendo el mayor valor hasta $10^{10}$). En el extremo, $R(10^{10})=0{,}612150504734\ldots$ y $D(10^{10})=-0{,}658978660170\ldots$

### Resultado 2 (d): extremos de $D(n)=S(n)-\tfrac12H(n)$ y media de $D^2$ por década

Ninguno de estos valores estaba publicado (el sitio solo dio $R$). Las cifras de los extremos son exactas (truncadas). La media de $D^2$ está redondeada; A y B la calculan en doble precisión y coinciden en 12 cifras.

| década | mín $D$ | en $n=$ | máx $D$ | en $n=$ | media de $D^2$ |
|---|---|---|---|---|---|
| $[10^2,10^3)$ | $-0{,}831608\ldots$ | 442 | $0{,}225618\ldots$ | 284 | 0,1830 |
| $[10^3,10^4)$ | $-0{,}864670\ldots$ | 1\,431 | $0{,}292821\ldots$ | 5\,354 | 0,1801 |
| $[10^4,10^5)$ | $-0{,}903967\ldots$ | 62\,496 | $0{,}344312\ldots$ | 16\,673 | 0,1782 |
| $[10^5,10^6)$ | $-0{,}920102\ldots$ | 489\,996 | $0{,}363044\ldots$ | 304\,259 | 0,1768 |
| $[10^6,10^7)$ | $-0{,}935897\ldots$ | 3\,837\,837 | $0{,}417915\ldots$ | 5\,818\,874 | 0,1758 |
| $[10^7,10^8)$ | $-0{,}965052\ldots$ | 33\,109\,155 | $0{,}427855\ldots$ | 70\,055\,123 | 0,1751 |
| $[10^8,10^9)$ | $-0{,}972542\ldots$ | 285\,847\,290 | $0{,}432718\ldots$ | 793\,898\,333 | 0,1745 |
| $[10^9,10^{10})$ | $-0{,}986395\ldots$ | 1\,155\,500\,391 | $0{,}454577\ldots$ | 4\,934\,073\,569 | 0,1741 |

En $[10^2,10^{10})$, $D(n)$ queda en $[-0{,}9864;\ 0{,}4546]$, mientras $\tfrac12\log\log n$ pasa de $0{,}76$ a $1{,}57$. El mínimo de $D$ baja y el máximo sube muy despacio, lo que es compatible con el lema 2 (que es asintótico).

### Lema 1 (a): $D$ tiene media cuadrática acotada; la conjetura vale para casi todo $n$

Existe una constante absoluta $C$ tal que $\sum_{n\le x}D(n)^2\le Cx$ para todo $x\ge2$. En consecuencia, para cada $\varepsilon>0$,
$$\#\{n\le x:\ |R(n)-1|>\varepsilon\}=O\!\left(\frac{x}{\varepsilon^2(\log\log x)^2}\right),$$
es decir, $S(n)\sim\tfrac12\log\log n$ para un conjunto de $n$ de densidad 1. Es un argumento estándar del tipo Turán–Kubilius; da una prueba de la observación del foro citada arriba.

### Lema 2 (a): el error no es $o(\log\log\log n)$

$$\limsup_{n\to\infty}\frac{D(n)}{\log\log\log n}\ge\frac12,\qquad \liminf_{n\to\infty}\frac{D(n)}{\log\log\log n}\le-\frac12 .$$
Como $S(n)-\tfrac12\log\log n=D(n)+O(1)$, la diferencia $S(n)-\tfrac12\log\log n$ no está acotada ni por arriba ni por abajo. Por tanto el término de error $O(\log\log\log n)$ que el preprint de Zeraoulia afirma (condicionalmente) tendría el orden correcto y no podría mejorarse a $o(\log\log\log n)$.

## 4. Pruebas de los lemas

Notación: para $p$ impar, $\mu_p=(p-1)/(2p)$ es la proporción de restos $r\bmod p$ con $2r>p$, y $X_p(n)=g_p(n)-\mu_p$; para $p=2$, $X_2\equiv0$. Entonces $|X_p|\le1$, $X_p$ tiene periodo $p$ y $\sum_{r\bmod p}X_p(r)=0$. Como $\mu_p-\tfrac12=-1/(2p)$,
$$D(n)=\sum_{p\le n}\frac{X_p(n)}{p}-c(n),\qquad c(n)=\frac14+\sum_{3\le p\le n}\frac1{2p^2}\in\Big[\frac14,\ 0{,}352\Big].\tag{1}$$

**Hecho (CRT).** Si $p\ne q$ son primos impares, $Q\ge1$ es primo con $pq$ y $\delta\in\mathbb Z$, entonces para todo $M\ge1$: $\bigl|\sum_{m\le M}X_p(Qm+\delta)X_q(Qm+\delta)\bigr|\le pq$.
*Prueba.* El sumando tiene periodo $pq$ en $m$. Como $Q$ es invertible módulo $pq$, en un periodo completo $Qm+\delta$ recorre una vez cada par de restos $(s\bmod p,\ t\bmod q)$, y la suma sobre el periodo es $\bigl(\sum_sX_p(s)\bigr)\bigl(\sum_tX_q(t)\bigr)=0$. Queda un trozo de menos de $pq$ términos, cada uno de valor absoluto $\le1$. $\square$

**Prueba del lema 1.** Sea $y=x^{1/3}$. Para $y<n\le x$ separo (1) en $T_1(n)=\sum_{p\le y}X_p(n)/p$ y $T_2(n)=\sum_{y<p\le n}X_p(n)/p$. Por Mertens, $|T_2(n)|\le\sum_{y<p\le x}1/p=\log3+o(1)$. Por el hecho con $Q=1$, $\delta=0$ (los términos con $p=2$ o $q=2$ son nulos):
$$\sum_{n\le x}T_1(n)^2\le\sum_{p\le y}\frac{x}{p^2}+\sum_{p\ne q\le y}\frac{pq}{pq}\le 0{,}46\,x+y^2 .$$
Como $|D(n)|\le|T_1(n)|+1{,}5$ para $x$ grande, $\sum_{y<n\le x}D(n)^2\le2\sum T_1^2+4{,}5x=O(x)$. Los $n\le y$ aportan como mucho $y\,(H(x)+1)^2=o(x)$. Para la consecuencia: si $\sqrt x<n\le x$ y $|R(n)-1|>\varepsilon$, entonces $|D(n)|>\varepsilon H(n)/2\ge\varepsilon(\log\log x-1)/2$ para $x$ grande, y por Chebyshev hay $O(x/(\varepsilon\log\log x)^2)$ de esos $n$; los $n\le\sqrt x$ son $o(x)$. $\square$

**Prueba del lema 2.** Sea $z\ge5$, $Q=\prod_{p\le z}p$, $M=Q^2$ y $n_m=Qm-1$ (caso $+$) o $n_m=Qm$ (caso $-$), con $1\le m\le M$. Así $Q-1\le n_m\le Q^3$.
- *Primos $p\le z$.* En el caso $+$, $n_m\bmod p=p-1>p/2$ para $p$ impar, luego $g_p=1$; en el caso $-$, $n_m\bmod p=0$ y $g_p=0$. Su aporte a $D(n_m)=\sum_{p\le n_m}(g_p(n_m)-\tfrac12)/p$ es exactamente $\tfrac12H(z)-\tfrac12$ (caso $+$) o $-\tfrac12H(z)$ (caso $-$).
- *Primos $z<p\le n_m$.* Su aporte es $U(m)-\sum_{z<p\le n_m}1/(2p^2)$, con $U(m)=\sum_{z<p\le n_m}X_p(n_m)/p$, y la última suma es $<1/z$. Separo $U=U_1+U_2$ en $p<Q$ y $Q<p\le n_m$ ($Q$ no es primo y todo primo $p<Q$ cumple $p\le n_m$). Por Mertens, $|U_2|\le\sum_{Q<p\le Q^3}1/p=\log3+o(1)$. Los primos $z<p<Q$ no dividen a $Q$, así que el hecho (con $\delta=-1$ en el caso $+$ y $\delta=0$ en el caso $-$) da
$$\sum_{m\le M}U_1(m)^2\le M\sum_{p>z}\frac1{p^2}+\pi(Q)^2\le M\Big(\frac1z+1\Big).$$
Luego existe $m\le M$ con $|U_1(m)|\le\sqrt{1+1/z}<1{,}1$.

Para ese $m$: $D(n_m)\ge\tfrac12H(z)-3$ en el caso $+$ y $D(n_m)\le-\tfrac12H(z)+3$ en el caso $-$, si $z$ es grande. Además $\log n_m\le3\log Q<3z\log4$ (Chebyshev: $\prod_{p\le z}p<4^z$), así que $\log\log\log n_m\le\log\log z+O(1)$, y $H(z)=\log\log z+O(1)$ por Mertens. Como $n_m\ge Q-1\to\infty$ cuando $z\to\infty$, se obtienen infinitos $n$ con $D(n)\ge\tfrac12\log\log\log n-O(1)$ y otros infinitos con $D(n)\le-\tfrac12\log\log\log n+O(1)$. $\square$

## 5. Método y comprobaciones

Los dos programas recorren $n$ en orden usando la identidad exacta (a), válida para todo $n\ge1$:
$$S(n+1)-S(n)=\sum_{p\mid 2n+1,\ p<2n+1}\frac1p-\sum_{p\mid n+1,\ p\ \text{impar},\ p<n+1}\frac1p .$$
Sale de $g_p(n)=\lfloor2n/p\rfloor-2\lfloor n/p\rfloor$ ($p$ impar), igualdad que ya está en el informe del sitio: al pasar de $n$ a $n+1$, el primer término sube en $1$ si y solo si $p\mid2n+1$ o $p\mid2n+2$, y el segundo sube en $2$ si y solo si $p\mid n+1$. Un primo nuevo $p=n+1$ aporta $0$. $H$ se acumula aparte.

- **A** (C): factoriza $n+1$ y $2n+1$ con una criba segmentada. Usa $\mathrm{fl}(1/p)$ (el double correctamente redondeado) guardado **exactamente** como entero por $2^{-92}$ en 128 bits; así las sumas son exactas y el único error es el de cada $\mathrm{fl}(1/p)$, con $|S_{\rm fl}-S|\le2^{-53}S$ y $|H_{\rm fl}-H|\le2^{-53}H$. Guarda por década el mínimo, el máximo y el segundo mejor valor de $R$ y de $D$, y la media de $D^2$. Tardó unos 8 minutos hasta $10^{10}$.
- **B** (C, escrito por separado): otra criba (división sucesiva en lugar de productos de potencias), pesos $w_p=\lfloor2^{100}/p\rfloor$ en enteros de 128 bits y contadores de términos; da $A\le2^{100}S\le A+C$ y $B\le2^{100}H\le B+\pi(n)-1$ (el peso de $p=2$ es exacto), de donde $2A/(B+\pi(n)-1)\le R(n)\le2(A+C)/B$. Tardó unos 9 minutos.
- **W** (C, definición literal): para cada testigo calcula $n\bmod p$ para **todos** los primos $p\le n$ y suma $w_p$ si $2(n\bmod p)>p$. No usa la identidad.
- **C** (C, definición literal, todos los $n\le10^5$) y un guion en Python con fracciones exactas ($n\le3000$).

Comprobaciones:
1. A y B dan el mismo $\pi(10^{10}+1)=455\,052\,511$ y las mismas sumas de control de los $C(n)$ (número de primos de $S(n)$) sobre todos los $n\le10^{10}$: $\sum C(n)=911\,546\,231\,039\,424\,734$ y un hash de toda la sucesión.
2. A y B eligen los mismos testigos en todas las décadas, y sus cotas se solapan en cada testigo y en 226 puntos de muestra (25 al azar en cada década y los $10^k-1,10^k,10^k+1$).
3. W reproduce **exactamente** los enteros $A,B,C,\pi$ de B en 36 puntos: los 23 testigos distintos de las dos tablas (décadas $10^2$ a $10^{10}$), $n=10^{10}$ y 12 puntos de muestra.
4. A y B coinciden con C en $S_{\rm fl}$, $H_{\rm fl}$, $C(n)$ y los enteros de B para todo $n\le10^5$; el guion con fracciones confirma la definición y los modelos de error para $n\le3000$.
5. A y B reproducen los diez testigos del sitio hasta $10^7$, y sus valores caen dentro de las cotas publicadas.
6. Las cotas de la tabla las da B; los testigos son únicos porque el segundo mejor valor de cada década (calculado por A, error relativo $<10^{-15}$) está a más de $10^{-4}$.

## 6. Observación (c)

Si los $g_p(n)$ fueran independientes con medias $\mu_p$, $D$ tendría media $-\tfrac18-\tfrac12\sum_p p^{-2}=-0{,}3511$ y varianza $\sum_{p\ \rm impar}(p^2-1)/(4p^4)=0{,}0469$, luego media de $D^2$ igual a $0{,}1702$. Las medias por década bajan despacio y siguen por encima de ese valor ($0{,}1830$ en $[10^2,10^3)$, $0{,}1741$ en $[10^9,10^{10})$). No he demostrado que ese sea el límite.

## 7. Qué queda abierto

La conjetura misma: que $D(n)=o(\log\log n)$ para **todo** $n$. Los lemas 1 y 2 muestran que el problema está en un conjunto de densidad cero de $n$ excepcionales y que $D$ sí oscila al menos como $\pm\tfrac12\log\log\log n$. El cálculo no puede decidirlo.

## 8. Reproducir

```
cc -O3 -march=native -o a726 a726.c && ./a726 10000000000 0 samples.txt > A_1e10.txt   # ~8 min
cc -O3 -march=native -o b726 b726.c && ./b726 10000000000 samples.txt > B_1e10.txt     # ~9 min
cc -O3 -o w726 w726.c && ./w726 witnesses.txt > W.txt                                  # ~35 s
python3 post726.py A_1e10.txt B_1e10.txt W.txt && python3 tables726.py B_1e10.txt
cc -O3 -o c726 c726.c && ./c726 100000 > C_1e5.txt       # comparar con ./a726 100000 100000
seq 1 100000 > all_100000.txt && python3 chk_small.py   # y con ./b726 100000 all_100000.txt
```

Los programas están en `codigo/` y las salidas completas en `datos/`.
