# Erdős #354: el mayor entero no representable $G(\alpha,\beta)$ en todo el cuadrado $[14,15)\times[17,18)$, y el mínimo exacto de $G$ en 91 clases de partes enteras

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos354 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional (umbrales exactos). La primera pregunta (base 2, cociente irracional) ya tiene respuesta afirmativa; esto no la toca, y tampoco la variante con $\gamma\in(1,2)$. Amplía la tabla de 16 celdas del informe de este sitio (28-07-2026) a las 4096 celdas de lado $1/64$ del cuadrado que contiene $(10\sqrt2,10\sqrt3)$, es decir, 256 veces el área.

## 1. Enunciado y notación

Para $\alpha,\beta>0$ sean $a_n=\lfloor2^n\alpha\rfloor$, $b_n=\lfloor2^n\beta\rfloor$ ($n\ge0$), y $\mathcal P(\alpha,\beta)$ el conjunto de sumas finitas $\sum_{s\in S}a_s+\sum_{t\in T}b_t$ con índices distintos (valores repetidos cuentan por separado; la suma vacía es $0$). Escribo $G(\alpha,\beta)=\max(\mathbb Z_{>0}\setminus\mathcal P)$, el mayor entero positivo no representable ($G=\infty$ si la sucesión no es completa). Celda diádica: $C_d(K,M)=[K/2^d,(K+1)/2^d)\times[M/2^d,(M+1)/2^d)$. Sea $Q=[14,15)\times[17,18)$, que es $\{\lfloor\alpha\rfloor=14,\lfloor\beta\rfloor=17\}$ y contiene $(10\sqrt2,10\sqrt3)$. Sus 4096 celdas de lado $1/64$ son $C_6(K,M)$ con $896\le K<960$, $1088\le M<1152$.

## 2. Qué se sabía (búsqueda del 24-12-2026)

- **Informe del sitio** (/report/354, 28-07-2026): el lema de propagación (lema 2 abajo), $G(10\sqrt2,10\sqrt3)=558$ y la tabla exacta de $G$ en las 16 celdas $C_6(K,M)$, $904\le K\le907$, $1108\le M\le1111$ (área $1/256$ de $Q$), con su reparto en 256 subceldas de lado $1/256$. Ningún otro valor de $G$.
- **La primera pregunta está resuelta** (sí). Según la wiki de `plasma-ai/erdos` (E0354), hay una prueba en Lean aceptada por Conjectures.io (registro de JenW1N; artículo de Kohlmeyer y Kruer) y un manuscrito de Yu y Chen (repositorio `Andrewyzzz/erdos354`, completitud fuerte). La misma wiki recoge certificados de completitud para pares concretos de cociente racional (página `research/erdos_354/connections`, lema 354.4), sin umbrales exactos. El repositorio `1337isnot1337/solved-conjectures` afirma (sin arbitraje) la conjetura de Hegyvári completa: completitud (fuerte) si $\alpha/\beta\notin2^{\mathbb Z}$ y uno de los dos no es racional diádico. Todos excluyen los pares con ambos parámetros diádicos.
- **No encontré** ningún otro valor de $G$, ni tablas de $G$ fuera de las 16 celdas, ni el mínimo de $G$ sobre una clase de partes enteras. Busqué en: la página del problema en este sitio (solo el informe, ningún envío), MathMining (0 filas sobre #354), la wiki, reclamaciones e investigación de plasma-ai/erdos, los repositorios de GitHub sobre «erdos 354» (los cuatro citados y una plantilla vacía de vibemathing), búsqueda de código en GitHub (tres consultas con los valores y términos clave), los issues de teorth/erdosproblems y el repositorio de verificación `pw/erdosproblemaday-verification` (no tiene ficheros de #354).

**Lo nuevo es** el mapa exacto de $G$ en 4038 de las 4096 celdas de lado $1/64$ del cuadrado $[14,15)\times[17,18)$ (resultado 1), la prueba de que las otras 58 celdas contienen pares incompletos (resultado 2) y el mínimo exacto de $G$ en 91 clases de partes enteras (resultado 3). **Ya era público**: el lema de propagación (lema 2), $G(10\sqrt2,10\sqrt3)=558$ y la tabla de las 16 celdas del informe del sitio, que reproduzco; y la respuesta afirmativa a la primera pregunta, que esto no toca.

## 3. Resultados

### Resultado 1 (d): mapa exacto de $G$ en 4038 de las 4096 celdas de $Q$

En 4038 celdas de lado $1/64$, **todo** par $(\alpha,\beta)$ de la celda (cociente racional o irracional, diádico o no) da una sucesión completa, y $G$ queda determinado exactamente:

- en 3773 celdas $G$ es constante (899 valores distintos, de 207 a 2073);
- en las otras 265, $G$ es constante en cada una de unas subceldas diádicas explícitas de profundidad $\le12$;
- en la unión de las 4038 celdas, $207\le G\le73\,038$. El máximo se alcanza exactamente en $[14669/1024,\,58677/4096)\times[573/32,\,36673/2048)$.

La tabla completa está en `datos/table64_Q16.csv` y las subceldas en `datos/Q16.txt`. Reproduce **exactamente** las 16 celdas publicadas: es el bloque de filas 904–907 y columnas 1108–1111 del extracto siguiente. Filas $K$ y columnas $M$; un número es el valor constante de $G$ en la celda y $x^*$ indica una celda no constante con mínimo $x$:

| $K\backslash M$ | 1104 | 1105 | 1106 | 1107 | 1108 | 1109 | 1110 | 1111 | 1112 | 1113 | 1114 | 1115 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 902 | 400 | 400 | 400 | 400 | 643 | 643 | 643 | 643 | 1165 | 1307 | 890 | 890 |
| 903 | 400 | 400 | 400 | 400 | 643 | 643 | 643 | 643 | 1165 | 1165 | 890 | 890 |
| 904 | 419 | 419 | 419 | 419 | **558** | **558** | **784** | **784** | 332 | 332 | 332 | 332 |
| 905 | 419 | 419 | 419 | 419 | **558** | **558** | **1322** | **784** | 332 | 332 | 332 | 332 |
| 906 | 419 | 419 | 803 | 803 | **569** | **569** | **870** | **870** | 332 | 332 | 332 | 332 |
| 907 | 419 | 419 | 1243 | 1312 | **569** | **569** | **870** | **870** | 332 | 332 | 332 | 332 |
| 908 | 619 | 619 | 1172 | 1784 | 780 | 780 | 647 | 647 | 560 | 560 | 673 | 673 |
| 909 | 619 | 1359 | 945 | 945 | 780 | 780 | 647 | 647 | 560 | 560 | 673 | 673 |
| 910 | 1198 | 1129 | 605 | 605 | 719 | 719 | 1233 | 1233 | 571 | 571 | 876 | 876 |
| 911 | 1833* | 1143 | 605 | 1499 | 719 | 719 | 778 | 778 | 571 | 571 | 876 | 876 |

A resolución $1/256$, de las 64 608 subceldas de esas 4038 celdas, 64 581 tienen $G$ constante.

**Mínimo.** $\min_Q G=207=14\cdot17-14-17$, y $G=207$ exactamente en el rectángulo $[14,14+\tfrac1{16})\times[17,17+\tfrac18)$ (área $1/128$). La cota $G\ge207$ vale en **todo** $Q$, incluidas las 58 celdas restantes.

**Familia natural.** Para los 952 pares $(\sqrt a,\sqrt b)$ con $197\le a\le224$, $290\le b\le323$ (todos los pares de raíces de enteros no cuadrados que caen en $Q$), $G$ calculado punto a punto coincide siempre con la tabla. Va de $G(\sqrt{197},\sqrt{290})=207$ a $G(\sqrt{201},\sqrt{314})=14\,326$ (614 valores distintos; lista en `datos/sqrt_family.txt`).

### Resultado 2 (a)+(d): las otras 58 celdas contienen pares incompletos

Cada una de las 58 celdas restantes contiene un par **incompleto** explícito, con ambos parámetros diádicos y cociente racional que no es potencia de 2. Por tanto $G$ **no está acotado** en ninguna de esas celdas (lema 5), y ninguna tabla finita puede cubrir todo $Q$. Ejemplos, con el módulo $g$ que obstruye:

| par | cociente | $g$ | clases que faltan mód $g$ |
|---|---|---|---|
| $(14,\ 35/2)$ | $5/4$ | 7 | 5 de 7 |
| $(57/4,\ 285/16)$ | $5/4$ | 57 | 29 de 57 |
| $(14,\ 4487/256)$ | $641/512$ | 7 | 2 de 7 |
| $(115/8,\ 69/4)$ | $6/5$ | 23 | 5 de 23 |
| $(119/8,\ 17)$ | $8/7$ | 17 | 10 de 17 |

De los 58 pares, 37 están en la recta $\beta=\tfrac54\alpha$; la lista completa está en `datos/bad58.txt`. Por ejemplo, para $(14,35/2)$ los términos son $14\cdot2^n$, $17$ y $35\cdot2^j$; salvo el 17, todos son múltiplos de 7. Así que toda suma es $\equiv0$ o $3\pmod 7$, y ningún $m\equiv1,2,4,5,6\pmod7$ es representable.

Aun dentro de esas 58 celdas, $G$ queda determinado exactamente fuera de 2339 cuadrados de lado $2^{-16}$ (área total $2339/2^{32}\approx5{,}4\cdot10^{-7}$), y en esos cuadrados $G\ge917\,558$ (lema 3). Con el programa A solo, a profundidad 20 el resto baja a 4133 cuadrados de lado $2^{-20}$ (área $\approx3{,}8\cdot10^{-9}$, con $G\ge14\,680\,118$ en ellos), en las mismas 58 celdas. Todo par incompleto de $Q$ está en ese resto.

### Resultado 3 (d): mínimo exacto de $G$ en 91 clases de partes enteras

Para cada par de enteros con $2\le i\le14$ e $i+1\le j\le2i-1$ (así $\alpha\le\beta\le2\alpha$ en toda la clase $[i,i+1)\times[j,j+1)$), el mínimo de $G$ sobre la clase existe y se calcula exactamente.

- En las **63 clases con $\gcd(i,j)=1$, el mínimo es $ij-i-j$**, el número de Frobenius de $i$ y $j$. Se alcanza, por ejemplo, en el propio par entero $(i,j)$, cuyas sumas son exactamente $\{iu+jv:u,v\ge0\}$.
- En las 28 clases con $\gcd(i,j)>1$ los mínimos son: $(4,6)$:15, $(6,8)$:35, $(6,9)$:41, $(6,10)$:55, $(8,10)$:63, $(8,12)$:79, $(8,14)$:91, $(9,12)$:89, $(9,15)$:143, $(10,12)$:119, $(10,14)$:127, $(10,15)$:129, $(10,16)$:135, $(10,18)$:193, $(12,14)$:155, $(12,15)$:155, $(12,16)$:167, $(12,18)$:191, $(12,20)$:269, $(12,21)$:221, $(12,22)$:275, $(14,16)$:195, $(14,18)$:239, $(14,20)$:267, $(14,21)$:265, $(14,22)$:295, $(14,24)$:323 y $(14,26)$:351.

No es trivial: $ij-i-j$ **sí** es representable en muchos pares de la clase (en $Q$, 207 es suma de términos en 3008 de las 4096 celdas). La cota inferior la da otro entero no representable mayor.

## 4. Pruebas (a)

**Lema 1 (extensión).** Si $\mathcal P(C)\supseteq[L,L+W]$ y se añade un término $c\le W+1$, entonces $\mathcal P(C\cup\{c\})\supseteq[L,L+W]\cup[L+c,L+W+c]=[L,L+W+c]$. $\square$

**Lema 2 (certificado de celda; es el lema de propagación del informe, adaptado a celdas).** Sean $d\ge0$ y $K,M$ enteros con $K+1\le M$ y $M+1\le2K$. Sean $T_d=\{\lfloor K/2^{d-n}\rfloor,\lfloor M/2^{d-n}\rfloor:0\le n\le d\}$ (con multiplicidad), $P_d$ sus sumas de subconjuntos, $S$ su suma total, $g=\max\{m\in[1,\lfloor S/2\rfloor]:m\notin P_d\}$ ($g=0$ si no hay ninguno) y $W=S-2g-2$. Si $W\ge2K$, $W\ge2M-2K$ y $g<2K$, entonces $G(\alpha,\beta)=g$ para todo $(\alpha,\beta)\in C_d(K,M)$.

*Prueba.* (i) Si $\alpha\in[K/2^d,(K+1)/2^d)$ y $n\le d$, entonces $2^n\alpha\in[K/2^{j},(K+1)/2^{j})$ con $j=d-n$. Si $K=q2^j+r$ con $0\le r<2^j$, entonces $q\le K/2^j$ y $(K+1)/2^j\le q+1$, así que ese intervalo está dentro de $[q,q+1)$ y $a_n=q=\lfloor K/2^{d-n}\rfloor$. Igual para $\beta$. Así, el prefijo $a_0,b_0,\dots,a_d,b_d$ es $T_d$ en toda la celda, y $a_{d+1}\in\{2K,2K+1\}$, $b_{d+1}\in\{2M,2M+1\}$.

(ii) En la celda, $\alpha<(K+1)/2^d\le M/2^d\le\beta$ y $\beta<(M+1)/2^d\le2K/2^d\le2\alpha$. Luego, para todo $n$, $a_n\le b_n\le a_{n+1}$ y $a_{n+1}\le2a_n+1$, $b_{n+1}\le2b_n+1$.

(iii) $P_d$ es simétrico ($m\in P_d\iff S-m\in P_d$). Por la definición de $g$, $[g+1,\lfloor S/2\rfloor]\subseteq P_d$, y por simetría $[g+1,S-g-1]\subseteq P_d$: un intervalo de anchura $W$.

(iv) Se añaden en orden $a_{d+1},b_{d+1},a_{d+2},b_{d+2},\dots$. Sea $W'$ la anchura antes de cada paso. Primero, $a_{d+1}\le2K+1\le W+1$. Después, $b_{d+1}\le2M+1\le W+2K+1\le W+a_{d+1}+1$. Para $n\ge d+1$, $W'$ ya incluye $a_n+b_n$, y por (ii) $a_{n+1}\le2a_n+1\le a_n+b_n+1\le W'+1$. Tras añadir $a_{n+1}$, $W'$ incluye $b_n+a_{n+1}$, y $b_{n+1}\le2b_n+1\le b_n+a_{n+1}+1\le W'+1$. Por el lema 1, todo entero $\ge g+1$ está en $\mathcal P(\alpha,\beta)$.

(v) Si $g\ge1$: $g\notin P_d$ y todo término no usado es $\ge2K>g$, así que $g\notin\mathcal P(\alpha,\beta)$. Luego $G=g$. $\square$

**Lema 3 (cota inferior).** Si $m\notin P_d$ y $m<2K$ (con $K\le M$), entonces $G\ge m$ en toda la celda $C_d(K,M)$ (mismo argumento que (v)). $\square$

**Lema 4 (pares diádicos incompletos).** Sea $\alpha_0$ con $2^{n_0}\alpha_0=A$ entero y $n_0\ge0$ mínimo; para $n\ge n_0$, $a_n=A\,2^{n-n_0}$. Las sumas de términos distintos de esa cola son exactamente $\{Au:u\ge0\}$, porque todo $u$ es suma de potencias de 2 distintas. Análogo para $\beta_0$, con $B$ y $m_0$. Así $\mathcal P(\alpha_0,\beta_0)=\{p+Au+Bv:\ p\in P_{\mathrm{pref}},\ u,v\ge0\}$, donde $P_{\mathrm{pref}}$ son las sumas de los $n_0+m_0$ términos del prefijo. Si $g=\gcd(A,B)>1$ y alguna clase $r\bmod g$ no contiene ningún elemento de $P_{\mathrm{pref}}$, ningún $m\equiv r\pmod g$ es representable y el par es incompleto. $\square$

**Lema 5 ($G$ no acotada).** Sea $(\alpha_0,\beta_0)\in Q$ incompleto con $2^D\alpha_0,2^D\beta_0$ enteros. Para $D'\ge D$ y $(\alpha,\beta)\in C_{D'}(2^{D'}\alpha_0,2^{D'}\beta_0)$, el prefijo hasta $D'$ coincide con el de $(\alpha_0,\beta_0)$ (parte (i) del lema 2), y los términos posteriores son $\ge2^{D'+1}\cdot14$. Toda excepción $m<2^{D'+1}\cdot14$ de $(\alpha_0,\beta_0)$ lo es también de $(\alpha,\beta)$. Como $(\alpha_0,\beta_0)$ tiene excepciones arbitrariamente grandes, $\sup G=\infty$ en cualquier celda que lo contenga. $\square$

## 5. Método y comprobaciones

- **A** (`cellsA.c`): mapas de bits de 64 bits con desplazamiento-OR. Parte de cada celda $C_6$, intenta el lema 2 y, si falla, subdivide en 4 hasta profundidad 16 (o 20). Al pasar de profundidad $d$ a $d+1$ solo añade los dos términos nuevos.
- **B** (`verifyB.c`, escrito aparte): para cada subcelda certificada, recalcula todo a partir de $(d,K,M)$. Usa la mochila 0/1 clásica sobre un vector de bytes (bucle descendente, sin desplazamientos), recorre **entero** el intervalo $[g+1,S-g-1]$ sin usar la simetría, y comprueba cada desigualdad del lema 2.
- **C** (`masksC.c`): enumeración literal de los $2^{14}$ subconjuntos de índices (profundidad 6) o de los $2^{18}$ (profundidad 8), en orden de Gray.
- **D** (`pointsD.py`, `sampleD.py`): $G$ en puntos concretos, a partir de los suelos **del propio punto**: fracciones exactas, o `isqrt` para $\lfloor2^n\sqrt a\rfloor=\lfloor\sqrt{4^na}\rfloor$. Usa enteros de Python como mapas de bits y aplica el lema con los términos siguientes reales del punto.
- **E** (`greedyE.c`): búsqueda con retroceso desde el término mayor (poda por sumas de cola) en la sucesión completa, para cada $m\le X$.
- **F** (`badpoints.py`, `badcheckF.py`): el lema 4 y, por separado, el conjunto de sumas de **todos** los términos $\le2^{21}$.

Toda la aritmética es entera o racional exacta; no se usa coma flotante. (En E, `sqrtl` solo da una semilla que luego se corrige con comparaciones enteras.)

Comprobaciones:
1. Las 16 celdas publicadas: A da la tabla (5) del informe. C, a profundidad 8, reproduce su reparto en 256 subceldas: 558 (64), 569 (64), 784 (48), 870 (64), 1322 (16).
2. Partición: `tiling.py` comprueba que las 37 591 celdas diádicas de la salida de A (35 252 certificadas y 2339 no) forman una partición exacta de $Q$, sin huecos ni solapes.
3. B verifica las 35 252 subceldas certificadas, con 0 fallos.
4. C a profundidad 6: las 2897 celdas que A certifica a esa profundidad son exactamente las que certifica C, con los mismos $g$ y $W$. Las cotas del lema 3 que da C valen $\ge207$ en las 4096 celdas, con igualdad solo donde $G=207$.
5. D: un punto racional no diádico al azar (denominadores $3^a5^b$ y $3^a7^b$) en cada una de las 35 252 subceldas. El $G$ del punto coincide siempre con el de su subcelda. Lo mismo para los 952 pares $(\sqrt a,\sqrt b)$.
6. E: para $(10\sqrt2,10\sqrt3)$ hay exactamente 154 enteros $m\le10^6$ no representables, y el mayor es 558. Para $(\sqrt{201},\sqrt{314})$ hay 370, el mayor 14 326. Con $X=4\cdot10^5$, otros 4 pares de la familia coinciden con la tabla: $(\sqrt{197},\sqrt{290})$:207, $(\sqrt{224},\sqrt{323})$:2222, $(\sqrt{210},\sqrt{310})$:759 y $(\sqrt{203},\sqrt{317})$:1703.
7. F: para los 58 pares, el lema 4 da una clase $r\bmod g$ ausente. El cálculo directo confirma que esa clase entera falta hasta $2^{21}$ y que cada par tiene al menos 1151 excepciones en $(2^{20},2^{21}]$.
8. Resultado 3: A (mapas de bits) y C (máscaras) coinciden en las 91 clases: el mismo número de celdas certificadas a profundidad 6, el mismo mínimo certificado, y todas las cotas inferiores son mayores o iguales que ese mínimo.
9. A a profundidad 20 (solo A): las mismas 58 celdas, y el resto tiene área $3{,}76\cdot10^{-9}$.

## 6. Qué queda abierto

- (c) Conjetura: $\min\{G(\alpha,\beta):\lfloor\alpha\rfloor=i,\lfloor\beta\rfloor=j\}=ij-i-j$ para todos los coprimos $i<j<2i$. Comprobado aquí para $i\le14$; no tengo prueba.
- La estructura exacta del conjunto de pares incompletos dentro de las 58 celdas. Si la conjetura de Hegyvári es cierta (afirmada, sin arbitraje, en el repositorio citado), en $Q$ solo son incompletos pares con ambos parámetros diádicos, porque el cociente nunca es potencia de 2 en $Q$.
- El comportamiento de $G$ cerca de esos pares, otras clases de partes enteras y la variante con base $\gamma\in(1,2)$.

## 7. Reproducir

Desde un directorio vacío: `zsh codigo/reproducir.sh codigo`. Compila A, B, C y E (`cc -O3`), ejecuta todo lo anterior y escribe los ficheros de `datos/`. Tarda menos de 2 minutos con 1 hilo. Pasos principales:

```
./cellsA 6 896 960 1088 1152 16 > Q16.txt          # A: mapa de Q
python3 -I tiling.py Q16.txt 6 896 960 1088 1152    # partición exacta
./verifyB 16 < Q16.txt                              # B: verificación independiente
./masksC 6 896 960 1088 1152 > masks6.txt           # C: máscaras, cotas inferiores
./masksC 8 3616 3632 4432 4448                      # C: 256 subceldas del informe
python3 -I sampleD.py Q16.txt                       # D: puntos y familia sqrt
python3 -I badpoints.py Q16.txt 6 > bad58.txt       # F: pares incompletos
python3 -I badcheckF.py bad58.txt
./greedyE 200 300 1000000                           # E: retroceso, 10*sqrt2, 10*sqrt3
python3 -I survey.py .                              # Resultado 3 (A y C)
```

Núcleo de A (la prueba del lema 2 en cada celda):

```c
long g = find_g(P, S);          /* mayor m <= S/2 ausente, 0 si no hay */
long W = S - 2*g - 2;           /* [g+1, S-g-1] dentro de P */
int geom = (K+1 <= M) && (M+1 <= 2*K);
if (geom && 2*K+1 <= W+1 && 2*M+1 <= W+2*K+1 && g < 2*K)  /* G = g en la celda */
```
