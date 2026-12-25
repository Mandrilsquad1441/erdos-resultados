# Erdős #684: $f(n)\le(3{,}6952+o(1))(\log n)^2$, mejorando la constante $24/(\pi^2-6)\approx6{,}2022$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos684 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial: mejora la constante de la cota superior asintótica de APSSV, con la misma dependencia (el teorema de los números primos). **No** cambia el orden $(\log n)^2$, que sigue lejos de las cotas inferiores conocidas.

## 1. Enunciado y notación

Para $0\le k\le n$ sea $u(n,k)=\prod_{p\le k}p^{v_p(\binom nk)}$, y $f(n)$ el menor $k$ con $u(n,k)>n^2$. Erdős pide cotas para $f(n)$.

Escribo $\lambda=\log n$, $r_p=n\bmod p$, $a_p=p-r_p\in[1,p]$ y $\theta(x)=\sum_{p\le x}\log p$. Para $0\le y<1$ y $t\ge1$ defino
$$U_t(y)=\bigcup_{j\ge2}\Big(\frac yj,\ \frac1{j+t-1}\Big]\subset(0,1],\qquad \mu_t(y)=|U_t(y)|,\qquad S(y)=\sum_{t\ge1}\mu_t(y)^2,\qquad C^*(y)=\frac{4(1-y)}{S(y)}.$$
Un punto $s\in(0,1]$ está en $U_t(y)$ si y solo si hay al menos $t$ enteros $j\ge2$ con $y<js\le1$ (lema 7). Escribo $S_T(y)=\sum_{t\le T}\mu_t(y)^2$ y $C_T(y)=4(1-y)/S_T(y)\ge C^*(y)$.

## 2. Qué se sabía (búsqueda del 25-12-2026; última comprobación de GitHub y del sitio a las 16:21 UTC)

- **APSSV** (arXiv:2603.29961, teorema 2.1): $f(n)\le\big(\tfrac{24}{\pi^2-6}+o(1)\big)(\log n)^2$, con $24/(\pi^2-6)=6{,}20218\ldots$. La prueba promedia $\log u(n,k)$ sobre todos los $k\le Y$ y usa el TNP. El enunciado de Formal Conjectures usa la constante $514$. También dan $f(n)>(\tfrac12-o(1))\log n$ infinitas veces.
- **Cotas inferiores y casi todo $n$:** Bae (arXiv:2604.23784v3): $f(n)\ge(\tfrac12-o(1))\log n\cdot\frac{\log\log n}{\log\log\log n}$ infinitas veces. Li (arXiv:2606.08216): $f(n)\sim c\log n$, $c\approx4{,}7305$, para casi todo $n$.
- **Informe del sitio** (/report/684, 31-10-2026): reproduce la constante superior $24/(\pi^2-6)$ y estudia la constante inferior. **Envíos del sitio:** aztvzm (thealex9817, tabla de $f$ hasta $2\cdot10^6$) y qdxpxx (David Balsa, tabla hasta $5\cdot10^6$). Ninguno toca la constante superior.
- **Formalizaciones en Lean** (gotrevor/binomial-thresholds, AItoBit/erdos-684-elementary-bounds): constantes relajadas. Ambas citan $6{,}20219$ como la constante fina.
- **Otros repositorios** (revisados a las 17:25 CET): `QuanyuTang/erdos-problem-684-note` (enero de 2026) prueba $f(n)\le n^{12/17+\varepsilon}$, más débil que APSSV. `jidodat/erdos684-lean` formaliza en Lean las cotas inferiores de Bae. Ninguno trata la constante de $(\log n)^2$.
- **No encontré ninguna mejora de $24/(\pi^2-6)$.** Busqué en GitHub: repositorios «erdos 684» ordenados por actualización (16:21 UTC; el más reciente es davidbp87-droid/erdos-684-f-table-5m, solo una tabla) y código («6.20219», «24/(pi^2-6)» junto a 684). También en arXiv (búsquedas «Problem 684» y Erdős/binomial/small prime), en la wiki de plasma-ai/erdos (E0684 da $24/(\pi^2-6)$ como la mejor cota), en /problem/684 de este sitio, releída a las 16:21 UTC, con sus dos envíos, y en MathMining (15:59 UTC; dos filas para #684: las dos tablas).

## 3. Resultados

### Teorema 1 (b: módulo el teorema de los números primos)

Sean $0\le y<1$ y $\varepsilon>0$. Para todo $n\ge n_0(y,\varepsilon)$, con $Y=\lfloor(C^*(y)+\varepsilon)(\log n)^2\rfloor$, la media de $\log u(n,k)$ sobre los enteros $k\in(yY,Y]$ es mayor que $2\log n$. En particular,
$$f(n)\le\big(C^*(y)+\varepsilon\big)(\log n)^2 .$$

**Control:** con $y=0$ se tiene $U_t(0)=(0,\frac1{t+1}]$, $\mu_t=\frac1{t+1}$ y $S(0)=\frac{\pi^2}6-1$. Así $C^*(0)=\frac{24}{\pi^2-6}$: es exactamente la constante de APSSV.

### Corolario 2 (b + d)

$$f(n)\le(3{,}6952+o(1))(\log n)^2 .$$
La razón es que $C^*(3/4)\le C_{4000}(3/4)<36952/10000$. Esta última desigualdad se comprueba con aritmética racional exacta, y dos programas independientes dan el mismo racional $S_{4000}(3/4)$. La constante baja de $6{,}2022$ a $3{,}6952$, un 40 % menos. Los primeros valores son $\mu_1(\tfrac34)=\tfrac{11}{24}$, $\mu_2=\tfrac{289}{1680}$ y $\mu_3=\tfrac{11213}{110880}$. Por ejemplo, $U_1(\tfrac34)=(\tfrac38,\tfrac12]\cup(0,\tfrac13]$, porque los intervalos con $j\ge3$ se encadenan.

Valores de $C_{600}(y)$, que son cotas superiores de $C^*(y)$:

| $y$ | 0 | 0,50 | 0,60 | 0,70 | 0,749 | **0,75** | 0,751 | 0,80 | 0,90 |
|---|---|---|---|---|---|---|---|---|---|
| $C_{600}(y)$ | 6,2182 | 4,1384 | 3,9141 | 3,7306 | 3,6977 | **3,6964** | 3,6982 | 3,7658 | 4,4556 |

La cola omitida es $\sum_{t>T}\mu_t^2\approx(1-y)^2/T$. Con ella, el valor límite estimado es $C^*(3/4)\approx3{,}6950$ (c).

### Resultado 3 (d): la cadena con primos reales

La proposición 6 (abajo) da, para cada $n$, una cota inferior $B$ de la media que solo depende de $\log(n+H)$. Dos programas la calculan con los primos reales:

| $\lambda_0$ | $y$ | $C$ | $Y$ | $B/(2\lambda_0)$ |
|---|---|---|---|---|
| 300 | 3/4 | 3,7 / 4,0 | 333 000 / 360 000 | 0,9413 / **1,0189** |
| 1000 | 3/4 | 3,7 / 3,8 / 4,0 | 3,7·10⁶ / 3,8·10⁶ / 4·10⁶ | 0,9834 / **1,0105** / **1,0629** |
| 2000 | 3/4 | 3,7 / 3,8 | 1,48·10⁷ / 1,52·10⁷ | 0,9924 / **1,0193** |
| 1000 | 0 (APSSV) | 6,2 / 6,5 | 6,2·10⁶ / 6,5·10⁶ | 0,9952 / **1,0437** |

Como $B$ decrece con $\log(n+H)$, cada valor mayor que 1 implica que $f(n)\le Y$ para todo $n$ con $Y\le n$ y $\log(n+H)\le\lambda_0$. Por ejemplo, $f(n)\le 15\,200\,000$ para todo $n\in[1{,}52\cdot10^7,\ e^{2000}-22\,800]$; cerca de $e^{2000}$ eso es $\approx3{,}8(\log n)^2$. Con $y=0$ (la ventana $[1,Y]$ de APSSV), la misma cadena no basta con $C=6{,}2$ y sí con $C=6{,}5$ en $\lambda_0=1000$. Los programas calculan en coma flotante de doble precisión, con un margen del 1 %, y coinciden en 4 decimales en los 9 casos.

**Lo nuevo es** la constante $3{,}6952$ en lugar de $24/(\pi^2-6)\approx6{,}2022$. Se obtiene con dos cambios en el argumento de APSSV. El primero: promediar $\log u(n,k)$ solo sobre la ventana $k\in(\tfrac34Y,Y]$. El segundo: contar exactamente cuántos $k=jp-i$ ($j\ge2$) de la ventana tienen acarreo en $p$, en vez de la descomposición $\lfloor Y/p\rfloor-1=\sum_{j\ge2}\mathbf 1(p\le Y/j)$. Esto da la fórmula general $C^*(y)=4(1-y)/\sum_t\mu_t(y)^2$, que recupera APSSV en $y=0$. También es nueva la cota explícita con primos reales del resultado 3.

## 4. Pruebas

Fijo $y$ y $C>C^*(y)$, y tomo $Y=\lfloor C\lambda^2\rfloor$, $H=\lceil3Y/\lambda\rceil$ y $\ell=\lfloor yY\rfloor+H$. Sean $K=\{k\in\mathbb Z:\ yY<k\le Y\}$, $N=|K|$, $K'=\{m\in\mathbb Z:\ \ell<m\le Y\}$ y $\lambda'=\log(n+H)$. Supongo $n\ge Y$.

**Lema 1 (a).** Si $p\le k\le n$, entonces $v_p\binom nk\ge\mathbf 1(k\bmod p>r_p)$.
*Prueba.* Por Legendre, $v_p\binom nk=\sum_{a\ge1}\big(\lfloor n/p^a\rfloor-\lfloor k/p^a\rfloor-\lfloor (n-k)/p^a\rfloor\big)$, y cada sumando vale 0 o 1. Sean $k\bmod p=r'$ y $r=r_p$. El sumando $a=1$ es $\big(r'+((n-k)\bmod p)-r\big)/p$. Si $r'\le r$, entonces $(n-k)\bmod p=r-r'$ y el sumando vale 0. Si $r'>r$, entonces $(n-k)\bmod p=r-r'+p$ y el sumando vale 1. $\square$

**Lema 2 (a, identidad).** Para $p\le Y$ y $c_p(i)=\#\{j\ge2:\ jp-i\in K\}$:
$$\sum_{k\in K,\ k\ge p}\mathbf 1(k\bmod p>r_p)=\sum_{i=1}^{a_p-1}c_p(i).$$
*Prueba.* $k\bmod p>r_p=p-a_p$ equivale a $k\equiv-i\pmod p$ con $1\le i\le a_p-1$, y estas clases son distintas y no nulas. Un $k\ge p$ con $k\equiv -i$ es $k=jp-i$ con $j\ge2$. $\square$

Por los lemas 1 y 2, como $k\le Y$:
$$\sum_{k\in K}\log u(n,k)\ \ge\ \sum_{p\le Y}\log p\sum_{i=1}^{a_p-1}c_p(i).$$

**Lema 3 (a, desplazamiento).** Sea $c'_p=\#\{j\ge2:\ jp\in K'\}$. Si $1\le i\le H$, entonces $c_p(i)\ge c'_p$.
*Prueba.* Si $\ell<jp\le Y$, entonces $\lfloor yY\rfloor<jp-i\le Y-1$, luego $jp-i\in K$. $\square$

Por tanto $\sum_{k\in K}\log u(n,k)\ge\sum_{p}\log p\cdot c'_p\cdot\min(a_p-1,H)$.

**Lema 4 (a, capacidad; es el de APSSV).** Para todo $i\ge1$: $\sum_{p:\ a_p\le i}\log p\le\sum_{m=1}^{i}\log(n+m)\le i\log(n+i)$.
*Prueba.* Si $a_p\le i$, entonces $p\mid n+a_p$, que es un factor de $P_i=\prod_{m=1}^i(n+m)$. El producto de primos distintos que dividen a $P_i$ es a lo sumo $P_i$. $\square$

**Lema 5 (a, capas).** Sea $\theta_t=\sum_{p\le Y:\ c'_p\ge t}\log p$. Entonces
$$\sum_p\log p\cdot c'_p\min(a_p-1,H)\ \ge\ \sum_{t\ge1}\sum_{i=1}^{H}(\theta_t-i\lambda')_+ .$$
*Prueba.* $c'_p\min(a_p-1,H)=\sum_{t=1}^{c'_p}\sum_{i=1}^H\mathbf 1(a_p>i)$. Luego el lado izquierdo es $\sum_t\sum_{i\le H}\big(\theta_t-\sum_{p:\,c'_p\ge t,\,a_p\le i}\log p\big)$. Por el lema 4, la suma interior es a lo sumo $\min(\theta_t,i\lambda')$. $\square$

**Proposición 6 (a).** Para todo $n\ge Y$:
$$\frac1N\sum_{k\in K}\log u(n,k)\ \ge\ B:=\frac1N\sum_{t\ge1}\sum_{i=1}^H(\theta_t-i\lambda')_+ .$$
Si $B>2\log n$, algún $k\in K$ cumple $u(n,k)>n^2$, y entonces $f(n)\le Y$. $B$ solo depende de $n$ a través de $\lambda'$, y es no creciente en $\lambda'$. $\square$

**Lema 7 (a).** $c'_p\ge t$ si y solo si $p\in\bigcup_{j\ge2}\big(\ell/j,\ Y/(j+t-1)\big]$. Es decir, $p/Y\in U_t(\ell/Y)$.
*Prueba.* Los $j\ge2$ con $\ell<jp\le Y$ forman un bloque de enteros consecutivos que empieza en $j_0=\max(2,\lfloor \ell/p\rfloor+1)$. Hay al menos $t$ si y solo si $(j_0+t-1)p\le Y$. Esto equivale a que exista algún $j\ge2$ con $jp>\ell$ y $(j+t-1)p\le Y$. $\square$

**Prueba del teorema 1 (b).** Sea $y'=\ell/Y=y+O(1/\lambda)$, y fijo $T$ y $\delta\in(0,1)$.

(i) $U_t(y')\cap[\delta,1]$ es una unión de a lo sumo $1/\delta+1$ intervalos. Por el TNP, $\theta(Yb)-\theta(Ya)=Y(b-a)+o(Y)$ uniformemente para $\delta\le a\le b\le1$. Por el lema 7, $\theta_t\ge Y\,|U_t(y')\cap[\delta,1]|-o(Y)$.

(ii) $(U_t(y)\cap[\delta,1])\setminus U_t(y')\subset\bigcup_{j\le1/\delta}(y/j,y'/j]$, que mide a lo sumo $(y'-y)(1+\log\frac1\delta)\to0$. Así, para $t\le T$ y $n$ grande, $\theta_t\ge Y(\mu_t(y)-2\delta)$.

(iii) No hay truncamiento en $H$: $c'_p\ge1$ exige $2p\le Y$, luego $\theta_t\le\theta(Y/2)<0{,}6\,Y$ para $Y$ grande, y $\theta_t/\lambda'<H$. Para $x=\theta/\lambda'$ y $m=\lfloor x\rfloor$ se tiene $\sum_{i\ge1}(\theta-i\lambda')_+=\lambda'(mx-\tfrac{m(m+1)}2)\ge\lambda'(\tfrac{x^2}2-\tfrac x2)$. Es decir, $\sum_{i\le H}(\theta_t-i\lambda')_+\ge\frac{\theta_t^2}{2\lambda'}-\frac{\theta_t}2$.

(iv) Como $N\le(1-y)Y+1$, $\lambda'=\lambda+o(1)$ y $\theta_t\le Y$:
$$B\ \ge\ \frac1N\sum_{t\le T}\Big(\frac{\theta_t^2}{2\lambda'}-\frac{\theta_t}2\Big)\ \ge\ (1+o(1))\frac{Y\sum_{t\le T}(\mu_t(y)-2\delta)_+^2}{2(1-y)\lambda}-O(T).$$
Esto es $(1+o(1))\,\frac{C\,\lambda}{2(1-y)}\big(S_T(y)-4T\delta\big)-O(T)$. Como $C>4(1-y)/S(y)$, elijo $T$ con $C\,S_T(y)>4(1-y)(1+2\eta)$ y después $\delta$ pequeño. Queda $B\ge(2+\eta)\lambda-O(T)>2\lambda$ para $n$ grande, y la proposición 6 da $f(n)\le Y$. $\square$

El corolario 2 sale de aplicar el teorema con $y=3/4$ y $\varepsilon=3{,}6952-C^*(3/4)>0$.

## 5. Método y comprobaciones

1. **Constante, dos programas exactos (`Fraction`).** `constante_union.py` calcula cada $\mu_t$ como la medida de la unión de los intervalos $(y/j,1/(j+t-1)]$. Para $j\ge\lceil yt/(1-y)\rceil$ esos intervalos se encadenan en $(0,1/(J_0+t-1)]$. `constante_barrido.py` no usa esa caracterización: parte $(0,1]$ por los puntos $y/j$ y $1/j$ y cuenta directamente $\#\{j\ge2: y<js\le1\}$ en cada tramo. `comparar_constantes.py` comprueba que los dos dan **el mismo racional** $S_{4000}(y)$ para $y=0$ y $y=3/4$, que $S_{4000}(0)=\sum_{t\le4000}(t+1)^{-2}$ (control APSSV) y que $C_{4000}(3/4)<36952/10000$.
2. **Elección de $y$.** Recorrí $y=k/100$ y $y=k/1000$ cerca de $0{,}75$ con $T=600$. El mínimo está en $3/4$ (tabla del §3). Una búsqueda aleatoria de unos 3 minutos (23 600 pasos) sobre densidades escalonadas de 40 pasos (la versión ponderada del mismo argumento) no mejoró la densidad uniforme en $[3/4,1]$. No demuestro que $3/4$ sea óptimo (c).
3. **Cadena de desigualdades, fuerza bruta** (`comprobar_cadena.py`). Para 15 pares $(n,Y)$, con $Y\in\{60,120,240\}$, $n$ aleatorios cerca de $10^{15}$ y $n$ adversarios, el programa calcula con exactitud entera $\sum_k\log u(n,k)$ (Legendre). Los adversarios son $n+1$ divisible por todos los primos de $(Y/8,Y]$ y $n=M-1$ con $M=\prod_{p\le Y/4}p^{e_p}$. También calcula la suma de nivel 1, la identidad del lema 2, la cota del lema 3, el lema 4 para todo $i\le H$ y $B$, y comprueba cada desigualdad. Todas se cumplen. El lema 2 se cumple con igualdad. Con $Y$ tan pequeño, $B$ es casi 0: esto comprueba la lógica, no la constante.
4. **$B$ con primos reales, dos programas.** `cota_explicita.c` usa un histograma de $c'_p$ y la forma cerrada $m\theta-\lambda'\frac{m(m+1)}2$. `cota_explicita_b.py` calcula $\theta_t$ como suma de $\log p$ sobre la unión de los intervalos del lema 7, con sumas prefijas, y suma $(\theta_t-i\lambda')_+$ término a término. Los dos coinciden en 4 decimales en los 9 casos del resultado 3. El caso $y=0$ reproduce el umbral de APSSV ($6{,}2$ no basta en $\lambda_0=1000$, $6{,}5$ sí).
5. **Novedad:** las búsquedas del §2, repetidas a las 16:21 UTC del 25-12-2026.

6. **Comprobación independiente** (Claude Opus 5.5).
   - Leí la prueba del §4 paso a paso: los lemas 1 a 7, la proposición 6 y el paso al límite del teorema 1, incluidas la cota $mx-\frac{m(m+1)}2\ge\frac{x^2}2-\frac x2$ y la ausencia de truncamiento en $H$. No encontré errores. Es la lectura de otro sistema de IA, no una revisión humana.
   - Escribí dos programas propios sin leer los de la carpeta. La salida está en `datos/comprobacion_independiente.txt`.
   - `codigo/comprobacion_constante.py` calcula cada $\mu_t$ de forma exacta, uniendo los intervalos $j<J_0$ y la cola encadenada. Comprueba los primeros $\mu_t$ con una rejilla literal: da $\mu_1,\mu_2,\mu_3=\frac{11}{24},\frac{289}{1680},\frac{11213}{110880}$. Acota $S_{4000}$ por debajo de forma rigurosa, redondeando cada $\mu_t^2$ hacia abajo a múltiplos de $10^{-40}$. Resultado: $C_{4000}(3/4)\le3{,}695183<3{,}6952$. Con $y=0$ reproduce $\sum_{t\le4000}(t+1)^{-2}$.
   - `codigo/comprobacion_cota.py` recalcula $B/(2\lambda_0)$ con los primos reales en los 9 casos del resultado 3, y coinciden todos: 0,9413, 1,0189, 0,9834, 1,0104 (aquí la tabla da 1,0105, diferencia de redondeo), 1,0629, 0,9952, 1,0437, 0,9924 y 1,0193.

**Qué descansa en un solo programa:** nada del resultado. Cada número del §3 lo calcularon dos programas escritos de forma distinta. La estimación límite $C^*(3/4)\approx3{,}6950$ es solo una extrapolación (c).

## 6. Qué queda abierto

- El orden de $f(n)$: entre $\log n\cdot\log\log n/\log\log\log n$ (infinitas veces) y $(\log n)^2$ (siempre). Aquí solo cambia la constante.
- El óptimo de este método. No sé si otras ponderaciones de $k$ bajan de $C^*(3/4)$ (c). Tampoco uso los niveles $a\ge2$ de Kummer, y el lema 4 desperdicia los primos pequeños. Cualquiera de las dos cosas podría bajar la constante.
- La convergencia es lenta: en $\lambda_0=2000$ la cadena aún necesita $C\approx3{,}8$.
- No está formalizado en Lean.

## 7. Reproducir

Todo cabe en un hilo y en unos minutos (`codigo/`; las salidas están en `datos/`):
```
python3 -I comparar_constantes.py          # exacto, ~2 min de CPU
python3 -I constante_union.py 3 4 4000     # C_T(3/4)
python3 -I constante_barrido.py 3 4 4000
python3 -I comprobar_cadena.py
cc -O2 -o cota_explicita cota_explicita.c -lm
./cota_explicita 2000 3.8 3 4 ; python3 -I cota_explicita_b.py 2000 3.8 3 4
./cota_explicita 1000 6.5 0 1 ; python3 -I cota_explicita_b.py 1000 6.5 0 1
```
