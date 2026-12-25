# Erdős #153: valor exacto para conjuntos de Sidon de 14 elementos, $S_{\min}(14)=1014$ y $f(14)=338/35$

**Código y datos:** https://github.com/Mandrilsquad1441/erdos-resultados/tree/main/erdos153 (las rutas `codigo/…` y `datos/…` que cita este texto están en esa carpeta del repositorio).

**Tipo:** resultado parcial y computacional: un valor exacto finito nuevo, con su minimizador, y la unicidad del minimizador para $n=13$ y $n=14$. **No** decide si $f(n)\to\infty$.

## 1. Enunciado y notación

Sea $A$ un conjunto de Sidon de $n$ enteros, es decir, todas las sumas $a_i+a_j$ con $i\le j$ son distintas. Escribo $A+A=\{s_1<\dots<s_t\}$, con $t=\binom{n+1}{2}$, y

$$S(A)=\sum_{i=1}^{t-1}(s_{i+1}-s_i)^2,\qquad S_{\min}(n)=\min_{|A|=n}S(A),\qquad f(n)=\frac{S_{\min}(n)}{t},$$

que es la normalización del enunciado formal de la página del problema. La pregunta es si $f(n)\to\infty$. Traslado $A$ para que $\min A=0$ y llamo $D=\max A$ (el diámetro). $\mathrm{OGR}(k)$ es la menor longitud de una regla de Golomb de $k$ marcas (OEIS A003022). Para $1\le m\le s$, $L(m,s)$ es el mínimo de la suma de los cuadrados de $m$ enteros positivos que suman $s$.

## 2. Qué se sabía (búsqueda del 25-12-2026)

- **itsfinidi** (envío zzdge4, PARTIAL, 20-12-2026; repositorio itsfinidi/erdos-153-sidon-gaps): $S_{\min}(n)$ y todos los minimizadores para $n\le12$, la cota de corte del diámetro $S(A)\ge L(t-1,2D)$ (su Teorema 1) y resultados asintóticos. La revisión del sitio reprodujo $n\le10$ y, el 23-12, también $n=11,12$, con minimizador único salvo reflexión.
- **David Balsa** (envío mgnd6v, VERIFIED, 23-12-2026; repositorio davidbp87-droid/erdos-153-sidon-gaps): $S_{\min}(11)=476$, $S_{\min}(12)=642$ y $S_{\min}(13)=794$, con el minimizador $\{0,2,9,12,32,47,48,72,76,90,98,103,109\}$. No afirma que sea único; la revisión del sitio rehízo la búsqueda para $D\in[106,133]$, apoyándose en los valores conocidos de OGR sin recalcularlos, y anota que el mínimo solo se alcanza con $D=109$, pero no dice cuántos conjuntos lo alcanzan.
- **Resultados asintóticos**, que no dan valores para un $n$ concreto: Liu (diámetro $(1+o(1))n^2$) y Kapoor (cota logarítmica), ambos en la wiki de plasma-ai/erdos; Yi Yu (Zenodo 24701351, cotas logarítmicas); C. Davis con Codex (repositorio 1337isnot1337/solved-conjectures: $\liminf f\ge22{,}13$ y una construcción con $f=O(\log n)$); jsprieto10/erdos-sidon-bounds (24-12-2026: $\liminf\ge30{,}14$); mrm-vdb/sidon-gap-bounds ($30{,}58$).
- **Dónde más busqué** (volví a mirarlo todo el 25-12-2026, justo antes de redactar): la página del problema y sus dos envíos; los datos de MathMining (solo hay dos filas sobre #153, las dos citadas); GitHub (repositorios «erdos-153», «erdos 153» y «sidon gaps», los últimos commits de los repositorios citados, los 108 repositorios de rolottr y una búsqueda de código con los valores clave); los issues de teorth/erdosproblems; OEIS (no aparecen ni la sucesión 2, 8, 18, 42, 74, 126, 198, 254, 376 ni 476, 642, 794). **No encontré ningún valor para $n=14$.**

## 3. Resultados

### Resultado 1 (d): $S_{\min}(14)=1014$

$$S_{\min}(14)=1014,\qquad f(14)=\frac{1014}{105}=\frac{338}{35}\approx9{,}657.$$

El mínimo se alcanza en

$$A_{14}=\{0,1,6,17,25,43,46,58,93,97,107,120,127,129\}\qquad(D=129=\mathrm{OGR}(14)+2),$$

y, salvo la reflexión $A\mapsto129-A$, **es el único minimizador** de 14 elementos. Sus 104 huecos suman $258=2D$.

### Resultado 2 (d): unicidad para $n=13$

El minimizador de Balsa para $n=13$ es el único salvo reflexión (no solo el diámetro 109: también el conjunto). Para $n=11$ y $n=12$ mi búsqueda confirma la unicidad que ya había comprobado la revisión de zzdge4. Además, los valores $\mathrm{OGR}(k)$, $k\le14$, en que se apoya el rango de diámetros se recalculan aquí desde cero, y $S_{\min}(13)=794$ se reproduce también empezando en $D=78$, sin usar $\mathrm{OGR}(13)$.

### Tabla (d)

| $n$ | $t$ | $S_{\min}(n)$ | $f(n)$ | $D^*$ | $\mathrm{OGR}(n)$ | minimizadores salvo reflexión |
|---|---|---|---|---|---|---|
| 8 | 36 | 198 | 11/2 = 5,500 | 35 | 34 | 2 |
| 9 | 45 | 254 | 254/45 ≈ 5,644 | 44 | 44 | 1 |
| 10 | 55 | 376 | 376/55 ≈ 6,836 | 60 | 55 | 1 |
| 11 | 66 | 476 | 238/33 ≈ 7,212 | 76 | 72 | 1 |
| 12 | 78 | 642 | 107/13 ≈ 8,231 | 96 | 85 | 1 |
| 13 | 91 | 794 | 794/91 ≈ 8,725 | 109 | 106 | 1 * |
| **14** | 105 | **1014** * | **338/35 ≈ 9,657** * | 129 * | 127 | 1 * |

Con * marco lo que no encontré publicado. Los valores con $n\le13$ ya eran públicos (itsfinidi para $n\le12$, Balsa para $n=13$); aquí solo los recalculo como control. $D^*$ es el diámetro del minimizador.

**Lo nuevo es** el valor $S_{\min}(14)=1014$ (es decir, $f(14)=338/35$), el minimizador $A_{14}$ y la prueba computacional, hecha con tres programas independientes, de que no hay ningún conjunto de Sidon de 14 elementos con $S<1014$; además, la unicidad salvo reflexión del minimizador para $n=13$ y para $n=14$. **No es nuevo:** los valores para $n\le13$, el minimizador de $n=13$, la cota de corte del lema 2 (Teorema 1 de itsfinidi) ni los valores de OGR.

## 4. Lemas y pruebas (a)

**Lema 1 (repartos equilibrados).** Para $1\le m\le s$, con $q=\lfloor s/m\rfloor$ y $r=s-mq$,
$$L(m,s)=(m-r)q^2+r(q+1)^2=\max_{k\ge0}\big[(2k+1)s-k(k+1)m\big].$$
En consecuencia, $L(\cdot,s)$ es convexa en $m$ y $L(m,s+1)-L(m,s)=2q+1>0$.

*Prueba.* Si dos partes cumplen $g\ge h+2$, cambiar $(g,h)$ por $(g-1,h+1)$ baja la suma de cuadrados en $2(g-h-1)>0$. Por tanto, en un óptimo todas las partes valen $q$ o $q+1$, y hay exactamente $r$ partes iguales a $q+1$; eso da la primera expresión, que es igual a $(2q+1)s-q(q+1)m$. Si $g_k=(2k+1)s-k(k+1)m$, entonces $g_k-g_{k-1}=2(s-km)$, que es $\ge0$ si $k\le q$ y $<0$ si $k\ge q+1$; así que el máximo sobre $k$ es $g_q$. Un máximo de funciones afines de $m$ es convexo. Por último, el reparto equilibrado de $s+1$ se obtiene subiendo una parte de $q$ a $q+1$. $\square$

**Lema 2 (corte del diámetro; es el Teorema 1 de itsfinidi).** $S(A)\ge L(t-1,2D)$. Por tanto, si $S(A)\le U$, entonces $D\le D_{\max}(U)$, el mayor $D$ con $L(t-1,2D)\le U$.

*Prueba.* Los $t-1$ huecos son enteros $\ge1$ que suman $s_t-s_1=2D$. Por el lema 1, $L(t-1,\cdot)$ es creciente. $\square$

Para $n=14$ y $U=1014$: $L(104,322)=1006$ y $L(104,324)=1020$, así que $D\le161$. Además $D\ge\mathrm{OGR}(14)=127$.

**Lema 3 (reflexión).** $S(D-A)=S(A)$, porque $(D-A)+(D-A)=2D-(A+A)$ tiene los mismos huecos en orden inverso. Por tanto basta buscar conjuntos con $a_2-a_1\le a_n-a_{n-1}$.

**Lema 4 (sumas definitivas).** Supongamos colocadas las marcas bajas $0=l_1<\dots<l_a$ y las altas $h_1<\dots<h_b=D$, de modo que las $r=n-a-b$ marcas restantes están en $(l_a,h_1)$. Entonces toda suma futura $X+m$ ($X$ por colocar, $m\in A$) cumple $l_a<X+m<h_1+D$. Como $l_a=l_a+0$ y $h_1+D$ ya son sumas, los huecos de $A+A$ contenidos en $[0,l_a]$ y en $[h_1+D,2D]$ ya son definitivos. Las $u=t-\binom{a+b+1}{2}$ sumas que faltan son enteros distintos entre sí y de las sumas ya fijadas, situados en los huecos entre sumas fijadas consecutivas dentro de $[l_a,h_1+D]$.

*Prueba.* $X>l_a$ y $m\ge0$ dan $X+m>l_a$; $X<h_1$ y $m\le D$ dan $X+m<h_1+D$. Las sumas son todas distintas porque el conjunto final es de Sidon. $\square$

**Lema 5 (cota del reparto).** Sean $\ell_1,\dots,\ell_K$ las longitudes de los huecos entre sumas fijadas consecutivas de $[l_a,h_1+D]$, y $j_k$ el número de sumas que faltan y caerán en el hueco $k$ ($\sum_kj_k=u$, $0\le j_k\le\ell_k-1$). El coste final de esa zona (la suma de los cuadrados de los huecos finales de $A+A$ dentro de $[l_a,h_1+D]$) es al menos $\sum_kL(j_k+1,\ell_k)$. Por tanto:

(o) si $K+u>\ell:=\sum_k\ell_k=h_1+D-l_a$ no hay completación posible, y en otro caso el coste es $\ge L(K+u,\ell)$;

(i) para todo $\lambda$ real, ese coste es $\ge\sum_k\min_{0\le j<\ell_k}\big[L(j+1,\ell_k)+\lambda j\big]-\lambda u$;

(ii) ese coste es $\ge\sum_k\ell_k^2-G_u$, donde $G_u$ es la suma de los $u$ mayores valores de la familia de ganancias $\delta_k(i)=L(i,\ell_k)-L(i+1,\ell_k)$, con $1\le i\le\ell_k-1$.

*Prueba.* El hueco $k$ queda partido en $j_k+1$ trozos enteros positivos que suman $\ell_k$. (o): en total hay $K+u$ huecos enteros positivos que suman $\ell$; se aplica el lema 1. (i): se suma y se resta $\lambda\sum_kj_k=\lambda u$ y se minimiza cada término por separado. (ii): $\ell_k^2-L(j_k+1,\ell_k)=\sum_{i\le j_k}\delta_k(i)$ es una suma de $j_k$ ganancias del hueco $k$; en total son $u$ ganancias de la familia, y su suma es como mucho $G_u$. Por el lema 1, $\delta_k(i)$ decrece en $i$, así que un voraz con montículo calcula $G_u$ exactamente. $\square$

**Lema 6 (espacio).** Si entre dos marcas $x<y$ de $A$ hay exactamente $k-2$ marcas, entonces $y-x\ge\mathrm{OGR}(k)\ge\binom k2$, porque esas $k$ marcas forman una regla de Golomb con $\binom k2$ diferencias positivas distintas, todas $\le y-x$.

**Teorema (d).** Para cada $D\in[127,161]$ la búsqueda exhaustiva, podada solo con los lemas 3 a 6, no encuentra ningún conjunto de Sidon de 14 elementos y diámetro $D$ con $S<1014$. Los diámetros $D>161$ quedan excluidos por el lema 2, y los $D<127$ son imposibles. Como $S(A_{14})=1014$, se sigue que $S_{\min}(14)=1014$. La unicidad sale de una pasada que lista todos los conjuntos con $S\le1014$; esa pasada es, por sí sola, una tercera comprobación completa del valor.

## 5. Método y comprobaciones

Hay seis programas, todos en `codigo/`.

- **P1** (`p1.c`, C, un hilo por proceso): coloca las marcas alternando entre el extremo bajo y el alto. Guarda $A+A$ como un mapa de 512 bits y filtra los candidatos con máscaras: rechaza $x$ si algún $x+m$ ya es suma, o si $2x$ lo es. La cota es la de los lemas 4 y 5(i), con $\lambda$ buscado por bisección. Para el espacio usa $\mathrm{OGR}(k)$ con $k\le13$ (lema 6). En modo 0 busca $S<U$ y baja $U$ cuando encuentra algo mejor; en modo 1 lista todos los conjuntos con $S\le U$.
- **P2** (`p2.c`, C, escrito aparte): comprueba Sidon con el conjunto de diferencias y guarda las sumas en una lista ordenada. Elige el lado dinámicamente: bajo si $l_a\le D-h_1$ y alto en otro caso. La cota es la de los lemas 4 y 5(ii), calculada con un montículo. Para el espacio usa solo $\binom k2$, sin tabla de OGR.
- **OGR** (`ogr.c`): calcula $\mathrm{OGR}(k)$ desde cero para $k=3,\dots,14$, con una búsqueda de izquierda a derecha sobre un conjunto de diferencias de 128 bits, usando solo los valores ya calculados.
- **Fuerza bruta** (`brute.py`, Python): recorre literalmente todos los subconjuntos de $\{0,\dots,D\}$ con $n$ elementos que contienen $0$ y $D$, para $n\le8$ y $D$ hasta el corte del lema 2.
- **Tercero** (`tercero.c`, C, escrito aparte de P1 y P2): búsqueda por los dos extremos, con la poda más simple posible: los huecos definitivos del lema 4 más $L(K+u,\ell)$ del lema 5(o) para la zona central, y $\mathrm{OGR}(k)$ (A003022) para el espacio. Para repartir el trabajo admite fijar $a_2$ y $a_{n-1}$.
- **`verifica.py`** (Python): comprueba el lema 1 numéricamente, los minimizadores y la cobertura de los registros.

Comprobaciones:

1. **Fuerza bruta.** Para $n=3,\dots,8$ da $S_{\min}=8,18,42,74,126,198$ y $2,1,3,2$ minimizadores salvo reflexión para $n=5,\dots,8$. El modo 1 de P1 da los mismos números.
2. **Reproducción de los valores publicados, sin suponer $\mathrm{OGR}(n)$.** Empezando en $D=\binom n2$ y con $U$ libre, P1 y P2 dan $S_{\min}(n)=8,18,42,74,126,198,254,376$ para $n=3,\dots,10$ ($n=2$ es trivial: $S(\{0,1\})=2$). Con el P1 definitivo: $n=11$ desde $D=55$ y $U$ libre da 476 ($1{,}17\cdot10^7$ nodos, 2,6 s); $n=12$ desde $D=66$ con $U=643$ da 642 ($5{,}85\cdot10^7$ nodos, 19 s); $n=13$ desde $D=78$ con $U=795$ da 794 ($4{,}88\cdot10^8$ nodos, 165 s). Con P2: $n=11$ desde $D=55$ con $U=477$ da 476 ($5{,}2\cdot10^6$ nodos, 3,8 s); $n=12$ desde $D=66$ con $U=643$ da 642 ($6{,}75\cdot10^7$ nodos, 65 s); $n=13$ desde $D=78$ con $U=795$ da 794 ($5{,}51\cdot10^8$ nodos, 587 s). En todos los casos el minimizador encontrado es el publicado.
3. **OGR.** `ogr.c` da $\mathrm{OGR}(k)=3,6,11,17,25,34,44,55,72,85,106,127$ para $k=3,\dots,14$; para $\mathrm{OGR}(14)$ necesitó $1{,}21\cdot10^{10}$ nodos (401 s). Coincide con A003022.
4. **$n=14$ con P1 (modo 0).** Recorrió todos los $D\in[127,161]$. Lo hice en varias tandas, empezando con $U=1032$ (un conjunto encontrado antes, con $D=136$); el primer conjunto por debajo apareció en $D=129$ con $S=1014$. Los diámetros 128, 133, 139, 140 y 141 solo se recorrieron con $U=1032$: allí no apareció nada por debajo de 1032 y, por tanto, tampoco por debajo de 1014. Total de todas las pasadas: $2{,}73\cdot10^9$ nodos.
5. **$n=14$ con P2.** Recorrió todos los $D\in[127,161]$, cada uno en un proceso aparte, con $U=1014$ fijo, y no encontró ningún conjunto con $S<1014$: $2{,}20\cdot10^9$ nodos y 4219 s de CPU en total. Una pasada aparte de P2 en $D=129$ con $U=1015$ encuentra el mismo $A_{14}$ y nada mejor.
6. **Unicidad (P1, modo 1, $U=S_{\min}$).** $n=14$, $D\in[127,161]$: un solo conjunto con $S\le1014$, que es $A_{14}$ ($2{,}37\cdot10^9$ nodos, 1188 s; llegaron a hoja 258 conjuntos de Sidon completos, todos los demás con $S>1014$). $n=13$, $D\in[106,133]$: solo el de Balsa (171 millones de nodos). $n=12$ y $n=11$: solo los de itsfinidi. Como la búsqueda solo recorre conjuntos con $a_2-a_1\le a_n-a_{n-1}$, «único» quiere decir único salvo reflexión; en los cuatro minimizadores la desigualdad es estricta, así que su reflejado es otro conjunto, con el mismo $S$.
7. **Minimizadores y lema 1.** `verifica.py` comprueba con las definiciones que cada minimizador de la tabla es de Sidon, que tiene $t$ sumas distintas y que su $S$ es el indicado. También comprueba el lema 1: la fórmula coincide con el mínimo exacto calculado por programación dinámica para $s\le70$, y la identidad del máximo, la convexidad en $m$ y los incrementos en $s$ valen para $s\le600$.
8. **Tercer programa** (`tercero.c`). Empezando en $D=\binom n2$, lista exactamente los minimizadores publicados para $n=7,\dots,12$ (3, 2, 1, 1, 1 y 1 conjuntos salvo reflexión). Para $n=14$ y $U=1014$ (modo listado): $D=147,\dots,161$ completos, y $D=127,\dots,146$ repartidos en las 13 425 ramas $(a_2,a_{n-1})$ con $a_{n-1}-a_2\ge\mathrm{OGR}(12)=85$ y $D-a_{n-1}\ge a_2$, todas terminadas ($1{,}03\cdot10^{10}$ nodos). El único conjunto con $S\le1014$ es $A_{14}$, en la rama $(1,127)$ de $D=129$. Registros: `datos/tercero_n14_D127_146.txt` y `datos/tercero_n14_D147_161.txt`.

## 6. Qué queda abierto

Si $f(n)\to\infty$. La tabla crece ($f(14)-f(13)\approx0{,}93$), pero un número finito de valores no decide nada. $n=15$ no está hecho: con P1 calculo que costaría unas diez veces lo de $n=14$, y no lo he lanzado.

## 7. Reproducir

```
cc -O3 -march=native -o p1 p1.c && cc -O3 -march=native -o p2 p2.c && cc -O3 -march=native -o ogr ogr.c && cc -O3 -march=native -o tercero tercero.c
./ogr 14                          # OGR(3..14), unos 7 min
./p1 14 127 161 1014 1            # lista los conjuntos con S <= 1014 (modo 1)
./p2 14 127 161 1014              # P2: ningún S < 1014 (yo lo repartí por diámetros en 2 procesos)
./p2 14 129 129 1015              # P2 encuentra A_14
./p1 13 106 133 794 1             # unicidad para n = 13
./tercero 14 127 146 1014 1                 # tercer programa (lento sin repartir; ver datos/tercero_*)
./p1 13 78 133 795 0              # n = 13 sin suponer OGR(13); igual con ./p2 13 78 133 795
python3 -I brute.py               # n <= 8 por fuerza bruta
python3 -I verifica.py ../datos   # lema 1, minimizadores y cobertura de los registros
```

Los registros completos de las ejecuciones están en `datos/`: `n14v3_*.log` (P1, modo 0), `p2_n14_*.log` (P2), `m1_n*.log` (P1, modo 1), `v3_n*.log` y `p2_n1[123].log` (reproducción de $n=11,12,13$), `small_p1.log`, `small_p2.log`, `brute.log` y `ogr14.log`. Cada línea `D=… done nodes=… U=…` (P1) o `D=… nodes=… U=…` (P2) indica que ese diámetro se recorrió entero sin encontrar nada con $S<U$.
