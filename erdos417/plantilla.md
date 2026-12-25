# Erdős #417: $V'(x)$ exacto hasta $10^{10}$ y extremos exactos de $V(x)/V'(x)$ en cada década hasta $10^{10}$

**Tipo:** resultado parcial y computacional. **No** decide si existe $\lim V(x)/V'(x)$. Amplía de $10^7$ a $10^{10}$ la tabla del informe de este sitio (28-07-2026).

## 1. Enunciado y notación

$V'(x)=\#\{\phi(m):1\le m\le x\}$ y $V(x)=\#\{\phi(m)\le x: m\ge 1\}$. Erdős pregunta si existe $\lim V(x)/V'(x)$. Escribo $E(x)=V(x)-V'(x)$ y $\ell(v)=\min\{n:\phi(n)=v\}$ (la menor preimagen del totiente $v$).

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/417, 28-07-2026): $V$ y $V'$ exactos hasta $10^7$; el lema de captura (lema 2 abajo); $\limsup V/V'>1$ módulo Ford; y los extremos exactos de $V/V'$ sobre los enteros de $[10^6,10^7]$: $191304/174077$ en $x=1\,065\,149$ y $160981/146316$ en $x=1\,836\,360$.
- **$V$** ya estaba calculado más lejos: OEIS A221283 ($V(10^k)$ hasta $10^{13}$), la tabla de Ford (1998) hasta $5\cdot10^8$ y Zeraoulia (2026, en la biblioteca de plasma-ai/erdos) hasta $10^{10}$. Aquí recalculo $V$ solo como control.
- **$V'(n)$** es OEIS A061070, que el issue #41 de teorth/erdosproblems enlaza con #417. Su b-file llega a $n=10^4$.
- **El paquete de verificación del sitio para #416** (21-10-2026, repositorio `pw/erdosproblemaday-verification`, fichero `416/openai-referee/numerics/analyze.out`) da los recuentos $N_0(x)$ de menores preimágenes para $x=10^6,10^7,10^8$. Por el lema 1, $N_0(x)=V'(x)$. Así que **$V'(10^8)=13\,663\,779$ ya era público**, aunque no con ese nombre.
- **No encontré** $V'(x)$ para ningún $x>10^8$, ni extremos de $V/V'$ fuera de $[10^6,10^7]$. Busqué en GitHub (repositorios y código: «erdos 417», A061070 y los valores nuevos junto a «totient» y «phi»), en los issues de teorth/erdosproblems, en la wiki y la biblioteca de plasma-ai/erdos (#417 figura abierto y sin reclamaciones; la entrada de Zeraoulia solo trata $V$), en arXiv, en OEIS (la sucesión $V'(10^k)=4,34,264,2160,\dots$ no está), en MathMining (0 envíos sobre #417) y en los envíos de este sitio.

## 3. Resultados

### Resultado 1 (d): tabla exacta

Con * marco los valores de $V'$ que no encontré publicados. Todos los valores de $V$ coinciden con los publicados.

| $x$ | $V(x)$ | $V'(x)$ | $E(x)$ | $V/V'$ |
|---|---|---|---|---|
| $10^7$ | 1 634 372 | 1 485 793 | 148 579 | 1,100000 |
| $2\cdot10^7$ | 3 183 543 | 2 893 424 * | 290 119 | 1,100268 |
| $5\cdot10^7$ | 7 699 989 | 6 996 848 * | 703 141 | 1,100494 |
| $10^8$ | 15 037 909 | 13 663 779 | 1 374 130 | 1,100567 |
| $2\cdot10^8$ | 29 395 153 | 26 705 458 * | 2 689 695 | 1,100717 |
| $5\cdot10^8$ | 71 399 658 | 64 854 191 * | 6 545 467 | 1,100926 |
| $10^9$ | 139 847 905 | 127 008 756 * | 12 839 149 | 1,101089 |
| $2\cdot10^9$ | 274 107 751 | 248 923 624 * | 25 184 127 | 1,101172 |
| $5\cdot10^9$ | 667 935 656 | 606 480 512 * | 61 455 144 | 1,101331 |
| $10^{10}$ | 1 311 179 363 | 1 190 430 236 * | 120 749 127 | 1,101433 |

### Resultado 2 (d): extremos exactos de $V(x)/V'(x)$ sobre todos los enteros de cada década

| intervalo | mínimo | en $x=$ | máximo | en $x=$ |
|---|---|---|---|---|
| $[10^6,10^7]$ (ya publicado) | $191304/174077\approx1{,}098962$ | 1 065 149 | $160981/146316\approx1{,}100228$ | 1 836 360 |
| $[10^7,10^8]$ * | $110723/100662\approx1{,}099948$ | 10 168 541 | $13017689/11827289\approx1{,}100649$ | 86 133 490 |
| $[10^8,10^9]$ * | $15045753/13670957\approx1{,}100563$ | 100 054 243 | $134516297/122165621\approx1{,}101098$ | 960 724 576 |
| $[10^9,10^{10}]$ * | @@MIN9@@ | @@XMIN9@@ | @@MAX9@@ | @@XMAX9@@ |

Las fracciones están reducidas, y $x$ es el menor entero del intervalo donde se alcanza el extremo. Consecuencia: @@CONSEC@@

## 4. Dos lemas elementales (a)

**Lema 1.** $V'(x)=\#\{v\le x:\ v \text{ es totiente y } \ell(v)\le x\}$, y por tanto $E(x)=\#\{v\le x:\ \ell(v)>x\}$.
*Prueba.* Si $\phi(m)=v$ con $m\le x$, entonces $v\le m\le x$ y $\ell(v)\le m\le x$. Recíprocamente, si $\ell(v)\le x$, $v=\phi(\ell(v))$ cuenta en $V'(x)$. $\square$

**Lema 2 (captura, del informe del sitio).** Sea $K(x)$ el mayor $r$ con $\prod_{i\le r}(p_i-1)\le x$ y $R(x)=\prod_{i\le K(x)}p_i/(p_i-1)$. Si $\phi(n)\le x$, entonces $n\le xR(x)$.
*Prueba.* Si $n$ tiene $r$ factores primos distintos $q_1<\dots<q_r$, entonces $\prod(q_i-1)$ divide a $\phi(n)$, luego $\prod_{i\le r}(p_i-1)\le\prod(q_i-1)\le x$ y $r\le K(x)$. Además $n/\phi(n)=\prod q_i/(q_i-1)\le R(x)$. $\square$

Para $x=10^{10}$: $K=10$ y $N_0=\lfloor 10^{10}R\rfloor=63\,312\,287\,507$. Como $xR(x)$ crece con $x$, cribar $\phi(n)$ para $n\le N_0$ da $V(x)$ exacto para **todo** $x\le10^{10}$. $V'(x)$ solo necesita $n\le x$.

## 5. Método y comprobaciones

- **A** (C, 8 hilos): criba segmentada de $n\le N_0$. Para cada primo $p\le\sqrt{N_0}$ que divide a $n$ hace $\phi\leftarrow\phi-\phi/p$, y después trata el único factor primo grande. Marca $\phi(n)\le 10^{10}$ en un mapa de bits compartido con OR atómico. Procesa $n$ por fases que acaban en cada punto $g$ de la tabla; al acabar la fase, $V'(g)$ es el número de bits. Al final cuenta los bits $\le g$, que dan $V(g)$. Tardó 392 s en total y 65 s hasta $n=10^{10}$, con unos 1,4 GB.
- **B** (C, 1 hilo, escrito por separado): $\phi(n)=\prod(p-1)p^{e-1}$ a partir de la factorización de la criba, sin atómicos y con mapas indexados por bytes. Cuenta cada valor nuevo en el momento en que aparece, guardando un bit $J(n)$, y luego recorre **todos** los enteros $x\le10^{10}$ para obtener $V(x)$, $V'(x)$ y los extremos. Compara fracciones de forma exacta, con productos de 128 bits. Tardó @@TB@@ s, con unos 3,7 GB.
- **C** (Python, definición literal): $\phi$ por división por tentativa. Calcula $V$ con la cota $m\le 2x^2$ (pues $\phi(m)\ge\sqrt{m/2}$), que no usa el lema 2. Solo para $x\le1000$.

Comprobaciones:
1. A y B dan los mismos $V'(g)$ y $V(g)$ en todos los $g\in\{1,2,5\}\cdot10^k$, $g\le10^{10}$. B obtiene además $V'(g)$ por dos vías internas (la cuenta incremental y la suma de $J$), que coinciden.
2. Los dos reproducen toda la tabla del informe del sitio hasta $10^7$. B reproduce también sus dos extremos en $[10^6,10^7]$.
3. $V(10^k)$ ($k\le10$) coincide con A221283. Los demás valores de $V$ coinciden con el paquete #416 del sitio (todos los $g\le10^9$) y con la tabla de Zeraoulia ($2\cdot10^9$ y $5\cdot10^9$).
4. C coincide con los 1000 primeros términos de A061070, y A y B coinciden con C en los puntos de la tabla hasta 1000.
5. $V'(10^6)$, $V'(10^7)$ y $V'(10^8)$ coinciden con los $N_0$ del paquete #416 del sitio.
6. Los extremos los calcula solo B. Su recorrido reproduce los dos extremos del sitio en $[10^6,10^7]$, y A recalcula por su cuenta $V(x)$ y $V'(x)$ en los seis puntos extremales nuevos, con los mismos valores.

## 6. Observación (c): el cociente sube despacio, y por qué el cálculo no puede decidir

En las potencias de 10, $V/V'$ vale 1,099615 ($10^6$), 1,100000, 1,100567, 1,101089 y 1,101433 ($10^{10}$). Los mínimos por década también crecen. Esto no prueba nada sobre el límite.

Contexto (c): el preprint de OpenAI «An asymptotic formula for the number of totients» (25-09-2026), que este sitio refereó para #416 el 21-10-2026 (/day/416-openai-totient-count-asymptotic-refereed), afirma, con prueba en Lean, dos cosas. Primera, $V(x)\sim(x/\log x)\,G_m\,A(1;\theta)$. Segunda, para cada $k\ge1$, $N_k(x)=(x/\log x)\,G_m\,(A(f_k;\theta)+o(1))$, donde $N_k(x)=\#\{v\le x: kx<\ell(v)\le(k+1)x\}$. La fase es $\theta(x)=\{(\log_3x-\log_4x)/\lambda\}$ con $\lambda=0{,}61138\ldots$. Por el lema 1, $E(x)=\sum_{k\ge1}N_k(x)$. Si la suma pudiera tomarse término a término (por ejemplo si $\ell(d)/d$ estuviera acotado; si no lo está es justo la pregunta abierta #51), se tendría $V/V'=A(1;\theta)/\bigl(A(1;\theta)-\sum_kA(f_k;\theta)\bigr)+o(1)$, y el límite existiría si y solo si ese cociente no depende de $\theta$. No he comprobado esta deducción en detalle.

Lo que sí es un cálculo directo de la fórmula de $\theta$: entre $10^6$ y $10^{10}$, $\theta(x)$ solo recorre $[0{,}6356;\,0{,}6509]$ (el mínimo está en $x=e^{e^e}\approx3{,}8\cdot10^6$), y completar un periodo desde $10^6$ exigiría llegar a $x\approx10^{152\,196}$. Por eso ningún cálculo factible puede ver esa dependencia de la fase. Dentro de ese marco (c), la subida observada no se debe a la fase sino a los términos $o(1)$.

## 7. Qué queda abierto

La existencia del límite (y su valor). Este envío solo da datos exactos nuevos y los extremos por década.

## 8. Reproducir

```
cc -O3 -o vA vA.c -lpthread && ./vA 10000000000 63312287507 8
cc -O3 -o vB vB.c && ./vB 10000000000 63312287507
python3 vC.py 1000 c.txt
```

Para la comprobación 6 usé `vA2`, que es `vA.c` con una sola línea cambiada: los puntos de evaluación se leen de la línea de órdenes (`./vA2 10000000000 63312287507 8 10168541 86133490 100054243 960724576 1029994379 9999618160`).

### vA.c
```c
@@VA@@
```

### vB.c
```c
@@VB@@
```

### vC.py
```python
@@VC@@
```
