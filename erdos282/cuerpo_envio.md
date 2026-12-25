# Erdős #282: el algoritmo voraz impar termina para todo $7/b$ y todo $8/b$ con $b$ impar, $b\le 2\cdot10^9$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos282 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial, computacional (verificación finita exhaustiva con dos implementaciones independientes). **No** decide #282. Es el mismo tipo de resultado que el envío verificado de Md Mahfooz (9fqjfk) para $6/b$ hasta $3\cdot10^7$, ahora para los numeradores $7$ y $8$ y hasta $2\cdot10^9$.

**Lo nuevo es** la verificación exhaustiva de $7/b$ y $8/b$ para todo $b$ impar hasta $2\cdot10^9$, cuando antes solo se había publicado $b<10^4$ (en el artículo del sitio). Incluye la terminación certificada de las $1\,857\,142\,850$ fracciones, sus listas de récords (máximos de 37 y 40 términos), la distribución exacta de longitudes y el numerador máximo. Ninguno de estos valores aparece en OEIS ni en los repositorios de otros participantes. No reclamo lo que ya era público: el seguimiento modular de los numeradores (Brown, Eppstein; usado también por el sitio, Mahfooz y rolottr), la reducción a $x<2/3$ (informe del sitio), la paridad (Pihko), los barridos de $5/b$ y $6/b$ (rolottr, Mahfooz) y todo $a/b$ con $b<10^4$ (sitio). Los datos de $3/b$ y $4/b$ van aparte y sin reclamar novedad.

## 1. Enunciado y notación

Para $x\in(0,1)$ racional con denominador impar, el algoritmo voraz impar elige en cada paso el menor impar $n$ no usado antes con $n\ge 1/x$ y sigue con $x-1/n$. Erdős #282 (pregunta de Stein) pide saber si siempre termina. $L(x)$ es el número de términos.

Un paso **sin** la regla de «no usado», sobre un resto reducido $a/b$ con $b$ impar y $a\ge2$: sea $r=b\bmod 2a$ y
$$c=\begin{cases}a-r,& r<a,\\ 3a-r,& r>a,\end{cases}\qquad n=\frac{b+c}{a},\qquad g=\gcd(c,bn),\qquad a'=\frac cg,\qquad b'=\frac{bn}{g}=\frac{b(b+c)}{ag}.$$
El resto siguiente es $a'/b'$. Si el numerador vale $1$, el resto $1/b$ es el último término. Llamo $a_0,a_1,\dots$ a los numeradores de los restos.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/282, julio de 2026): todo $a/b$ con $b$ impar $\le 999$ termina; reducción a $x<2/3$ (lema 1).
- **Artículo del sitio** (/day/282-odd-greedy-after-the-factorial-runs-out, 9-11-2026): todo $a/b$ con $b$ impar $<10^4$ termina, y las familias $3/(N!-1)$, $3/(2\cdot N!-1)$ para $3\le N\le3000$. Su revisión bibliográfica no halló rangos exhaustivos mayores; el mayor ajeno era el repositorio Ashutosh0x/jsp-000240-odd-greedy ($b\le199$ para todo $a$; $a=2,3$ hasta $b\le10^4$).
- **Mahfooz** (9fqjfk, VERIFIED; OEIS A401318): récords de longitud de $6/b$ hasta $3\cdot10^7$; el árbitro llegó a $3\cdot10^8$.
- **rolottr/erdos-282-odd-greedy-frontier** (GitHub, 24-12-2026): $5/b$ hasta $2\cdot10^9$ y $6/b$ hasta $3\cdot10^9$. No trata $7/b$ ni $8/b$ (revisado de nuevo antes de enviar: un único commit).
- **OEIS**: A030541–A030546 y A031285 (Broadhurst) siguen fracciones concretas de numerador $2,\dots,6$. Ninguna secuencia contiene los récords de abajo (busqué varias ventanas de las dos listas, con y sin $b=9$, y los valores $1\,535\,775\,907$ y $1\,190\,203\,451$).
- **Brown** (MathPages kmath478) explicó la «escalera» de numeradores $n\to n+1$ y citó una búsqueda de Bailey sin rango conocido. **Eppstein (1997)**, «Odd Greediness and 3/179», construyó por clases residuales fracciones $7/x$ con numeradores $7,8,\dots,38$ y $x$ de 25 cifras: son construcciones, no un barrido.
- **Pihko** (Fibonacci Quart. 39, 2001, 221–227): los numeradores alternan de paridad, luego $L(a/b)\equiv a\pmod 2$. Pihko (2010) generalizó la escalera de Brown a la familia $b=2k+1$, $k=-1+t\,a(a+1)\cdots(a+n)$, en la que los numeradores suben al menos hasta $a+n$. Louwsma–Martino (Integers 25, 2025) clasifican las expansiones de longitud 2.
- **No encontré** ningún barrido exhaustivo de $7/b$ u $8/b$ más allá de $b<10^4$. Fuentes: envíos y artículos del sitio y su repositorio pw/erdosproblemaday-verification (carpeta 282), la tabla de MathMining (un único envío sobre #282, el de Mahfooz), la wiki de plasma-ai/erdos (#282 abierto, sin reclamaciones), repositorios de GitHub («erdos 282», «odd greedy», etc.), OEIS y la web. La búsqueda de **código** de GitHub respondió HTTP 429 (límite de uso) en todos los intentos; no pude hacerla.

## 3. Resultados

### Resultado 1 (d): $7/b$

Para **todo** $b$ impar con $7<b\le 2\cdot10^9$ el algoritmo termina en $7/b$. Si $7\mid b$ es trivial ($7/b=1/(b/7)$); las demás son $857\,142\,854$ fracciones: $7/9$, que da 7 términos $(7,4,11,32,37,2,1)$ con la regla de «no usado» (cálculo exacto), y $857\,142\,853$ con $11\le b\le2\cdot10^9$. La longitud máxima es $37$ y la alcanzan exactamente 2 fracciones, $7/1\,535\,775\,907$ y $7/1\,646\,049\,637$, con la misma forma de escalera.

Récords para $b>7$ (el menor $b$ con más términos que todos los anteriores):

| $b$ | $L$ | numeradores $a_0,a_1,\dots$ |
|---:|---:|:---|
| 9 (\*) | 7 | 7, 4, 11, 32, 37, 2, 1 |
| 65 | 9 | 7, 12, 17, 24, 31, 8, 3, 2, 1 |
| 487 | 11 | 7, 10, 13, 16, 19, 22, 25, 38, 25, 44, 1 |
| 1 387 | 13 | 7, 6, 5, 6, …, 11, 4, 7, 2, 1 |
| 1 597 | 15 | 7, 6, 5, 6, …, 14, 3, 2, 1 |
| 2 927 | 17 | 7, 6, 5, 6, …, 18, 1 |
| 33 727 | 19 | 7, 6, 5, 6, …, 17, 26, 5, 2, 1 |
| 46 811 | 21 | 7, 12, 17, 22, 27, 32, 37, 6, 11, 20, 7, 10, 17, 28, 23, 32, 25, 22, 13, 2, 1 |
| 271 867 | 23 | 7, 6, 5, 6, …, 20, 3, 4, 5, 2, 1 |
| 1 617 713 | 25 | 7, 8, …, 25, 2, 3, 4, 5, 2, 1 |
| 1 851 137 | 29 | 7, 6, 5, 6, …, 30, 1 |
| 9 071 369 | 31 | 7, 8, …, 33, 2, 3, 4, 1 |
| 55 752 817 | 35 | 7, 6, 5, 6, …, 33, 2, 3, 4, 1 |
| 1 535 775 907 | 37 | 7, 6, 5, 6, …, 37, 2, 1 |

(\*) con la regla de «no usado» (cálculo exacto con fracciones).

«…» abrevia una escalera de pasos $+1$. Menor $b>7$ para las longitudes que no son récord: $L=3$: 13; $5$: 11; $27$: 3 957 157; $33$: 225 600 887 (y $L=7$ aparece por primera vez entre $b\ge11$ en $b=39$).

Distribución exacta de $L(7/b)$, $11\le b\le 2\cdot10^9$ ($b$ impar, $7\nmid b$):

| $L$ | fracciones | $L$ | fracciones | $L$ | fracciones |
|---:|---:|---:|---:|---:|---:|
| 3 | 593 385 045 | 15 | 649 938 | 27 | 443 |
| 5 | 146 603 891 | 17 | 173 512 | 29 | 302 |
| 7 | 99 825 453 | 19 | 90 497 | 31 | 32 |
| 9 | 10 331 446 | 21 | 32 903 | 33 | 16 |
| 11 | 4 736 656 | 23 | 9 344 | 35 | 6 |
| 13 | 1 301 898 | 25 | 1 469 | 37 | 2 |

El mayor numerador que aparece es $12\,746$, en $7/1\,666\,849\,277$ (25 términos).

### Resultado 2 (d): $8/b$

Para **todo** $b$ impar con $8<b\le 2\cdot10^9$ el algoritmo termina en $8/b$. Son $999\,999\,996$ fracciones: $8/9$ (8 términos, $8,5,16,67,32,37,2,1$) y $8/11$ (6 términos, $8,13,32,59,4,1$), ambas con la regla, y $999\,999\,994$ con $13\le b\le 2\cdot10^9$. La longitud máxima es $40$, alcanzada solo por $8/1\,190\,203\,451$.

Récords para $b>8$:

| $b$ | $L$ | numeradores $a_0,a_1,\dots$ |
|---:|---:|:---|
| 9 (\*) | 8 | 8, 5, 16, 67, 32, 37, 2, 1 |
| 127 | 10 | 8, 9, 10, 11, 20, 21, 16, 11, 6, 1 |
| 411 | 14 | 8, 13, 2, 3, …, 12, 1 |
| 5 179 | 16 | 8, 13, 18, 23, 42, 61, 48, 83, 20, 13, 2, 3, 4, 5, 2, 1 |
| 59 691 | 18 | 8, 13, 2, 3, …, 16, 1 |
| 116 891 | 22 | 8, 13, 2, 3, …, 17, 2, 3, 4, 1 |
| 505 851 | 24 | 8, 13, 2, 3, …, 17, 26, 51, 52, 7, 2, 1 |
| 789 771 | 26 | 8, 13, 2, 3, …, 20, 3, 4, 5, 2, 1 |
| 3 101 051 | 32 | 8, 13, 2, 3, …, 25, 2, 3, 4, 5, 2, 1 |
| 14 774 651 | 36 | 8, 13, 2, 3, …, 32, 3, 2, 1 |
| 1 190 203 451 | 40 | 8, 13, 2, 3, …, 37, 2, 1 |

(\*) con la regla de «no usado» (cálculo exacto con fracciones).

Menor $b>8$ para las longitudes que no son récord: $L=2$: 15; $4$: 13; $6$: 11; $12$: 1 177; $20$: 152 651; $28$: 27 992 233; $30$: 80 987 833; $34$: 780 494 399; $38$: 1 899 061 611 (entre $b\ge13$, $L=6$ y $L=8$ aparecen por primera vez en $31$ y $51$).

Distribución exacta de $L(8/b)$, $13\le b\le 2\cdot10^9$:

| $L$ | fracciones | $L$ | fracciones | $L$ | fracciones |
|---:|---:|---:|---:|---:|---:|
| 2 | 280 502 830 | 16 | 122 939 | 30 | 21 |
| 4 | 440 270 238 | 18 | 45 873 | 32 | 82 |
| 6 | 187 602 976 | 20 | 16 115 | 34 | 3 |
| 8 | 75 960 429 | 22 | 11 448 | 36 | 4 |
| 10 | 12 462 055 | 24 | 3 405 | 38 | 1 |
| 12 | 2 319 423 | 26 | 932 | 40 | 1 |
| 14 | 681 130 | 28 | 89 |  |  |

El mayor numerador es $4\,580$, en $8/1\,527\,696\,139$ (18 términos).

**Observación (d).** Todos los récords a partir de 13 términos ($7/b$) o 14 ($8/b$), salvo $7/46\,811$ y $8/5\,179$, contienen una escalera de Brown de al menos 6 pasos $+1$: en los dos récords máximos los numeradores suben de uno en uno hasta $37$. Encaja con las construcciones de Eppstein, que con denominadores de 25 cifras llegan a $38$.

### Datos adicionales (d): $3/b$ y $4/b$ con $b\le10^9$ (no afirmo que sean nuevos)

Con el mismo barrido doble, el algoritmo termina en todo $3/b$ con $b$ impar, $3<b\le10^9$ (si $3\mid b$ es trivial), y en todo $4/b$ con $b$ impar, $4<b\le10^9$. Coinciden la cuenta exacta, el histograma, el menor $b$ de cada longitud y el numerador máximo; aquí no calculé la suma de control por $b$. Son $333\,333\,332$ y $499\,999\,997$ fracciones, más $4/5$ (6 términos con la regla).
Récords ($b$: $L$) de $3/b$: 5: 3, 17: 5, 89: 7, 107: 11, 179: 19, 2879: 21, 21599: 25, 46547: 29, 1104317: 35, 11994317: 37, 32854949: 39, 806733197: 41. El máximo, 41, lo alcanzan 2 fracciones.
Récords de $4/b$: 5: 6, 13: 10, 551: 12, 599: 14, 719: 18, 2399: 20, 9637: 24, 538199: 28, 4518671: 32, 7560599: 34, 186788999: 36, 195392399: 40. El máximo, 40, solo lo alcanza $4/195\,392\,399$.
$3/179$ (Wagon), $3/46547$ (A030543) y $4/538199$ (A030542) ya eran conocidos. Los $3/b$ son los más estudiados, y la búsqueda de Bailey citada por Brown no tiene rango publicado, así que no afirmo novedad para estas dos listas.

## 4. Pruebas de los lemas

**Lema 1 (a; del informe del sitio).** Si $0<a/b<2/3$, el algoritmo sin la regla de «no usado» elige denominadores estrictamente crecientes, así que coincide con el de #282.
*Prueba.* Si se elige $n=3$, el resto es $<2/3-1/3=1/3$, y el siguiente denominador es $\ge5$. Si $n\ge5$, por minimalidad $x<1/(n-2)$, luego $x-1/n<2/(n(n-2))\le 1/n$ y el siguiente denominador es $>n$. $\square$

Así cubre $7/b$ con $b\ge11$ y $8/b$ con $b\ge13$. $7/9$, $8/9$ y $8/11$ se calcularon con la regla y fracciones exactas.

**Lema 2 (a; un paso).** Con la notación de §1: $r$ es impar, $r\ne a$, $1\le c\le 2a-1$, $n$ es el menor impar con $an\ge b$, $bn$ es impar y $a'/b'$ es el resto reducido. Además, dado $c$, $g$ solo depende de $b \bmod ac$.
*Prueba.* $b=2aq+r$ con $b$ impar, luego $r$ impar; $r=a$ daría $a\mid b$. El menor impar $\ge b/a$ es $2q+1$ si $r<a$ y $2q+3$ si $r>a$, y $c=an-b$ vale $a-r$ o $3a-r$. El resto es $a/b-1/n=c/(bn)$. Como $\gcd(c,bn)=g$, la reducción da $a'/b'$. Si $b\equiv u\pmod{ac}$, entonces $b(b+c)-u(u+c)=(b-u)(b+u+c)$ es múltiplo de $ac$; como $a$ divide a $b(b+c)=abn$ y a $u(u+c)$, se tiene $bn\equiv u(u+c)/a\pmod c$. $\square$

**Lema 3 (a; seguimiento modular).** Sea $d=ag$, que divide a $b(b+c)$.
(i) Si $y\equiv b\pmod K$ y $d\mid K$, entonces $d$ divide a $z=y(y+c)\bmod K$ y $z/d\equiv b'\pmod{K/d}$.
(ii) Si $x\equiv b\pmod{p^e}$ y $v=v_p(d)\le e$, con $d=p^vu$, entonces $p^v$ divide a $z=x(x+c)\bmod p^e$ y $(z/p^v)\,u^{-1}\equiv b'\pmod{p^{e-v}}$.
*Prueba.* (i) $z=b(b+c)+Kj$ con $j$ entero, y $d$ divide a los dos sumandos. (ii) $z\equiv b(b+c)\pmod{p^e}$ y $p^v\mid b(b+c)$, luego $p^v\mid z$ y $z/p^v\equiv b(b+c)/p^v=u\,b'\pmod{p^{e-v}}$; $u$ es invertible módulo $p$. $\square$

Por tanto los numeradores de $a/b$ se calculan con $b$ módulo un número adecuado, sin escribir nunca los denominadores, que crecen de forma doblemente exponencial. Si el módulo restante no es divisible por $2a$, $ac$ o $d$, o falta precisión en un primo, el programa lo detecta y pasa a un nivel mayor; nunca adivina. Si llega a $a=1$, la terminación de esa fracción queda **probada**, no solo observada.

**Lema 4 (a; paridad, Pihko 2001).** $a'\equiv a+1\pmod 2$, luego $L(a/b)\equiv a\pmod 2$.
*Prueba.* $c=an-b$ con $n,b$ impares da $c\equiv a+1$, y $g\mid bn$ es impar. Si $a_{L-1}=1$, entonces $1\equiv a+L-1$. $\square$

## 5. Método y comprobaciones

- **A** (`ptrack.c`, C): guarda $b_t\bmod p^{e_p}$ para cada primo por separado (lema 3 (ii)), con inversos modulares y control de la precisión de cada primo. Tres niveles: primos $\le31$, $\le251$, $<8192$.
- **B** (`cshrink.c`, C, escrito aparte): un módulo compuesto que se divide por $d$ en cada paso (lema 3 (i)), sin inversos. Dos niveles: $K_0\approx2^{60.5}$ y $K_0\approx2^{105.4}$. Los $b$ que no resuelve van a C.
- **C** (`cert_big.py`, Python): el método de B con enteros de precisión arbitraria; agranda el módulo (más primos o más exponente) hasta que basta.
- **R** (`exact_ref.py`, Python): la definición literal con `Fraction`, la regla de «no usado» incluida.

Comprobaciones:
1. R y A dan la **misma sucesión completa** de numeradores para todo $b\le2500$ ($1067$ fracciones $7/b$ y $1244$ fracciones $8/b$ con $b\ge11$, $13$). R da además $7/9$, $8/9$ y $8/11$.
2. A y B+C dan la misma sucesión completa para todo $b\le10^6$ ($428\,567$ y $499\,994$ fracciones), comparadas línea a línea.
3. En todo el rango hasta $2\cdot10^9$: A y B+C coinciden en una **suma de control** por $b$ (suma módulo $2^{64}$ de un hash de 64 bits de $b$ y su sucesión completa de numeradores): $4\,123\,726\,632\,639\,392\,186$ en las dos para $7/b$ y $16\,179\,401\,314\,067\,091\,570$ en las dos para $8/b$. Coinciden también el histograma de longitudes, el menor $b$ de cada longitud (y por tanto los récords) y el numerador máximo. El número de fracciones coincide con la cuenta exacta de $b$ impares coprimos con el numerador. A no dejó ningún $b$ sin resolver. B dejó $3\,103\,366$ ($7/b$) y $6\,318\,748$ ($8/b$) $b$ para C, y C los resolvió todos.
4. Las sucesiones de todos los récords se recalcularon una a una con A y con C: son iguales.
5. Todas las longitudes respetan la paridad de Pihko.
6. Controles con la literatura: A y C reproducen $3/179$ (19 términos), $5/5809$ (27), $5/1\,444\,613$ (37) y $6/104\,651$ (30). A reproduce los récords de A401318 ($6/b\le3\cdot10^7$, desde $b=43$) y los de rolottr para $5/b\le2\cdot10^7$ (hasta $16\,355\,453$ con 41 términos).
7. Controles negativos (`codigo/controles/`, `datos/controles/negativos.txt`). Si se estropea el cálculo de $g$, A y B se detienen en el primer $b$ por violar un invariante (paridad, divisibilidad). Si se cambia un solo numerador en una línea de la salida de C, la suma de control deja de coincidir aunque el histograma no cambie.

Tiempo de pared en un solo hilo de un Mac compartido, con `nice`: A tarda unos 16 min para $7/b$ y unos 23 min para $8/b$; B+C, unos 5 y 10 min. Memoria: menos de 50 MB.

## 6. Qué queda abierto

- Que el algoritmo termine para **todo** $7/b$ y $8/b$ sigue abierto; esto es evidencia finita.
- (b, módulo Pihko, Fibonacci Quart. 48 (2010), teorema 2.3, citado según la revisión bibliográfica del sitio) Un certificado por un número finito de clases residuales que valga para todo $b$ no puede existir. Si la trayectoria de toda una clase queda determinada, $L$ es constante en ella. Pero la familia de Pihko, $b=2t\cdot7\cdot8\cdots(7+n)-1$, da longitudes no acotadas. Lo que sí se puede es ampliar el rango: el coste es aproximadamente proporcional al número de fracciones.
- No sé si $37$ y $40$ siguen siendo los máximos más allá de $2\cdot10^9$. La escalera de Brown sugiere que no.

## 7. Reproducir

```
cd codigo
cc -O3 -march=native -o ptrack ptrack.c
cc -O3 -march=native -o cshrink cshrink.c
ALIST="7 8" BMAX=2000000000 OUT=scan ./run_scan.sh
python3 -I merge.py scan 7 ; python3 -I merge.py scan 8
```
Con `BMAX=2000000` la prueba tarda unos segundos. Para una sola fracción: `./ptrack 8 1190203451 1190203451 -v`. La referencia exacta se ejecuta con `python3 -I exact_ref.py 7 2500`. En `datos/` están las salidas resumidas de cada bloque, con su suma de control.

### cert_min.py

Versión mínima de C para comprobar a mano cualquier fracción de las tablas (`python3 cert_min.py 7 1535775907`). Coincide con A en todos los récords y en 300 fracciones al azar con $b\le10^6$.
```python
# cert_min.py A b : numeradores del algoritmo voraz impar para A/b (b impar, 2b>3A), por el lema 3 (i)
import sys
from math import gcd
def run(A, b, K):  # devuelve la sucesion, o el divisor m que falta en K
    y, a, out = b % K, A, [A]
    while a > 1:
        if K % (2 * a): return 2 * a
        r = y % (2 * a); c = a - r if r < a else 3 * a - r
        if K % (a * c): return a * c
        u = y % (a * c); g = gcd(c, (u * (u + c) % (a * c)) // a); d = a * g
        if K % d: return d
        z = y * (y + c) % K; assert z % d == 0
        y, K, a = z // d, K // d, c // g; out.append(a)
    return out
A, b = int(sys.argv[1]), int(sys.argv[2]); assert b % 2 and gcd(A, b) == 1 and 2 * b > 3 * A
P, dep = 64, 8
while True:
    ps = [p for p in range(2, P + 1) if all(p % q for q in range(2, int(p ** .5) + 1))]
    K = 1
    for p in ps:
        e = 1
        while p ** (e + 1) <= 2 * P: e += 1
        K *= p ** (e * dep)
    s = run(A, b, K)
    if isinstance(s, list): print(b, len(s), ",".join(map(str, s))); break
    for p in ps:
        while s % p == 0: s //= p
    if s > 1: P *= 2      # falta un primo mayor que P
    else: dep *= 2        # falta exponente
```
